#include <TFile.h>
#include <TKey.h>
#include <TCanvas.h>
#include <TGraphErrors.h>
#include <TList.h>
#include <algorithm>
#include <iostream>
#include <vector>
void dump_nlow()
{
    TFile *f = TFile::Open("H++SignalParameterFits.root");
    for (auto k : *f->GetListOfKeys())
    {
        TString n = ((TKey *)k)->GetName();
        if (!n.Contains("n_{low}")) continue;
        auto *c = (TCanvas *)f->Get(n);
        for (auto o : *c->GetListOfPrimitives())
        {
            auto *g = dynamic_cast<TGraphErrors *>(o);
            if (!g) continue;
            std::vector<std::vector<double>> pts;
            for (int i = 0; i < g->GetN(); ++i) pts.push_back({g->GetX()[i], g->GetY()[i], g->GetEY()[i]});
            std::sort(pts.begin(), pts.end());
            std::cout << "NLOW " << n << " :";
            for (auto &p : pts) std::cout << " " << p[0] << ":" << p[1] << "+-" << p[2];
            std::cout << std::endl;
        }
    }
}
