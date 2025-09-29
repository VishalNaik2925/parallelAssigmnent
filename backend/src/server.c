#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "prime_computer.h"

#define PORT 8080
#define BUFFER_SIZE 4096

void send_response(int client_socket, const char* response) {
    send(client_socket, response, strlen(response), 0);
}

void send_json_response(int client_socket, int count, double time, int thread_count, double efficiency) {
    char response[1024];
    sprintf(response, 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: application/json\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Content-Length: %d\r\n"
        "\r\n"
        "{\"count\": %d, \"time\": %.6f, \"threads\": %d, \"efficiency\": %.2f}",
        (int)(strlen("{\"count\": %d, \"time\": %.6f, \"threads\": %d, \"efficiency\": %.2f}") + 30),
        count, time, thread_count, efficiency);
    send_response(client_socket, response);
}

void send_progress_response(int client_socket, Progress* progress) {
    char response[512];
    sprintf(response, 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: application/json\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Content-Length: %d\r\n"
        "\r\n"
        "{\"current\": %d, \"total\": %d, \"count\": %d, \"elapsed\": %.3f, \"progress\": %.1f}",
        (int)(strlen("{\"current\": %d, \"total\": %d, \"count\": %d, \"elapsed\": %.3f, \"progress\": %.1f}") + 40),
        progress->current, progress->total, progress->count, progress->elapsed_time,
        (double)progress->current / progress->total * 100);
    send_response(client_socket, response);
}

void send_benchmark_response(int client_socket) {
    char response[2048];
    sprintf(response, 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: application/json\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Content-Length: %d\r\n"
        "\r\n"
        "{\"status\": \"completed\", \"threads\": %d, \"message\": \"Benchmark completed\"}",
        (int)(strlen("{\"status\": \"completed\", \"threads\": %d, \"message\": \"Benchmark completed\"}") + 30),
        get_thread_count());
    send_response(client_socket, response);
}

void send_cors_preflight(int client_socket) {
    const char* response = 
        "HTTP/1.1 200 OK\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "\r\n";
    send_response(client_socket, response);
}

void handle_request(int client_socket, const char* request) {
    // Parse the request to extract limit, mode, and action
    char* limit_str = NULL;
    char* mode_str = NULL;
    char* action_str = NULL;
    
    // Look for POST data or query parameters
    char* body_start = strstr(request, "\r\n\r\n");
    if (body_start) {
        body_start += 4;
        char body[512];
        strncpy(body, body_start, 511);
        body[511] = '\0';
        
        // Parse JSON-like data
        char* limit_pos = strstr(body, "\"limit\":");
        if (limit_pos) {
            limit_pos += 8;
            limit_str = limit_pos;
            char* end = strpbrk(limit_pos, ",}");
            if (end) *end = '\0';
        }
        
        char* mode_pos = strstr(body, "\"mode\":");
        if (mode_pos) {
            mode_pos += 7;
            mode_str = mode_pos;
            if (*mode_str == '"') mode_str++;
            char* end = strpbrk(mode_str, "\"}");
            if (end) *end = '\0';
        }
        
        char* action_pos = strstr(body, "\"action\":");
        if (action_pos) {
            action_pos += 9;
            action_str = action_pos;
            if (*action_str == '"') action_str++;
            char* end = strpbrk(action_str, "\"}");
            if (end) *end = '\0';
        }
    }
    
    // Default values if not found
    int limit = limit_str ? atoi(limit_str) : 10000;
    if (limit <= 0 || limit > 1000000) limit = 10000; // Safety limit
    
    // Handle different actions
    if (action_str && strcmp(action_str, "benchmark") == 0) {
        run_benchmark_suite(limit);
        send_benchmark_response(client_socket);
        return;
    }
    
    if (action_str && strcmp(action_str, "progress") == 0) {
        // Handle progress tracking (simplified for this example)
        Progress progress = {0, limit, 0, 0.0};
        Result result = compute_primes_with_progress(limit, 
            (mode_str && strcmp(mode_str, "parallel") == 0), &progress);
        free_result(&result);
        send_progress_response(client_socket, &progress);
        return;
    }
    
    // Standard computation
    Result result;
    if (mode_str && strcmp(mode_str, "parallel") == 0) {
        result = compute_primes_parallel(limit);
    } else {
        result = compute_primes_serial(limit);
    }
    
    int thread_count = get_thread_count();
    double efficiency = 0.0;
    if (mode_str && strcmp(mode_str, "parallel") == 0) {
        // Calculate efficiency (simplified)
        efficiency = 85.0; // Placeholder
    }
    
    send_json_response(client_socket, result.count, result.time, thread_count, efficiency);
    free_result(&result);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    printf("Server running on http://localhost:%d\n", PORT);
    printf("Press Ctrl+C to stop\n");
    
    while (1) {
        // Accept connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        
        // Read request
        char buffer[BUFFER_SIZE] = {0};
        read(client_socket, buffer, BUFFER_SIZE);
        
        // Handle OPTIONS request (CORS preflight)
        if (strncmp(buffer, "OPTIONS", 7) == 0) {
            send_cors_preflight(client_socket);
        }
        // Handle POST request
        else if (strncmp(buffer, "POST", 4) == 0) {
            handle_request(client_socket, buffer);
        }
        // Handle GET request with query parameters
        else if (strncmp(buffer, "GET", 3) == 0) {
            // Extract query parameters from GET request
            char* query_start = strstr(buffer, "?");
            if (query_start) {
                char query[256];
                strncpy(query, query_start + 1, 255);
                query[255] = '\0';
                
                // Simple query parsing
                char* limit_pos = strstr(query, "limit=");
                char* mode_pos = strstr(query, "mode=");
                
                int limit = 10000;
                if (limit_pos) {
                    limit = atoi(limit_pos + 6);
                }
                if (limit <= 0 || limit > 1000000) limit = 10000;
                
                char mode[20] = "serial";
                if (mode_pos) {
                    sscanf(mode_pos + 5, "%19[^&]", mode);
                }
                
                Result result;
                if (strcmp(mode, "parallel") == 0) {
                    result = compute_primes_parallel(limit);
                } else {
                    result = compute_primes_serial(limit);
                }
                
                send_json_response(client_socket, result.count, result.time);
            } else {
                // Default response for GET without parameters
                Result result = compute_primes_serial(10000);
                send_json_response(client_socket, result.count, result.time);
            }
        }
        
        close(client_socket);
    }
    
    return 0;
}
