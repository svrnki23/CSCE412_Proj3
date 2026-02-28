#include "Switch.h"
#include <fstream>
#include <iostream>
#include <cstdlib>

Switch::Switch(int servers, int cycles, std::string config_file) : lb_processing("Processing_LB"), lb_streaming("Streaming_LB") {
    total_cycles = cycles;
    min_task_time = 5;
    max_task_time = 500;
    int cooldown = 100;
    malicious_blocked = 0;

    std::ifstream file(config_file);
    std::string key;
    int value;

    // Read the advanced config settings
    if (file.is_open()) {
        while (file >> key >> value) {
            if (key == "MIN_TIME") min_task_time = value;
            else if (key == "MAX_TIME") max_task_time = value;
            else if (key == "COOLDOWN") cooldown = value;
        }
        file.close();
        std::cout << "Loaded advanced settings from " << config_file << "\n";
    }

    lb_processing.initialize(servers, cooldown);
    lb_streaming.initialize(servers, cooldown);
    generateInitialQueue(servers);
}

std::string Switch::generateRandomIP() {
    return std::to_string(rand() % 256) + "." + std::to_string(rand() % 256) + "." + 
           std::to_string(rand() % 256) + "." + std::to_string(rand() % 256);
}

bool Switch::isIPBlocked(std::string ip) {
    return ip.substr(0, 4) == "192."; // Block IPs starting with 192.
}

void Switch::generateInitialQueue(int servers_per_lb) {
    int initial_size = (servers_per_lb * 2) * 100; // Total initial requests
    for (int i = 0; i < initial_size; ++i) {
        Request req = {generateRandomIP(), generateRandomIP(), (rand() % (max_task_time - min_task_time + 1)) + min_task_time, (rand() % 2 == 0) ? 'P' : 'S'};
        
        if (isIPBlocked(req.ip_in)) {
            malicious_blocked++;
            continue;
        }
        
        // The core switch routing logic
        if (req.job_type == 'P') lb_processing.addRequest(req);
        else lb_streaming.addRequest(req);
    }
    lb_processing.recordStartingQueue();
    lb_streaming.recordStartingQueue();
}

void Switch::runSimulation() {
    std::cout << "\nStarting Switch Routing Simulation for " << total_cycles << " cycles...\n";

    for (int time = 0; time < total_cycles; ++time) {
        // Simulate random incoming traffic
        if (rand() % 100 < 30) {
            int new_burst = (rand() % 3) + 1;
            for (int i = 0; i < new_burst; i++) {
                Request req = {generateRandomIP(), generateRandomIP(), (rand() % (max_task_time - min_task_time + 1)) + min_task_time, (rand() % 2 == 0) ? 'P' : 'S'};
                if (isIPBlocked(req.ip_in)) {
                    malicious_blocked++;
                } else {
                    if (req.job_type == 'P') lb_processing.addRequest(req);
                    else lb_streaming.addRequest(req);
                }
            }
        }

        // Tick both load balancers forward by 1 clock cycle
        lb_processing.processCycle();
        lb_streaming.processCycle();
    }

    // Output Final Logs
    std::cout << "\n\033[1;36m=== GLOBAL SWITCH SUMMARY ===\033[0m\n";
    std::cout << "Total Malicious Requests Blocked: " << malicious_blocked << "\n\n";
    lb_processing.printSummary(min_task_time, max_task_time);
    lb_streaming.printSummary(min_task_time, max_task_time);
}