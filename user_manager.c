#include "user_manager.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <ctype.h>

static int user_id_counter = 1;
static int admin_id_counter = 1;

// Simple hash function (in production, use bcrypt or similar)
char* hash_password(const char *password) {
    if (password == NULL) return NULL;
    
    char *hash = (char *)malloc(MAX_PASSWORD);
    if (hash == NULL) return NULL;
    
    // Simple XOR-based hash (NOT FOR PRODUCTION)
    // For demo purposes only!
    unsigned int seed = 5381;
    for (int i = 0; password[i]; i++) {
        seed = ((seed << 5) + seed) + password[i];
    }
    
    snprintf(hash, MAX_PASSWORD, "%u", seed);
    return hash;
}

int verify_password(const char *plaintext, const char *hash) {
    if (plaintext == NULL || hash == NULL) return 0;
    
    char *test_hash = hash_password(plaintext);
    if (test_hash == NULL) return 0;
    
    int result = (strcmp(test_hash, hash) == 0) ? 1 : 0;
    free(test_hash);
    return result;
}

// ============================================================================
// REGULAR USER FUNCTIONS
// ============================================================================

int user_register(UserList *list, const char *name, const char *email, const char *phone,
                  const char *password, const char *address, const char *residence_type) {
    if (list == NULL || name == NULL || email == NULL || password == NULL) {
        return -1;
    }
    
    // Check if email already exists
    if (user_list_find_by_email(list, email) != NULL) {
        return -2; // Email already registered
    }
    
    // Validate email format (simple check)
    if (strchr(email, '@') == NULL || strchr(email, '.') == NULL) {
        return -3; // Invalid email format
    }
    
    User new_user;
    new_user.user_id = user_id_counter++;
    
    strncpy(new_user.name, name, MAX_NAME - 1);
    new_user.name[MAX_NAME - 1] = '\0';
    
    strncpy(new_user.email, email, MAX_EMAIL - 1);
    new_user.email[MAX_EMAIL - 1] = '\0';
    
    strncpy(new_user.phone, phone ? phone : "", MAX_PHONE - 1);
    new_user.phone[MAX_PHONE - 1] = '\0';
    
    char *pass_hash = hash_password(password);
    if (pass_hash == NULL) return -1;
    strncpy(new_user.password_hash, pass_hash, MAX_PASSWORD - 1);
    new_user.password_hash[MAX_PASSWORD - 1] = '\0';
    free(pass_hash);
    
    strncpy(new_user.address, address ? address : "", MAX_ADDRESS - 1);
    new_user.address[MAX_ADDRESS - 1] = '\0';
    
    strncpy(new_user.residence_type, residence_type ? residence_type : "", 49);
    new_user.residence_type[49] = '\0';
    
    new_user.is_active = 1;
    new_user.created_at = time(NULL);
    new_user.last_login = 0;
    
    user_list_add(list, new_user);
    return new_user.user_id;
}

User* user_login(UserList *list, const char *email, const char *password) {
    if (list == NULL || email == NULL || password == NULL) return NULL;
    
    User *user = user_list_find_by_email(list, email);
    if (user == NULL) return NULL;
    
    if (!user->is_active) return NULL; // Account is inactive
    
    if (!verify_password(password, user->password_hash)) {
        return NULL; // Password mismatch
    }
    
    user->last_login = time(NULL);
    return user;
}

User* user_get_by_email(UserList *list, const char *email) {
    return user_list_find_by_email(list, email);
}

User* user_get_by_id(UserList *list, int user_id) {
    return user_list_find_by_id(list, user_id);
}

int user_update_profile(UserList *list, int user_id, const char *phone, const char *address) {
    if (list == NULL) return -1;
    
    User *user = user_list_find_by_id(list, user_id);
    if (user == NULL) return -1;
    
    if (phone != NULL) {
        strncpy(user->phone, phone, MAX_PHONE - 1);
        user->phone[MAX_PHONE - 1] = '\0';
    }
    
    if (address != NULL) {
        strncpy(user->address, address, MAX_ADDRESS - 1);
        user->address[MAX_ADDRESS - 1] = '\0';
    }
    
    return 0;
}

