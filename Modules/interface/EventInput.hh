#ifndef EVENTINPUT_HH
#define EVENTINPUT_HH

#include <memory>

#include "TVector2.h"
#include "Module.hh"
#include "CMSAnalysis/Utility/interface/ParticleCollection.hh"
#include "CMSAnalysis/Utility/interface/Lepton.hh"
#include "SimDataFormats/PileupSummaryInfo/interface/PileupSummaryInfo.h"
#include "SimDataFormats/GeneratorProducts/interface/GenEventInfoProduct.h"
#include "DataFormats/Common/interface/TriggerResults.h"
#include "FWCore/Common/interface/TriggerNames.h"
#include "CMSAnalysis/Utility/interface/ParticleType.hh"


class TFile;
class EventLoader;
class Selector;
class FileParams;
class EventInterface; // Added during the refactor; disabled to restore the original file.

class EventInput
{
public:
    virtual ~EventInput(){}

    enum class RecoLevel
    {
        Reco,
        GenSim
    };

    virtual ParticleCollection<Lepton> getLeptons(RecoLevel level) const;
    virtual ParticleCollection<Particle> getParticles(RecoLevel level, const ParticleType& particleType = ParticleType::none(), 
        bool includeSpecials = false) const = 0;
    virtual ParticleCollection<Particle> getJets(RecoLevel level) const = 0;
    virtual ParticleCollection<Particle> getSpecial(std::string key) const = 0;
    virtual double getEventQuantity(std::string key) const = 0;
    virtual int getNumPileUpInteractions() const = 0;
    virtual std::vector<double> getPDFWeights() const = 0;

    virtual std::vector<bool> getTriggerResults(std::string subProcess) const = 0;
    virtual std::vector<std::string> getTriggerNames(std::string subProcess) const= 0;
    
    virtual reco::Candidate::LorentzVector getMET() const = 0;
    virtual unsigned long long getEventIDNum() const = 0; 
    virtual long getRunNum() const = 0;
    virtual int getLumiBlock() const = 0;

    virtual const std::shared_ptr<FileParams> getFileParams() const = 0;

    virtual bool checkTrigger(std::string triggerName, std::string subProcess = "") const = 0;

    virtual const EventInterface** getEventInterface() const = 0;

private:
};

#endif
