#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "prime_computer.h"

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 4096

void send_response(SOCKET client_socket, const char* response) {
    send(client_socket, response, strlen(response), 0);
}

void send_json_response(SOCKET client_socket, int count, double time) {
    char response[512];
    sprintf(response, 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: application/json\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Content-Length: %d\r\n"
        "\r\n"
        "{\"count\": %d, \"time\": %.6f}",
        (int)(strlen("{\"count\": %d, \"time\": %.6f}") + 20),
        count, time);
    send_response(client_socket, response);
}

void send_cors_preflight(SOCKET client_socket) {
    const char* response = 
        "HTTP/1.1 200 OK\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "\r\n";
    send_response(client_socket, response);
}

void handle_request(SOCKET client_socket, const char* request) {
    // Parse the request to extract limit and mode
    char* limit_str = NULL;
    char* mode_str = NULL;
    
    // Look for POST data or query parameters
    char* body_start = strstr(request, "\r\n\r\n");
    if (body_start) {
        body_start += 4;
        char body[256];
        strncpy(body, body_start, 255);
        body[255] = '\0';
        
        // Parse JSON-like data
        char* limit_pos = strstr(body, "\"limit\":");
        if (limit_pos) {
            limit_pos += 8;
            limit_str = limit_pos;
            // Find the next comma or closing brace
            char* end = strpbrk(limit_pos, ",}");
            if (end) *end = '\0';
        }
        
        char* mode_pos = strstr(body, "\"mode\":");
        if (mode_pos) {
            mode_pos += 7;
            mode_str = mode_pos;
            // Remove quotes and find end
            if (*mode_str == '"') mode_str++;
            char* end = strpbrk(mode_str, "\"}");
            if (end) *end = '\0';
        }
    }
    
    // Default values if not found
    int limit = limit_str ? atoi(limit_str) : 10000;
    if (limit <= 0 || limit > 1000000) limit = 10000; // Safety limit
    
    Result result;
    if (mode_str && strcmp(mode_str, "parallel") == 0) {
        result = compute_primes_parallel(limit);
    } else {
        result = compute_primes_serial(limit);
    }
    
    send_json_response(client_socket, result.count, result.time);
}

int main() {
    WSADATA wsaData;
    SOCKET server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    
    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }
    
    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("socket failed\n");
        WSACleanup();
        return 1;
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == SOCKET_ERROR) {
        printf("bind failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }
    
    // Listen for connections
    if (listen(server_fd, 3) == SOCKET_ERROR) {
        printf("listen failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }
    
    printf("Server running on http://localhost:%d\n", PORT);
    printf("Press Ctrl+C to stop\n");
    
    while (1) {
        // Accept connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen)) == INVALID_SOCKET) {
            printf("accept failed\n");
            continue;
        }
        
        // Read request
        char buffer[BUFFER_SIZE] = {0};
        recv(client_socket, buffer, BUFFER_SIZE, 0);
        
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
        
        closesocket(client_socket);
    }
    
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
