#include "G4MTRunManager.hh"
#include "G4Threading.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh"
#include "G4VisExecutive.hh"

#include "DetectorConstruction.hh"
#include "PhysicsList.hh"
#include "ActionInitialization.hh"

#include "ScanConfig.hh"

#include <cstdlib>

int main (int argc, char** argv)
{
    // =========================
    // SCAN INPUT (WAJIB)
    // =========================
    if (argc >= 3)
    {
        ScanConfig::scanX = std::atof(argv[1]);
        ScanConfig::scanY = std::atof(argv[2]);
    }

    G4UIExecutive* ui = nullptr;
    if (argc == 1){
        ui = new G4UIExecutive(argc, argv);
    }

    auto runManager = new G4MTRunManager();
    runManager->SetNumberOfThreads(8);

    runManager->SetUserInitialization(new DetectorConstruction());
    runManager->SetUserInitialization(new PhysicsList());
    runManager->SetUserInitialization(new ActionInitialization());

    auto uiManager = G4UImanager::GetUIpointer();

    auto visManager = new G4VisExecutive();
    visManager->Initialize();

    if (!ui){
        G4String command = "/control/execute ";
        G4String filename = argv [1];
        uiManager->ApplyCommand(command + filename);
    } else {
        uiManager->ApplyCommand("/control/execute vis.mac");
        ui->SessionStart();
        delete ui;
    }

    delete visManager;
    delete runManager;
    return 0;
}