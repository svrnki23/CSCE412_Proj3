#include "WebServer.h"

WebServer::WebServer() {
    idle = true;
    time_remaining = 0;
}

// Assign a new request to this server
void WebServer::addRequest(Request req) {
    current_request = req;
    time_remaining = req.time;
    idle = false;
}

// Simulates one clock cycle of processing
bool WebServer::processCycle() {
    if (!idle) {
        time_remaining--;
        if (time_remaining <= 0) {
            idle = true;
            return true; // Task finished runnin g
        }
    }
    return false; // Still processing or already idle
}

bool WebServer::isIdle() {
    return idle;
}