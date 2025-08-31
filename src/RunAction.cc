#include "RunAction.hh"
#include "PrimaryGeneratorAction.hh"
#include "DetectorConstruction.hh"

#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4AccumulableManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

RunAction::RunAction()
: G4UserRunAction(),
  fEdep(0.),
  fEdep2(0.),
  fEventCounter(0)
{ 
    // add new units for dose
    const G4double milligray = 1.e-3*gray;
    const G4double microgray = 1.e-6*gray;
    const G4double nanogray  = 1.e-9*gray;  
    const G4double picogray  = 1.e-12*gray;
   
    new G4UnitDefinition("milligray", "milliGy" , "Dose", milligray);
    new G4UnitDefinition("microgray", "microGy" , "Dose", microgray);
    new G4UnitDefinition("nanogray" , "nanoGy"  , "Dose", nanogray);
    new G4UnitDefinition("picogray" , "picoGy"  , "Dose", picogray); 

    // Register accumulable to the accumulable manager
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->RegisterAccumulable(fEdep);
    accumulableManager->RegisterAccumulable(fEdep2); 
}

RunAction::~RunAction()
{
    if (fDataFile.is_open()) {
        fDataFile.close();
    }
}

void RunAction::BeginOfRunAction(const G4Run*)
{ 
    // inform the runManager to save random number seed
    G4RunManager::GetRunManager()->SetRandomNumberStore(false);

    // reset accumulables to their initial values
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Reset();
    
    // Clear data vectors and reset counter
    fEventEnergyDeposition.clear();
    fIncidentEnergies.clear();
    fParticleTypes.clear();
    fEventCounter = 0;
    
    // Open CSV file for detailed data output
    fDataFile.open("glass_radiation_data.csv");
    if (fDataFile.is_open()) {
        fDataFile << "EventID,IncidentEnergy_MeV,ParticleType,EnergyDeposited_MeV,EnergyFraction\n";
        G4cout << "📊 Data will be saved to: glass_radiation_data.csv" << G4endl;
    }
}

void RunAction::EndOfRunAction(const G4Run* run)
{
    G4int nofEvents = run->GetNumberOfEvent();
    if (nofEvents == 0) return;

    // Merge accumulables 
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Merge();

    // Compute dose = total energy deposit in a run and its variance
    G4double edep  = fEdep.GetValue();
    G4double edep2 = fEdep2.GetValue();
 
    G4double rms = edep2 - edep*edep/nofEvents;
    if (rms > 0.) rms = std::sqrt(rms); else rms = 0.;  

    const DetectorConstruction* detectorConstruction
     = static_cast<const DetectorConstruction*>
       (G4RunManager::GetRunManager()->GetUserDetectorConstruction());
     
    // Run conditions
    const PrimaryGeneratorAction* generatorAction
     = static_cast<const PrimaryGeneratorAction*>
       (G4RunManager::GetRunManager()->GetUserPrimaryGeneratorAction());
    G4String runCondition;
    if (generatorAction)
    {
        const G4GeneralParticleSource* particleGun = generatorAction->GetParticleGun();
        runCondition += "Primary particles: ";
        runCondition += G4BestUnit(nofEvents,"Events");
    }
        
    // Print
    if (IsMaster()) {
        G4cout
         << G4endl
         << "--------------------End of Global Run-----------------------";
    }
    else {
        G4cout
         << G4endl
         << "--------------------End of Local Run------------------------";
    }
    
    G4cout
     << G4endl
     << " The run consists of " << nofEvents << " events"
     << G4endl
     << " Cumulated dose per run, in glass : " 
     << G4BestUnit(edep,"Energy") << " +- " << G4BestUnit(rms,"Energy")
     << G4endl;
     
    // Calculate additional statistics
    if (!fEventEnergyDeposition.empty()) {
        G4double totalIncidentEnergy = 0.0;
        for (size_t i = 0; i < fIncidentEnergies.size(); ++i) {
            totalIncidentEnergy += fIncidentEnergies[i];
        }
        G4double averageEnergyFraction = (totalIncidentEnergy > 0) ? edep/totalIncidentEnergy : 0.0;
        
        G4cout << " Total incident energy: " << G4BestUnit(totalIncidentEnergy, "Energy") << G4endl
               << " Energy absorption efficiency: " << averageEnergyFraction*100 << "%" << G4endl
               << " Average energy per event: " << G4BestUnit(edep/nofEvents, "Energy") << G4endl;
    }
    
    // Close data file
    if (fDataFile.is_open()) {
        fDataFile.close();
        G4cout << " 📊 Detailed data saved to: glass_radiation_data.csv" << G4endl;
    }
    
    G4cout << "------------------------------------------------------------"
     << G4endl
     << G4endl;
}

void RunAction::AddEdep(G4double edep)
{
    fEdep  += edep;
    fEdep2 += edep*edep;
}

void RunAction::AddEventData(G4double edep, G4double incidentEnergy, G4int particleID)
{
    fEventEnergyDeposition.push_back(edep);
    fIncidentEnergies.push_back(incidentEnergy);
    fParticleTypes.push_back(particleID);
    
    // Write to CSV file
    if (fDataFile.is_open()) {
        G4double energyFraction = (incidentEnergy > 0) ? edep/incidentEnergy : 0.0;
        fDataFile << fEventCounter << "," 
                  << incidentEnergy/CLHEP::MeV << ","
                  << particleID << ","
                  << edep/CLHEP::MeV << ","
                  << energyFraction << "\n";
    }
    fEventCounter++;
}
