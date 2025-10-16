// PHYS30762 Programming in C++
// 21/03/2025 Assignment 4
// Zak Trivedi 10841354
// Particle Implementation
// Implements member functions for the Particle class.

#include<iostream>
#include "particle.h"

// Parameterized constructor
Particle::Particle(const std::string& particle_type, double E, double px, double py, double pz)
    : four_momentum(new std::vector<double>{0, 0, 0, 0}) 
{
  std::cout<<"Calling parameterized constructor for: "<<particle_type<<std::endl;
  set_type(particle_type);
  setE(E);
  set_px(px);
  set_py(py);
  set_pz(pz);
}

// Copy constructor
Particle::Particle(const Particle& other)
  : type(other.type), four_momentum(new std::vector<double>(*other.four_momentum))
{
  std::cout<<"Calling Copy Constructor for "<<type<<std::endl;
}

// Copy assignment operator with self assignment check
Particle& Particle::operator=(const Particle& other)
{
  std::cout<<"Calling Copy Assignment Operator for "<<type<<std::endl;
  if (this != &other) 
  {
    type = other.type;
    delete four_momentum;
    four_momentum = new std::vector<double>(*other.four_momentum);
  }

  return *this;
}

// Move constructor (nulls out original particles data)
Particle::Particle(Particle&& other) noexcept
  : type(std::move(other.type)), four_momentum(other.four_momentum)
{
  std::cout<<"Calling Move Constructor for: "<<type<<std::endl;
  other.four_momentum = nullptr;
}

// Move assignment operator (nulls out original particles data)
Particle& Particle::operator=(Particle&& other) noexcept
{
  std::cout<<"Calling Move Assignment Operator for "<<type<<std::endl;
  if (this != &other)
  {
    delete four_momentum;
    type = std::move(other.type);
    four_momentum = other.four_momentum;
    other.four_momentum = nullptr;
  }
  return *this;
}

// Input validation for checking particle names are in allowed (valid) list
bool Particle::is_valid_type(const std::string& particle_name)
{
  for (const auto& valid_type : valid_particles)
  {
    if (particle_name == valid_type)
    {
      return true;
    }
  }
  return false;
}

// Type setter with validation (accepts capitalised inputs)
void Particle::set_type(const std::string& new_type)
{
  // Converts input type to lowercase
  std::string lowercase_type = new_type;
  for (char& c : lowercase_type)
  {
    c = std::tolower(c);
  }
  if (is_valid_type(lowercase_type))
  {
    type = lowercase_type;
  }
  else
  {
    std::cerr << "Invalid particle type! Defaulting to 'unknown'.\n";
    type = "unknown";
  }
}

// Energy setter with validation
void Particle::setE(double E) 
{
  if (E < 0) 
  {
    std::cerr << "Energy cannot be negative. Setting E to 0.\n";
    (*four_momentum)[0] = 0;
  } 
  else 
  {
    (*four_momentum)[0] = E;
  }
}

// Overloaded Operator to sum two particles' four momenta (returns a new combined particle)
Particle Particle::operator+(const Particle& other) const
{
  return Particle("combined_particle",
                  get_E() + other.get_E(),
                  get_px() + other.get_px(),
                  get_py() + other.get_py(),
                  get_pz() + other.get_pz());
}

// Overloaded Operator to dot product of two particles' four-momentum vectors
double Particle::dot_product(const Particle& other) const
{
  return (get_E() * other.get_E()) - 
         (get_px() * other.get_px() + get_py() * other.get_py() + get_pz() * other.get_pz());
}

// Print particle data
void Particle::print_data() const
{
  if (!four_momentum || four_momentum->size() != 4) 
  {
    std::cout<<"Particle: "<<type<<" has invalid data!\n";
    return;
  }
  std::cout.precision(3);
  std::cout<<"Particle: "<<type<<"\n"
            <<"Four-Momentum: ("<<(*four_momentum)[0]<<", "
            <<(*four_momentum)[1]<<", "
            <<(*four_momentum)[2]<<", "
            <<(*four_momentum)[3]<<") MeV\n"
            <<"Memory Location: "<<this<<std::endl;
}