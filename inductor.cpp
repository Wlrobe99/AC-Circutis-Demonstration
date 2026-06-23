/*
  PHYS30762 Project - Analogue Circuits - inductor.cpp

  Inductor class implementation file

  ID: 11013476
  Last edited: 29/04/2025
*/

#include "Inductor.h"
#include <complex>
#include <cmath> // For M_PI
#include <sstream> // For std::ostringstream

// If M_PI is not defined, define it
#ifndef M_PI
  #define M_PI 3.14159265358979323846
#endif

using std::complex;

// Constructor
Inductor::Inductor(double inductance)
  : m_inductance(inductance), m_frequency(0.0)
{
}

// Set frequency
void Inductor::set_frequency(double frequency)
{
  m_frequency = frequency;
}

// Compute complex impedance, Z = jωL
complex<double> Inductor::impedance() const
{
  double omega = 2.0 * M_PI * m_frequency;
  return complex<double>(0.0, omega * m_inductance);
}

// Return magnitude of impedance, |Z| = ωL
double Inductor::magnitude() const
{
  double omega = 2.0 * M_PI * m_frequency;
  return omega * m_inductance;
}

// Return phase of impedance, arg(Z) = π/2
double Inductor::phase() const
{
  return M_PI / 2.0;
}

// Returns the frequency of the component
double Inductor::get_frequency() const
{
  return m_frequency;
}

// Deep copy component
std::unique_ptr<Component> Inductor::clone() const
{
  return std::make_unique<Inductor>(*this);
}

// Return a short string describing the component
std::string Inductor::repr() const
{
  std::ostringstream oss;
  oss<<"Inductor("<<m_inductance<<" H)";
  return oss.str();
}