#ifndef UNCERTAINTY_HH
#define UNCERTAINTY_HH

#include <utility>
#include "CMSAnalysis/Modules/interface/SystematicEventInput.hh"
#include "CMSAnalysis/Utility/interface/ScaleFactor.hh"

// template <typename T>
class Uncertainty
{
public:

	template <typename T>
	Uncertainty(std::in_place_type_t<T>, const EventInput* eventInterface);
	template <typename T>
	Uncertainty(std::in_place_type_t<T>, const EventInput* eventInterface, std::shared_ptr<ScaleFactor> scaleFactor);

	// Accessors for the Up and Down inputs
	SystematicEventInput *getUpInput() const { return upInput.get(); }
	SystematicEventInput *getDownInput() const { return downInput.get(); }

private:
	std::unique_ptr<SystematicEventInput> upInput;
	std::unique_ptr<SystematicEventInput> downInput;
};

template <typename T>
inline Uncertainty::Uncertainty(std::in_place_type_t<T>, const EventInput* eventInterface)
{
	upInput = std::make_unique<T>(eventInterface, ScaleFactor::SystematicType::Up);
	downInput = std::make_unique<T>(eventInterface, ScaleFactor::SystematicType::Down);
}

template <typename T>
inline Uncertainty::Uncertainty(std::in_place_type_t<T>, const EventInput* eventInterface, std::shared_ptr<ScaleFactor> scaleFactor)
{
	upInput = std::make_unique<T>(eventInterface, ScaleFactor::SystematicType::Up, scaleFactor);
	downInput = std::make_unique<T>(eventInterface, ScaleFactor::SystematicType::Down, scaleFactor);
}

#endif