#include "SensitiveDetector.hh"

#include "EventAction.hh"

#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include "G4Threading.hh"
#include "G4AutoLock.hh"

#include <fstream>

// ===============================
// GLOBAL LOCK (WAJIB UNTUK MT)
// ===============================
namespace {
    G4Mutex fileMutex = G4MUTEX_INITIALIZER;
}

// Constructor
SensitiveDetector::SensitiveDetector(const G4String& name)
: G4VSensitiveDetector(name)
{}

// Destructor
SensitiveDetector::~SensitiveDetector()
{}

// ===============================
// ProcessHits
// ===============================
G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    // ===============================
    // ENERGY DEPOSIT (INI YANG BENAR)
    // ===============================
    G4double edep = step->GetTotalEnergyDeposit();

    // skip kalau tidak ada deposit
    if (edep <= 0)
        return false;

    auto prePoint = step->GetPreStepPoint();

    G4int id = prePoint->GetTouchableHandle()->GetCopyNumber();
    G4ThreeVector pos = prePoint->GetPosition();

    // ===============================
    // THREAD-SAFE WRITE
    // ===============================
    G4AutoLock lock(&fileMutex);

    std::ofstream file("Spectrum.csv", std::ios::app);

    file << EventAction::GetEventID() << ","
         << id << ","
         << edep/MeV << ","
         << pos.x()/cm << ","
         << pos.y()/cm << "\n";

    file.close();

    return true;
}