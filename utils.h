#ifndef UTILS_H
#define UTILS_H

#include "data_structures.h"
#include <time.h>

// JSON Generation functions
char* pet_to_json(Pet *pet);
char* user_to_json(User *user);
char* application_to_json(AdoptionApplication *app);

char* pet_list_to_json(Pet **pets, int count);
char* application_list_to_json(AdoptionApplication **apps, int count);

// String utilities
char* trim_whitespace(char *str);
int is_valid_email(const char *email);
int is_strong_password(const char *password);

// Time utilities
char* time_to_string(time_t timestamp);
time_t string_to_time(const char *time_str);

// File utilities
int create_directory_if_not_exists(const char *path);
int file_exists(const char *filename);

// Error handling
char* get_error_message(int error_code);

// Debugging
void print_pet(Pet *pet);
void print_user(User *user);
void print_application(AdoptionApplication *app);

#endif // UTILS_H
