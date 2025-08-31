#include "PhysicsList.hh"

#include "G4SystemOfUnits.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTypes.hh"
#include "G4ParticleTable.hh"

#include "G4PhotoElectricEffect.hh"
#include "G4ComptonScattering.hh"
#include "G4GammaConversion.hh"
#include "G4eMultipleScattering.hh"
#include "G4eIonisation.hh"
#include "G4eBremsstrahlung.hh"
#include "G4eplusAnnihilation.hh"

#include "G4ProcessManager.hh"

PhysicsList::PhysicsList() 
: G4VUserPhysicsList()
{
    SetVerboseLevel(1);
}

PhysicsList::~PhysicsList()
{ 
}

void PhysicsList::ConstructParticle()
{
    // Construct particles used in this simulation
    G4Gamma::GammaDefinition();
    G4Electron::ElectronDefinition();
    G4Positron::PositronDefinition();
}

void PhysicsList::ConstructProcess()
{
    // Transportation is always required
    AddTransportation();

    // EM processes for gamma
    G4ProcessManager* pManager = G4Gamma::Gamma()->GetProcessManager();
    pManager->AddDiscreteProcess(new G4PhotoElectricEffect);
    pManager->AddDiscreteProcess(new G4ComptonScattering);
    pManager->AddDiscreteProcess(new G4GammaConversion);

    // EM processes for electron
    pManager = G4Electron::Electron()->GetProcessManager();
    pManager->AddProcess(new G4eMultipleScattering, -1, 1, 1);
    pManager->AddProcess(new G4eIonisation,         -1, 2, 2);
    pManager->AddProcess(new G4eBremsstrahlung,     -1, 3, 3);

    // EM processes for positron  
    pManager = G4Positron::Positron()->GetProcessManager();
    pManager->AddProcess(new G4eMultipleScattering, -1, 1, 1);
    pManager->AddProcess(new G4eIonisation,         -1, 2, 2);
    pManager->AddProcess(new G4eBremsstrahlung,     -1, 3, 3);
    pManager->AddProcess(new G4eplusAnnihilation,    0,-1, 4);
}

void PhysicsList::SetCuts()
{
    // Set production cuts for gamma, e-, e+, and protons
    // These cuts are important for radiation simulation accuracy
    
    // Default cut value (range cut)
    G4double defaultCut = 0.1*mm;
    
    // Set cuts for gamma
    SetCutValue(defaultCut, "gamma");
    
    // Set cuts for electrons
    SetCutValue(defaultCut, "e-");
    
    // Set cuts for positrons  
    SetCutValue(defaultCut, "e+");
    
    // Set cuts for protons
    SetCutValue(defaultCut, "proton");

    // Dump cuts table
    if (verboseLevel > 0) DumpCutValuesTable();
}

