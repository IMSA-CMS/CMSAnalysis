void FitTest()
{
	std::cout << "Starting FitTest()...\n";

    // loads functions from the text file
    FitFunctionCollection functions;
    try {
        functions = FitFunctionCollection::loadFunctions("H++SignalParameterFunctions.txt");
        std::cout << "Successfully read H++SignalParameterFunctions.txt\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Failed to load functions: " << e.what() << std::endl;
        return;
    }

    // accesses the internal map of functions
    auto& funcMap = functions.getFunctionsMap();

    if (funcMap.empty()) {
        std::cerr << "No functions were loaded. Check the file format or path.\n";
        return;
    }

    std::cout << "Loaded " << funcMap.size() << " functions:\n";

    // loops over each function and print details including parameter values and errors
    for (const auto& pair : funcMap)
    {
        const std::string& key = pair.first;  // function key, e.g., "\sigma_2"
        const SimpleFitFunction& func = *pair.second;

        const TF1* tf1 = func.getFunction();
        if (!tf1) {
            std::cerr << "Function '" << key << "' is null.\n";
            continue;
        }

        std::cout << "-----------------------------------------\n";
        std::cout << "Function name: " << key << "\n";
        std::cout << "TF1 formula: " << tf1->GetExpFormula("P") << "\n";
        std::cout << "Npar: " << tf1->GetNpar() << "\n";

        // prints parameter names, values, and errors
        std::cout << "Parameters and errors:\n";
        for (int i = 0; i < tf1->GetNpar(); ++i) {
            std::cout << "   " << tf1->GetParName(i)
                      << " = " << tf1->GetParameter(i)
                      << " ± " << tf1->GetParError(i) << "\n";
        }
    }

    std::cout << "FitTest() finished successfully.\n";
}

void FitTestParam()
{
    std::vector<FitFunctionParameterization> params;
    try {
        params = FitFunctionParameterization::loadFunctions("H++SignalParameterFunctions.txt");
    }
    catch (const std::exception& e) {
        std::cerr << "Failed to load: " << e.what() << std::endl;
        return;
    }
    std::cout << "Loaded " << params.size() << " parameterizations\n";
    for (const auto& p : params)
    {
        try {
            std::cout << "!!! PARAM " << p.getName()
                      << " | 500=" << p.evaluate(500, 500)
                      << " | 1000=" << p.evaluate(1000, 1000)
                      << " | 1500=" << p.evaluate(1500, 1500) << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "!!! PARAM " << p.getName() << " ERROR " << e.what() << "\n";
        }
    }
    std::cout << "FitTestParam() finished successfully.\n";
}
