#ifndef RUN_ACTON_HH
#define RUN_ACTION_HH

#include "G4UserRunAction.hh"
#include <fstream>

class RunAction : public G4UserRunAction
{
    public :
        RunAction();
        virtual ~RunAction();

        void BeginOfRunAction(const G4Run*) override;
        void EndOfRunAction(const G4Run*) override;

        static std::ofstream& GetOutputFile();

    private :
        static std::ofstream fOutputFiles;
};



#endif