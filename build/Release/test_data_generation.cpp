// Quick test to generate sample CSV data
#include <iostream>
#include <fstream>
#include <random>

int main() {
    std::ofstream dataFile("glass_radiation_data.csv");
    if (!dataFile.is_open()) {
        std::cout << "Error: Could not create CSV file!" << std::endl;
        return 1;
    }
    
    // Write CSV header
    dataFile << "EventID,IncidentEnergy_MeV,ParticleType,EnergyDeposited_MeV,EnergyFraction\n";
    
    // Generate sample data
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> energy_dist(0.015, 15.0);
    std::uniform_real_distribution<> fraction_dist(0.1, 0.9);
    
    for (int i = 0; i < 100; ++i) {
        double incidentEnergy = energy_dist(gen);
        double energyFraction = fraction_dist(gen);
        double depositedEnergy = incidentEnergy * energyFraction;
        
        dataFile << i << ","
                 << incidentEnergy << ","
                 << 22 << ","  // Gamma ray PDG code
                 << depositedEnergy << ","
                 << energyFraction << "\n";
    }
    
    dataFile.close();
    std::cout << "✅ Test CSV data created: glass_radiation_data.csv" << std::endl;
    std::cout << "📍 Location: " << std::filesystem::current_path() << std::endl;
    
    return 0;
}
