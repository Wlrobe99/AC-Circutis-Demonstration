/*
  PHYS30762 Project - Analogue Circuits - Capacitor.h

  Capacitor class header file

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef CAPACITOR_H
#define CAPACITOR_H

#include <string>
#include "Component.h"

class Capacitor : public Component
{
public:
  // Explicit constructor
  explicit Capacitor(double capacitance);

  // Set frequency
  void set_frequency(double frequency) override;

  // Compute complex impedance, Z = 1/(jωC)
  complex<double> impedance() const override;

  // Return magnitude of impedance, |Z| = 1/(ωC)
  double magnitude() const override;

  // Return phase of impedance, arg(Z) = -π/2
  double phase() const override;

  // Returns the frequency of the component
  double get_frequency() const override;

  // Return a short string describing the component
  std::string repr() const override;

  // Deep copy component
  std::unique_ptr<Component> clone() const override;

private:
  double m_capacitance; // Capacitance in farads
  double m_frequency;   // Frequency in hertz
};

#endif // CAPACITOR_H