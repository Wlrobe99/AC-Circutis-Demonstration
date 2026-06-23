[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/GkbsjKcA)

# PHYS30762 C++ Project - Analogue Circuits

## This is a C++ program that computes the complex impedance of arbitrary A.C. circuits.

Student ID: 11013476

__________________________________________________________________________________________________________________________________________________________________________________________________________________________

## Features:
  
  It supports the following components:
  [ resistor, capacitor, inductor, non_ideal_resistor, diode] the last two of which are additional features.

  It is also able to to so for series, parallel and nested circuits, another additional feature.

  This program supports two separate interfaces: A text-based DSL using ".cir" files, and native C++ API via series operator+ and parallel operator|.

__________________________________________________________________________________________________________________________________________________________________________________________________________________________

## Prerequisites:
  
  C++-17 compatible compiler
  
  C++ standard libraries

__________________________________________________________________________________________________________________________________________________________________________________________________________________________

## Build instructions:
  
  In the project working directory, run the following in your terminal:

    g++ .\capacitor.cpp .\circuit.cpp .\circuit_parser.cpp .\inductor.cpp .\resistor.cpp .\non_ideal_resistor.cpp .\diode.cpp .\main.cpp -o testing

  This will produce an executable, "testing.exe". To run this executable, you must specify the ".cir" pathfile, e.g. ".\testing.exe .\demo.cir" otherwise the code will not run.

__________________________________________________________________________________________________________________________________________________________________________________________________________________________

## Expected Parameters and Units:

For both the DSL and C++ API, the expected units for all the quantities are as follows:

```
  resistor <resistance>,   ohms
  capacitor <capacitance>, farads
  inductor <inductance>,   henries

  non_ideal_resistor <dc_resistance_ohms,               ohms,
                      parasitic_inductance_henry,       henries,
                      temp_coefficient_per_kelvin,      ohms/kelvin,
                      reference_temp_celsius>           degrees celcius
  
  diode <saturation_current_amps,                       amperes,
         ideality_factor,                               dimensionless,
         zero_bias_capacitance_farad,                   farads,
         built_in_potential_volt,                       volts,
         grading_coefficient,                           dimensionless,
         bias_current_amps>                             amperes
```

__________________________________________________________________________________________________________________________________________________________________________________________________________________________

## DSL Usage:
  
  Create a new file ending in ".cir".

  Declare a frequency value as follows:

    frequency <value>

  Build a circuit block by specifying the circuit type, "series" or "parallel", and open the circuit using "{". Components (or a nested circuit) can then be declared in the space, and the circuit can be closed with "}".
  Example:

    series {
      resistor 1000
      inductor 0.01
    }

  See "demo.cir" for more examples.

__________________________________________________________________________________________________________________________________________________________________________________________________________________________

## Native C++ API:
  
  Circuits can be built in "main.cpp" directly within the main() function. A component must be build first, followed by frequency delcaration. Using auto circuits can then be built. Example usage:

    Resistor r(1000.0);
    Capacitor c(1e-6);
    r.set_frequency(1000);
    c.set_frequency(1000);

    auto series = r + c

    auto parallel = r | c

    auto nested = (r + c) | (r + c)

___________________________________________________________________________________________________________________________________________________________________________________________________________________________

## Limitations:
  
  The program will abort if there are any invalid values, but it will let you know where and why.

  Running the executable requires the ".cir" filepath. You MUST include it or else it will not run.

__________________________________________________________________________________________________________________________________________________________________________________________________________________________

## Acknowledgments:

  PHYS30762 course team and material

  Online material available at GeeksforGeeks and StackOverflow for parser help

  OpenAI "o4-mini-high" used for code formatting and structure help.

  __________________________________________________________________________________________________________________________________________________________________________________________________________________________