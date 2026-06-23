/*
  PHYS30762 Project - Analogue Circuits - Non_Ideal_Resistor.h

  Non-ideal resistor class header file

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef NON_IDEAL_RESISTOR_H
#define NON_IDEAL_RESISTOR_H

#include <memory>
#include <string>
#include "Component.h"

class Non_Ideal_Resistor : public Component
{
public:
  // Constructor
  explicit Non_Ideal_Resistor(double dc_resistance_ohms, 
                              double parasitic_inductance_henry, 
                              double temp_coefficient_per_kelvin = 0.00392, 
                              double reference_temp_celcius = 20.0);

  // Set frequency
  void set_frequency(double frequency) override;

  // Set temperature
  void set_temperature(double temperature_celcius);

  // Impedance
  std::complex<double> impedance() const override;

  // Return magnitude of impedance
  double magnitude() const override;

  // Return phase of impedance
  double phase() const override;

  // Returns the frequency of the component
  double get_frequency() const override;

  // Return a short string describing the component
  std::string repr() const override;

  // Deep copy component

  std::unique_ptr<Component> clone() const override;

private:
  double m_dc_resistance; // DC resistance in ohms
  double m_parasitic_inductance; // Parasitic inductance in henries
  double m_temp_coefficient; // Temperature coefficient in ohms per kelvin
  double m_reference_temp; // Reference temperature in celcius
  double m_frequency; // Frequency in hertz
  double m_temperature; // Temperature in celcius
};

#endif // NON_IDEAL_RESISTOR_H
