#include "EventAction.hh"
#include "RunAction.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"

EventAction::EventAction(RunAction* runAction)
: G4UserEventAction(),
  fRunAction(runAction),
  fEnergyDeposit(0.),
  fIncidentEnergy(0.),
  fParticleType(0)
{
}

EventAction::~EventAction()
{
}

void EventAction::BeginOfEventAction(const G4Event* event)
{
    fEnergyDeposit = 0.;
    
    // Get primary particle information
    G4PrimaryVertex* primaryVertex = event->GetPrimaryVertex();
    if (primaryVertex) {
        G4PrimaryParticle* primaryParticle = primaryVertex->GetPrimary();
        if (primaryParticle) {
            fIncidentEnergy = primaryParticle->GetKineticEnergy();
            fParticleType = primaryParticle->GetPDGcode();
        }
    }
}

void EventAction::EndOfEventAction(const G4Event* event)
{
    // Accumulate statistics in run action
    if (fEnergyDeposit > 0.) {
        fRunAction->AddEdep(fEnergyDeposit);
        fRunAction->AddEventData(fEnergyDeposit, fIncidentEnergy, fParticleType);
    }
}
