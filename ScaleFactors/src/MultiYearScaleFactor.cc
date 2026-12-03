#include "CMSAnalysis/ScaleFactors/interface/MultiYearScaleFactor.hh"
#include "CMSAnalysis/ScaleFactors/interface/DummyScaleFactorReader.hh"
#include "CMSAnalysis/Modules/interface/EventInput.hh"
#include "CMSAnalysis/Utility/interface/FileParams.hh"
#include <stdexcept>
#include <iostream>
#include <memory>


MultiYearScaleFactor::MultiYearScaleFactor(std::string name)
	: MapBasedScaleFactor(name, std::make_shared<DummyScaleFactorReader>()) // Using a dummy reader since we don't read data directly here
{
}

void MultiYearScaleFactor::addScaleFactor(std::string year, std::shared_ptr<ScaleFactor> scaleFactor) 
{
	scaleFactors[year] = scaleFactor;
}

const ScaleFactor* MultiYearScaleFactor::getScaleFactorForInput(const EventInput* input) const
{
	auto yearIt = input->getFileParams()->getParameters().find("Year");
	if (yearIt == input->getFileParams()->getParameters().end())
	{
		throw std::runtime_error("Year not found in file parameters");
	}

	auto sfIt = scaleFactors.find(yearIt->second);
	if (sfIt == scaleFactors.end())
	{
		throw std::runtime_error("No scale factor found for year: " + yearIt->second);
	}

	return sfIt->second.get();
}

double MultiYearScaleFactor::getScaleFactor(const EventInput* input, ScaleFactor::SystematicType type) const
{
	if (input->getFileParams()->getProcess() == "Data")
 	{
	 	return 1.0; // No scale factor for data
 	}

	return getScaleFactorForInput(input)->getScaleFactor(input, type);
}

double MultiYearScaleFactor::getScaleFactor(
	const EventInput* input,
	const Particle& particle,
	ScaleFactor::SystematicType type) const
{
	if (input->getFileParams()->getProcess() == "Data")
	{
		return 1.0;
	}

	return getScaleFactorForInput(input)->getScaleFactor(input, particle, type);
}


std::vector<std::string> MultiYearScaleFactor::getKey(const EventInput* input) const
{
	throw std::runtime_error("getKey method is not implemented for MultiYearScaleFactor");
}