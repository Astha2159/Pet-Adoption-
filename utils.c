#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <errno.h>

#ifdef _WIN32
    #include <direct.h>
#else
    #include <sys/stat.h>
#endif

// ============================================================================
// JSON GENERATION FUNCTIONS
// ============================================================================

char* pet_to_json(Pet *pet) {
    if (pet == NULL) return NULL;
    
    char *json = (char *)malloc(2000);
    if (json == NULL) return NULL;
    
    snprintf(json, 2000,
        "{"
        "\"pet_id\":%d,"
        "\"name\":\"%s\","
        "\"type\":\"%s\","
        "\"breed\":\"%s\","
        "\"age_years\":%d,"
        "\"age_months\":%d,"
        "\"gender\":\"%s\","
        "\"location\":\"%s\","
        "\"image_url\":\"%s\","
        "\"is_adopted\":%d,"
        "\"created_at\":%ld"
        "}",
        pet->pet_id,
        pet->name,
        pet->type,
        pet->breed,
        pet->age_years,
        pet->age_months,
        pet->gender,
        pet->location,
        pet->image_url,
        pet->is_adopted,
        pet->created_at
    );
    
    return json;
}

char* user_to_json(User *user) {
    if (user == NULL) return NULL;
    
    char *json = (char *)malloc(1500);
    if (json == NULL) return NULL;
    
    snprintf(json, 1500,
        "{"
        "\"user_id\":%d,"
        "\"name\":\"%s\","
        "\"email\":\"%s\","
        "\"phone\":\"%s\","
        "\"address\":\"%s\","
        "\"residence_type\":\"%s\","
        "\"is_active\":%d,"
        "\"created_at\":%ld"
        "}",
        user->user_id,
        user->name,
        user->email,
        user->phone,
        user->address,
        user->residence_type,
        user->is_active,
        user->created_at
    );
    
    return json;
}

char* application_to_json(AdoptionApplication *app) {
    if (app == NULL) return NULL;
    
    char *json = (char *)malloc(2500);
    if (json == NULL) return NULL;
    
    snprintf(json, 2500,
        "{"
        "\"application_id\":%d,"
        "\"user_id\":%d,"
        "\"pet_id\":%d,"
        "\"user_name\":\"%s\","
        "\"user_email\":\"%s\","
        "\"user_phone\":\"%s\","
        "\"residence_type\":\"%s\","
        "\"pet_ownership\":%d,"
        "\"pet_care_plan\":\"%s\","
        "\"status\":%d,"
        "\"submitted_at\":%ld,"
        "\"status_notes\":\"%s\""
        "}",
        app->application_id,
        app->user_id,
        app->pet_id,
        app->user_name,
        app->user_email,
        app->user_phone,
        app->residence_type,
        app->pet_ownership,
        app->pet_care_plan,
        app->status,
        app->submitted_at,
        app->status_notes
    );
    
    return json;
}

char* pet_list_to_json(Pet **pets, int count) {
    if (pets == NULL || count <= 0) {
        char *json = (char *)malloc(10);
        strcpy(json, "[]");
        return json;
    }
    
    char *json = (char *)malloc(count * 2000 + 100);
    if (json == NULL) return NULL;
    
    strcpy(json, "[");
    
    for (int i = 0; i < count; i++) {
        if (i > 0) strcat(json, ",");
        
        char *pet_json = pet_to_json(pets[i]);
        if (pet_json != NULL) {
            strcat(json, pet_json);
            free(pet_json);
        }
    }
    
    strcat(json, "]");
    return json;
}

char* application_list_to_json(AdoptionApplication **apps, int count) {
    if (apps == NULL || count <= 0) {
        char *json = (char *)malloc(10);
        strcpy(json, "[]");
        return json;
    }
    
    char *json = (char *)malloc(count * 2500 + 100);
    if (json == NULL) return NULL;
    
    strcpy(json, "[");
    
    for (int i = 0; i < count; i++) {
        if (i > 0) strcat(json, ",");
        
        char *app_json = application_to_json(apps[i]);
        if (app_json != NULL) {
            strcat(json, app_json);
            free(app_json);
        }
    }
    
    strcat(json, "]");
    return json;
}

// ============================================================================
// STRING UTILITIES
// ============================================================================

char* trim_whitespace(char *str) {
    if (str == NULL) return str;
    
    // Trim leading whitespace
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }
    
    // Trim trailing whitespace
    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        end--;
    }
    
    *(end + 1) = '\0';
    return str;
}

int is_valid_email(const char *email) {
    if (email == NULL) return 0;
    
    // Check for @ and . characters
    char *at = strchr(email, '@');
    char *dot = strchr(email, '.');
    
    if (at == NULL || dot == NULL) return 0;
    if (at > dot) return 0; // @ should come before last .
    
    // At least 3 characters (a@b.c)
    if (strlen(email) < 5) return 0;
    
    return 1;
}

