/*
  PHYS30762 Project - Analogue Circuits - Diode.h

  Diode class header file

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef DIODE_H
#define DIODE_H

#include <memory>
#include <string>
#include "Component.h"

class Diode : public Component
{
public:
  // Constructor
  Diode(double saturation_current_amps, 
        double ideality_factor, 
        double zero_bias_capacitance_farad, 
        double built_in_potential_volt, 
        double grading_coefficient, 
        double bias_current_amps);

  // Set frequency
  void set_frequency(double frequency) override;
  
  // Set bias current
  void set_bias_current(double bias_current_amps);

  // Compute complex impedance
  complex<double> impedance() const override;

  // Return magnitude of impedance
  double magnitude() const override;

  // Return phase of impedance
  double phase() const override;

  // Returns the frequency of the component
  double get_frequency() const override;

  // Return a short string describing the component
  std::string repr() const override;

  // Deep copy component
  std::unique_ptr<Component> clone() const override;

private:
  double m_saturation_current;      // Saturation current in amps
  double m_ideality_factor;         // Ideality factor (dimensionless)
  double m_zero_bias_capacitance;   // Zero-bias capacitance in farads
  double m_built_in_potential;      // Built-in potential in volts
  double m_grading_coefficient;     // Grading coefficient (dimensionless)
  double m_bias_current;            // Bias current in amps
  double m_frequency;               // Frequency in hertz
};

#endif // DIODE_H