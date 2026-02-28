#ifndef SWITCH_H
#define SWITCH_H

#include "LoadBalancer.h"
#include <string>

/**
 * @brief Switch class that parses config, generates requests, and routes them.
 */
class Switch {
private:
    LoadBalancer lb_processing;
    LoadBalancer lb_streaming;
    
    int total_cycles;
    int min_task_time;
    int max_task_time;
    int malicious_blocked;

    std::string generateRandomIP();
    bool isIPBlocked(std::string ip);

public:
   /** @brief Initializes the switch using user inputs and a configuration file. */
    Switch(int servers, int cycles, std::string config_file);
    
    /** @brief Generates the initial surge of requests and routes them. */
    void generateInitialQueue(int servers_per_lb);
    
    /** @brief Runs the main simulation loop for both load balancers. */
    void runSimulation();
};

#endif