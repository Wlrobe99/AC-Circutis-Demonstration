/*
  PHYS30762 Project - Analogue Circuits - circuit.cpp

  Circuit class implementation file

  ID: 11013476
  Last edited: 29/04/2025
*/

#include "Circuit.h"
#include <complex>
#include <stdexcept>
#include <memory>
#include <sstream> // For std::ostringstream

using std::complex;
using std::logic_error;

// Constructor
Circuit::Circuit()
  : m_mode{Mode::Serial}, m_frequency(0.0)
{
}

// Set operating frequency
void Circuit::set_frequency(double frequency)
{
  m_frequency = frequency;
  for(const auto& comp : m_components)
  {
    comp->set_frequency(m_frequency);
  }
}

// Add component in series, throw if already added in parallel
void Circuit::add_series(unique_ptr<Component> component)
{
  if(m_components.empty())
  {
    m_mode = Mode::Serial;
  }
  else if(m_mode != Mode::Serial)
  {
    throw logic_error("Cannot mix series and parallel components in the same circuit.");
  }

  component->set_frequency(m_frequency);
  m_components.push_back(std::move(component));
}

// Add component in parallel, throw if already added in series
void Circuit::add_parallel(unique_ptr<Component> component)
{
  if(m_components.empty())
  {
    m_mode = Mode::Parallel;
  }
  else if(m_mode != Mode::Parallel)
  {
    throw logic_error("Cannot mix series and parallel components in the same circuit.");
  }

  component->set_frequency(m_frequency);
  m_components.push_back(std::move(component));
}

// Compute total impedance of the circuit
complex<double> Circuit::impedance() const
{
  if(m_components.empty())
  {
    return complex<double>(0.0, 0.0); // No components, return zero impedance
  }

  if(m_mode == Mode::Serial)
  {
    complex<double> total_impedance(0.0, 0.0);
    for(auto const& comp : m_components)
    {
      total_impedance += comp->impedance();
    }
    return total_impedance;
  }
  else // Parallel
  {
    complex<double> inv_sum(0.0, 0.0);
    for(auto const& comp : m_components)
    {
      inv_sum += complex<double>(1.0, 0.0) / comp->impedance();
    }
    return complex<double>(1.0, 0.0) / inv_sum;
  }
}

// Return magnitude of total impedance
double Circuit::magnitude() const
{
  return std::abs(impedance());
}

// Return phase of total impedance
double Circuit::phase() const
{
  return std::arg(impedance());
}

// Get the frequency of the circuit
double Circuit::get_frequency() const
{
  return m_frequency;
}

// Return a short string describing the circuit
std::string Circuit::repr() const
{
  std::ostringstream oss;
  oss<<(m_mode == Mode::Serial ? "Series{" : "Parallel{");
  for(size_t i = 0; i < m_components.size(); ++i)
  {
    if(i)
      oss<<(m_mode == Mode::Serial ? " + " : " | ");
    oss<<m_components[i]->repr();
  }
  oss<<"}";
  return oss.str();
}

// Deep copy circuit
std::unique_ptr<Component> Circuit::clone() const
{
  auto copy = std::make_unique<Circuit>();
  copy->m_mode = m_mode;
  copy->m_frequency = m_frequency;
  
  // Clone and re-add each component
  for(auto const& comp : m_components)
  {
    if(m_mode == Mode::Serial)
    {
      copy->add_series(comp->clone());
    }
    else // Parallel
    {
      copy->add_parallel(comp->clone());
    }
  }
  return copy;
}