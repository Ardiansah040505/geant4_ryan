#include "EventAction.hh"
#include "G4Event.hh"

G4int EventAction::fEventID = -1;

EventAction::EventAction()
: G4UserEventAction()
{}

EventAction::~EventAction()
{}

void EventAction::BeginOfEventAction(const G4Event* event)
{
    fEventID = event->GetEventID();
}

void EventAction::EndOfEventAction(const G4Event*)
{}

G4int EventAction::GetEventID()
{
    return fEventID;
}
