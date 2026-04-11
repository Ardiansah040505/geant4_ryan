#ifndef EVENT_ACTION_HH
#define EVENT_ACTION_HH

#include "G4UserEventAction.hh"
#include "globals.hh"
#include <vector>

class G4Event;

class EventAction : public G4UserEventAction
{
    public :
        EventAction();
        virtual ~EventAction();

        virtual void BeginOfEventAction(const G4Event*);
        virtual void EndOfEventAction(const G4Event*);

        static G4int GetEventID();

        void AddEdep(G4int id, G4double edep);

    public :
        static G4int fEventID;

        std::vector<G4double> fEdep;
};


#endif