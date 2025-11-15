#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <process.h>

#include "data_structures.h"
#include "pet_manager.h"
#include "user_manager.h"
#include "application_manager.h"
#include "utils.h"
#include "parson.h"

#pragma comment(lib, "ws2_32.lib")

// Global data structures
PetList *pets = NULL;
UserList *users = NULL;
AdminUserList *admins = NULL;
ApplicationList *applications = NULL;

// Server configuration
#define PORT 5500
#define BACKLOG 10
#define BUFFER_SIZE 4096
#define MAX_CONNECTIONS 100

typedef struct {
    SOCKET socket;
    HANDLE thread;
} ClientConnection;

ClientConnection clients[MAX_CONNECTIONS];
int client_count = 0;
CRITICAL_SECTION cs;

// ============================================================================
// INITIALIZATION
// ============================================================================

void initialize_system() {
    printf("[INIT] Initializing Paw Paradise Backend System...\n");
    
    create_directory_if_not_exists("data");
    
    pets = pet_list_create();
    users = user_list_create();
    admins = (AdminUserList *)malloc(sizeof(AdminUserList));
    admins->capacity = 10;
    admins->count = 0;
    admins->items = (AdminUser *)malloc(sizeof(AdminUser) * admins->capacity);
    
    applications = app_list_create();
    
    printf("[INIT] Loading data from database...\n");
    int pet_count = pet_load_from_file(pets);
    printf("[INIT] Loaded %d pets\n", pet_count >= 0 ? pet_count : 0);
    
    int user_count = user_load_from_file(users);
    printf("[INIT] Loaded %d users\n", user_count >= 0 ? user_count : 0);
    
    int admin_count = admin_load_from_file(admins);
    printf("[INIT] Loaded %d admins\n", admin_count >= 0 ? admin_count : 0);
    
    int app_count = application_load_from_file(applications);
    printf("[INIT] Loaded %d applications\n", app_count >= 0 ? app_count : 0);
    
    printf("[INIT] System initialized successfully!\n\n");
}

void cleanup_system() {
    printf("[CLEANUP] Saving data and cleaning up...\n");
    
    pet_save_to_file(pets);
    user_save_to_file(users);
    admin_save_to_file(admins);
    application_save_to_file(applications);
    
    pet_list_free(pets);
    user_list_free(users);
    app_list_free(applications);
    
    if (admins != NULL) {
        if (admins->items != NULL) {
            free(admins->items);
        }
        free(admins);
    }
    
    printf("[CLEANUP] Cleanup complete!\n");
}

// ============================================================================
// HTTP REQUEST/RESPONSE HANDLING
// ============================================================================

typedef struct {
    char method[10];        // GET, POST, PUT, DELETE
    char path[256];         // /api/pets, /api/users, etc.
    char query_string[512]; // ?key=value&key2=value2
    char body[2048];        // POST/PUT body
    char headers[1024];     // HTTP headers
} HTTPRequest;

typedef struct {
    int status_code;        // 200, 201, 400, 401, 404, 500
    char content_type[50];  // application/json
    char body[4096];        // Response body
} HTTPResponse;

// Parse HTTP request
int parse_http_request(const char *raw_request, HTTPRequest *req) {
    char buffer[4096];
    strcpy(buffer, raw_request);
    
    // Parse request line
    char *line = strtok(buffer, "\r\n");
    if (line == NULL) return -1;
    
    if (sscanf(line, "%s %s HTTP", req->method, req->path) != 2) {
        return -1;
    }
    
    // Extract query string
    char *question = strchr(req->path, '?');
    if (question != NULL) {
        strcpy(req->query_string, question + 1);
        *question = '\0';
    }
    
    // Parse headers and body
    char *headers_end = strstr(raw_request, "\r\n\r\n");
    if (headers_end != NULL) {
        int headers_len = headers_end - raw_request;
        strncpy(req->headers, raw_request, headers_len < 1024 ? headers_len : 1023);
        strcpy(req->body, headers_end + 4);
    }
    
    return 0;
}

// Create HTTP response
char* create_http_response(HTTPResponse *resp) {
    char *response = (char *)malloc(5000);
    if (response == NULL) return NULL;
    
    char status_text[50];
    switch (resp->status_code) {
        case 200: strcpy(status_text, "OK"); break;
        case 201: strcpy(status_text, "Created"); break;
        case 400: strcpy(status_text, "Bad Request"); break;
        case 401: strcpy(status_text, "Unauthorized"); break;
        case 404: strcpy(status_text, "Not Found"); break;
        case 500: strcpy(status_text, "Internal Server Error"); break;
        default: strcpy(status_text, "Unknown");
    }
    
    snprintf(response, 5000,
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type, Authorization\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        resp->status_code, status_text,
        resp->content_type,
        (int)strlen(resp->body),
        resp->body
    );
    
    return response;
}

