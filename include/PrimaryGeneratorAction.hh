#ifndef PRIMARY_GENERATOR_ACTION_HH
#define PRIMARY_GENERATOR_ACTION_HH

#include "G4VUserPrimaryGeneratorAction.hh"
//#include "G4GeneralParticleGun.hh"
#include "G4GeneralParticleSource.hh"
#include "G4Event.hh"

class G4GeneralParticleSource;
class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
    public :
        PrimaryGeneratorAction();
        virtual ~PrimaryGeneratorAction();

        void GeneratePrimaries(G4Event*) override;
    private :
        G4GeneralParticleSource* fParticleGun;
};



#endif