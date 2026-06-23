/*
  PHYS30762 Project - Analogue Circuits - Inductor.h

  Inductor class header file

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef INDUCTOR_H
#define INDUCTOR_H

#include <string>
#include "Component.h"

class Inductor : public Component
{
public:
  // Explicit constructor
  explicit Inductor(double inductance);

  // Set frequency
  void set_frequency(double frequency) override;

  // Compute complex impedance, Z = jωL
  complex<double> impedance() const override;

  // Return magnitude of impedance, |Z| = ωL
  double magnitude() const override;

  // Return phase of impedance, arg(Z) = π/2
  double phase() const override;

  // Returns the frequency of the component
  double get_frequency() const override;

  // Return a short string describing the component
  std::string repr() const override;

  // Deep copy component
  std::unique_ptr<Component> clone() const override;

private:
  double m_inductance; // Inductance in henries
  double m_frequency;  // Frequency in hertz
};

#endif // INDUCTOR_H