int user_load_from_file(UserList *list) {
    if (list == NULL) return -1;
    
    FILE *file = fopen(USER_DATA_FILE, "rb");
    if (file == NULL) {
        return -1; // File doesn't exist
    }
    
    User user;
    int count = 0;
    
    while (fread(&user, sizeof(User), 1, file) == 1) {
        user_list_add(list, user);
        if (user.user_id >= user_id_counter) {
            user_id_counter = user.user_id + 1;
        }
        count++;
    }
    
    fclose(file);
    return count;
}

int user_save_to_file(UserList *list) {
    if (list == NULL) return -1;
    
    FILE *file = fopen(USER_DATA_FILE, "wb");
    if (file == NULL) {
        printf("Error: Cannot create user data file\n");
        return -1;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (fwrite(&list->items[i], sizeof(User), 1, file) != 1) {
            fclose(file);
            return -1;
        }
    }
    
    fclose(file);
    return list->count;
}

// ============================================================================
// ADMIN USER FUNCTIONS
// ============================================================================

int admin_register(AdminUserList *list, const char *name, const char *email, 
                   const char *password, int role) {
    if (list == NULL || name == NULL || email == NULL || password == NULL) {
        return -1;
    }
    
    // Check if email already exists
    if (admin_get_by_email(list, email) != NULL) {
        return -2; // Email already registered
    }
    
    AdminUser new_admin;
    new_admin.admin_id = admin_id_counter++;
    
    strncpy(new_admin.name, name, MAX_NAME - 1);
    new_admin.name[MAX_NAME - 1] = '\0';
    
    strncpy(new_admin.email, email, MAX_EMAIL - 1);
    new_admin.email[MAX_EMAIL - 1] = '\0';
    
    char *pass_hash = hash_password(password);
    if (pass_hash == NULL) return -1;
    strncpy(new_admin.password_hash, pass_hash, MAX_PASSWORD - 1);
    new_admin.password_hash[MAX_PASSWORD - 1] = '\0';
    free(pass_hash);
    
    new_admin.role = role;
    new_admin.is_active = 1;
    new_admin.created_at = time(NULL);
    new_admin.last_login = 0;
    
    if (list->count >= list->capacity) {
        list->capacity *= 2;
        AdminUser *new_items = (AdminUser *)realloc(list->items, sizeof(AdminUser) * list->capacity);
        if (new_items == NULL) return -1;
        list->items = new_items;
    }
    
    list->items[list->count++] = new_admin;
    return new_admin.admin_id;
}

AdminUser* admin_login(AdminUserList *list, const char *email, const char *password) {
    if (list == NULL || email == NULL || password == NULL) return NULL;
    
    AdminUser *admin = admin_get_by_email(list, email);
    if (admin == NULL) return NULL;
    
    if (!admin->is_active) return NULL;
    
    if (!verify_password(password, admin->password_hash)) {
        return NULL;
    }
    
    admin->last_login = time(NULL);
    return admin;
}

AdminUser* admin_get_by_email(AdminUserList *list, const char *email) {
    if (list == NULL || email == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].email, email) == 0) {
            return &list->items[i];
        }
    }
    return NULL;
}

int admin_load_from_file(AdminUserList *list) {
    if (list == NULL) return -1;
    
    FILE *file = fopen(ADMIN_DATA_FILE, "rb");
    if (file == NULL) {
        return -1;
    }
    
    AdminUser admin;
    int count = 0;
    
    while (fread(&admin, sizeof(AdminUser), 1, file) == 1) {
        if (list->count >= list->capacity) {
            list->capacity *= 2;
            AdminUser *new_items = (AdminUser *)realloc(list->items, sizeof(AdminUser) * list->capacity);
            if (new_items == NULL) break;
            list->items = new_items;
        }
        
        list->items[list->count++] = admin;
        if (admin.admin_id >= admin_id_counter) {
            admin_id_counter = admin.admin_id + 1;
        }
        count++;
    }
    
    fclose(file);
    return count;
}

int admin_save_to_file(AdminUserList *list) {
    if (list == NULL) return -1;
    
    FILE *file = fopen(ADMIN_DATA_FILE, "wb");
    if (file == NULL) {
        printf("Error: Cannot create admin data file\n");
        return -1;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (fwrite(&list->items[i], sizeof(AdminUser), 1, file) != 1) {
            fclose(file);
            return -1;
        }
    }
    
    fclose(file);
    return list->count;
}
