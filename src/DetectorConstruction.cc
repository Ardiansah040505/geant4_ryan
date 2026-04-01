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

#include "G4RotationMatrix.hh"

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
    auto solidWorld = new G4Box("WorldSolid", 50*cm, 50*cm, 50*cm);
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
    // Source (Cs-137)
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

    // Geometri Pipa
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

    auto rot = new G4RotationMatrix();
    rot->rotateX(90*deg);



    new G4PVPlacement(
        rot,
        G4ThreeVector(0, 0, 60.0*cm),
        logicPipe,
        "PipePV",
        logicWorld,
        false,
        0
    );



    // =====================
    // NaI(Tl) Detector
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
    logicNaI->SetVisAttributes(naiVis);

    // 🔥 DETECTOR DIPINDAH KE SAMPING (arah X)
    new G4PVPlacement(
        nullptr,
        G4ThreeVector(20.0*cm, 0, 0),  // posisi samping sumber
        logicNaI,
        "NaiPV",
        logicWorld,
        false,
        0
    );

    // =====================
    // Sensitive Detector
    // =====================
    auto sdManager = G4SDManager::GetSDMpointer();
    auto naiSD = new SensitiveDetector("NaISD");

    sdManager->AddNewDetector(naiSD);
    logicNaI->SetSensitiveDetector(naiSD);

    return physWorld;
}