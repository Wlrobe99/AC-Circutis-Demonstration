/*
  PHYS30762 Project - Analogue Circuits - Resistor.h

  Resistor class header file
  Defines the Resistor class, which represents a resistor component in an AC circuit.

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef RESISTOR_H
#define RESISTOR_H

#include <string>
#include "Component.h"

class Resistor : public Component
{
public:
  // Explicit constructor
  explicit Resistor(double resistance);

  // Set frequency
  void set_frequency(double frequency) override;

  // Compute complex impedance, Z = R + j0
  complex<double> impedance() const override;

  // Return magnitude of impedance, |Z| = R
  double magnitude() const override;

  // Return phase of impedance, arg(Z) = 0
  double phase() const override;

  // Returns the frequency of the component
  double get_frequency() const override;

  // Return a short string describing the component
  std::string repr() const override;

  // Deep copy component
  std::unique_ptr<Component> clone() const override;

private:
  double m_resistance; // Resistance in ohms
  double m_frequency;  // Frequency in hertz
};

#endif // RESISTOR_H