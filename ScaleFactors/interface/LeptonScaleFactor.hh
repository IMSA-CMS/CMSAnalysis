#ifndef LEPTONSCALEFACTOR_HH
#define LEPTONSCALEFACTOR_HH
#include "CMSAnalysis/ScaleFactors/interface/MapBasedScaleFactor.hh"
#include "CMSAnalysis/ScaleFactors/interface/ScaleFactorReader.hh"
#include "CMSAnalysis/Utility/interface/Lepton.hh"
#include "CMSAnalysis/Utility/interface/ParticleType.hh"
#include <map>
#include <set>
#include <vector>

class LeptonScaleFactor : public MapBasedScaleFactor
{

	public:
	static std::shared_ptr<LeptonScaleFactor> create(
		std::string name,
		std::shared_ptr<ScaleFactorReader> reader,
		ParticleType particleType);
	using MapBasedScaleFactor::getScaleFactor;
	double getScaleFactor(const EventInput* input, const Particle& particle,
	                      SystematicType type = SystematicType::Nominal) const override;
	
	protected:
	LeptonScaleFactor(
		std::string name,
		std::shared_ptr<ScaleFactorReader> reader,
		ParticleType particleType,
		ScaleFactorReader::BinningValue binningValue);
		virtual std::vector<std::string> getKey(const EventInput* input) const override;
		virtual std::string getKey(Lepton lepton) const;
		virtual double getSecondValue(Lepton lepton) const = 0;

	private:
		ParticleType particleType;
		ScaleFactorReader::BinningValue binningValue;
		std::map<double, std::set<std::pair<double, std::string>>> bins;
		struct GainEtaBin
		{
			int gain;
			double etaMin;
			double etaMax;
			std::string key;
		};
		std::vector<GainEtaBin> gainEtaBins;

};

class LeptonScaleFactorPt : public LeptonScaleFactor
{
	public:
		LeptonScaleFactorPt(std::string name, std::shared_ptr<ScaleFactorReader> reader, ParticleType particleType);

	protected:
		double getSecondValue(Lepton lepton) const override;
};

class LeptonScaleFactorGain : public LeptonScaleFactor
{
	public:
		LeptonScaleFactorGain(std::string name, std::shared_ptr<ScaleFactorReader> reader, ParticleType particleType);

	protected:
		double getSecondValue(Lepton lepton) const override;
};
#endif