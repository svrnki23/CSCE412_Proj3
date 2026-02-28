#ifndef WEBSERVER_H
#define WEBSERVER_H

#include "Request.h"

/**
 * @brief Simulates a single web server processing requests.
 */
class WebServer {
private:
    Request current_request;
    int time_remaining;
    bool idle;

public:
    /** @brief Default constructor setting server to idle. */
    WebServer();

    /** * @brief Assigns a new request to the server.
     * @param req The Request object to process.
     */
    void addRequest(Request req);

    /** * @brief Progresses the server's task by one clock cycle.
     * @return True if a task just finished, false otherwise.
     */
    bool processCycle();

    /** @brief Checks if the server is available. */
    bool isIdle();
};

#endif