// ============================================================================
// API ENDPOINTS
// ============================================================================

// Simple helper to extract a JSON string field value (naive parser, demo-only)
// This is intentionally simple and only supports top-level string/number fields
void extract_json_string(const char *body, const char *key, char *out, int out_len) {
    out[0] = '\0';
    if (body == NULL || key == NULL) return;

    // Find the key occurrence
    char *pos = strstr((char *)body, key);
    if (!pos) return;

    // Find the colon after the key
    char *colon = strchr(pos, ':');
    if (!colon) return;

    // Find the first double-quote after the colon (for string values)
    char *open = strchr(colon, '"');
    if (!open) {
        // Not a quoted string; try to parse a simple number/unquoted token
        char *start = colon + 1;
        while (*start == ' ' || *start == '\t') start++;
        int i = 0;
        while (*start != '\0' && *start != ',' && *start != '}' && i < out_len - 1) {
            out[i++] = *start++;
        }
        out[i] = '\0';
        return;
    }

    open++; // move past opening quote
    int i = 0;
    while (*open != '\0' && *open != '"' && i < out_len - 1) {
        out[i++] = *open++;
    }
    out[i] = '\0';
}


void handle_api_request(HTTPRequest *req, HTTPResponse *resp) {
    resp->status_code = 404;
    strcpy(resp->content_type, "application/json");
    
    // GET /api/pets
    if (strcmp(req->method, "GET") == 0 && strcmp(req->path, "/api/pets") == 0) {
        if (pets->count > 0) {
            Pet **all = (Pet **)malloc(sizeof(Pet *) * pets->count);
            if (all != NULL) {
                for (int i = 0; i < pets->count; i++) {
                    all[i] = &pets->items[i];
                }
                char *json = pet_list_to_json(all, pets->count);
                snprintf(resp->body, 4096,
                    "{\"success\":true,\"message\":\"Retrieved %d pets\",\"data\":%s}",
                    pets->count, json);
                resp->status_code = 200;
                free(json);
                free(all);
            } else {
                strcpy(resp->body, "{\"success\":false,\"message\":\"Server memory error\",\"data\":null}");
                resp->status_code = 500;
            }
        } else {
            strcpy(resp->body, "{\"success\":true,\"message\":\"No pets\",\"data\":[]}");
            resp->status_code = 200;
        }
    }
    
    // GET /api/pets/available
    else if (strcmp(req->method, "GET") == 0 && strcmp(req->path, "/api/pets/available") == 0) {
        int count = 0;
        Pet **available = pet_get_available(pets, &count);
        
        if (count > 0) {
            char *json = pet_list_to_json(available, count);
            snprintf(resp->body, 4096,
                "{\"success\":true,\"message\":\"Retrieved %d available pets\",\"data\":%s}",
                count, json);
            resp->status_code = 200;
            free(json);
            free(available);
        } else {
            strcpy(resp->body, "{\"success\":true,\"message\":\"No available pets\",\"data\":[]}");
            resp->status_code = 200;
        }
    }
    
    // POST /api/pets
    else if (strcmp(req->method, "POST") == 0 && strcmp(req->path, "/api/pets") == 0) {
        // Parse JSON body and add pet using parson
        JSON_Value *root = json_parse_string(req->body);
        if (root == NULL) {
            strcpy(resp->body, "{\"success\":false,\"message\":\"Invalid JSON\",\"data\":null}");
            resp->status_code = 400;
        } else {
            JSON_Object *obj = json_value_get_object(root);
            char *name = (char*)json_object_get_string(obj, "name");
            char *type = (char*)json_object_get_string(obj, "type");
            char *breed = (char*)json_object_get_string(obj, "breed");
            int age_years = (int)json_object_get_number(obj, "age_years");
            int age_months = (int)json_object_get_number(obj, "age_months");
            char *gender = (char*)json_object_get_string(obj, "gender");
            char *location = (char*)json_object_get_string(obj, "location");
            char *image_url = (char*)json_object_get_string(obj, "image_url");

            // Apply defaults
            if (!name) name = strdup("NewPet");
            if (!type) type = strdup("Dog");
            if (!breed) breed = strdup("Mixed");
            if (!gender) gender = strdup("Unknown");
            if (!location) location = strdup("Shelter");
            if (!image_url) image_url = strdup("http://example.com/pet.jpg");

            int pet_id = pet_add_new(pets, name, type, breed, age_years > 0 ? age_years : 0, age_months > 0 ? age_months : 0, gender, location, image_url);

            // free allocated strings returned by parson or strdup
            if (name) free(name);
            if (type) free(type);
            if (breed) free(breed);
            if (gender) free(gender);
            if (location) free(location);
            if (image_url) free(image_url);
            json_value_free(root);

            if (pet_id > 0) {
                Pet *new_pet = pet_get_by_id(pets, pet_id);
                char *json = pet_to_json(new_pet);
                snprintf(resp->body, 4096,
                    "{\"success\":true,\"message\":\"Pet added successfully\",\"data\":%s}",
                    json);
                resp->status_code = 201;
                free(json);
            } else {
                strcpy(resp->body, "{\"success\":false,\"message\":\"Failed to add pet\",\"data\":null}");
                resp->status_code = 400;
            }
        }
    }
    
    // POST /api/users/register
    else if (strcmp(req->method, "POST") == 0 && strcmp(req->path, "/api/users/register") == 0) {
        JSON_Value *root = json_parse_string(req->body);
        if (root == NULL) {
            strcpy(resp->body, "{\"success\":false,\"message\":\"Invalid JSON\",\"data\":null}");
            resp->status_code = 400;
        } else {
            JSON_Object *obj = json_value_get_object(root);
            char *name = (char*)json_object_get_string(obj, "name");
            char *email = (char*)json_object_get_string(obj, "email");
            char *password = (char*)json_object_get_string(obj, "password");
            char *phone = (char*)json_object_get_string(obj, "phone");
            char *address = (char*)json_object_get_string(obj, "address");
            char *residence = (char*)json_object_get_string(obj, "residence_type");

            if (!name || !email || !password) {
                strcpy(resp->body, "{\"success\":false,\"message\":\"Missing required fields\",\"data\":null}");
                resp->status_code = 400;
            } else {
                int user_id = user_register(users, name, email, phone ? phone : "", password, address ? address : "", residence ? residence : "");
                if (user_id > 0) {
                    snprintf(resp->body, 4096,
                        "{\"success\":true,\"message\":\"User registered successfully\",\"data\":{\"user_id\":%d}}",
                        user_id);
                    resp->status_code = 201;
                } else {
                    strcpy(resp->body, "{\"success\":false,\"message\":\"Registration failed\",\"data\":null}");
                    resp->status_code = 400;
                }
            }

            if (name) free(name);
            if (email) free(email);
            if (password) free(password);
            if (phone) free(phone);
            if (address) free(address);
            if (residence) free(residence);
            json_value_free(root);
        }
    }

    // POST /api/users/login
    else if (strcmp(req->method, "POST") == 0 && strcmp(req->path, "/api/users/login") == 0) {
        JSON_Value *root = json_parse_string(req->body);
        if (root == NULL) {
            strcpy(resp->body, "{\"success\":false,\"message\":\"Invalid JSON\",\"data\":null}");
            resp->status_code = 400;
        } else {
            JSON_Object *obj = json_value_get_object(root);
            char *email = (char*)json_object_get_string(obj, "email");
            char *password = (char*)json_object_get_string(obj, "password");

            if (!email || !password) {
                strcpy(resp->body, "{\"success\":false,\"message\":\"Missing credentials\",\"data\":null}");
                resp->status_code = 400;
            } else {
                User *u = user_login(users, email, password);
                if (u != NULL) {
                    snprintf(resp->body, 4096,
                        "{\"success\":true,\"message\":\"Login successful\",\"data\":{\"user_id\":%d,\"email\":\"%s\",\"token\":\"demo-token\"}}",
                        u->user_id, u->email);
                    resp->status_code = 200;
                } else {
                    strcpy(resp->body, "{\"success\":false,\"message\":\"Invalid credentials\",\"data\":null}");
                    resp->status_code = 401;
                }
            }

            if (email) free(email);
            if (password) free(password);
            json_value_free(root);
        }
    }

    // POST /api/applications
    else if (strcmp(req->method, "POST") == 0 && strcmp(req->path, "/api/applications") == 0) {
        JSON_Value *root = json_parse_string(req->body);
        if (root == NULL) {
            strcpy(resp->body, "{\"success\":false,\"message\":\"Invalid JSON\",\"data\":null}");
            resp->status_code = 400;
        } else {
            JSON_Object *obj = json_value_get_object(root);
            int user_id = (int)json_object_get_number(obj, "user_id");
            int pet_id = (int)json_object_get_number(obj, "pet_id");
            char *user_name = (char*)json_object_get_string(obj, "user_name");
            char *user_email = (char*)json_object_get_string(obj, "user_email");
            char *user_phone = (char*)json_object_get_string(obj, "user_phone");
            char *user_address = (char*)json_object_get_string(obj, "user_address");
            char *residence = (char*)json_object_get_string(obj, "residence_type");
            int pet_ownership = (int)json_object_get_number(obj, "pet_ownership");
            char *pet_care_plan = (char*)json_object_get_string(obj, "pet_care_plan");

            int app_id = application_submit(applications, user_id, pet_id,
                                            user_name ? user_name : "",
                                            user_email ? user_email : "",
                                            user_phone ? user_phone : "",
                                            user_address ? user_address : "",
                                            residence ? residence : "",
                                            pet_ownership,
                                            pet_care_plan ? pet_care_plan : "");

            if (user_name) free(user_name);
            if (user_email) free(user_email);
            if (user_phone) free(user_phone);
            if (user_address) free(user_address);
            if (residence) free(residence);
            if (pet_care_plan) free(pet_care_plan);
            json_value_free(root);

            if (app_id > 0) {
                snprintf(resp->body, 4096,
                    "{\"success\":true,\"message\":\"Application submitted\",\"data\":{\"application_id\":%d}}",
                    app_id);
                resp->status_code = 201;
            } else {
                strcpy(resp->body, "{\"success\":false,\"message\":\"Failed to submit application\",\"data\":null}");
                resp->status_code = 400;
            }
        }
    }

    // DELETE /api/pets/{id}
    else if (strcmp(req->method, "DELETE") == 0 && strncmp(req->path, "/api/pets/", 10) == 0) {
        int pet_id = atoi(req->path + 10);
        if (pet_delete(pets, pet_id) == 0) {
            snprintf(resp->body, 4096, "{\"success\":true,\"message\":\"Pet deleted\",\"data\":{\"pet_id\":%d}}", pet_id);
            resp->status_code = 200;
        } else {
            snprintf(resp->body, 4096, "{\"success\":false,\"message\":\"Pet not found\",\"data\":null}");
            resp->status_code = 404;
        }
    }

    // GET /api/applications
    else if (strcmp(req->method, "GET") == 0 && strcmp(req->path, "/api/applications") == 0) {
        if (applications->count > 0) {
            AdoptionApplication **all_apps = (AdoptionApplication **)malloc(sizeof(AdoptionApplication *) * applications->count);
            if (all_apps != NULL) {
                for (int i = 0; i < applications->count; i++) {
                    all_apps[i] = &applications->items[i];
                }
                char *json = application_list_to_json(all_apps, applications->count);
                snprintf(resp->body, 4096,
                    "{\"success\":true,\"message\":\"Retrieved %d applications\",\"data\":%s}",
                    applications->count, json);
                resp->status_code = 200;
                free(json);
                free(all_apps);
            } else {
                strcpy(resp->body, "{\"success\":false,\"message\":\"Server memory error\",\"data\":null}");
                resp->status_code = 500;
            }
        } else {
            strcpy(resp->body, "{\"success\":true,\"message\":\"No applications\",\"data\":[]}");
            resp->status_code = 200;
        }
    }
    
    // GET /api/stats
    else if (strcmp(req->method, "GET") == 0 && strcmp(req->path, "/api/stats") == 0) {
        int total_pets = pets->count;
        int available_pets = pet_get_available_count(pets);
        int total_users = users->count;
        int pending_apps = application_get_pending_count(applications);
        int approved_apps = application_get_approved_count(applications);
        
        snprintf(resp->body, 4096,
            "{\"success\":true,\"message\":\"Dashboard stats\","
            "\"data\":{"
            "\"total_pets\":%d,"
            "\"available_pets\":%d,"
            "\"adopted_pets\":%d,"
            "\"total_users\":%d,"
            "\"total_applications\":%d,"
            "\"pending_applications\":%d,"
            "\"approved_applications\":%d"
            "}}",
            total_pets, available_pets, total_pets - available_pets,
            total_users, applications->count, pending_apps, approved_apps
        );
        resp->status_code = 200;
    }
    
    // Handle CORS preflight
    else if (strcmp(req->method, "OPTIONS") == 0) {
        strcpy(resp->body, "");
        resp->status_code = 200;
    }
    
    // 404 - Not Found
    else {
        snprintf(resp->body, 4096,
            "{\"success\":false,\"message\":\"Endpoint not found: %s\",\"data\":null}",
            req->path);
        resp->status_code = 404;
    }
}

