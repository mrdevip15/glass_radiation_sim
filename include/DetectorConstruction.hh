#ifndef DetectorConstruction_h
#define DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"

class G4Box;
class G4Material;
class G4VisAttributes;

class DetectorConstruction : public G4VUserDetectorConstruction
{
public:
    DetectorConstruction();
    virtual ~DetectorConstruction();

    virtual G4VPhysicalVolume* Construct();
    virtual void ConstructSDandField();

private:
    void DefineMaterials();
    G4VPhysicalVolume* DefineVolumes();

    // Materials
    G4Material* fGlassMaterial;
    G4Material* fWorldMaterial;

    // Logical volumes
    G4LogicalVolume* fWorldLogical;
    G4LogicalVolume* fGlassLogical;

    // Physical volumes
    G4VPhysicalVolume* fWorldPhysical;
    G4VPhysicalVolume* fGlassPhysical;

    // Visualization attributes
    G4VisAttributes* fWorldVisAtt;
    G4VisAttributes* fGlassVisAtt;
};

#endif
