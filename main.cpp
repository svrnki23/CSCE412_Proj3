/**
 * @mainpage Project 3 - Load Balancer Simulation
 * * @section intro_sec Introduction
 * This project simulates a dynamic load balancer for a large-scale web architecture.
 * It manages a queue of network requests and routes them to a dynamically scaling pool of web servers.
 * * @section features_sec System Features
 * - **Switch Routing (Bonus):** Separates 'Processing' (P) and 'Streaming' (S) jobs into two distinct load balancers.
 * - **Dynamic Scaling:** Automatically adds or removes servers based on traffic thresholds (the 50x to 80x rule).
 * - **Security Firewall:** Actively blocks malicious incoming network requests based on IP subnets.
 * * @section author_sec Author
 * Siddhi Sai Srikar Veeranki - CSCE 412
 */

#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Switch.h"

int main() {
    srand(time(0)); 
    
    int num_servers, cycles;

    std::cout << "Enter initial number of servers per load balancer (e.g., 10): ";
    std::cin >> num_servers;

    std::cout << "Enter number of clock cycles to simulate (e.g., 10000): ";
    std::cin >> cycles;

    // Pass the user inputs and  config file to Switch
    Switch network_switch(num_servers, cycles, "config.txt");
    
    network_switch.runSimulation();

    return 0;
}