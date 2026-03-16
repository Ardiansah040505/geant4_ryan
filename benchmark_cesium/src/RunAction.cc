#include "RunAction.hh"

RunAction::RunAction()
{}

RunAction::~RunAction()
{}

void RunAction::BeginOfRunAction(const G4Run*)
{
    fOutputFiles.open("benchmark.csv");
    fOutputFiles << "EventID,Energy_MeV\n";

}

void RunAction::EndOfRunAction(const G4Run*)
{
    fOutputFiles.close();
}

std::ofstream RunAction::fOutputFiles;
std::ofstream& RunAction::GetOutputFile()
{
    return fOutputFiles;
}