// ============================================================================
// CLIENT CONNECTION HANDLER
// ============================================================================

unsigned int __stdcall client_thread(void *param) {
    SOCKET client_socket = (SOCKET)param;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    
    HTTPRequest req = {0};
    HTTPResponse resp = {0};
    
    // Receive request
    bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
    
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        printf("[REQUEST] Received %d bytes\n", bytes_received);
        printf("[REQUEST] %s %s\n", req.method, req.path);
        
        // Parse request
        if (parse_http_request(buffer, &req) == 0) {
            printf("[HANDLER] Processing %s %s\n", req.method, req.path);
            
            // Route request
            if (strncmp(req.path, "/api/", 5) == 0) {
                handle_api_request(&req, &resp);
            } else if (strcmp(req.path, "/") == 0 || strcmp(req.path, "/index.html") == 0) {
                strcpy(resp.body, "{\"success\":true,\"message\":\"Paw Paradise API Server\",\"version\":\"1.0\"}");
                resp.status_code = 200;
                strcpy(resp.content_type, "application/json");
            } else {
                snprintf(resp.body, 4096,
                    "{\"success\":false,\"message\":\"Not found\",\"data\":null}");
                resp.status_code = 404;
                strcpy(resp.content_type, "application/json");
            }
        }
    }
    
    // Send response
    char *http_response = create_http_response(&resp);
    if (http_response != NULL) {
        send(client_socket, http_response, strlen(http_response), 0);
        free(http_response);
    }
    
    // Close connection
    closesocket(client_socket);
    printf("[CLIENT] Connection closed\n");
    
    return 0;
}

