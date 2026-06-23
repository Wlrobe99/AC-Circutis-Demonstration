/*
  PHYS30762 Project - Analogue Circuits - Diode.cpp

  Diode class implementation file

  ID: 11013476
  Last edited: 29/04/2025
*/

#include "Diode.h"
#include <complex>
#include <cmath> // For M_PI
#include <sstream> // For std::ostringstream

// If M_PI is not defined, define it
#ifndef M_PI
  #define M_PI 3.14159265358979323846
#endif

using std::complex;

static constexpr double k_BOLTZMANN_CONSTANT = 1.380649e-23; // J/K
static constexpr double e_ELECTRON_CHARGE = 1.602176634e-19; // C

// Constructor
Diode::Diode(double saturation_current_amps, 
             double ideality_factor, 
             double zero_bias_capacitance_farad, 
             double built_in_potential_volt, 
             double grading_coefficient, 
             double bias_current_amps)
  : m_saturation_current(saturation_current_amps), 
    m_ideality_factor(ideality_factor), 
    m_zero_bias_capacitance(zero_bias_capacitance_farad), 
    m_built_in_potential(built_in_potential_volt), 
    m_grading_coefficient(grading_coefficient), 
    m_bias_current(bias_current_amps), 
    m_frequency(0.0)
{
}

// Set frequency
void Diode::set_frequency(double frequency)
{
  m_frequency = frequency;
}

// Set bias current
void Diode::set_bias_current(double bias_current_amps)
{
  m_bias_current = bias_current_amps;
}

// Compute complex impedance
complex<double> Diode::impedance() const
{
  double thermal_voltage = (k_BOLTZMANN_CONSTANT * 300.0) / e_ELECTRON_CHARGE; // 300 K
  double dynamic_resistance = (m_bias_current > 0.0) ? (m_ideality_factor * thermal_voltage / m_bias_current) : 1e12; // High resistance for reverse bias
  double junction_capacitance = m_zero_bias_capacitance / std::pow(1.0 + 0.0 / m_built_in_potential, m_grading_coefficient);
  double omega = 2.0 * M_PI * m_frequency;
  complex<double> admittance(1.0 / dynamic_resistance, omega * junction_capacitance);
  return 1.0 / admittance; // Return impedance as the inverse of admittance
}

// Return magnitude of impedance
double Diode::magnitude() const
{
  return std::abs(impedance());
}

// Return phase of impedance
double Diode::phase() const
{
  return std::arg(impedance());
}

// Returns the frequency of the component
double Diode::get_frequency() const
{
  return m_frequency;
}

// Return a short string describing the component
std::string Diode::repr() const
{
  std::ostringstream oss;
  oss<<"Diode(Saturation current = "<<m_saturation_current<<" A, Ideality factor = "<<m_ideality_factor<<", Zero bias capacitance = "<<m_zero_bias_capacitance<<" F, Built in potential = "<<m_built_in_potential<<" V, Grading coefficient = "<<m_grading_coefficient<<", Bias current = "<<m_bias_current<<" A)";
  return oss.str();
}

// Deep copy component
std::unique_ptr<Component> Diode::clone() const
{
  return std::make_unique<Diode>(*this);
}
