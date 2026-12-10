#include "CMSAnalysis/Analysis/interface/SimpleFitFunction.hh"
#include "CMSAnalysis/Analysis/interface/FitFunctionCollection.hh"
#include "CMSAnalysis/Analysis/interface/Fitter.hh"
#include "CMSAnalysis/Analysis/interface/HiggsCompleteAnalysis.hh"
#include "CMSAnalysis/Analysis/interface/HiggsKansasStateAnalysis.hh"
#include "TF1.h"
#include "TGraph.h" 
#include "TH1.h"
#include <iostream>
#include <map>
// #include <stdexcept>
#include <string>
#include <vector>
#include "TROOT.h"


std::shared_ptr<SimpleFitFunction> fitProcess(const std::shared_ptr<Process> process, const HistVariable &histVar,
                const std::string &channelName, int min, int max, const std::vector<std::string>& systs, TFile* rootFile);

const std::vector<HistVariable> histogramTypes = {
    HistVariable(HistVariable::VariableType::InvariantMass, "", true, false),
    HistVariable(HistVariable::VariableType::InvariantMass, "", false, true),
};

// const std::string fitHistsName = "H++BackgroundFits.root";
const std::string fitHistsName = "H++BackgroundFits.root";
// const std::string fitParameterValueFile = "H++BackgroundFunctions.txt";
const std::string fitParameterValueFile = "H++BackgroundFunctions.txt";
// These don't do anything
const std::string parameterFits = "H++BackgroundParameterFits.root";
const std::string parameterFunctions = "H++BackgroundParameterFunctions.txt";

const std::map<std::string, std::pair<int, int>> bgsToRange = {
    {"Drell-Yan Background", {0, 1500}},            // 140-500
    {"QCD Background", {0, 1500}},                  // 200-2000
    {"ZZ Background", {0, 1500}},                   // 90-930
    {"WJets Background", {0, 1500}},                //
    {"t#bar{t}", {0, 1500}},
    {"Multiboson Background", {0, 1500}}, //
};

const int minData = 1; // originally 10

// run in batch mode for faster processing: root -b HiggsBackgroundFit.C+
void HiggsBackgroundFit(bool useKansasState = false)
{
    gROOT->SetBatch(kTRUE);
        //const auto analysis = HiggsKansasStateAnalysis();
    //remove(fitParameterValueFile.c_str());
    //remove(parameterFunctions.c_str());

    //Fitter fitter(fitHistsName, fitParameterValueFile, parameterFits, parameterFunctions);

//     auto rootFile = TFile::Open(outputHists.c_str(), "RECREATE");
//     if (!rootFile || rootFile->IsZombie())
//         throw std::runtime_error("Cannot create " + outputHists);
    auto rootFile = TFile::Open(fitHistsName.c_str(), "RECREATE");
    FitFunctionCollection allFunctions; 

    std::shared_ptr<FullAnalysis> analysis;
    if (useKansasState)
    {
        analysis = std::make_shared<HiggsKansasStateAnalysis>();
    }
    else 
    {
        analysis= std::make_shared<HiggsCompleteAnalysis>();
    }

    const auto systs = analysis->getSystematics();
    std::cout << "Loaded histograms\n";

    

    for (const auto &histVar : histogramTypes)
    {
        for (const auto &channel : analysis->getChannels())
        {
            if (channel->getName().find("ZPeak") != std::string::npos)
            {
                continue;
            }

            for (const auto &bgAndRange : bgsToRange)
            {
                const auto process =
                    channel->findProcess(bgAndRange.first);

                if (!process)
                {
                    std::cout
                        << "Could not find process '"
                        << bgAndRange.first
                        << "' in channel '"
                        << channel->getName()
                        << "'\n";

                        continue;
                }

                std::cout
                    << "Found background '"
                    << process->getName()
                    << "' in channel '"
                    << channel->getName()
                    << "'\n";

                if (useKansasState && (bgAndRange.first == "Multiboson Background" || bgAndRange.first == "t#bar{t}"))
                {
                    const auto removedName = bgAndRange.first == "Multiboson Background"
                        ? "Removed Multiboson" : "Removed t#bar{t}";
                    const auto removed = channel->findProcess(removedName);
                    if (removed)
                    {
                        process->setScale(1.0);
                        const auto keptHist = process->getHist(histVar, true);
                        const auto removedHist = removed->getHist(histVar, true);
                        const double keptYield = keptHist ? keptHist->Integral() : 0.0;
                        const double removedYield = removedHist ? removedHist->Integral() : 0.0;
                        std::cout << "Yield check for " << process->getName()
                                  << " | channel=" << channel->getName()
                                  << " | histogram=" << histVar.getName()
                                  << " | kept(unscaled)=" << keptYield
                                  << " | removed=" << removedYield;
                        if (keptYield > 0.0)
                        {
                            const double scale = (keptYield + removedYield) / keptYield;
                            process->setScale(scale);
                            const auto scaledKeptHist = process->getHist(histVar, true);
                            const double scaledKeptYield = scaledKeptHist ? scaledKeptHist->Integral() : 0.0;
                            std::cout << " | scale=" << scale
                                      << " | expected(kept+removed)=" << keptYield + removedYield
                                      << " | kept(scaled)=" << scaledKeptYield
                                      << " | difference=" << scaledKeptYield - (keptYield + removedYield)
                                      << '\n';
                        }
                        else
                        {
                            std::cout << " | scaling skipped: kept histogram integral is not positive\n";
                        }
                    }
                }

                auto func = fitProcess(process, histVar, channel->getName(), bgAndRange.second.first, bgAndRange.second.second, systs, rootFile);
                if (func)
                    allFunctions.insert(func);
            }
        }
    }
    allFunctions.saveFunctions(fitParameterValueFile, true);
    rootFile->Close();
    delete rootFile;
}


