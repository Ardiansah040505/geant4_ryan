#include "SensitiveDetector.hh"
#include "EventAction.hh"

#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include "G4EventManager.hh"

// ===============================
// Constructor
// ===============================
SensitiveDetector::SensitiveDetector(const G4String& name)
: G4VSensitiveDetector(name)
{}

// ===============================
// Destructor
// ===============================
SensitiveDetector::~SensitiveDetector()
{}

// ===============================
// ProcessHits
// ===============================
G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    // ===============================
    // ENERGY DEPOSIT
    // ===============================
    G4double edep = step->GetTotalEnergyDeposit();
    if (edep <= 0) return false;

    // ===============================
    // AMBIL EVENT ACTION
    // ===============================
    auto eventAction =
        static_cast<EventAction*>(
            G4EventManager::GetEventManager()
            ->GetUserEventAction());

    // ===============================
    // ENERGY WINDOW (COMPTON BACKSCATTER)
    // ===============================
    G4double energy = step->GetPreStepPoint()->GetKineticEnergy();

    // ⚠️ SESUAIKAN dengan sumber kamu (contoh Cs-137)
    G4double Emin = 0.2 * MeV;
    G4double Emax = 0.4 * MeV;

    if (energy > Emin && energy < Emax)
    {
        eventAction->AddCount();
    }

    return true;
}