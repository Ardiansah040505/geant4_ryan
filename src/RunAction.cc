#include "RunAction.hh"
#include "G4Run.hh"
#include "G4SystemOfUnits.hh"

#include <fstream>
#include <iomanip>

// static file
std::ofstream RunAction::fOutputFiles;

RunAction::RunAction()
{}

RunAction::~RunAction()
{}

void RunAction::BeginOfRunAction(const G4Run*)
{
    fOutputFiles.open("Spectrum.csv");

    // header disesuaikan dengan SensitiveDetector
    fOutputFiles << "EventID,DetectorID,Energy_MeV,X_cm,Y_cm\n";

    // optional: format angka lebih rapi
    fOutputFiles << std::fixed << std::setprecision(6);
}

void RunAction::EndOfRunAction(const G4Run* run)
{
    // ambil jumlah event
    G4int nEvents = run->GetNumberOfEvent();

    // info ke terminal (biar kamu tahu run berhasil)
    G4cout << "====================================\n";
    G4cout << "Run selesai\n";
    G4cout << "Jumlah event : " << nEvents << "\n";
    G4cout << "Output file  : Spectrum.csv\n";
    G4cout << "====================================\n";

    fOutputFiles.close();
}

std::ofstream& RunAction::GetOutputFile()
{
    return fOutputFiles;
}