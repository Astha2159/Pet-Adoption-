#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include "data_structures.h"

// User file storage
#define USER_DATA_FILE "data/users.dat"
#define ADMIN_DATA_FILE "data/admins.dat"

// Function declarations for regular users
int user_register(UserList *list, const char *name, const char *email, const char *phone,
                  const char *password, const char *address, const char *residence_type);

User* user_login(UserList *list, const char *email, const char *password);
User* user_get_by_email(UserList *list, const char *email);
User* user_get_by_id(UserList *list, int user_id);
int user_update_profile(UserList *list, int user_id, const char *phone, const char *address);
int user_verify_password(const char *password, const char *hash);

// File I/O operations
int user_load_from_file(UserList *list);
int user_save_to_file(UserList *list);

// Admin operations
int admin_register(AdminUserList *list, const char *name, const char *email, 
                   const char *password, int role);
AdminUser* admin_login(AdminUserList *list, const char *email, const char *password);
AdminUser* admin_get_by_email(AdminUserList *list, const char *email);
int admin_load_from_file(AdminUserList *list);
int admin_save_to_file(AdminUserList *list);

// Security functions
char* hash_password(const char *password);
int verify_password(const char *plaintext, const char *hash);

#endif // USER_MANAGER_H
