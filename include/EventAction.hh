#ifndef EVENT_ACTION_HH
#define EVENT_ACTION_HH

#include "G4UserEventAction.hh"
#include "globals.hh"

class G4Event;

class EventAction : public G4UserEventAction
{
    public :
        EventAction();
        virtual ~EventAction();

        virtual void BeginOfEventAction(const G4Event*);
        virtual void EndOfAction(const G4Event*);

        static G4int GetEventID();

    public :
        static G4int fEventID;
};


#endif