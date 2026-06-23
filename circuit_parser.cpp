/*
  PHYS30762 Project - Analogue Circuits - circuit_parser.cpp

  Circuit parser class implementation file
  Parses circuit blocks from a .cir file format, handling series and parallel components and nested blocks.

  ID: 11013476
  Last edited: 29/04/2025
*/

#include "Circuit_Parser.h"
#include "Resistor.h"
#include "Capacitor.h"
#include "Inductor.h"
#include "Non_Ideal_Resistor.h"
#include "Diode.h"

#include <vector>
#include <memory>
#include <sstream>
#include <string>
#include <stdexcept>

using std::string;
using std::vector;
using std::unique_ptr;
using std::istream;
using std::getline;
using std::istringstream;
using std::stringstream;
using std::runtime_error;

/*
  @brief Reads a positive numeric value from the input stream.

  @param in The input stream to read from.
  @param what A string describing the expected value (for error messages).
  @return The positive numeric value read from the stream.
  @throws std::runtime_error If the value is not a valid number or is not positive.
*/
static double read_positive(istream &in, const string &what)
{
  double value;
  if(!(in>>value))
  {
    throw runtime_error("Expected numeric value for "+what+".");
  }
  if(value <= 0.0)
  {
    throw runtime_error("Invalid value for "+what+". Expected a positive number, got: "+std::to_string(value)+".");
  }
  return value;
}

/*
  @brief Reads the next non-empty line from the input stream, removing comments and whitespace.
  Lines starting with '#' are treated as comments and ignored.

  @param input_stream The input stream to read from.
  @param raw_line The string to store the read line.
  @return true if a non-empty line is found, false if EOF is reached.
*/
static bool get_line(istream& input_stream, string& raw_line)
{
  while(getline(input_stream, raw_line))
  {
    auto comment_pos = raw_line.find('#');
    if(comment_pos != string::npos)
    {
      raw_line.resize(comment_pos);
    }

    // Remove leading and trailing whitespace
    auto first = raw_line.find_first_not_of(" \t\n\r");
    if(first == string::npos)
    {
      continue; // Skip empty lines
    }
    auto last = raw_line.find_last_not_of(" \t\n\r");
    raw_line = raw_line.substr(first, last - first + 1);
    return true; // Return true if a non-empty line is found
  }
  return false; // No more lines to read
}

// Forward declaration of recursive block parser
static unique_ptr<Circuit> parse_block(istream& block_stream, double operating_frequency);

/*
  @brief Parses all top-level circuit blocks from the input stream.

  Input stream is expected to start with a frequency declaration, followed by one or more circuit blocks:
    frequency <value>;
    ...
    series { ... } or parallel { ... }

  Each block can contain nested blocks, and the function will recursively parse them.
  Expected component types are "resistor", "capacitor", and "inductor".
  Each component should be followed by its value, e.g.:
    resistor 1000; // 1k ohm
    capacitor 0.001; // 1 mF
    inductor 0.01; // 10 mH

  @param input_stream The input stream containing the circuit description from .cir file.
  @return std::vector<std::unique_ptr<Circuit>> A vector of unique pointers to the parsed Circuit objects.
  @throws std::runtime_error If the input format is invalid or if any component type is unknown.
*/
vector<unique_ptr<Circuit>> parse_circuits(istream& input_stream)
{
  string raw_line;
  if(!get_line(input_stream, raw_line))
    {
      throw runtime_error("No circuits found in input stream.");
    }
  
    // Read frequency
  istringstream header_stream(raw_line);
  string header_token, freq_token;
  header_stream>>header_token>>freq_token;
  if(!header_stream || header_token != "frequency")
  {
    throw runtime_error("Invalid header line. Expected 'frequency <value>'.");
  }

  // Parse and validate frequency value
  istringstream freq_stream(freq_token);
  double operating_frequency = read_positive(freq_stream, "operating frequency");

  // Check for trailing junk
  char leftover;
  if(freq_stream>>leftover)
  {
    throw runtime_error("Unexpected token after frequency value: '"+freq_token+"'.");
  }

  vector<unique_ptr<Circuit>> circuit_list;

  // Parse each top-level circuit block
  while(get_line(input_stream, raw_line))
  {
    istringstream block_header_stream(raw_line);
    string block_keyword;
    block_header_stream>>block_keyword;
    if(block_keyword != "series" && block_keyword != "parallel")
    {
      continue; // Skip lines that are not circuit blocks
    }

    // Collect entire block into block_stream
    stringstream block_stream;
    block_stream<<raw_line<<'\n';
    int brace_balance = (raw_line.find('{') != string::npos ? 1 : 0);

    while(brace_balance > 0 && get_line(input_stream, raw_line))
    {
      block_stream<<raw_line<<'\n';
      for(char c : raw_line)
      {
        if(c == '{')
        {
          ++brace_balance;
        }
        else if(c == '}')
        {
          --brace_balance;
        }
      }
    }
    // Parse and store the circuit block
    circuit_list.push_back(parse_block(block_stream, operating_frequency));
  }
  return circuit_list;
}

