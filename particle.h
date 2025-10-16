// PHYS30762 Programming in C++
// 21/03/2025 Assignment 4
// Zak Trivedi 10841354
// Class Header for a Particle with a type and a 4 momentum

#ifndef PARTICLE_H
#define PARTICLE_H

#include<iostream>
#include<string>
#include<cmath>
#include<vector>

class Particle
{
private:
  std::string type{"Ghost"};
  std::vector<double>* four_momentum;

  // Valid names
  const std::vector<std::string> valid_particles{"electron", "muon", "tau", "combined_particle"};

  // Private helper for input validation
  bool is_valid_type(const std::string& particle_type);

public:
  // Default constructor
  Particle() : type("unknown"), four_momentum(new std::vector<double>{0, 0, 0, 0}) {};

  // Paramaterised Constructor
  Particle(const std::string& particle_name, double E, double px, double py, double pz);

  // Destructor - differentiates between empy and filled particles and frees memory
  ~Particle()
{
  if(!type.empty())
  {
    std::cout<<"Calling Destructor for: "<<type<<std::endl;
    delete four_momentum; 
  }
  else
  {
    std::cout<<"Calling Destructor for empty particle"<<std::endl;
    delete four_momentum; 
  }
}
  // Copy constructor
  Particle(const Particle& other);  
  
   // Copy assignment operator
  Particle& operator=(const Particle& other);  

  // Move constructor
  Particle(Particle&& other) noexcept;   
  
  // Move assignment operator
  Particle& operator=(Particle&& other) noexcept; 

  // Getters
  std::string get_type() const {return type;}
  double get_E() const {return (*four_momentum)[0];} 
  double get_px() const {return (*four_momentum)[1];} 
  double get_py() const {return (*four_momentum)[2];}
  double get_pz() const {return (*four_momentum)[3];}

  // Setters
  void set_type(const std::string& new_type);
  void setE(double E);
  void set_px(double px) {(*four_momentum)[1] = px;};
  void set_py(double py) {(*four_momentum)[2] = py;};
  void set_pz(double pz) {(*four_momentum)[3] = pz;};

  // Function to print Particle data
  void print_data() const;

  // Overloaded Operator to sum two particles' four momenta (returns a new combined particle)
  Particle operator+(const Particle& other) const; 

  // Overloaded Operator to dot product of two particles' four-momentum vectors
  double dot_product(const Particle& other) const;  
};

#endif