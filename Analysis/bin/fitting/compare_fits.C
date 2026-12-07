#include <TFile.h>
#include <TKey.h>
#include <TCanvas.h>
#include <TGraphErrors.h>
#include <TF1.h>
#include <TList.h>
#include <TString.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
void compare_fits(const char *fname)
{
    TFile *f = TFile::Open(fname);
    for (auto k : *f->GetListOfKeys())
    {
        TString n = ((TKey *)k)->GetName();
        const char *names[] = {"#alpha_{low}", "#alpha_{high}", "n_{low}", "n_{high}", "#mu", "#sigma"};
        bool nonNorm = false;
        for (auto s : names) if (n.EndsWith(TString("parameter ") + s)) nonNorm = true;
        if (!nonNorm) continue;
        auto *c = (TCanvas *)f->Get(n);
        if (!c) continue;
        for (auto o : *c->GetListOfPrimitives())
        {
            auto *g = dynamic_cast<TGraphErrors *>(o);
            if (!g) continue;
            TF1 *fn = nullptr;
            for (auto p : *g->GetListOfFunctions()) if (!fn) fn = dynamic_cast<TF1 *>(p);
            if (!fn) { std::cout << "REL nofit " << n << std::endl; continue; }
            std::vector<double> devs;
            for (int i = 0; i < g->GetN(); ++i)
            {
                if (g->GetX()[i] > 1300) continue;
                const double y = g->GetY()[i];
                devs.push_back(std::abs(fn->Eval(g->GetX()[i]) - y) / std::max(std::abs(y), 1e-12));
            }
            std::sort(devs.begin(), devs.end());
            const double median = devs.empty() ? 0 : devs[devs.size() / 2];
            std::cout << "REL " << median << " " << n << std::endl;
            int nGood = 0;
            for (const double d : devs) if (d < 0.1) ++nGood;
            std::cout << "GOOD " << nGood << " " << n << std::endl;
        }
    }
}
