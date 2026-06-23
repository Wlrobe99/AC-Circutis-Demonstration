/*
  PHYS30762 Project - Analogue Circuits - Circuit.h

  Circuit class header file

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef CIRCUIT_H
#define CIRCUIT_H

#include <iostream>
#include <vector>
#include <memory>
#include <complex>
#include "Component.h"

using std::vector;
using std::unique_ptr;
using std::complex;

class Circuit : public Component
{
public:
  // Constructor
  Circuit();
  ~Circuit() override = default;

  // Disable copy constructor and assignment operator
  Circuit(const Circuit&) = delete;
  Circuit& operator=(const Circuit&) = delete;

  // Enable move constructor and assignment operator
  Circuit(Circuit&&) = default;
  Circuit& operator=(Circuit&&) = default;

  // Set operating frequency
  void set_frequency(double frequency) override;

  // Add component in series, throw if already added in parallel
  void add_series(unique_ptr<Component> component);

  // Add component in parallel, throw if already added in series
  void add_parallel(unique_ptr<Component> component);

  // Compute total impedance of the circuit
  complex<double> impedance() const override;

  // Return magnitude of total impedance
  double magnitude() const override;

  // Return phase of total impedance
  double phase() const override;

  // Get the frequency of the circuit
  double get_frequency() const override;

  // Return a short string describing the circuit
  std::string repr() const override;

  // Deep copy circuit
  std::unique_ptr<Component> clone() const override;

private:
  vector<unique_ptr<Component>> m_components; // Vector of components
  enum class Mode { Serial, Parallel };       // Circuit mode
  Mode m_mode;                                // Current mode of the circuit
  double m_frequency;                         // Operating frequency
};

#endif // CIRCUIT_H