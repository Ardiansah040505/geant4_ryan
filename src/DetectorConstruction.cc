#include "DetectorConstruction.hh"

#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4Element.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4SystemOfUnits.hh"

#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"

#include "G4SDManager.hh"
#include "SensitiveDetector.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4RotationMatrix.hh"
#include <cmath>

// Constructor & Destructor
DetectorConstruction::DetectorConstruction()
: G4VUserDetectorConstruction()
{}

DetectorConstruction::~DetectorConstruction()
{}

// Construct
G4VPhysicalVolume* DetectorConstruction::Construct()
{
    defineMaterials();
    return ConstructWorld();
}

// =====================
// Materials
// =====================
void DetectorConstruction::defineMaterials()
{
    auto nist = G4NistManager::Instance();

    fAir    = nist->FindOrBuildMaterial("G4_AIR");
    fCesium = nist->FindOrBuildMaterial("G4_Cs");
    fNaiTI  = nist->FindOrBuildMaterial("G4_SODIUM_IODIDE");
    fAl     = nist->FindOrBuildMaterial("G4_Al");
}

// =====================
// Geometry
// =====================
G4VPhysicalVolume* DetectorConstruction::ConstructWorld()
{
    // =====================
    // World
    // =====================
    auto solidWorld = new G4Box("WorldSolid", 70*cm, 70*cm, 70*cm);
    auto logicWorld = new G4LogicalVolume(solidWorld, fAir, "WorldLV");
    logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());

    auto physWorld = new G4PVPlacement(
        nullptr,
        G4ThreeVector(),
        logicWorld,
        "WorldPV",
        nullptr,
        false,
        0
    );

    // =====================
    // Source
    // =====================
    auto solidSource = new G4Box("SourceSolid", 0.5*cm, 0.5*cm, 0.1*cm);
    auto logicSource = new G4LogicalVolume(solidSource, fCesium, "SourceLV");

    auto sourceVis = new G4VisAttributes(G4Colour::Blue());
    logicSource->SetVisAttributes(sourceVis);

    new G4PVPlacement(
        nullptr,
        G4ThreeVector(0, 0, 0),
        logicSource,
        "SourcePV",
        logicWorld,
        false,
        0
    );

    // =====================
    // PIPE
    // =====================
    auto solidPipe = new G4Tubs(
        "PipeSolid",
        20.0*cm,
        24.0*cm,
        40.0*cm,
        0.0,
        360.0*deg
    );

    auto logicPipe = new G4LogicalVolume(solidPipe, fAl, "PipeLV");

    auto pipeVis = new G4VisAttributes(G4Colour::Gray());
    logicPipe->SetVisAttributes(pipeVis);

    auto rotPipe = new G4RotationMatrix();
    rotPipe->rotateX(90*deg);

    new G4PVPlacement(
        rotPipe,
        G4ThreeVector(0, 0, 68*cm),
        logicPipe,
        "PipePV",
        logicWorld,
        false,
        0
    );

    // =====================
    // NaI Detector (MULTI)
    // =====================
    auto solidNaI = new G4Tubs(
        "NaISolid",
        0.0*cm,
        10.0*cm,
        10.0*cm,
        0.0,
        360.0*deg
    );

    auto logicNaI = new G4LogicalVolume(solidNaI, fNaiTI, "NaILV");

    auto naiVis = new G4VisAttributes(G4Colour::Green());
    naiVis->SetForceSolid(true);
    logicNaI->SetVisAttributes(naiVis);

    // =====================
    // MULTI DETECTOR ARC
    // =====================
    G4int Ndet = 6;

    G4double theta_min = 130.0 * deg;
    G4double theta_max = 170.0 * deg;

    G4double r = 20.0 * cm; // 🔥 diperbesar supaya kelihatan jelas

    for (G4int i = 0; i < Ndet; i++)    
    {
        G4double phi = i * 360.0*deg / Ndet;

        G4double x = r * std::cos(phi);
        G4double y = r * std::sin(phi);
        G4double z = 0.0; // pusat di sumber

        G4ThreeVector pos(x, y, z);

        // rotasi detector menghadap pusat
        auto rot = new G4RotationMatrix();
        rot->rotateZ(phi);

        new G4PVPlacement(
            rot,
            pos,
            logicNaI,
            "NaIPV",
            logicWorld,
            false,
            i
        );
    }
    

    // =====================
    // Sensitive Detector
    // =====================

    return physWorld;
}

void DetectorConstruction::ConstructSDandField()
{
    auto sdManager = G4SDManager::GetSDMpointer();

    auto naiSD = new SensitiveDetector("NaISD");
    sdManager->AddNewDetector(naiSD);

    SetSensitiveDetector("NaILV", naiSD);

    G4cout << ">>> SD ATTACHED TO NaILV <<<" << G4endl;
}