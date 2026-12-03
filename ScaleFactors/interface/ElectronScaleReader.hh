#ifndef ELECTRONSCALEREADER_HH
#define ELECTRONSCALEREADER_HH

#include "CMSAnalysis/ScaleFactors/interface/JSONReader.hh"
#include "CMSAnalysis/ScaleFactors/interface/ScaleFactorReader.hh"
#include "CMSAnalysis/Utility/interface/ParticleCollection.hh"
#include "CMSAnalysis/Utility/interface/Particle.hh"
#include "CMSAnalysis/Modules/interface/EventInput.hh"
#include <iostream>
#include <memory>
#include <map>
#include <string>

class EventInput;

class ElectronScaleReader : public JSONReader 
{
public:
    ElectronScaleReader(std::string filename);
    BinningValue getBinningValue() const override { return BinningValue::Gain; }
protected:
    virtual std::map<std::string, ScaleFactor::ScaleFactorSet>  loadScaleFactors(jsoncollector::Json::Value output) override;
private:
    static std::string makeGainEtaKey(int gain, double etaMin, double etaMax);
};

#endif