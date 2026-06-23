/*
  PHYS30762 Project - Analogue Circuits - Component.h

  Component class header file

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef COMPONENT_H
#define COMPONENT_H

#include <complex>
#include <iostream>
#include <string>
#include <memory>

using std::complex;

class Component
{
public:
  // Set frequency
  virtual void set_frequency(double frequency) = 0;

  // Compute complex impedance
  virtual complex<double> impedance() const = 0;

  // Return magnitude of impedance
  virtual double magnitude() const = 0;

  // Return phase of impedance
  virtual double phase() const = 0;
  
  // Destructor
  virtual ~Component() = default;

  // Returns the frequency of the component
  virtual double get_frequency() const = 0;

  // Returns a short string describing the component
  virtual std::string repr() const = 0;

  // Deep copy component
  virtual std::unique_ptr<Component> clone() const = 0;

  // Print component information
  void print_info(const std::string& label, std::ostream &os = std::cout) const
  {
    os<<label<<": Z = "<<impedance()<<" | |Z| = "<<magnitude()<<" | arg(Z) = "<<phase()<<std::endl;
  }
};

#endif // COMPONENT_H