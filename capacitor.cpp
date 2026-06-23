/*
  PHYS30762 Project - Analogue Circuits - capacitor.cpp

  Capacitor class implementation file

  ID: 11013476
  Last edited: 29/04/2025
*/

#include "Capacitor.h"
#include <complex>
#include <cmath> // For M_PI
#include <sstream> // For std::ostringstream

// If M_PI is not defined, define it
#ifndef M_PI
  #define M_PI 3.14159265358979323846
#endif

using std::complex;

// Constructor
Capacitor::Capacitor(double capacitance)
  : m_capacitance(capacitance), m_frequency(0.0)
{
}

// Set frequency
void Capacitor::set_frequency(double frequency)
{
  m_frequency = frequency;
}

// Compute complex impedance, Z = 1/(jωC)
complex<double> Capacitor::impedance() const
{
  double omega = 2.0 * M_PI * m_frequency;
  return complex<double>(0.0, -1.0 / (omega * m_capacitance));
}

// Return magnitude of impedance, |Z| = 1/(ωC)
double Capacitor::magnitude() const
{
  double omega = 2.0 * M_PI * m_frequency;
  return 1.0 / (omega * m_capacitance);
}

// Return phase of impedance, arg(Z) = -π/2
double Capacitor::phase() const
{
  return -M_PI / 2.0;
}

// Returns the frequency of the component
double Capacitor::get_frequency() const
{
  return m_frequency;
}

// Deep copy component
std::unique_ptr<Component> Capacitor::clone() const
{
  return std::make_unique<Capacitor>(*this);
}

// Return a short string describing the component
std::string Capacitor::repr() const
{
  std::ostringstream oss;
  oss<<"Capacitor("<<m_capacitance<<" F)";
  return oss.str();
}
