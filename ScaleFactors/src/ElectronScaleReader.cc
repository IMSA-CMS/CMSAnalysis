

#include "CMSAnalysis/ScaleFactors/interface/ElectronScaleReader.hh"

using jsoncollector::Json::Value;

ElectronScaleReader:: ElectronScaleReader(std::string filename) : JSONReader(filename)
{

}
 std::map<std::string, ScaleFactor::ScaleFactorSet> ElectronScaleReader::loadScaleFactors(Value output)
{
    std::map<std::string, ScaleFactor::ScaleFactorSet> scaleFactorMap;

    Value allCorrections = output["corrections"];
    Value allData = allCorrections[0u]["data"]["content"][0u]["value"]["content"];
    std::vector<Value> allKey = {allData[0u]["content"], allData[1u]["content"], allData[0u]["content"][1u], allData[1u]["content"][1u], allData[0u]["content"][1u], allData[1u]["content"][1u]};

    // scale up is first and scale down is second, they are in pairs by key, goes 12, 6, 1
    
    for (size_t i = 0; i < allKey.size(); i++) 
    {
        double eta_min = allKey[i].asDouble();

        Value allContent = allKey[i]["content"];
        Value allEdges = allKey[i]["edges"];

        for (size_t k = 0; k < allEdges.size(); k++)
         {
             double pt_max = allEdges[k].asDouble();

            double nominal = 1, systUp = 1, systDown = 1; 
            for (size_t j = 0; j < allContent.size(); j++) 
            {
                
                if (j % 2 == 0)
                {
                    systUp = allContent[j]["value"].asDouble();
                }
                else if (j % 2  == 1) 
                {
                    systDown = allContent[j]["value"].asDouble();
                }
            }
            std::string etaMinString = std::to_string(eta_min);
            std::string ptMaxString = std::to_string(pt_max);
            scaleFactorMap[etaMinString + "_" + ptMaxString] = ScaleFactor::ScaleFactorSet(nominal, systUp, systDown);
            //std::cout << "Adding nominal scale factor for eta bin [" << eta_min << "] and pt bin [" << pt_max << "] with scale factor: " << nominal << std::endl;

        }
    }

    return scaleFactorMap;
}


