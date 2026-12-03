#ifndef ElectronSystematicEventInput_HH
#define ElectronSystematicEventInput_HH
#include "CMSAnalysis/Modules/interface/ProductionModule.hh"
#include "CMSAnalysis/Utility/interface/Event.hh"
#include "CMSAnalysis/Modules/interface/AnalyzerEventInput.hh"
#include "CMSAnalysis/Modules/interface/SystematicEventInput.hh"
class LeptonScaleFactor;

class ElectronSystematicEventInput : public SystematicEventInput
{
public:
	// Constructor: takes the EventInterface pointer and desired variation
	ElectronSystematicEventInput(const EventInput* eventInterface, ScaleFactor::SystematicType variation, std::shared_ptr<ScaleFactor> scaleFactor);

protected:
	virtual double getScale(const Particle &p) const override;

private:
	// Shared pointer to the scale factor reader for electrons
	std::shared_ptr<ScaleFactor> electronScaleFactor;
	const ScaleFactor* inputScaleFactor;
	const EventInput* sourceEventInput;
	bool isData;
};

#endif