/*
  PHYS30762 Project - Analogue Circuits - Circuit_Operations.h

  Circuit operations class header file

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef CIRCUIT_OPERATIONS_H
#define CIRCUIT_OPERATIONS_H

#include "Circuit.h"
#include <memory>

/*
  @brief Adds two components in series and returns a new Circuit object.
  
  This function creates a new Circuit object that represents the series combination of two components.
  The frequency of the resulting circuit is set to the frequency of the first component.

  @param a The first component to add.
  @param b The second component to add.
  @return A new Circuit object representing the series combination of the two components.
*/
inline Circuit operator+(Component const &a, Component const &b)
{
  Circuit result;
  result.set_frequency(a.get_frequency());
  result.add_series(a.clone());
  result.add_series(b.clone());
  return result;
}

/*
  @brief Adds two components in parallel and returns a new Circuit object.
  
  This function creates a new Circuit object that represents the parallel combination of two components.
  The frequency of the resulting circuit is set to the frequency of the first component.

  @param a The first component to add.
  @param b The second component to add.
  @return A new Circuit object representing the parallel combination of the two components.
*/
inline Circuit operator|(Component const &a, Component const &b)
{
  Circuit result;
  result.set_frequency(a.get_frequency());
  result.add_parallel(a.clone());
  result.add_parallel(b.clone());
  return result;
}

#endif // CIRCUIT_OPERATIONS_H