#include "LoadBalancer.h"
#include <iostream>

const std::string RESET = "\033[0m";
const std::string GREEN = "\033[1;32m";
const std::string YELLOW = "\033[1;33m";
const std::string CYAN = "\033[1;36m";

LoadBalancer::LoadBalancer(std::string lb_name) {
    name = lb_name;
    tasks_processed = 0;
    current_cooldown = 0;
    starting_queue_size = 0;
}

void LoadBalancer::initialize(int num_servers, int cooldown) {
    scaling_cooldown = cooldown;
    for (int i = 0; i < num_servers; ++i) {
        servers.push_back(WebServer());
    }
}

void LoadBalancer::addRequest(Request req) {
    request_queue.push(req);
}

void LoadBalancer::recordStartingQueue() {
    starting_queue_size = request_queue.size();
}

void LoadBalancer::adjustServers() {
    if (current_cooldown > 0) return;

    int target_min = 50 * servers.size();
    int target_max = 80 * servers.size();

    if (request_queue.size() > (size_t)target_max) {
        servers.push_back(WebServer());
        std::cout << YELLOW << "[" << name << " SCALING] High load. Added 1 server. Total: " << servers.size() << RESET << "\n";
        current_cooldown = scaling_cooldown; 
    } 
    else if (request_queue.size() < (size_t)target_min && servers.size() > 1) {
        servers.pop_back();
        std::cout << CYAN << "[" << name << " SCALING] Low load. Removed 1 server. Total: " << servers.size() << RESET << "\n";
        current_cooldown = scaling_cooldown; 
    }
}

void LoadBalancer::processCycle() {
    for (auto& server : servers) {
        if (server.processCycle()) tasks_processed++;
        
        if (server.isIdle() && !request_queue.empty()) {
            server.addRequest(request_queue.front());
            request_queue.pop();
        }
    }
    if (current_cooldown > 0) current_cooldown--;
    adjustServers();
}

void LoadBalancer::printSummary(int min_time, int max_time) {
    // Calculate how many servers are currently busy vs idle
    int idle_count = 0;
    for (auto& server : servers) {
        if (server.isIdle()) idle_count++;
    }
    int busy_count = servers.size() - idle_count;

    std::cout << GREEN << "--- " << name << " SUMMARY ---" << RESET << "\n";
    std::cout << "1. Starting Queue Size: " << starting_queue_size << "\n";
    std::cout << "2. Ending Queue Size (Remaining Requests): " << request_queue.size() << "\n";
    std::cout << "3. Task Time Range: " << min_time << " to " << max_time << " clock cycles\n";
    std::cout << "4. Total Tasks Processed: " << tasks_processed << "\n";
    std::cout << "5. Total Servers in Pool: " << servers.size() << "\n";
    std::cout << "6. Active (Busy) Servers: " << busy_count << "\n";
    std::cout << "7. Inactive (Idle) Servers: " << idle_count << "\n\n";
}