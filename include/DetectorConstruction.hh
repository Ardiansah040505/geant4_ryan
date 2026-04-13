#ifndef DETECTOR_CONSTRUCTION_HH
#define DETECTOR_CONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4VPhysicalVolume.hh"
#include "G4Material.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;
class G4Material;

class DetectorConstruction : public G4VUserDetectorConstruction
{
    public :
        DetectorConstruction();
        virtual ~DetectorConstruction();

        virtual G4VPhysicalVolume* Construct();
        virtual void ConstructSDandField() override;

    private :
        void defineMaterials();
        G4VPhysicalVolume* ConstructDetector();
        G4VPhysicalVolume* ConstructWorld();

        G4Material* fAir;
        G4Material* fCesium;
        G4Material* fNaiTI;
        G4Material* fAl;
};









#endif