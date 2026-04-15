#ifndef EVENT_ACTION_HH
#define EVENT_ACTION_HH

#include "G4UserEventAction.hh"
#include "globals.hh"

class G4Event;

class EventAction : public G4UserEventAction
{
public:
    EventAction();
    virtual ~EventAction();

    void BeginOfEventAction(const G4Event*) override;
    void EndOfEventAction(const G4Event*) override;

    // =========================
    // UNTUK SENSITIVE DETECTOR
    // =========================
    void AddCount();   // ← WAJIB ADA

private:
    int fEventCount;   // ← WAJIB ADA
};

#endif