/*
  PHYS30762 Project - Analogue Circuits - main.cpp

  Main program for testing the circuit classes

  ID: 11013476
  Last edited: 29/04/2025
*/

#include <iostream>
#include <fstream>
#include <memory>
#include <complex>
#include <iomanip>
#include <vector>

#include "Circuit_Parser.h"
#include "Circuit_Operations.h"
#include "Resistor.h"
#include "Capacitor.h"
#include "Inductor.h"
#include "Non_Ideal_Resistor.h"
#include "Diode.h"

using std::cout;
using std::cerr;
using std::endl;
using std::fixed;
using std::setprecision;
using std::ifstream;
using std::vector;
using std::unique_ptr;

// Main function
int main(int argc, char* argv[])
{
  if(argc != 2)
  {
    cerr<<"Usage: "<<argv[0]<<" <file.cir>"<<endl;
    return 1;
  }

  const char* const filename = argv[1];
  ifstream file_stream(filename);
  if(!file_stream)
  {
    cerr<<"Error: Unable to open file "<<filename<<endl;
    return 1;
  }

  try
  {
    // DSL (.cir) file parsing demonstration
    cout<<"========== DSL (.cir) file parsing demonstration =========="<<endl;
    auto circuit_list = parse_circuits(file_stream);
    
    cout<<fixed<<setprecision(3);
    for(size_t index = 0; index < circuit_list.size(); ++index)
    {
      cout<<"\n========== Circuit "<<index+1<<" =========="<<endl;
      cout<<"Structure: "<<circuit_list[index]->repr()<<endl;
      circuit_list[index]->print_info("Computed Impedance");
    }

    // Circuit overloading demonstration
    cout<<"\n========== Circuit overloading demonstration =========="<<endl;
    const double frequency = 1000.0; // Hz

    // Build components
    Resistor r1(1000.0);  // Ohm
    Capacitor c1(100e-9); // mF
    Inductor l1(10e-3);   // mH
    Resistor r2(500.0);   // Ohm
    Non_Ideal_Resistor nir1(1000.0, 1e-6, 0.00392, 20.0); // Ohm, H, Ohm/K, C
    Diode d1(1e-6, 1.0, 1e-12, 0.7, 0.5, 1e-3);           // A, -, F, V, -, A

    r1.set_frequency(frequency);
    c1.set_frequency(frequency);
    l1.set_frequency(frequency);
    r2.set_frequency(frequency);
    
    nir1.set_frequency(frequency);
    nir1.set_temperature(75.0); // Set temperature for non-ideal resistor, eg 75 C
    
    d1.set_frequency(frequency);
    d1.set_bias_current(0.001); // Set bias current for diode, eg 1 mA

    // Series circuit
    auto series_circuit = r1 + c1 + l1;
    cout<<"Series circuit structure: "<<series_circuit.repr()<<endl;
    series_circuit.print_info("Computed Series Impedance");
    cout<<endl;

    // Parallel circuit
    auto parallel_circuit = r1 | c1 | l1;
    cout<<"Parallel circuit structure: "<<parallel_circuit.repr()<<endl;
    parallel_circuit.print_info("Computed Parallel Impedance");
    cout<<endl;

    // Nested circuit
    auto nested_circuit = (r1 + c1) | (l1 + r2);
    cout<<"Nested circuit structure: "<<nested_circuit.repr()<<endl;
    nested_circuit.print_info("Computed Nested Impedance");
    cout<<endl;

    // Series with non-ideal resistor and diode
    auto series_with_nir_diode = (r1 + c1) + (nir1 + d1);
    cout<<"Series with non-ideal resistor and diode structure: "<<series_with_nir_diode.repr()<<endl;
    series_with_nir_diode.print_info("Computed Series with NIR and Diode Impedance");
    cout<<endl;

    // Parallel with non-ideal resistor and diode
    auto parallel_with_nir_diode = (r1 | c1) | (nir1 | d1);
    cout<<"Parallel with non-ideal resistor and diode structure: "<<parallel_with_nir_diode.repr()<<endl;
    parallel_with_nir_diode.print_info("Computed Parallel with NIR and Diode Impedance");
    cout<<endl;
  }
  catch(const std::runtime_error& e)
  {
    cerr<<"Error:"<<e.what()<<endl;
    return 2;
  }
  return 0;
}