std::shared_ptr<SimpleFitFunction> fitProcess(const std::shared_ptr<Process> process, const HistVariable &histVar, const std::string &channelName,
                int min, int max, const std::vector<std::string>& systs, TFile* rootFile)
{
    TH1 *const selectedHist = process->getHist(histVar, true);
    if (!selectedHist || selectedHist->GetEntries() < minData)
    {
        return nullptr;
    }

    //std::string systDesc;
    //switch (histVar.getSystematicType())
    //{
    // case ScaleFactor::SystematicType::Nominal:
    //     systDesc = "Nominal";
    //     break;
    // case ScaleFactor::SystematicType::Up:
    //     systDesc = histVar.getSystematicName() + " Up";
    //     break;
    // case ScaleFactor::SystematicType::Down:
    //     systDesc = histVar.getSystematicName() + " Down";
    //     break;
    //}

    std::map<std::string, std::string> nameParams;
    nameParams["Process"] = process->getName();
    nameParams["Channel"] = channelName;
    nameParams["Projection"] = histVar.getName().substr(histVar.getName().find_last_of(" ") - 1, 1); // just X or Y
    //nameParams["systematic"] = systDesc;

    const std::string name = FitFunction::encodeName(nameParams);
    const auto title = "Higgs " + channelName + " " + process->getName();
    selectedHist->SetTitle(title.c_str());

    // const std::string name = process.getName() + "->" + channelName + "/" + histVar.getName() + " " + systDesc;

    std::cout << "Fitting " + name + "\n";
    FitFunction::FunctionType type = FitFunction::FunctionType::GausLogPowerNorm;
    auto func =
        SimpleFitFunction::createFunctionOfType(type, name, "", min, max);

        Fitter::fitSingleFunction(selectedHist, *func, rootFile);
        // print integral of func here
        std::cout << "Integral of fitted function: " << selectedHist->Integral() << '\n';

        // for (const auto &systName : systs)
        //         {
        //                 auto systHistVar = histVar;

        //                 systHistVar.setSystematic(ScaleFactor::SystematicType::Down, systName);
        //                 TH1 *histDown = process->getHist(systHistVar, true);

        //                 auto downFunction = SimpleFitFunction::createFunctionOfType(type, name, "", min, max);
        //                 Fitter::fitSingleFunction(histDown, *downFunction);

        //                 systHistVar.setSystematic(ScaleFactor::SystematicType::Up, systName);
        //                 TH1 *histUp = process->getHist(systHistVar, true);

        //                 // skip up and down histograms if empty
        //                 if (!histDown || histDown->GetEntries() == 0)
        //                 {
        //                     continue;
        //                 }

        //                 if (!histUp || histUp->GetEntries() == 0)
        //                 {
        //                     continue;
        //                 }
                        
        //                 auto upFunction = SimpleFitFunction::createFunctionOfType(type, name, "", min, max);
        //                 Fitter::fitSingleFunction(histUp, *upFunction);

        //                 func->addSystematic(systName, *upFunction->getFunction(), *downFunction->getFunction());
        //                 //fitProcess(*process, fitter, systHistVar, channel->getName(), bgAndRange.second.first,
        //                            //bgAndRange.second.second);
                    
        //         }

    //FitFunctionCollection currentFunctions;
    //currentFunctions.insert(name, func);
    //std::unordered_map<std::string, TH1 *> histogramMap = {{name, selectedHist}};

    //fitter.loadFunctions(currentFunctions);
    //fitter.fitFunctions(histogramMap);
    return func;
}
