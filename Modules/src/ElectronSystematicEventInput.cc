#include "CMSAnalysis/Modules/interface/ElectronSystematicEventInput.hh"
#include "CMSAnalysis/Utility/interface/FileParams.hh"

// Constructor, just forwards eventInterface to the base class and stores variation
ElectronSystematicEventInput::ElectronSystematicEventInput(const EventInput* eventInterface, ScaleFactor::SystematicType variation2, std::shared_ptr<ScaleFactor> scaleFactor)
	: SystematicEventInput(eventInterface, variation2),
	  electronScaleFactor(scaleFactor),
	  inputScaleFactor(electronScaleFactor.get()),
	  sourceEventInput(eventInterface),
	  isData(eventInterface->getFileParams()->getProcess() == "Data")
{
	if (!isData)
		inputScaleFactor = electronScaleFactor->getScaleFactorForInput(eventInterface);
}

double ElectronSystematicEventInput::getScale(const Particle &p) const
{
	if (isData)
		return 1.0;

	// Get the scale factor for this electron from the ScaleFactor object
	ScaleFactor::SystematicType variation = getVariation();
	double scale = inputScaleFactor->getScaleFactor(sourceEventInput, p, variation);

	return scale;
}