int is_strong_password(const char *password) {
    if (password == NULL) return 0;
    
    int len = strlen(password);
    if (len < 8) return 0; // Minimum 8 characters
    
    int has_upper = 0, has_lower = 0, has_digit = 0;
    
    for (int i = 0; i < len; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
    }
    
    // For now, just require at least 8 chars with mix of types
    return (has_upper || has_lower) && has_digit;
}

// ============================================================================
// TIME UTILITIES
// ============================================================================

char* time_to_string(time_t timestamp) {
    char *str = (char *)malloc(30);
    if (str == NULL) return NULL;
    
    struct tm *timeinfo = localtime(&timestamp);
    strftime(str, 30, "%Y-%m-%d %H:%M:%S", timeinfo);
    
    return str;
}

time_t string_to_time(const char *time_str) {
    if (time_str == NULL) return 0;
    
    struct tm tm = {0};
    sscanf(time_str, "%d-%d-%d %d:%d:%d",
           &tm.tm_year, &tm.tm_mon, &tm.tm_mday,
           &tm.tm_hour, &tm.tm_min, &tm.tm_sec);
    
    tm.tm_year -= 1900;
    tm.tm_mon -= 1;
    
    return mktime(&tm);
}

// ============================================================================
// FILE UTILITIES
// ============================================================================

int create_directory_if_not_exists(const char *path) {
    if (path == NULL) return -1;
    
    #ifdef _WIN32
        // Windows implementation
        int result = _mkdir(path);
        if (result == 0) {
            return 0; // Directory created successfully
        }
        if (errno == EEXIST) {
            return 0; // Directory already exists
        }
    #else
        // Unix/Linux implementation
        int result = mkdir(path, 0755);
        if (result == 0) {
            return 0; // Directory created successfully
        }
        if (errno == EEXIST) {
            return 0; // Directory already exists
        }
    #endif
    
    return -1;
}

int file_exists(const char *filename) {
    if (filename == NULL) return 0;
    
    FILE *file = fopen(filename, "r");
    if (file != NULL) {
        fclose(file);
        return 1;
    }
    return 0;
}

// ============================================================================
// ERROR HANDLING
// ============================================================================

char* get_error_message(int error_code) {
    char *message = (char *)malloc(200);
    if (message == NULL) return NULL;
    
    switch (error_code) {
        case -1:
            strcpy(message, "Invalid parameters or operation failed");
            break;
        case -2:
            strcpy(message, "Email already registered");
            break;
        case -3:
            strcpy(message, "Invalid email format");
            break;
        case -4:
            strcpy(message, "Password too weak");
            break;
        case -5:
            strcpy(message, "User not found");
            break;
        case -6:
            strcpy(message, "Pet not found");
            break;
        case -7:
            strcpy(message, "Application not found");
            break;
        case -8:
            strcpy(message, "Unauthorized access");
            break;
        default:
            strcpy(message, "Unknown error");
    }
    
    return message;
}

// ============================================================================
// DEBUGGING FUNCTIONS
// ============================================================================

void print_pet(Pet *pet) {
    if (pet == NULL) {
        printf("Pet is NULL\n");
        return;
    }
    
    printf("========== PET INFO ==========\n");
    printf("ID: %d\n", pet->pet_id);
    printf("Name: %s\n", pet->name);
    printf("Type: %s\n", pet->type);
    printf("Breed: %s\n", pet->breed);
    printf("Age: %d years %d months\n", pet->age_years, pet->age_months);
    printf("Gender: %s\n", pet->gender);
    printf("Location: %s\n", pet->location);
    printf("Adopted: %s\n", pet->is_adopted ? "Yes" : "No");
    printf("Created: %s\n", time_to_string(pet->created_at));
    printf("=============================\n");
}

void print_user(User *user) {
    if (user == NULL) {
        printf("User is NULL\n");
        return;
    }
    
    printf("========== USER INFO ==========\n");
    printf("ID: %d\n", user->user_id);
    printf("Name: %s\n", user->name);
    printf("Email: %s\n", user->email);
    printf("Phone: %s\n", user->phone);
    printf("Address: %s\n", user->address);
    printf("Active: %s\n", user->is_active ? "Yes" : "No");
    printf("Created: %s\n", time_to_string(user->created_at));
    printf("=============================\n");
}

void print_application(AdoptionApplication *app) {
    if (app == NULL) {
        printf("Application is NULL\n");
        return;
    }
    
    printf("========== APPLICATION INFO ==========\n");
    printf("ID: %d\n", app->application_id);
    printf("User: %s (%s)\n", app->user_name, app->user_email);
    printf("Pet ID: %d\n", app->pet_id);
    printf("Status: %d\n", app->status);
    printf("Submitted: %s\n", time_to_string(app->submitted_at));
    printf("Care Plan: %s\n", app->pet_care_plan);
    printf("=====================================\n");
}
