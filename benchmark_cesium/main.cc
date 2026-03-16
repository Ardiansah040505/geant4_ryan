#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh"
#include "G4VisExecutive.hh"
#include "DetectorConstruction.hh"
#include "PhysicsList.hh"
#include "ActionInitialization.hh"

int main (int argc, char** argv)
{
    G4UIExecutive* ui = nullptr;
    if (argc == 1){
        ui = new G4UIExecutive(argc, argv);
    }

    auto runManager = new G4RunManager();

    runManager->SetUserInitialization(new DetectorConstruction());    

    runManager->SetUserInitialization(new PhysicsList());
    runManager->SetUserInitialization(new ActionInitialization());

    runManager->Initialize();
    
    auto UImanager = G4UImanager::GetUIpointer();

    auto visManager = new G4VisExecutive();
    visManager->Initialize();

    if (!ui){
        G4String command = "/control/execute ";
        G4String filename = argv [1];
        UImanager->ApplyCommand(command + filename);

    }else {
        UImanager->ApplyCommand("/control/execute vis.mac");
        ui->SessionStart();
        delete ui;
    }

    delete visManager;
    delete runManager;
    return 0;


}