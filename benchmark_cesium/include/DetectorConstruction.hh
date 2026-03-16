#ifndef DETECTOR_CONSTRUCTION_HH
#define DETECTOR_CONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;
class G4Material;

class DetectorConstruction : public G4VUserDetectorConstruction
{
    public :
        DetectorConstruction();
        virtual ~DetectorConstruction();

        virtual G4VPhysicalVolume* Construct();

    private :
        void definematerials();
        G4VPhysicalVolume* ConstructDetector();
        G4VPhysicalVolume* ConstructWorld();

        G4Material* fAir;
        G4Material* fCesium;
        G4Material* fNaITI;
        G4Material* fPb;
};





#endif