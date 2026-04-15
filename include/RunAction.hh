#ifndef RUN_ACTION_HH
#define RUN_ACTION_HH

#include "G4UserRunAction.hh"
#include "globals.hh"
#include <fstream>

class RunAction : public G4UserRunAction
{
public:
    RunAction();
    virtual ~RunAction();

    void BeginOfRunAction(const G4Run*) override;
    void EndOfRunAction(const G4Run*) override;

    // ======================
    // SCAN CONTROL
    // ======================
    void SetScanPosition(double x, double y);
    void AddCounts(int count);

private:
    double fScanX;
    double fScanY;

    int fTotalCounts;
};

#endif