#include <TFile.h>
#include <TKey.h>
#include <TCanvas.h>
#include <TGraphErrors.h>
#include <TF1.h>
#include <TList.h>
#include <TString.h>
#include <iostream>
void dump_pts(const char *fname)
{
    TFile *f = TFile::Open(fname);
    for (auto k : *f->GetListOfKeys())
    {
        TString n = ((TKey *)k)->GetName();
        if (!(n.EndsWith("parameter #sigma") || n.EndsWith("parameter #alpha_{high}"))) continue;
        auto *c = (TCanvas *)f->Get(n);
        if (!c) continue;
        for (auto o : *c->GetListOfPrimitives())
        {
            auto *g = dynamic_cast<TGraphErrors *>(o);
            if (!g) continue;
            TF1 *fn = nullptr;
            for (auto p : *g->GetListOfFunctions()) if (!fn) fn = dynamic_cast<TF1 *>(p);
            if (!fn) continue;
            TString s = n;
            s.ReplaceAll("Channel - ", "").ReplaceAll(" | GenSim -  | Projection - ", " ").ReplaceAll(" |  parameter ", " ");
            std::cout << "PTS " << s << " :";
            for (int i = 0; i < g->GetN(); ++i)
                std::cout << " " << g->GetX()[i] << ":" << g->GetY()[i] << "/" << fn->Eval(g->GetX()[i]);
            std::cout << std::endl;
        }
    }
}
