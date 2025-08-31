# SetGeant4Data.ps1 - Geant4 Data Environment Setup
# Run this script before running your simulation

Write-Host "Setting up Geant4 data environment variables..." -ForegroundColor Cyan

# Set all Geant4 data environment variables
$env:G4LEDATA = "C:\Program Files\Geant4-11.3\share\Geant4\data\G4EMLOW8.6.1"
$env:G4ENSDFSTATEDATA = "C:\Program Files\Geant4-11.3\share\Geant4\data\G4ENSDFSTATE3.0"
$env:G4PHOTONEVAPORATIONDATA = "C:\Program Files\Geant4-11.3\share\Geant4\data\PhotonEvaporation6.1"
$env:G4RADIOACTIVEDATA = "C:\Program Files\Geant4-11.3\share\Geant4\data\RadioactiveDecay6.1.2"
$env:G4PARTICLEXSDATA = "C:\Program Files\Geant4-11.3\share\Geant4\data\G4PARTICLEXS4.1"
$env:G4PIIDATA = "C:\Program Files\Geant4-11.3\share\Geant4\data\G4PII1.3"
$env:G4SAIDXSDATA = "C:\Program Files\Geant4-11.3\share\Geant4\data\G4SAIDDATA2.0"

Write-Host "✓ G4LEDATA set to G4EMLOW8.6.1" -ForegroundColor Green
Write-Host "✓ G4ENSDFSTATEDATA set to G4ENSDFSTATE3.0" -ForegroundColor Green
Write-Host "✓ G4PHOTONEVAPORATIONDATA set to PhotonEvaporation6.1" -ForegroundColor Green
Write-Host "✓ G4RADIOACTIVEDATA set to RadioactiveDecay6.1.2" -ForegroundColor Green
Write-Host "✓ G4PARTICLEXSDATA set to G4PARTICLEXS4.1" -ForegroundColor Green
Write-Host "✓ G4PIIDATA set to G4PII1.3" -ForegroundColor Green
Write-Host "✓ G4SAIDXSDATA set to G4SAIDDATA2.0" -ForegroundColor Green

Write-Host ""
Write-Host "🎉 All Geant4 data environment variables are now set!" -ForegroundColor Yellow
Write-Host ""
Write-Host "You can now run your simulation:" -ForegroundColor White
Write-Host "  cd build\Release" -ForegroundColor Gray
Write-Host "  .\glass_radiation_sim.exe -m ..\run.mac" -ForegroundColor Gray
Write-Host ""
