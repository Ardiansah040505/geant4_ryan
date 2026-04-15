#include "RunAction.hh"
#include "G4Run.hh"
#include "G4SystemOfUnits.hh"
#include "G4RunManager.hh"
#include <fstream>
#include "ScanConfig.hh"

// ===============================
// Constructor
// ===============================
RunAction::RunAction()
: fScanX(0), fScanY(0), fTotalCounts(0)
{}

// ===============================
// Destructor
// ===============================
RunAction::~RunAction()
{}

// ===============================
// Set posisi scan
// ===============================
void RunAction::SetScanPosition(double x, double y)
{
    fScanX = x;
    fScanY = y;
}

// ===============================
// Tambah counts dari EventAction
// ===============================
void RunAction::AddCounts(int count)
{
    fTotalCounts += count;
}

// ===============================
// Begin Run
// ===============================
void RunAction::BeginOfRunAction(const G4Run*)
{
    fTotalCounts = 0;

    G4cout << "====================================\n";
    G4cout << "Run mulai...\n";
    G4cout << "Scan position: (" 
           << fScanX/cm << ", " << fScanY/cm << ") cm\n";
    G4cout << "====================================\n";
}

// ===============================
// End Run
// ===============================
void RunAction::EndOfRunAction(const G4Run* run)
{
    G4int nEvents = run->GetNumberOfEvent();

    // ======================
    // SIMPAN HASIL SCAN
    // ======================
    std::ofstream file("scan_result.csv", std::ios::app);

    file << ScanConfig::scanX << ","
         << ScanConfig::scanY << ","
         << fTotalCounts << ","
         << nEvents << "\n";

    file.close();

    G4cout << "====================================\n";
    G4cout << "Run selesai\n";
    G4cout << "Jumlah event : " << nEvents << "\n";
    G4cout << "Total counts : " << fTotalCounts << "\n";
    G4cout << "Saved to scan_result.csv\n";
    G4cout << "====================================\n";
}