// ============================================================================
// SERVER MAIN LOOP
// ============================================================================

int main() {
    WSADATA wsa_data;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(client_addr);
    HANDLE hThread;
    unsigned int thread_id;
    
    printf("\n");
    printf("============================================\n");
    printf("   PAW PARADISE HTTP SERVER (Windows)\n");
    printf("   Port: %d\n", PORT);
    printf("============================================\n\n");
    
    // Initialize Windows Socket
    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
        printf("ERROR: WSAStartup failed\n");
        return 1;
    }
    
    // Initialize critical section for thread safety
    InitializeCriticalSection(&cs);
    
    // Initialize backend system
    initialize_system();
    
    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_socket == INVALID_SOCKET) {
        printf("ERROR: socket() failed\n");
        WSACleanup();
        return 1;
    }
    
    // Allow address reuse
    int reuse = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, 
                   (const char*)&reuse, sizeof(reuse)) < 0) {
        printf("ERROR: setsockopt() failed\n");
    }
    
    // Bind socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);
    
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("ERROR: bind() failed\n");
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }
    
    // Listen for connections
    if (listen(server_socket, BACKLOG) == SOCKET_ERROR) {
        printf("ERROR: listen() failed\n");
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }
    
    printf("[SERVER] Server listening on http://localhost:%d\n\n", PORT);
    printf("[INFO] Press Ctrl+C to shutdown\n");
    printf("[INFO] API Base URL: http://localhost:%d/api/\n\n", PORT);
    
    // Accept connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        
        if (client_socket == INVALID_SOCKET) {
            printf("ERROR: accept() failed\n");
            continue;
        }
        
        // Get client IP (simplified for Windows compatibility)
        char client_ip[INET_ADDRSTRLEN];
        sprintf(client_ip, "%s", inet_ntoa(client_addr.sin_addr));
        printf("[CLIENT] New connection from %s:%d\n", client_ip, ntohs(client_addr.sin_port));
        
        // Create thread to handle client
        hThread = (HANDLE)_beginthreadex(NULL, 0, client_thread, 
                                        (void *)client_socket, 0, &thread_id);
        if (hThread == NULL) {
            printf("ERROR: Failed to create thread\n");
            closesocket(client_socket);
        } else {
            CloseHandle(hThread);
        }
    }
    
    // Cleanup
    closesocket(server_socket);
    cleanup_system();
    DeleteCriticalSection(&cs);
    WSACleanup();
    
    return 0;
}
