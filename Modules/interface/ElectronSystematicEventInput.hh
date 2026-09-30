#ifndef ElectronSystematicEventInput_HH
#define ElectronSystematicEventInput_HH

#include "CMSAnalysis/Modules/interface/ProductionModule.hh"
#include "CMSAnalysis/Utility/interface/Event.hh"
#include "CMSAnalysis/Modules/interface/AnalyzerEventInput.hh"
#include "CMSAnalysis/Utility/interface/ScaleFactor.hh"
#include "CMSAnalysis/Modules/interface/SystematicEventInput.hh"
class LeptonScaleFactor;

class ElectronSystematicEventInput : public SystematicEventInput
{
public:
	// Constructor: takes the EventInterface pointer and desired variation
	ElectronSystematicEventInput(const EventInterface **eventInterface,
						 ScaleFactor::SystematicType variation,
						 std::shared_ptr<LeptonScaleFactor> scaleFactor);


protected:
	virtual double getScale(const Particle &p) const override;

private:
	// Shared pointer to the scale factor reader for electrons
	std::shared_ptr<LeptonScaleFactor> electronScaleFactor;

};

#endif