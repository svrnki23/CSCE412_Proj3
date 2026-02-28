#ifndef REQUEST_H
#define REQUEST_H

#include <string>

/**
 * @brief Represents a network request.
 * Contains IP addresses, task time, and job type.
 */
struct Request {
    std::string ip_in;  ///< Originating IP address
    std::string ip_out; ///< Destination IP address
    int time;           ///< Time required to process in clock cycles
    char job_type;      ///< 'P' for Processing, 'S' for Streaming
};

#endif