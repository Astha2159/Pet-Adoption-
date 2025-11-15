#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#include "data_structures.h"
#include "pet_manager.h"
#include "user_manager.h"
#include "application_manager.h"
#include "utils.h"

// Global data structures
PetList *pets = NULL;
UserList *users = NULL;
AdminUserList *admins = NULL;
ApplicationList *applications = NULL;

// ============================================================================
// INITIALIZATION AND CLEANUP
// ============================================================================

void initialize_system() {
    printf("[INIT] Initializing Paw Paradise Backend System...\n");
    
    // Create data directory
    create_directory_if_not_exists("data");
    
    // Create all lists
    pets = pet_list_create();
    users = user_list_create();
    admins = (AdminUserList *)malloc(sizeof(AdminUserList));
    admins->capacity = 10;
    admins->count = 0;
    admins->items = (AdminUser *)malloc(sizeof(AdminUser) * admins->capacity);
    
    applications = app_list_create();
    
    // Load data from files
    printf("[INIT] Loading pets from database...\n");
    int pet_count = pet_load_from_file(pets);
    printf("[INIT] Loaded %d pets\n", pet_count >= 0 ? pet_count : 0);
    
    printf("[INIT] Loading users from database...\n");
    int user_count = user_load_from_file(users);
    printf("[INIT] Loaded %d users\n", user_count >= 0 ? user_count : 0);
    
    printf("[INIT] Loading admin users from database...\n");
    int admin_count = admin_load_from_file(admins);
    printf("[INIT] Loaded %d admins\n", admin_count >= 0 ? admin_count : 0);
    
    printf("[INIT] Loading applications from database...\n");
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
// API RESPONSE HELPERS
// ============================================================================

void send_success_response(const char *message, const char *data) {
    printf("{\"success\":true,\"message\":\"%s\",\"data\":%s}\n", message, data ? data : "null");
}

void send_error_response(const char *message) {
    printf("{\"success\":false,\"message\":\"%s\",\"data\":null}\n", message);
}

// ============================================================================
// PET API ENDPOINTS
// ============================================================================

void api_add_pet(const char *name, const char *type, const char *breed, int age_years, 
                 int age_months, const char *gender, const char *location, const char *image_url) {
    printf("\n[API] Add Pet Request: %s\n", name);
    
    int pet_id = pet_add_new(pets, name, type, breed, age_years, age_months, gender, location, image_url);
    
    if (pet_id > 0) {
        Pet *new_pet = pet_get_by_id(pets, pet_id);
        char *json = pet_to_json(new_pet);
        send_success_response("Pet added successfully", json);
        free(json);
    } else {
        send_error_response("Failed to add pet");
    }
}

void api_get_pets() {
    printf("\n[API] Get All Pets Request\n");
    
    if (pets->count > 0) {
        Pet **all_pets = pets->items;
        char *json = pet_list_to_json(all_pets, pets->count);
        
        char response[100];
        snprintf(response, 100, "Retrieved %d pets", pets->count);
        send_success_response(response, json);
        free(json);
    } else {
        send_success_response("No pets available", "[]");
    }
}

void api_get_available_pets() {
    printf("\n[API] Get Available Pets Request\n");
    
    int count = 0;
    Pet **available = pet_get_available(pets, &count);
    
    if (count > 0) {
        char *json = pet_list_to_json(available, count);
        char response[100];
        snprintf(response, 100, "Retrieved %d available pets", count);
        send_success_response(response, json);
        free(json);
        free(available);
    } else {
        send_success_response("No available pets", "[]");
    }
}

void api_delete_pet(int pet_id) {
    printf("\n[API] Delete Pet Request: %d\n", pet_id);
    
    if (pet_delete(pets, pet_id) == 0) {
        send_success_response("Pet deleted successfully", NULL);
    } else {
        send_error_response("Pet not found");
    }
}

// ============================================================================
// USER API ENDPOINTS
// ============================================================================

void api_register_user(const char *name, const char *email, const char *phone,
                       const char *password, const char *address, const char *residence_type) {
    printf("\n[API] Register User Request: %s\n", email);
    
    int user_id = user_register(users, name, email, phone, password, address, residence_type);
    
    if (user_id > 0) {
        User *new_user = user_get_by_id(users, user_id);
        char *json = user_to_json(new_user);
        send_success_response("User registered successfully", json);
        free(json);
    } else if (user_id == -2) {
        send_error_response("Email already registered");
    } else if (user_id == -3) {
        send_error_response("Invalid email format");
    } else {
        send_error_response("Registration failed");
    }
}

void api_login_user(const char *email, const char *password) {
    printf("\n[API] Login User Request: %s\n", email);
    
    User *user = user_login(users, email, password);
    
    if (user != NULL) {
        char *json = user_to_json(user);
        send_success_response("Login successful", json);
        free(json);
    } else {
        send_error_response("Invalid email or password");
    }
}

// ============================================================================
// ADMIN API ENDPOINTS
// ============================================================================

void api_register_admin(const char *name, const char *email, const char *password, int role) {
    printf("\n[API] Register Admin Request: %s\n", email);
    
    int admin_id = admin_register(admins, name, email, password, role);
    
    if (admin_id > 0) {
        send_success_response("Admin registered successfully", NULL);
    } else if (admin_id == -2) {
        send_error_response("Email already registered");
    } else {
        send_error_response("Admin registration failed");
    }
}

void api_login_admin(const char *email, const char *password) {
    printf("\n[API] Login Admin Request: %s\n", email);
    
    AdminUser *admin = admin_login(admins, email, password);
    
    if (admin != NULL) {
        printf("{\"success\":true,\"message\":\"Admin login successful\",\"admin_id\":%d}\n", admin->admin_id);
    } else {
        send_error_response("Invalid admin credentials");
    }
}

// ============================================================================
// ADOPTION APPLICATION API ENDPOINTS
// ============================================================================

void api_submit_application(int user_id, int pet_id, const char *user_name,
                           const char *user_email, const char *user_phone, const char *user_address,
                           const char *residence_type, int pet_ownership, const char *pet_care_plan) {
    printf("\n[API] Submit Application Request: %s for pet %d\n", user_email, pet_id);
    
    int app_id = application_submit(applications, user_id, pet_id, user_name, user_email,
                                    user_phone, user_address, residence_type, pet_ownership, pet_care_plan);
    
    if (app_id > 0) {
        AdoptionApplication *new_app = application_get_by_id(applications, app_id);
        char *json = application_to_json(new_app);
        send_success_response("Application submitted successfully", json);
        free(json);
    } else {
        send_error_response("Failed to submit application");
    }
}

void api_get_applications() {
    printf("\n[API] Get All Applications Request\n");
    
    if (applications->count > 0) {
        AdoptionApplication **all_apps = applications->items;
        char *json = application_list_to_json(all_apps, applications->count);
        
        char response[100];
        snprintf(response, 100, "Retrieved %d applications", applications->count);
        send_success_response(response, json);
        free(json);
    } else {
        send_success_response("No applications", "[]");
    }
}

void api_update_application_status(int app_id, int status, const char *notes) {
    printf("\n[API] Update Application Status Request: %d\n", app_id);
    
    if (application_update_status(applications, app_id, status, notes) == 0) {
        send_success_response("Application status updated", NULL);
    } else {
        send_error_response("Application not found");
    }
}

// ============================================================================
// ADMIN DASHBOARD API ENDPOINTS
// ============================================================================

void api_get_dashboard_stats() {
    printf("\n[API] Get Dashboard Statistics\n");
    
    int total_pets = pets->count;
    int available_pets = pet_get_available_count(pets);
    int total_users = users->count;
    int pending_apps = application_get_pending_count(applications);
    int approved_apps = application_get_approved_count(applications);
    
    printf("{"
           "\"success\":true,"
           "\"message\":\"Dashboard stats\","
           "\"stats\":{"
           "\"total_pets\":%d,"
           "\"available_pets\":%d,"
           "\"adopted_pets\":%d,"
           "\"total_users\":%d,"
           "\"total_applications\":%d,"
           "\"pending_applications\":%d,"
           "\"approved_applications\":%d"
           "}"
           "}\n",
           total_pets,
           available_pets,
           total_pets - available_pets,
           total_users,
           applications->count,
           pending_apps,
           approved_apps
    );
}

// ============================================================================
// MAIN MENU AND TESTING
// ============================================================================

void print_menu() {
    printf("\n========================================\n");
    printf("  PAW PARADISE BACKEND SYSTEM\n");
    printf("========================================\n");
    printf("1. Add Pet\n");
    printf("2. View All Pets\n");
    printf("3. View Available Pets\n");
    printf("4. Register User\n");
    printf("5. Login User\n");
    printf("6. Submit Adoption Application\n");
    printf("7. View All Applications\n");
    printf("8. Register Admin\n");
    printf("9. Login Admin\n");
    printf("10. View Dashboard Stats\n");
    printf("11. Delete Pet\n");
    printf("12. Update Application Status\n");
    printf("0. Exit\n");
    printf("========================================\n");
    printf("Enter choice: ");
}

int main() {
    initialize_system();
    
    int choice;
    char buffer[500];
    
    // Demo: Add some pets for testing
    printf("\n[DEMO] Adding sample pets to the system...\n");
    pet_add_new(pets, "Leo", "Dog", "Golden Retriever", 2, 0, "Male", "Shelter A", 
                "https://example.com/leo.jpg");
    pet_add_new(pets, "Mittens", "Cat", "Siamese", 1, 6, "Female", "Shelter B",
                "https://example.com/mittens.jpg");
    pet_add_new(pets, "Shadow", "Dog", "German Shepherd", 3, 0, "Male", "Foster Home",
                "https://example.com/shadow.jpg");
    printf("[DEMO] Sample pets added!\n");
    
    while (1) {
        print_menu();
        scanf("%d", &choice);
        getchar(); // Consume newline
        
        switch (choice) {
            case 1: {
                printf("Enter pet name: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                
                api_add_pet(buffer, "Dog", "Mixed", 2, 0, "Male", "Shelter", "https://example.com/pet.jpg");
                break;
            }
            
            case 2:
                api_get_pets();
                break;
            
            case 3:
                api_get_available_pets();
                break;
            
            case 4: {
                printf("Enter name: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char name[MAX_NAME];
                strcpy(name, buffer);
                
                printf("Enter email: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char email[MAX_EMAIL];
                strcpy(email, buffer);
                
                printf("Enter password: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char password[MAX_PASSWORD];
                strcpy(password, buffer);
                
                api_register_user(name, email, "555-1234", password, "123 Main St", "House");
                break;
            }
            
            case 5: {
                printf("Enter email: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char email[MAX_EMAIL];
                strcpy(email, buffer);
                
                printf("Enter password: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char password[MAX_PASSWORD];
                strcpy(password, buffer);
                
                api_login_user(email, password);
                break;
            }
            
            case 6: {
                printf("Enter user ID: ");
                int user_id;
                scanf("%d", &user_id);
                getchar();
                
                printf("Enter pet ID: ");
                int pet_id;
                scanf("%d", &pet_id);
                getchar();
                
                printf("Enter applicant name: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char name[MAX_NAME];
                strcpy(name, buffer);
                
                printf("Enter email: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char email[MAX_EMAIL];
                strcpy(email, buffer);
                
                printf("Enter care plan: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char care_plan[500];
                strcpy(care_plan, buffer);
                
                api_submit_application(user_id, pet_id, name, email, "555-5678", "456 Oak St", "Apartment", 0, care_plan);
                break;
            }
            
            case 7:
                api_get_applications();
                break;
            
            case 8: {
                printf("Enter admin name: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char name[MAX_NAME];
                strcpy(name, buffer);
                
                printf("Enter admin email: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char email[MAX_EMAIL];
                strcpy(email, buffer);
                
                printf("Enter admin password: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char password[MAX_PASSWORD];
                strcpy(password, buffer);
                
                api_register_admin(name, email, password, 0);
                break;
            }
            
            case 9: {
                printf("Enter admin email: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char email[MAX_EMAIL];
                strcpy(email, buffer);
                
                printf("Enter admin password: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                char password[MAX_PASSWORD];
                strcpy(password, buffer);
                
                api_login_admin(email, password);
                break;
            }
            
            case 10:
                api_get_dashboard_stats();
                break;
            
            case 11: {
                printf("Enter pet ID to delete: ");
                int pet_id;
                scanf("%d", &pet_id);
                getchar();
                api_delete_pet(pet_id);
                break;
            }
            
            case 12: {
                printf("Enter application ID: ");
                int app_id;
                scanf("%d", &app_id);
                getchar();
                
                printf("Enter new status (0=Pending, 1=Approved, 2=Rejected): ");
                int status;
                scanf("%d", &status);
                getchar();
                
                printf("Enter notes: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                
                api_update_application_status(app_id, status, buffer);
                break;
            }
            
            case 0:
                printf("Exiting system...\n");
                cleanup_system();
                return 0;
            
            default:
                printf("Invalid choice!\n");
        }
    }
    
    cleanup_system();
    return 0;
}
