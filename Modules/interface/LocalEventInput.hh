#ifndef LOCALEVENTINPUT_HH
#define LOCALEVENTINPUT_HH

#include <memory>

#include "CMSAnalysis/Modules/interface/Module.hh"
#include "CMSAnalysis/Utility/interface/ParticleCollection.hh"
#include "SimDataFormats/PileupSummaryInfo/interface/PileupSummaryInfo.h"
#include "SimDataFormats/GeneratorProducts/interface/GenEventInfoProduct.h"
#include "DataFormats/Common/interface/TriggerResults.h"
#include "FWCore/Common/interface/TriggerNames.h"
#include "CMSAnalysis/Modules/interface/EventInput.hh"
#include "CMSAnalysis/Utility/interface/Lepton.hh"
#include "CMSAnalysis/Utility/interface/Event.hh"
class TFile;

class EventInterface;

class LocalEventInput : public EventInput
{
    public:
        LocalEventInput(const Event* event1);

        void setEventFile(const EventInput* eventFile);

        virtual ParticleCollection<Particle> getParticles(RecoLevel level, const ParticleType& particleType = ParticleType::none(),
            bool includeSpecials = false) const override;
        virtual ParticleCollection<Particle> getJets(RecoLevel level) const override;
        virtual ParticleCollection<Particle> getSpecial(std::string key) const override;
        virtual int getNumPileUpInteractions() const override;
        virtual double getEventQuantity(std::string key) const override;

        virtual std::vector<double> getPDFWeights() const override;
        virtual std::vector<bool> getTriggerResults(std::string subProcess) const override;
        virtual std::vector<std::string> getTriggerNames(std::string subProcess) const override;
        virtual reco::Candidate::LorentzVector getMET() const override;
        virtual unsigned long long getEventIDNum() const override; 
        virtual long getRunNum() const override; 
        virtual int getLumiBlock() const override;
        virtual bool checkTrigger(std::string triggerName, std::string subProcess) const override;
        virtual const std::shared_ptr<FileParams> getFileParams() const override;

        virtual const EventInterface** getEventInterface() const override;

    private:
        const Event* event = nullptr;
        const EventInput* eventFile = nullptr;
};
#endif