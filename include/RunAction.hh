#ifndef RunAction_h
#define RunAction_h 1

#include "G4UserRunAction.hh"
#include "G4Accumulable.hh"
#include "globals.hh"
#include <vector>
#include <fstream>

class G4Run;

class RunAction : public G4UserRunAction
{
public:
    RunAction();
    virtual ~RunAction();

    // virtual G4Run* GenerateRun();
    virtual void BeginOfRunAction(const G4Run*);
    virtual void   EndOfRunAction(const G4Run*);

    void AddEdep (G4double edep); 
    void AddEventData(G4double edep, G4double incidentEnergy, G4int particleID);

private:
    G4Accumulable<G4double> fEdep;
    G4Accumulable<G4double> fEdep2;
    
    // Enhanced data collection
    std::vector<G4double> fEventEnergyDeposition;
    std::vector<G4double> fIncidentEnergies;
    std::vector<G4int> fParticleTypes;
    std::ofstream fDataFile;
    G4int fEventCounter;
};

#endif
