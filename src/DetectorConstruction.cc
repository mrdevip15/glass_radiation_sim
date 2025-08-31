#include "DetectorConstruction.hh"

#include "G4RunManager.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4Cons.hh"
#include "G4Orb.hh"
#include "G4Sphere.hh"
#include "G4Trd.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4PhysicalConstants.hh"

DetectorConstruction::DetectorConstruction()
    : G4VUserDetectorConstruction(),
      fGlassMaterial(nullptr), fWorldMaterial(nullptr),
      fWorldLogical(nullptr), fGlassLogical(nullptr),
      fWorldPhysical(nullptr), fGlassPhysical(nullptr),
      fWorldVisAtt(nullptr), fGlassVisAtt(nullptr)
{
}

DetectorConstruction::~DetectorConstruction()
{
    delete fWorldVisAtt;
    delete fGlassVisAtt;
}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    // Define materials
    DefineMaterials();

    // Define volumes
    return DefineVolumes();
}

void DetectorConstruction::DefineMaterials()
{
    G4NistManager* nist = G4NistManager::Instance();

    // Get NIST elements
    G4Element* Si = nist->FindOrBuildElement("Si");
    G4Element* O  = nist->FindOrBuildElement("O");
    G4Element* Al = nist->FindOrBuildElement("Al");
    G4Element* K  = nist->FindOrBuildElement("K");
    G4Element* Na = nist->FindOrBuildElement("Na");
    G4Element* Ca = nist->FindOrBuildElement("Ca");
    G4Element* Fe = nist->FindOrBuildElement("Fe");
    G4Element* Mg = nist->FindOrBuildElement("Mg");
    G4Element* Ti = nist->FindOrBuildElement("Ti");

    // Create glass material with your composition:
    // SiO2 0.72, Al2O3 0.14, K2O 0.04, Na2O 0.04, CaO 0.02, Fe2O3 0.02, MgO 0.01, TiO2 0.01
    G4double density = 2.5*g/cm3;  // Typical glass density
    fGlassMaterial = new G4Material("Glass", density, 9);
    
    // Add components by mass fraction
    fGlassMaterial->AddElement(Si, 0.72 * 28.085/(28.085 + 2*15.999));  // Si from SiO2
    fGlassMaterial->AddElement(O,  0.72 * 2*15.999/(28.085 + 2*15.999) + // O from SiO2
                                   0.14 * 3*15.999/(2*26.982 + 3*15.999) + // O from Al2O3
                                   0.04 * 15.999/(2*39.098 + 15.999) +     // O from K2O
                                   0.04 * 15.999/(2*22.990 + 15.999) +     // O from Na2O
                                   0.02 * 15.999/(40.078 + 15.999) +       // O from CaO
                                   0.02 * 3*15.999/(2*55.845 + 3*15.999) + // O from Fe2O3
                                   0.01 * 15.999/(24.305 + 15.999) +       // O from MgO
                                   0.01 * 2*15.999/(47.867 + 2*15.999));   // O from TiO2
    
    fGlassMaterial->AddElement(Al, 0.14 * 2*26.982/(2*26.982 + 3*15.999));  // Al from Al2O3
    fGlassMaterial->AddElement(K,  0.04 * 2*39.098/(2*39.098 + 15.999));    // K from K2O
    fGlassMaterial->AddElement(Na, 0.04 * 2*22.990/(2*22.990 + 15.999));    // Na from Na2O
    fGlassMaterial->AddElement(Ca, 0.02 * 40.078/(40.078 + 15.999));        // Ca from CaO
    fGlassMaterial->AddElement(Fe, 0.02 * 2*55.845/(2*55.845 + 3*15.999));  // Fe from Fe2O3
    fGlassMaterial->AddElement(Mg, 0.01 * 24.305/(24.305 + 15.999));        // Mg from MgO
    fGlassMaterial->AddElement(Ti, 0.01 * 47.867/(47.867 + 2*15.999));      // Ti from TiO2

    // World material (air)
    fWorldMaterial = nist->FindOrBuildMaterial("G4_AIR");

    // Print materials
    G4cout << *(G4Material::GetMaterialTable()) << G4endl;
}

G4VPhysicalVolume* DetectorConstruction::DefineVolumes()
{
    // World geometry
    G4double worldSizeXY = 50*cm;
    G4double worldSizeZ  = 50*cm;
    
    G4Box* worldS = new G4Box("World", worldSizeXY/2, worldSizeXY/2, worldSizeZ/2);
    
    fWorldLogical = new G4LogicalVolume(worldS,
                                        fWorldMaterial,
                                        "World");
    
    fWorldPhysical = new G4PVPlacement(0,                // no rotation
                                       G4ThreeVector(),  // at (0,0,0)
                                       fWorldLogical,    // its logical volume
                                       "World",          // its name
                                       0,                // its mother volume
                                       false,            // no boolean operation
                                       0,                // copy number
                                       true);            // overlaps checking

    // Glass target geometry
    G4double glassX = 20*cm;
    G4double glassY = 20*cm;
    G4double glassZ = 5*cm;
    
    G4Box* glassS = new G4Box("Glass", glassX/2, glassY/2, glassZ/2);
    
    fGlassLogical = new G4LogicalVolume(glassS,
                                        fGlassMaterial,
                                        "Glass");
    
    fGlassPhysical = new G4PVPlacement(0,                // no rotation
                                       G4ThreeVector(),  // at (0,0,0)
                                       fGlassLogical,    // its logical volume
                                       "Glass",          // its name
                                       fWorldLogical,    // its mother volume
                                       false,            // no boolean operation
                                       0,                // copy number
                                       true);            // overlaps checking

    // Visualization attributes
    fWorldVisAtt = new G4VisAttributes(G4Colour(1.0, 1.0, 1.0, 0.1)); // White, transparent
    fWorldVisAtt->SetVisibility(false);
    fWorldLogical->SetVisAttributes(fWorldVisAtt);

    fGlassVisAtt = new G4VisAttributes(G4Colour(0.0, 0.8, 1.0, 0.8)); // Light blue, semi-transparent
    fGlassVisAtt->SetVisibility(true);
    fGlassLogical->SetVisAttributes(fGlassVisAtt);

    return fWorldPhysical;
}

void DetectorConstruction::ConstructSDandField()
{
    // Sensitive detectors and fields can be added here if needed
}
