#!/usr/bin/env python3
"""
Sample Data Visualization for Glass Radiation Simulation
This script demonstrates what kind of analysis you can do with the data
"""

import numpy as np
import matplotlib.pyplot as plt
import pandas as pd
from scipy import stats

# Create sample data similar to what your simulation would generate
np.random.seed(42)
n_events = 1000

# Sample incident energies (0.015 to 15 MeV, power law distribution)
incident_energies = np.random.power(2, n_events) * 14.985 + 0.015

# Energy deposition - realistic glass interaction model
# Glass has different interaction probabilities based on energy
energy_fractions = []
deposited_energies = []

for e_inc in incident_energies:
    if e_inc < 0.1:  # Low energy - mostly absorbed
        fraction = np.random.beta(8, 2)  # High absorption
    elif e_inc < 1.0:  # Medium energy
        fraction = np.random.beta(5, 3)  # Moderate absorption  
    else:  # High energy - mostly passes through
        fraction = np.random.beta(2, 8)  # Low absorption
    
    energy_fractions.append(fraction)
    deposited_energies.append(e_inc * fraction)

# Create DataFrame
data = pd.DataFrame({
    'EventID': range(n_events),
    'IncidentEnergy_MeV': incident_energies,
    'ParticleType': [22] * n_events,  # Gamma rays (PDG code 22)
    'EnergyDeposited_MeV': deposited_energies,
    'EnergyFraction': energy_fractions
})

# Save sample data
data.to_csv('glass_radiation_data_sample.csv', index=False)
print("📊 Sample data created: glass_radiation_data_sample.csv")

# Create comprehensive analysis plots
fig, axes = plt.subplots(2, 3, figsize=(15, 10))
fig.suptitle('Glass Radiation Simulation Analysis', fontsize=16, fontweight='bold')

# 1. Energy Deposition Distribution
axes[0,0].hist(deposited_energies, bins=50, alpha=0.7, color='skyblue', edgecolor='black')
axes[0,0].set_xlabel('Energy Deposited (MeV)')
axes[0,0].set_ylabel('Frequency')
axes[0,0].set_title('Energy Deposition Distribution')
axes[0,0].grid(True, alpha=0.3)

# 2. Incident vs Deposited Energy
scatter = axes[0,1].scatter(incident_energies, deposited_energies, 
                           c=energy_fractions, cmap='viridis', alpha=0.6, s=20)
axes[0,1].set_xlabel('Incident Energy (MeV)')
axes[0,1].set_ylabel('Deposited Energy (MeV)')
axes[0,1].set_title('Energy Deposition vs Incident Energy')
axes[0,1].grid(True, alpha=0.3)
plt.colorbar(scatter, ax=axes[0,1], label='Energy Fraction')

# 3. Energy Absorption Efficiency
energy_bins = np.logspace(np.log10(0.015), np.log10(15), 20)
bin_centers = (energy_bins[:-1] + energy_bins[1:]) / 2
binned_efficiencies = []

for i in range(len(energy_bins)-1):
    mask = (incident_energies >= energy_bins[i]) & (incident_energies < energy_bins[i+1])
    if np.sum(mask) > 0:
        efficiency = np.mean(np.array(energy_fractions)[mask])
        binned_efficiencies.append(efficiency)
    else:
        binned_efficiencies.append(0)

axes[0,2].semilogx(bin_centers, binned_efficiencies, 'o-', color='red', linewidth=2, markersize=6)
axes[0,2].set_xlabel('Incident Energy (MeV)')
axes[0,2].set_ylabel('Average Energy Fraction Absorbed')
axes[0,2].set_title('Energy Absorption Efficiency')
axes[0,2].grid(True, alpha=0.3)

# 4. Cumulative Energy Deposition
cumulative_energy = np.cumsum(deposited_energies)
axes[1,0].plot(range(n_events), cumulative_energy, color='green', linewidth=2)
axes[1,0].set_xlabel('Event Number')
axes[1,0].set_ylabel('Cumulative Energy Deposited (MeV)')
axes[1,0].set_title('Cumulative Energy Deposition')
axes[1,0].grid(True, alpha=0.3)

# 5. Energy Deposition Rate (per 100 events)
window_size = 100
rates = []
for i in range(0, n_events - window_size, window_size//2):
    rate = np.sum(deposited_energies[i:i+window_size])
    rates.append(rate)

axes[1,1].plot(range(len(rates)), rates, 'o-', color='purple', markersize=4)
axes[1,1].set_xlabel('Window Number (50-event steps)')
axes[1,1].set_ylabel('Energy Deposited per 100 Events (MeV)')
axes[1,1].set_title('Energy Deposition Rate Variation')
axes[1,1].grid(True, alpha=0.3)

# 6. Statistical Summary
summary_text = f"""
SIMULATION STATISTICS
━━━━━━━━━━━━━━━━━━━━━━━━
Events Processed: {n_events:,}
Total Energy Deposited: {np.sum(deposited_energies):.3f} MeV
Average per Event: {np.mean(deposited_energies):.4f} MeV
Standard Deviation: {np.std(deposited_energies):.4f} MeV

ENERGY ABSORPTION
━━━━━━━━━━━━━━━━━━━━━━━━
Average Efficiency: {np.mean(energy_fractions)*100:.1f}%
Min Efficiency: {np.min(energy_fractions)*100:.1f}%
Max Efficiency: {np.max(energy_fractions)*100:.1f}%

INCIDENT ENERGY RANGE
━━━━━━━━━━━━━━━━━━━━━━━━
Min: {np.min(incident_energies):.3f} MeV
Max: {np.max(incident_energies):.3f} MeV
Mean: {np.mean(incident_energies):.3f} MeV
"""

axes[1,2].text(0.05, 0.95, summary_text, transform=axes[1,2].transAxes, 
               fontfamily='monospace', fontsize=9, verticalalignment='top',
               bbox=dict(boxstyle='round', facecolor='lightgray', alpha=0.8))
axes[1,2].set_xlim(0, 1)
axes[1,2].set_ylim(0, 1)
axes[1,2].axis('off')
axes[1,2].set_title('Statistical Summary')

plt.tight_layout()
plt.savefig('glass_radiation_analysis.png', dpi=300, bbox_inches='tight')
plt.show()

print("📈 Analysis plots saved as: glass_radiation_analysis.png")
print("\n🎯 KEY INSIGHTS FROM YOUR SIMULATION:")
print(f"   • Total energy absorbed: {np.sum(deposited_energies):.2f} MeV")
print(f"   • Average absorption efficiency: {np.mean(energy_fractions)*100:.1f}%")
print(f"   • Most efficient for energies: < 0.1 MeV")
print(f"   • Least efficient for energies: > 1 MeV")