/*
  @brief Parses a block of components (series or parallel) from the input stream.

  The block starts with either "series" or "parallel", followed by '{', and contains components or nested blocks.
  Each component is expected to be defined as "resistor", "capacitor", or "inductor" followed by its value.

  @param block_stream The input stream containing the block description.
  @param operating_frequency The frequency at which the circuit operates.
  @return std::unique_ptr<Circuit> A unique pointer to the parsed Circuit object.
  @throws std::runtime_error If the input format is invalid or if any component type is unknown.
*/
static unique_ptr<Circuit> parse_block(istream& block_stream, double operating_frequency)
{
  string keyword;
  block_stream>>keyword;
  bool is_series = (keyword == "series");
  if(!(is_series || keyword == "parallel"))
  {
    throw runtime_error("Expected 'series' or 'parallel' keyword, got: " + keyword + ".");
  }

  // Expect '{' after series/parallel keyword
  block_stream>>keyword;
  if(keyword != "{")
  {
    throw runtime_error("Expected '{' after " + string(is_series ? "series" : "parallel") + " keyword.");
  }

  auto current_circuit = std::make_unique<Circuit>();
  current_circuit->set_frequency(operating_frequency);
  
  while(true)
  {
    block_stream>>keyword;
    if(!block_stream)
    {
      throw runtime_error("Unexpected EOF inside block.");
    }
    if(keyword == "}")
    {
      break; // End of block
    }

    if(keyword == "resistor" || keyword == "capacitor" || keyword == "inductor" || 
       keyword == "non_ideal_resistor" || keyword == "diode")
    {
      unique_ptr<Component> comp;

      if(keyword == "resistor")
      {
        double value = read_positive(block_stream, "resistor value");
        comp = std::make_unique<Resistor>(value);
      }
      else if(keyword == "capacitor")
      {
        double value = read_positive(block_stream, "capacitor value");
        comp = std::make_unique<Capacitor>(value);
      }
      else if(keyword == "inductor")
      {
        double value = read_positive(block_stream, "inductor value");
        comp = std::make_unique<Inductor>(value);
      }
      else if(keyword == "non_ideal_resistor")
      {
        double dc_resistance = read_positive(block_stream, "NIR DC resistance");
        double parasitic_inductance = read_positive(block_stream, "NIR parasitic inductance");
        double temp_coefficient = read_positive(block_stream, "NIR temperature coefficient");
        double reference_temp = read_positive(block_stream, "NIR reference temperature");

        comp = std::make_unique<Non_Ideal_Resistor>(dc_resistance, parasitic_inductance, temp_coefficient, reference_temp);
      }
      else if(keyword == "diode")
      {
        double saturation_current = read_positive(block_stream, "diode saturation current");
        double ideality_factor = read_positive(block_stream, "diode ideality factor");
        double zero_bias_capacitance = read_positive(block_stream, "diode zero bias capacitance");
        double built_in_potential = read_positive(block_stream, "diode built-in potential");
        double grading_coefficient = read_positive(block_stream, "diode grading coefficient");
        double bias_current = read_positive(block_stream, "diode bias current");
      
        comp = std::make_unique<Diode>(saturation_current, ideality_factor, zero_bias_capacitance, built_in_potential, grading_coefficient, bias_current);
      }
      else
      {
        throw runtime_error("Unknown component type: " + keyword + ".");
      }
      comp->set_frequency(operating_frequency);
      if(is_series)
      {
        current_circuit->add_series(std::move(comp));
      }
      else
      {
        current_circuit->add_parallel(std::move(comp));
      }
    }
    else if(keyword == "series" || keyword == "parallel")
    {
      block_stream.putback(' '); // Put back the last read character
      for(int i = int(keyword.size()) - 1; i >= 0; --i)
      {
        block_stream.putback(keyword[i]);
      }
      auto nested = parse_block(block_stream, operating_frequency);
      if(is_series)
      {
        current_circuit->add_series(std::move(nested));
      }
      else
      {
        current_circuit->add_parallel(std::move(nested));
      }
    }
    else
    {
      throw runtime_error("Unrecognised token inside block: " + keyword + ".");
    }
  }
  return current_circuit;
}
