/*
  PHYS30762 Project - Analogue Circuits - non_ideal_resistor.cpp

  Non-ideal resistor class implementation file

  ID: 11013476
  Last edited: 29/04/2025
*/

#include "Non_Ideal_Resistor.h"
#include <complex>
#include <cmath> // For M_PI
#include <sstream> // For std::ostringstream

// If M_PI is not defined, define it
#ifndef M_PI
  #define M_PI 3.14159265358979323846
#endif

using std::complex;

// Constructor
Non_Ideal_Resistor::Non_Ideal_Resistor(double dc_resistance_ohms, 
                                       double parasitic_inductance_henry, 
                                       double temp_coefficient_per_kelvin, 
                                       double reference_temp_celcius)
  : m_dc_resistance(dc_resistance_ohms), 
    m_parasitic_inductance(parasitic_inductance_henry), 
    m_temp_coefficient(temp_coefficient_per_kelvin), 
    m_reference_temp(reference_temp_celcius), 
    m_frequency(0.0), 
    m_temperature(reference_temp_celcius)
{
}

// Set frequency
void Non_Ideal_Resistor::set_frequency(double frequency)
{
  m_frequency = frequency;
}

// Set temperature
void Non_Ideal_Resistor::set_temperature(double temperature_celcius)
{
  m_temperature = temperature_celcius;
}

// Compute impedance of the non-ideal resistor
complex<double> Non_Ideal_Resistor::impedance() const
{
  double omega = 2.0 * M_PI * m_frequency;

  // Temperature-dependent resistance
  double r_temp = m_dc_resistance * (1.0 + m_temp_coefficient * (m_temperature - m_reference_temp));

  // Skin effect approximation
  double r_skin = (m_frequency > 0.0) ? r_temp * std::sqrt(omega / (2.0 * M_PI)) : r_temp;
  double x_inductive = omega * m_parasitic_inductance;
  return complex<double>(r_skin, x_inductive);
}

// Return magnitude of impedance
double Non_Ideal_Resistor::magnitude() const
{
  return std::abs(impedance());
}

// Return phase of impedance
double Non_Ideal_Resistor::phase() const
{
  return std::arg(impedance());
}

// Returns the frequency of the component
double Non_Ideal_Resistor::get_frequency() const
{
  return m_frequency;
}

// Return a short string describing the component
std::string Non_Ideal_Resistor::repr() const
{
  std::ostringstream oss;
  oss<<"Non-Ideal Resistor(DC Resistance = "<<m_dc_resistance<<" Ohms, Parasitic inductance = "<<m_parasitic_inductance<<" H, Reference temperature = "<<m_temperature<<" degrees C, Temperature coefficient = "<<m_temp_coefficient<<" Ohms/K)";
  return oss.str();
}

// Deep copy component
std::unique_ptr<Component> Non_Ideal_Resistor::clone() const
{
  return std::make_unique<Non_Ideal_Resistor>(*this);
}
