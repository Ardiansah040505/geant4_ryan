#include "SensitiveDetector.hh"
#include "EventAction.hh"
#include "RunAction.hh"
#include "G4Step.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4Gamma.hh"
#include "G4SystemOfUnits.hh"

//Constructor

SensitiveDetector::SensitiveDetector(const G4String& name)
: G4VSensitiveDetector(name)
{}

SensitiveDetector::~SensitiveDetector()
{}

// Process Hits

G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    auto track = step -> GetTrack();
    //hanya gamma
    if (track->GetParticleDefinition() != G4Gamma::Definition())
        return false;
    
    //hanya step yang masuk ke detector
    if (step -> GetPreStepPoint()->GetStepStatus() != fGeomBoundary)
  
    return false;

    //gamma energi
    G4double energy = step->GetPreStepPoint()->GetKineticEnergy();

    //tulis ke benchmark.csv
    auto& file = RunAction::GetOutputFile();
    file << EventAction::GetEventID()<< ","
         << energy/MeV << "\n";

    return true;
}