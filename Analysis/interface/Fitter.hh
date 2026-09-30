#ifndef FITTER_HH
#define FITTER_HH

#include "CMSAnalysis/Analysis/interface/FitFunctionCollection.hh"
#include "CMSAnalysis/Analysis/interface/FitFunctionParameterization.hh"
#include "CMSAnalysis/Analysis/interface/HistVariable.hh"
#include <TCanvas.h>
#include <TFile.h>
#include <TGraph.h>
#include <TH1.h>
#include <map>

class Fitter
{
  public:
    Fitter(const std::string &functionFile, std::string fitTextFile, const std::string &parameterRootFile,
           std::string parameterizationFuncFile);
    ~Fitter();

    void setFunctionRootOutput(const std::string &name);
    void setFunctionOutput(std::string name);
    void setParameterizationRootOutput(const std::string &name);
    void setParameterizationOutput(std::string name);

    void loadFunctions(FitFunctionCollection fitFunctions);
    // void loadHistogram(const std::vector<string>& histNames);

    void fitFunctions(std::unordered_map<std::string, TH1 *> &histograms);
    void parameterizeFunctions(std::unordered_map<std::string, double> &xData, const std::string &genSim,
                               const std::string &reco, const std::string &var, const HistVariable &histVar);

    const FitFunctionCollection &getFunctions() const
    {
        return functions;
    }
    void setFunctions(const FitFunctionCollection &newFunctions)
    {
        functions = newFunctions;
    }

  private:
    static void fitExpressionFormula(TH1 *histogram, FitFunction &fitFunction);
    static void fitDSCB(TH1 *histogram, FitFunction &fitFunction);
    static void fitPowerLaw(TH1 *histogram, FitFunction &fitFunction);
    static void fitDoubleGaussian(TH1 *histogram, FitFunction &fitFunction);
    static void fitGausLogPowerNorm(TH1 *hist, FitFunction &func);
    static void fitVoigt(TH1 *histogram, FitFunction &fitFunction);

    // Insert blank TF1* function ptr which will have the fitted function written to
    static void fitSingleFunction(TH1* histogram, SimpleFitFunction& function, TFile* rootFile = nullptr);

    static FitFunctionCollection fitFunctions(const std::vector<std::pair<TH1*, std::shared_ptr<SimpleFitFunction>>>& histogramPairs,
        std::string rootFileName);
    // FitFunctionCollection parameterizeFunctions(std::unordered_map<double, TF1*>& xData, const std::string &genSim,
    //     const std::string &reco, const std::string &var, const HistVariable &histVar);
    static FitFunctionParameterization parameterizeFunction(std::string name,
        const std::unordered_map<double, SimpleFitFunction*>& xData, TFile* rootFile);

  private:
    static void fitExpressionFormula(TH1 *histogram, SimpleFitFunction &fitFunction);
    static void fitDSCB(TH1 *histogram, SimpleFitFunction &fitFunction);
    static void fitPowerLaw(TH1 *histogram, SimpleFitFunction &fitFunction);
    static void fitDoubleGaussian(TH1 *histogram, SimpleFitFunction &fitFunction);
    static void fitGausLogPowerNorm(TH1 *hist, SimpleFitFunction &func);
    static void fitVoigt(TH1 *histogram, SimpleFitFunction &fitFunction);

    static std::shared_ptr<SimpleFitFunction> fitPowerLawToGraph(TGraph* graph, std::string name);
};

#endif
