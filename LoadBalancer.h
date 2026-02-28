#ifndef LOADBALANCER_H
#define LOADBALANCER_H

#include <queue>
#include <vector>
#include <string>
#include "WebServer.h"
#include "Request.h"

/**
 * @brief Manages a queue of requests and a pool of web servers.
 */
class LoadBalancer {
private:
    std::string name;
    std::queue<Request> request_queue;
    std::vector<WebServer> servers;
    int tasks_processed;
    int scaling_cooldown;
    int current_cooldown;
    int starting_queue_size;

public:
    LoadBalancer(std::string lb_name);
    void initialize(int num_servers, int cooldown);
    void addRequest(Request req);
    void recordStartingQueue();
    void adjustServers();
    void processCycle();
    void printSummary(int min_time, int max_time);
};

#endif