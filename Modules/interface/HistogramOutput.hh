#ifndef HISTOGRAMOUTPUT_HH
#define HISTOGRAMOUTPUT_HH

#include "CMSAnalysis/Modules/interface/AnalysisModule.hh"
#include "CMSAnalysis/Modules/interface/Module.hh"
#include "CMSAnalysis/Utility/interface/ScaleFactor.hh"
#include <TH1.h>
#include <map>
#include <string>

class TObject;
class PtResolutionModule;
class HistogramPrototype;
class EventInput;

// An AnalysisModule designed to fill histograms into a Root file
// class HistogramOutput : public AnalysisModule
class HistogramOutput
{
  public:
    void writeObjects(TFile *outFile);
    // virtual void initialize() override {}; // Empty function
    //virtual void finalize() override;
    void finalize();

    // virtual bool process() override;    
    bool process();
    // Fills the histograms
    void addHistogram(std::shared_ptr<HistogramPrototype> hist); // Adds a HistogramPrototype* to histogram (the vector)
    // virtual void setInput(const EventInput *iInput) override;
    void addScaleFactor(std::shared_ptr<ScaleFactor> scaleFactor);

    void setInput(const EventInput* iInput) {input = iInput;}
    const EventInput* getInput() const {return input;}


    double eventWeightL(ScaleFactor::SystematicType type = ScaleFactor::SystematicType::Nominal, std::shared_ptr<ScaleFactor> scaleFactorToChange = nullptr) const;
  
    std::string getName() const
    {
        return "HistogramOutput";
    }

  protected:
    // This adds an object to the collection to be written.
    // All objects that use this method are duplicated for different filter categories
    // If you add two objects of the same name, the second will replace the first.
    void addObject(std::string path, std::string name, TObject *obj);

    // Gets objects from the collection.
    // These automatically get the version for the current filter category.
    // You do NOT need to consider filter names in your code - the implementation
    // takes care of that.  Simply code as though there was only one set of histograms,
    // and they will duplicate automatically as needed.
    TObject *getObject(const std::string &path, const std::string &name);
    const TObject *getObject(const std::string &path, const std::string &name) const;

    void makeHistogram(const std::string &name, const std::string &title, int nbins, double min, double max)
    {
        throw std::runtime_error("Don't use this function!");
    }

    // Creates a histogram from a HistogramPrototype* and adds it to the collection.
    void makeHistogram(std::shared_ptr<HistogramPrototype> h);

    // Convenient getter methods to access histograms
    TH1 *getHistogram(const std::string &path, const std::string &name);
    const TH1 *getHistogram(const std::string &path, const std::string &name) const
    {
        return dynamic_cast<const TH1 *>(getObject(path, name));
    }

    // Convenient function to fill a histogram by name
    void fillHistogram(const std::string &path, const std::string &name, std::vector<double> vectors,
                       double weight = 1.00);

   std::vector<std::string> getFilters() const {return currentFilters;}

  private:
    std::string getFilterPath();
    const EventInput* input = nullptr;

    // (path, name) -> TObject *
    std::map<std::tuple<std::string, std::string>, TObject *> objects;
    std::vector<std::shared_ptr<ScaleFactor>> scaleFactors;

    std::vector<std::shared_ptr<HistogramPrototype>> histograms;
    std::vector<std::string> currentFilters;

    float total = 0;
};

#endif
