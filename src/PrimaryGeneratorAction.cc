#include "PrimaryGeneratorAction.hh"

#include "G4GeneralParticleSource.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"

#include "ScanConfig.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction()
: G4VUserPrimaryGeneratorAction(),
  fScanX(0), fScanY(0)
{
    fParticleGun = new G4GeneralParticleSource();
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
}

// ===============================
// SET SCAN POSITION
// ===============================
void PrimaryGeneratorAction::SetScanPosition(double x, double y)
{
    fScanX = x;
    fScanY = y;
}

// ===============================
// GENERATE EVENT
// ===============================
void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
    // ===============================
    // UPDATE POSISI SOURCE (WAJIB)
    // ===============================
    G4ThreeVector pos(
        ScanConfig::scanX * cm,
        ScanConfig::scanY * cm,
        0
    );

    fParticleGun->GetCurrentSource()
        ->GetPosDist()
        ->SetCentreCoords(pos);

    // generate
    fParticleGun->GeneratePrimaryVertex(event);
}