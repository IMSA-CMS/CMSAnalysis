

#include "CMSAnalysis/ScaleFactors/interface/ElectronScaleReader.hh"

using jsoncollector::Json::Value;

ElectronScaleReader:: ElectronScaleReader(std::string filename) : JSONReader(filename)
{

}

std::string ElectronScaleReader::makeGainEtaKey(int gain, double etaMin, double etaMax)
{
    return std::to_string(gain) + "_" +
        std::to_string(etaMin) + "_" +
        std::to_string(etaMax);
}

std::map<std::string, ScaleFactor::ScaleFactorSet> ElectronScaleReader::loadScaleFactors(Value output)
{
    std::map<std::string, ScaleFactor::ScaleFactorSet> scaleFactorMap;
    
     const Value& corrections = output["corrections"];
     if (!corrections.isArray())
         return scaleFactorMap;

     for (size_t i = 0; i < corrections.size(); ++i)
     {
         const Value& yearData = corrections[i]["data"]["content"];
         if (!yearData.isArray())
             continue;

         for (size_t y = 0; y < yearData.size(); ++y)
         {
             const Value& valTypes = yearData[y]["value"]["content"];
             if (!valTypes.isArray())
                 continue;

             for (size_t v = 0; v < valTypes.size(); ++v)
             {
                 const std::string valType = valTypes[v]["key"].asString();
                 if (valType != "scaleup" && valType != "scaledown")
                     continue;

                 const Value& gains = valTypes[v]["value"]["content"];
                 if (!gains.isArray())
                     continue;

                 for (size_t g = 0; g < gains.size(); ++g)
                 {
                     const int gain = gains[g]["key"].asInt();
                     const Value& etaData = gains[g]["value"];
                     const Value& edges = etaData["edges"][0u];
                     const Value& values = etaData["content"];

                     if (!edges.isArray() || !values.isArray() ||
                         edges.size() < 2 || values.size() != edges.size() - 1)
                         continue;

                     for (size_t e = 0; e + 1 < edges.size(); ++e)
                     {
                         const std::string key = makeGainEtaKey(
                             gain,
                             edges[e].asDouble(),
                             edges[e + 1].asDouble());

                         auto& scaleFactor = scaleFactorMap[key];
                         scaleFactor.nominal = 1.0;
                         if (valType == "scaleup")
                             scaleFactor.systUp = values[e].asDouble();
                         else
                             scaleFactor.systDown = values[e].asDouble();
                     }
                 }
             }
         }
     }

    return scaleFactorMap;
}


