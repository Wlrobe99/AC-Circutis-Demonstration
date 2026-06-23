/*
  PHYS30762 Project - Analogue Circuits - resistor.cpp

  Resistor class implementation file

  ID: 11013476
  Last edited: 29/04/2025
*/

#include "Resistor.h"
#include <complex>
#include <sstream>
#include <memory>

using std::complex;

// Constructor
Resistor::Resistor(double resistance)
  : m_resistance(resistance), m_frequency(0.0)
{
}

// Set frequency
void Resistor::set_frequency(double frequency)
{
  m_frequency = frequency;
}

// Compute complex impedance, Z = R + j0
complex<double> Resistor::impedance() const
{
  return complex<double>(m_resistance, 0.0);
}

// Return magnitude of impedance, |Z| = R
double Resistor::magnitude() const
{
  return m_resistance;
}

// Return phase of impedance, arg(Z) = 0
double Resistor::phase() const
{
  return 0.0;
}

// Return a short string describing the component
std::string Resistor::repr() const
{
  std::ostringstream oss;
  oss<<"Resistor("<<m_resistance<<" Ohms)";
  return oss.str();
}

// Returns the frequency of the component
double Resistor::get_frequency() const
{
  return m_frequency;
}

// Deep copy component
std::unique_ptr<Component> Resistor::clone() const
{
  return std::make_unique<Resistor>(*this);
}
