#include "CMSAnalysis/Plans/interface/CommonOperations.hh"
//#include "CMSAnalysis/Modules/interface/JSONScaleFactor.hh"
#include "CMSAnalysis/ScaleFactors/interface/MultiYearScaleFactor.hh"
//#include "CMSAnalysis/Modules/interface/ElectronScaleFactor.hh"
//#include "CMSAnalysis/Modules/interface/MuonScaleFactor.hh"
#include "CMSAnalysis/Modules/interface/EventModule.hh"
#include "CMSAnalysis/ScaleFactors/interface/RootReader.hh"
#include "CMSAnalysis/ScaleFactors/interface/MuonJSONReader.hh"
#include "CMSAnalysis/ScaleFactors/interface/ElectronJSONReader.hh"
#include "CMSAnalysis/ScaleFactors/interface/ElectronScaleReader.hh"

//#include "CMSAnalysis/ScaleFactors/interface/MultiYearScaleFactorReader.hh"
#include "CMSAnalysis/ScaleFactors/interface/LeptonScaleFactor.hh"
#include "CMSAnalysis/ScaleFactors/interface/PileUpRootReader.hh"
#include "CMSAnalysis/ScaleFactors/interface/PileUpScaleFactor.hh"
#include "CMSAnalysis/ScaleFactors/interface/VariableScaleFactor.hh"

using std::make_shared;

