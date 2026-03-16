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

// Constructor/Destructor

DetectorConstruction::DetectorConstruction()
: G4VUserDetectorConstruction()
{};

DetectorConstruction::~DetectorConstruction()
{};

//Construct

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    definematerials();
    return ConstructDetector();
};

// Materials

void DetectorConstruction::definematerials()
{
    auto nist = G4NistManager::Instance();

    fAir = nist -> FindOrBuildMaterial("G4_AIR");
    fCesium = nist -> FindOrBuildMaterial("G4_Cs");
    fNaITI = nist -> FindOrBuildMaterial("G4_SODIUM_IODIDE");
    fPb = nist -> FindOrBuildMaterial("G4_Pb");
};

//Geometry

G4VPhysicalVolume* DetectorConstruction::ConstructDetector()
{
    //world
    auto solidWorld = new G4Box("WorldSolid", 50*cm, 50*cm, 50*cm);
    auto logicWorld = new G4LogicalVolume(solidWorld, fAir, "WorldLV");
    logicWorld -> SetVisAttributes(G4VisAttributes::GetInvisible());
    auto physWorld = new G4PVPlacement (
        nullptr,
        G4ThreeVector(),
        logicWorld,
        "WorldPV",
        nullptr,
        false,
        0
    );

    //source
    auto solidSource = new G4Box("SourceSolid", 0.5*cm, 0.5*cm, 0.1*cm);
    auto logicSource = new G4LogicalVolume(solidSource, fCesium, "SourceLV");

    auto sourceVis = new G4VisAttributes(G4Colour::Blue());
    logicSource -> SetVisAttributes(sourceVis);

    new G4PVPlacement (
        nullptr, 
        G4ThreeVector(0, 0, 0),
        logicSource,
        "SourcePV",
        logicWorld,
        false,
        0
    );

    //NaI(TI) Detector
    
    auto solidNaI = new G4Tubs(
        "NaISolid",
        0.0*cm,
        10*cm,
        10*cm,
        0.0,
        360.0*deg
    );

    auto logicNaI = new G4LogicalVolume(solidNaI, fNaITI, "NaILV");

    auto naiVis = new G4VisAttributes(G4Colour::Green());
    logicNaI -> SetVisAttributes(naiVis);

    new G4PVPlacement (
        nullptr,
        G4ThreeVector(0, 0, 50*cm),
        logicNaI,
        "NaIPV",
        logicWorld,
        false,
        0
    );

    //Collimator
    auto solidCollimator = new G4Tubs(
        "Collimator",
        9*cm,
        10*cm,
        20*cm,
        0.0,
        360.0*deg
    );

    auto logicCollimator = new G4LogicalVolume(solidCollimator, fPb, "CollimatorLV");

    auto collimatorVis = new G4VisAttributes(G4Colour::Grey());
    logicCollimator -> SetVisAttributes(collimatorVis);

    new G4PVPlacement (
        nullptr,
        G4ThreeVector(0, 0, 10*cm),
        logicCollimator,
        "CollimatorPV",
        logicWorld,
        false,
        0
    );

    //Sensitive Detector

    auto sdManager = G4SDManager::GetSDMpointer();
    auto naiSD = new SensitiveDetector("NaISD");
    sdManager -> AddNewDetector(naiSD);
    logicNaI -> SetSensitiveDetector(naiSD);

    return physWorld;

}



