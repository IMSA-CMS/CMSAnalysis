#include "CMSAnalysis/Modules/interface/ElectronSystematicEventInput.hh"
#include "CMSAnalysis/ScaleFactors/interface/LeptonScaleFactor.hh"

#include <cmath>

// Constructor, just forwards eventInterface to the base class and stores variation
ElectronSystematicEventInput::ElectronSystematicEventInput(const EventInterface **eventInterface,
														   ScaleFactor::SystematicType variation2,
														   std::shared_ptr<LeptonScaleFactor> scaleFactor)
	: SystematicEventInput(eventInterface, variation2), electronScaleFactor(scaleFactor)
{
}

double ElectronSystematicEventInput::getScale(const Particle &p) const
{
	// Get the scale factor for this electron from the ScaleFactor object
	ScaleFactor::SystematicType variation = getVariation();
	double scale = electronScaleFactor->getScaleFactor(this, variation);

	return scale;
}
