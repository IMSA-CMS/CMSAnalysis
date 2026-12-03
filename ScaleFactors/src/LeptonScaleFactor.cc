#include "CMSAnalysis/ScaleFactors/interface/LeptonScaleFactor.hh"
#include "CMSAnalysis/ScaleFactors/interface/ScaleFactorReader.hh"
#include "CMSAnalysis/Modules/interface/EventInput.hh"
#include "CMSAnalysis/Utility/interface/Particle.hh"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include "CMSAnalysis/Utility/interface/FileParams.hh"

std::shared_ptr<LeptonScaleFactor> LeptonScaleFactor::create(
    std::string name,
    std::shared_ptr<ScaleFactorReader> reader,
    ParticleType particleType)
{
    switch (reader->getBinningValue())
    {
        case ScaleFactorReader::BinningValue::Pt:
            return std::make_shared<LeptonScaleFactorPt>(
                std::move(name), std::move(reader), particleType);
        case ScaleFactorReader::BinningValue::Gain:
            return std::make_shared<LeptonScaleFactorGain>(
                std::move(name), std::move(reader), particleType);
    }

    throw std::runtime_error("LeptonScaleFactor: unsupported reader binning value");
}

LeptonScaleFactor::LeptonScaleFactor(
    std::string name,
    std::shared_ptr<ScaleFactorReader> reader,
    ParticleType particleType,
    ScaleFactorReader::BinningValue binningValue)
    : MapBasedScaleFactor(name, reader),
      particleType(particleType),
      binningValue(binningValue)
{
	for (const auto& entry : getScaleFactorMap())
	{
		const std::string& key = entry.first;
		const size_t firstUnderscore = key.find('_');
		if (firstUnderscore == std::string::npos)
			throw std::runtime_error("LeptonScaleFactor: invalid bin key " + key);

		if (binningValue == ScaleFactorReader::BinningValue::Gain)
		{
			const size_t secondUnderscore = key.find('_', firstUnderscore + 1);
			if (secondUnderscore == std::string::npos ||
				key.find('_', secondUnderscore + 1) != std::string::npos)
				throw std::runtime_error("LeptonScaleFactor: invalid gain bin key " + key);

			const int gain = std::stoi(key.substr(0, firstUnderscore));
			const double etaMin = std::stod(key.substr(
				firstUnderscore + 1,
				secondUnderscore - firstUnderscore - 1));
			const double etaMax = std::stod(key.substr(secondUnderscore + 1));
			gainEtaBins.push_back({gain, etaMin, etaMax, key});
		}
		else
		{
			if (key.find('_', firstUnderscore + 1) != std::string::npos)
				throw std::runtime_error("LeptonScaleFactor: invalid pT bin key " + key);

			const double eta =
				std::stod(key.substr(0, firstUnderscore));
			const double pt =
				std::stod(key.substr(firstUnderscore + 1));
			bins[eta].insert({pt, key});
		}
	}
}

std::vector<std::string> LeptonScaleFactor::getKey(const EventInput* input) const
{
	// Implement your logic to retrieve the scale factor using the reader
	auto particles = input->getParticles(EventInput::RecoLevel::Reco, particleType);

	std::vector<std::string> keys;
	for (const auto& particle : particles)
	{
		auto leptonKey = getKey(particle);
		keys.push_back(leptonKey);
	}
	return keys;

}

double LeptonScaleFactor::getScaleFactor(
    const EventInput* input,
    const Particle& particle,
    SystematicType type) const
{
    if (input->getFileParams()->getProcess() == "Data")
        return 1.0;

    const std::string key = getKey(Lepton(particle));
    const auto entry = getScaleFactorMap().find(key);
    if (entry == getScaleFactorMap().end())
        throw std::runtime_error("Scale factor " + key + " not found!");

    return entry->second.getSystematic(type);
}

std::string LeptonScaleFactor::getKey(Lepton lepton) const
{
    if (getScaleFactorMap().empty())
        throw std::runtime_error("LeptonScaleFactor: scale factor map is empty");

    const double eta = lepton.getEta();
    const double absEta = std::abs(eta);
    const double second = getSecondValue(lepton);

    if (binningValue == ScaleFactorReader::BinningValue::Gain)
    {
        for (const GainEtaBin& bin : gainEtaBins)
        {
            if (second == bin.gain && absEta >= bin.etaMin && absEta < bin.etaMax)
                return bin.key;
        }

        throw std::runtime_error(
            "LeptonScaleFactor: no matching gain/eta bin for eta=" +
            std::to_string(absEta) +
            ", second=" +
            std::to_string(second));
    }

    for (auto etaIt = bins.rbegin(); etaIt != bins.rend(); ++etaIt)
    {
        if (etaIt->first >= absEta)
            continue;

        for (const std::pair<double, std::string>& ptBin : etaIt->second)
        {
            if (ptBin.first > second)
                return ptBin.second;
        }
    }

    throw std::runtime_error(
        "LeptonScaleFactor: no matching bin for eta=" +
        std::to_string(absEta) +
        ", second=" +
        std::to_string(second));
}   

LeptonScaleFactorPt::LeptonScaleFactorPt(
    std::string name,
    std::shared_ptr<ScaleFactorReader> reader,
    ParticleType particleType)
    : LeptonScaleFactor(
          name, reader, particleType, ScaleFactorReader::BinningValue::Pt)
{
}

double LeptonScaleFactorPt::getSecondValue(Lepton lepton) const
{
    return lepton.getPt();
}

LeptonScaleFactorGain::LeptonScaleFactorGain(
    std::string name,
    std::shared_ptr<ScaleFactorReader> reader,
    ParticleType particleType)
    : LeptonScaleFactor(
          name, reader, particleType, ScaleFactorReader::BinningValue::Gain)
{
}

double LeptonScaleFactorGain::getSecondValue(Lepton lepton) const
{
    return lepton.getInfo("Gain");
}
