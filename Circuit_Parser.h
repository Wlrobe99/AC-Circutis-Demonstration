/*
  PHYS30762 Project - Analogue Circuits - Circuit_Parser.h

  Circuit parser class header file

  ID: 11013476
  Last edited: 29/04/2025
*/

#ifndef CIRCUIT_PARSER_H
#define CIRCUIT_PARSER_H

#include <vector>
#include <memory>
#include <istream>
#include "Circuit.h"

/*
  @brief Parses all top level circuit blocks from the input stream.

  Input stream is expected to start with a frequency declaration, followed by one or more circuit blocks:
    frequency <value>;
    ...
    series { ... } or parallel { ... }

  Each block can contain nested blocks, and the function will recursively parse them.
  Expected component types are "resistor", "capacitor", "inductor", "non_ideal_resistor", and "diode".
  Each component should be followed by its value, e.g.:
    resistor 1000; // 1k ohm
    capacitor 0.001; // 1 mF
    inductor 0.01; // 10 mH
    non_ideal_resistor 1000 0.001 0.00392 20.0; // 1k ohm, 1 mH, 0.00392 Ohm/K, 20 C
    diode 0.0001 1.0 0.00001 0.7 0.5; // 100 uA, ideality factor, zero-bias capacitance, built-in potential, grading coefficient

  @param input_stream The input stream containing the circuit description from .cir file.
  @return std::vector<std::unique_ptr<Circuit>> A vector of unique pointers to the parsed Circuit objects.
  @throws std::runtime_error If the input format is invalid or if any component type is unknown.
*/
std::vector<std::unique_ptr<Circuit>> parse_circuits(std::istream& input_stream);

#endif // CIRCUIT_PARSER_H
