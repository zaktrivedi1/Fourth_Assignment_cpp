// PHYS 30762 Programming in C++
// Zak Trivedi 10841354
// Assignment 4 - Practice special functions and operators in C++ classes
// Code to create a vector of particles, print their data, excecute dot products,
// sum four momenta and use special functions to alter and move data including 
// assignment, copy constructor, move assignment and move constructor operators

#include<iostream>
#include<string>
#include<vector>
#include<cmath>
#include "particle.h"

int main()
{
  // Create a vector of different particles
  std::vector<Particle> particles;
  particles.reserve(6);
  std::cout<<"=== Creating particles ===\n";
  particles.emplace_back("Electron", 50, 10, 20, 30);
  particles.emplace_back("electron", 60, 15, 25, 35);
  particles.emplace_back("muon", 100, 30, 40, 50);
  particles.emplace_back("muon", 110, 35, 45, 55);
  particles.emplace_back("tau", 200, 40, 50, 60);
  particles.emplace_back("tau", 210, 45, 55, 65);

  // Print particle data
  std::cout<<"\n=== Particle Data ===\n";
  for (const auto& particle : particles)
  {
    particle.print_data();
  }

  // Sum the four-momenta of the two electrons
  std::cout<<"\n=== Summing electrons' four-momentum ===\n";
  Particle combined_electron = particles[0] + particles[1];
  combined_electron.set_type("combined_particle");
  combined_electron.print_data();

  // Take the dot product of the two muons
  std::cout<<"\n=== Dot product of the two muons ===\n";
  double muon_dot = particles[2].dot_product(particles[3]);
  std::cout<<"Dot product result: "<<muon_dot<<" MeV^2\n";

  // Ues assignment operator to create new electron from first electron
  std::cout<<"\n=== Assignment operator test ===\n";
  Particle new_electron;
  new_electron = particles[0];
  new_electron.print_data();

  // Use copy constructor to create new muon from first muon
  std::cout<<"\n=== Copy constructor test ===\n";
  Particle copied_muon = particles[2];
  copied_muon.print_data();

  // Use move assignment to assign the first tau to another different tau  
  std::cout<<"\n=== Move assignment test ===\n";
  Particle different_tau;  
  different_tau = std::move(particles[4]);         
  different_tau.print_data();

  // Use move constructor to move the second tau into a new tau and then move assign the new tau into the 
  // first tau's position
  std::cout<<"\n=== Move constructor test (replace first tau with second tau) ===\n";
  Particle new_tau(std::move(particles[5]));  
  particles[4] = std::move(new_tau);           
  particles[4].print_data();

  // (Challenge) Print memory locations to track behavior
  std::cout<<"\n=== Final Memory Location Check ===\n";
  std::cout<<"Electron 1 memory location: "<<&particles[0]<<std::endl;
  std::cout<<"Electron 2 memory location: "<<&particles[1]<<std::endl;
  std::cout<<"New Electron memory location: "<<&new_electron<<std::endl;
  std::cout<<"Muon 1 memory location: "<<&particles[2]<<std::endl;
  std::cout<<"Copied Muon memory location: "<<&copied_muon<<std::endl;
  std::cout<<"Tau 1 memory location (after move): "<<&particles[4]<<std::endl;
  std::cout<<"Tau 2 original memory location: "<<&particles[5]<<std::endl;  
  std::cout<<"Different Tau (moved from Tau 1) memory location: "<<&different_tau<<std::endl;
  std::cout<<"New Tau (moved from Tau 2) memory location: "<<&new_tau<<std::endl;
  std::cout<<"Combined Electron memory location: "<<&combined_electron<<std::endl;
  std::cout<<"\n=== End of Demonstration ===\n";
  return 0;
}
