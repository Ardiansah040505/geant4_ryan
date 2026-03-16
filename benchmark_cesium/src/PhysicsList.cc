#include "PhysicsList.hh"

#include "G4EmStandardPhysics.hh"
#include "G4SystemOfUnits.hh"

PhysicsList::PhysicsList()
: G4VModularPhysicsList()
{
    defaultCutValue = 0.01*cm;
    RegisterPhysics(new G4EmStandardPhysics());
    SetVerboseLevel(1);
}

PhysicsList::~PhysicsList()
{}

void PhysicsList::SetCuts()
{
    SetCutsWithDefault();
}