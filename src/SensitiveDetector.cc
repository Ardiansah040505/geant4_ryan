#include "SensitiveDetector.hh"

#include "EventAction.hh"
#include "RunAction.hh"
#include "G4Step.hh"

#include "G4Track.hh"
#include "G4Gamma.hh"
#include "G4SystemOfUnits.hh"

// Constructor
SensitiveDetector::SensitiveDetector(const G4String& name)
: G4VSensitiveDetector(name)
{}

SensitiveDetector::~SensitiveDetector()
{}

// ProcessHits
G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    auto track = step->GetTrack();

    // hanya gamma
    if (track->GetParticleDefinition() != G4Gamma::Definition())
        return false;

    // hanya partikel yang masuk detektor (boundary crossing)
    auto prePoint = step->GetPreStepPoint();
    if (prePoint->GetStepStatus() != fGeomBoundary)
        return false;

    // ambil ID detector
    G4int id = prePoint->GetTouchableHandle()->GetCopyNumber();

    // ambil energi kinetik (MeV)
    G4double energy = prePoint->GetKineticEnergy();

    // ambil posisi (penting untuk tomography)
    G4ThreeVector pos = prePoint->GetPosition();

    // tulis ke file
    auto& file = RunAction::GetOutputFile();
    file << EventAction::GetEventID() << ","
         << id << ","
         << energy/MeV << ","
         << pos.x()/cm << ","
         << pos.y()/cm << "\n";

    return true;
}