void CommonOperations::addHiggsScaleFactors(std::shared_ptr<EventModule> eventMod)
{
   // auto pileUpScaleFactor = make_shared<MuonScaleFactor>("","");
   // auto recoScaleFactor = make_shared<MultiYearScaleFactorReader>();
    
    auto pileUpScaleFactor = make_shared<MultiYearScaleFactor>("PileupScaleFactor");
    auto pileUpScaleFactor2016Reader = make_shared<PileUpRootReader>("ScaleFactors/PileupHistogram-UL2016-100bins_withVar.root", "ScaleFactors/mcPileupUL2016.root", "pileup", "pu_mc", "pileup_plus", "pileup_minus");
    auto pileUpScaleFactor2016 = make_shared<PileUpScaleFactor>("PileupScaleFactor2016", pileUpScaleFactor2016Reader);
    pileUpScaleFactor->addScaleFactor("2016", pileUpScaleFactor2016);
    auto pileUpScaleFactor2017Reader = make_shared<PileUpRootReader>("ScaleFactors/PileupHistogram-UL2017-100bins_withVar.root", "ScaleFactors/mcPileupUL2017.root", "pileup", "pu_mc", "pileup_plus", "pileup_minus");
    auto pileUpScaleFactor2017 = make_shared<PileUpScaleFactor>("PileupScaleFactor2017", pileUpScaleFactor2017Reader);
    pileUpScaleFactor->addScaleFactor("2017", pileUpScaleFactor2017);
    auto pileUpScaleFactor2018Reader = make_shared<PileUpRootReader>("ScaleFactors/PileupHistogram-UL2018-100bins_withVar.root", "ScaleFactors/mcPileupUL2018.root", "pileup", "pu_mc", "pileup_plus", "pileup_minus");
    auto pileUpScaleFactor2018 = make_shared<PileUpScaleFactor>("PileupScaleFactor2018", pileUpScaleFactor2018Reader);
    pileUpScaleFactor->addScaleFactor("2018", pileUpScaleFactor2018);
    auto pileUpScaleFactor2016APVReader = make_shared<PileUpRootReader>("ScaleFactors/PileupHistogram-UL2016-100bins_withVar.root", "ScaleFactors/mcPileupUL2016.root", "pileup", "pu_mc", "pileup_plus", "pileup_minus");
    auto pileUpScaleFactor2016APV = make_shared<PileUpScaleFactor>("PileupScaleFactor2016APV", pileUpScaleFactor2016APVReader);
    pileUpScaleFactor->addScaleFactor("2016APV", pileUpScaleFactor2016APV);


   // Muon Reco
//auto recoScaleFactorReader = make_shared<MultiYearScaleFactorReader>();
    auto muonScaleFactor = make_shared<MultiYearScaleFactor>("MuonRecoScaleFactor");
    auto muonScaleFactorReader2016 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_RECO_2016_schemaV2.json");
    auto muonScaleFactor2016 = LeptonScaleFactor::create("MuonRecoScaleFactor2016", muonScaleFactorReader2016, ParticleType::muon());
    muonScaleFactor->addScaleFactor("2016", muonScaleFactor2016);
    auto muonScaleFactorReader2017 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_RECO_2017_schemaV2.json");
    auto muonScaleFactor2017 = LeptonScaleFactor::create("MuonRecoScaleFactor2017", muonScaleFactorReader2017, ParticleType::muon());
    muonScaleFactor->addScaleFactor("2017", muonScaleFactor2017);
    auto muonScaleFactorReader2018 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_RECO_2018_schemaV2.json");
    auto muonScaleFactor2018 = LeptonScaleFactor::create("MuonRecoScaleFactor2018", muonScaleFactorReader2018, ParticleType::muon());
    muonScaleFactor->addScaleFactor("2018", muonScaleFactor2018);
    auto muonScaleFactorReader2016APV = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_RECO_2016_preVFP_schemaV2.json");
    auto muonScaleFactor2016APV = LeptonScaleFactor::create("MuonRecoScaleFactor2016APV", muonScaleFactorReader2016APV, ParticleType::muon());
    muonScaleFactor->addScaleFactor("2016APV", muonScaleFactor2016APV);

    // Trigger 
    auto triggerScaleFactorReader = make_shared<MultiYearScaleFactor>("MuonTriggerScaleFactor");
    auto muonTriggerScaleFactorReader2016APV = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_HLT_2016_preVFP_schemaV2.json");
    auto muonTriggerScaleFactor2016APV = LeptonScaleFactor::create("MuonTriggerScaleFactor2016APV", muonTriggerScaleFactorReader2016APV, ParticleType::muon());
    triggerScaleFactorReader->addScaleFactor("2016APV", muonTriggerScaleFactor2016APV);
    auto muonTriggerScaleFactorReader2016 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_HLT_2016_schemaV2.json");
    auto muonTriggerScaleFactor2016 = LeptonScaleFactor::create("MuonTriggerScaleFactor2016", muonTriggerScaleFactorReader2016, ParticleType::muon());
    triggerScaleFactorReader->addScaleFactor("2016", muonTriggerScaleFactor2016);
    auto muonTriggerScaleFactorReader2017 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_HLT_2017_schemaV2.json");
    auto muonTriggerScaleFactor2017 = LeptonScaleFactor::create("MuonTriggerScaleFactor2017", muonTriggerScaleFactorReader2017, ParticleType::muon());
    triggerScaleFactorReader->addScaleFactor("2017", muonTriggerScaleFactor2017);
    auto muonTriggerScaleFactorReader2018 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_HLT_2018_schemaV2.json");
    auto muonTriggerScaleFactor2018 = LeptonScaleFactor::create("MuonTriggerScaleFactor2018", muonTriggerScaleFactorReader2018, ParticleType::muon());
    triggerScaleFactorReader->addScaleFactor("2018", muonTriggerScaleFactor2018);

    // IDISO
    auto iDISOScaleFactorReader = make_shared<MultiYearScaleFactor>("MuonIDISOScaleFactor");
    auto muonIDISOScaleFactorReader2016APV = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_IDISO_2016_preVFP_schemaV2.json");
    auto muonIDISOScaleFactor2016APV = LeptonScaleFactor::create("MuonIDISOScaleFactor2016APV", muonIDISOScaleFactorReader2016APV, ParticleType::muon());
    iDISOScaleFactorReader->addScaleFactor("2016APV", muonIDISOScaleFactor2016APV);
    auto muonIDISOScaleFactorReader2016 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_IDISO_2016_schemaV2.json");
    auto muonIDISOScaleFactor2016 = LeptonScaleFactor::create("MuonIDISOScaleFactor2016", muonIDISOScaleFactorReader2016, ParticleType::muon());
    iDISOScaleFactorReader->addScaleFactor("2016", muonIDISOScaleFactor2016);
    auto muonIDISOScaleFactorReader2017 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_IDISO_2017_schemaV2.json");
    auto muonIDISOScaleFactor2017 = LeptonScaleFactor::create("MuonIDISOScaleFactor2017", muonIDISOScaleFactorReader2017, ParticleType::muon());
    iDISOScaleFactorReader->addScaleFactor("2017", muonIDISOScaleFactor2017);
    auto muonIDISOScaleFactorReader2018 = make_shared<MuonJSONReader>("ScaleFactors/ScaleFactors_Muon_highPt_IDISO_2018_schemaV2.json");
    auto muonIDISOScaleFactor2018 = LeptonScaleFactor::create("MuonIDISOScaleFactor2018", muonIDISOScaleFactorReader2018, ParticleType::muon());
    iDISOScaleFactorReader->addScaleFactor("2018", muonIDISOScaleFactor2018);

    // Electron
    auto electronScaleFactorReader = make_shared<MultiYearScaleFactor>("ElectronScaleFactor");
    auto electronScaleFactorReader2016APV = make_shared<ElectronJSONReader>("ScaleFactors/2016APVelectron.json");
    auto electronScaleFactor2016APV = LeptonScaleFactor::create("ElectronScaleFactor2016APV", electronScaleFactorReader2016APV, ParticleType::electron());
    electronScaleFactorReader->addScaleFactor("2016APV", electronScaleFactor2016APV);
    auto electronScaleFactorReader2016 = make_shared<ElectronJSONReader>("ScaleFactors/2016electron.json");
    auto electronScaleFactor2016 = LeptonScaleFactor::create("ElectronScaleFactor2016", electronScaleFactorReader2016, ParticleType::electron());
    electronScaleFactorReader->addScaleFactor("2016", electronScaleFactor2016);
    auto electronScaleFactorReader2017 = make_shared<ElectronJSONReader>("ScaleFactors/2017electron.json");
    auto electronScaleFactor2017 = LeptonScaleFactor::create("ElectronScaleFactor2017", electronScaleFactorReader2017, ParticleType::electron());
    electronScaleFactorReader->addScaleFactor("2017", electronScaleFactor2017);
    auto electronScaleFactorReader2018 = make_shared<ElectronJSONReader>("ScaleFactors/2018electron.json");
    auto electronScaleFactor2018 = LeptonScaleFactor::create("ElectronScaleFactor2018", electronScaleFactorReader2018, ParticleType::electron());
    electronScaleFactorReader->addScaleFactor("2018", electronScaleFactor2018);

    //Electron Energy Scale Factor
    auto electronEnergyScaleFactorReader = make_shared<MultiYearScaleFactor>("ElectronEnergyScaleFactor");
    auto electronEnergyScaleFactorReader2016APV = make_shared<ElectronScaleReader>("ScaleFactors/2016preVFPEGM_ScaleUnc.json");
    auto electronEnergyScaleFactor2016APV = LeptonScaleFactor::create("ElectronEnergyScaleFactor2016APV", electronEnergyScaleFactorReader2016APV, ParticleType::electron());
    electronEnergyScaleFactorReader->addScaleFactor("2016APV", electronEnergyScaleFactor2016APV);
    auto electronEnergyScaleFactorReader2016 = make_shared<ElectronScaleReader>("ScaleFactors/2016postVFPEGM_ScaleUnc.json");
    auto electronEnergyScaleFactor2016 = LeptonScaleFactor::create("ElectronEnergyScaleFactor2016", electronEnergyScaleFactorReader2016, ParticleType::electron());
    electronEnergyScaleFactorReader->addScaleFactor("2016", electronEnergyScaleFactor2016);
    auto electronEnergyScaleFactorReader2017 = make_shared<ElectronScaleReader>("ScaleFactors/2017EGM_ScaleUnc.json");
    auto electronEnergyScaleFactor2017 = LeptonScaleFactor::create("ElectronEnergyScaleFactor2017", electronEnergyScaleFactorReader2017, ParticleType::electron());
    electronEnergyScaleFactorReader->addScaleFactor("2017", electronEnergyScaleFactor2017);
    auto electronEnergyScaleFactorReader2018 = make_shared<ElectronScaleReader>("ScaleFactors/2018EGM_ScaleUnc.json");
    auto electronEnergyScaleFactor2018 = LeptonScaleFactor::create("ElectronEnergyScaleFactor2018", electronEnergyScaleFactorReader2018, ParticleType::electron());
    electronEnergyScaleFactorReader->addScaleFactor("2018", electronEnergyScaleFactor2018);

    // auto recoScaleFactor = make_shared<MultiYearScaleFactor<LeptonScaleFactor>>("MuonRecoScaleFactor", muonScaleFactor, ParticleType::muon());
    // auto iDISOScaleFactor = make_shared<MultiYearScaleFactor<LeptonScaleFactor>>("MuonIDISOScaleFactor", iDISOScaleFactorReader, ParticleType::muon());
    // auto triggerScaleFactor = make_shared<MultiYearScaleFactor<LeptonScaleFactor>>("MuonTriggerScaleFactor", triggerScaleFactorReader, ParticleType::muon());
    // auto electronScaleFactor = make_shared<MultiYearScaleFactor<LeptonScaleFactor>>("ElectronScaleFactor", electronScaleFactorReader, ParticleType::electron());

    // auto recoScaleFactor = make_shared<MultiYearScaleFactor>("MuonRecoScaleFactor");
    // auto iDISOScaleFactor = make_shared<MultiYearScaleFactor>("MuonIDISOScaleFactor");
    // auto triggerScaleFactor = make_shared<MultiYearScaleFactor>("MuonTriggerScaleFactor");
    // auto electronScaleFactor = make_shared<MultiYearScaleFactor>("ElectronScaleFactor");

    auto preFireScaleFactor = make_shared<VariableScaleFactor>("L1PreFireScaleFactor", "PreFiringWeight", "PreFiringWeightUp", "PreFiringWeightDown");

    eventMod->addScaleFactor(preFireScaleFactor);
    eventMod->addScaleFactor(muonScaleFactor);
    //std::cout << "Added scale factor" << std::endl;
    eventMod->addScaleFactor(iDISOScaleFactorReader);
    //std::cout << "Added IDISO scale factor" << std::endl;
    eventMod->addScaleFactor(triggerScaleFactorReader);
    //std::cout << "Added trigger scale factor" << std::endl;
    eventMod->addScaleFactor(electronScaleFactorReader);
    //std::cout << "Added electron scale factor" << std::endl;
    eventMod->addScaleFactor(pileUpScaleFactor);

    eventMod->addScaleFactor(electronEnergyScaleFactorReader);
}