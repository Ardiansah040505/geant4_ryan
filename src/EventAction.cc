#include "EventAction.hh"
#include "RunAction.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"

// ===============================
EventAction::EventAction()
: fEventCount(0)
{}

// ===============================
EventAction::~EventAction()
{}

// ===============================
void EventAction::BeginOfEventAction(const G4Event*)
{
    fEventCount = 0;
}

// ===============================
void EventAction::AddCount()
{
    fEventCount++;
}

// ===============================
void EventAction::EndOfEventAction(const G4Event*)
{
    auto runAction = const_cast<RunAction*>(
        static_cast<const RunAction*>(
            G4RunManager::GetRunManager()->GetUserRunAction()));

    runAction->AddCounts(fEventCount);
}