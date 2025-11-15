#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <time.h>

// ============================================================================
// PET ADOPTION SYSTEM - DATA STRUCTURES
// ============================================================================

// Maximum string lengths
#define MAX_NAME 100
#define MAX_EMAIL 150
#define MAX_PHONE 20
#define MAX_ADDRESS 200
#define MAX_PASSWORD 100
#define MAX_BREED 100
#define MAX_LOCATION 100
#define MAX_IMAGE_URL 300
#define MAX_GENDER 20
#define MAX_PETS 1000
#define MAX_USERS 500
#define MAX_APPLICATIONS 1000
#define MAX_ADMIN_USERS 50

// ============================================================================
// PET STRUCTURE
// ============================================================================
typedef struct {
    int pet_id;
    char name[MAX_NAME];
    char type[50];           // Dog, Cat, Bird, Other
    char breed[MAX_BREED];
    int age_years;
    int age_months;
    char gender[MAX_GENDER]; // Male, Female
    char location[MAX_LOCATION];
    char image_url[MAX_IMAGE_URL];
    int is_adopted;          // 0 = Available, 1 = Adopted
    time_t created_at;
    time_t updated_at;
} Pet;

// ============================================================================
// USER STRUCTURE (Regular Adopter)
// ============================================================================
typedef struct {
    int user_id;
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    char phone[MAX_PHONE];
    char password_hash[MAX_PASSWORD];
    char address[MAX_ADDRESS];
    char residence_type[50]; // House, Apartment, etc.
    int is_active;           // 0 = Inactive, 1 = Active
    time_t created_at;
    time_t last_login;
} User;

// ============================================================================
// ADMIN USER STRUCTURE
// ============================================================================
typedef struct {
    int admin_id;
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    char password_hash[MAX_PASSWORD];
    int role;                // 0 = Regular Admin, 1 = Super Admin
    int is_active;
    time_t created_at;
    time_t last_login;
} AdminUser;

// ============================================================================
// ADOPTION APPLICATION STRUCTURE
// ============================================================================
typedef struct {
    int application_id;
    int user_id;
    int pet_id;
    char user_name[MAX_NAME];
    char user_email[MAX_EMAIL];
    char user_phone[MAX_PHONE];
    char user_address[MAX_ADDRESS];
    char residence_type[50];
    int pet_ownership;       // 0 = First time, 1 = Experienced
    char pet_care_plan[500];
    int status;              // 0 = Pending, 1 = Approved, 2 = Rejected, 3 = Completed
    time_t submitted_at;
    time_t updated_at;
    char status_notes[300];
} AdoptionApplication;

// ============================================================================
// DYNAMIC ARRAY STRUCTURES FOR MANAGING COLLECTIONS
// ============================================================================

typedef struct {
    Pet *items;
    int count;
    int capacity;
} PetList;

typedef struct {
    User *items;
    int count;
    int capacity;
} UserList;

typedef struct {
    AdminUser *items;
    int count;
    int capacity;
} AdminUserList;

typedef struct {
    AdoptionApplication *items;
    int count;
    int capacity;
} ApplicationList;

// ============================================================================
// LINKED LIST STRUCTURE (Alternative to dynamic arrays)
// ============================================================================

typedef struct PetNode {
    Pet data;
    struct PetNode *next;
} PetNode;

typedef struct {
    PetNode *head;
    int count;
} PetLinkedList;

typedef struct UserNode {
    User data;
    struct UserNode *next;
} UserNode;

typedef struct {
    UserNode *head;
    int count;
} UserLinkedList;

// ============================================================================
// QUEUE STRUCTURE (For processing applications in order)
// ============================================================================

typedef struct ApplicationQueueNode {
    AdoptionApplication data;
    struct ApplicationQueueNode *next;
} ApplicationQueueNode;

typedef struct {
    ApplicationQueueNode *front;
    ApplicationQueueNode *rear;
    int count;
} ApplicationQueue;

// ============================================================================
// HASH TABLE STRUCTURE (For fast user lookups by email)
// ============================================================================

#define HASH_TABLE_SIZE 101

typedef struct {
    User user;
    int is_used;
} HashEntry;

typedef struct {
    HashEntry entries[HASH_TABLE_SIZE];
} UserHashTable;

// ============================================================================
// API RESPONSE STRUCTURE
// ============================================================================

typedef struct {
    int success;             // 1 = success, 0 = failure
    char message[300];
    char data[1000];         // JSON response data
} APIResponse;

// ============================================================================
// FUNCTION DECLARATIONS
// ============================================================================

// Pet List Operations
PetList* pet_list_create();
void pet_list_add(PetList *list, Pet pet);
Pet* pet_list_find_by_id(PetList *list, int pet_id);
void pet_list_remove(PetList *list, int pet_id);
void pet_list_free(PetList *list);

// User List Operations
UserList* user_list_create();
void user_list_add(UserList *list, User user);
User* user_list_find_by_email(UserList *list, const char *email);
User* user_list_find_by_id(UserList *list, int user_id);
void user_list_free(UserList *list);

// Application List Operations
ApplicationList* app_list_create();
void app_list_add(ApplicationList *list, AdoptionApplication app);
AdoptionApplication* app_list_find_by_id(ApplicationList *list, int app_id);
void app_list_free(ApplicationList *list);

// Queue Operations
ApplicationQueue* queue_create();
void queue_enqueue(ApplicationQueue *queue, AdoptionApplication app);
AdoptionApplication* queue_dequeue(ApplicationQueue *queue);
void queue_free(ApplicationQueue *queue);

// Hash Table Operations
UserHashTable* hash_table_create();
void hash_table_insert(UserHashTable *table, User user);
User* hash_table_lookup(UserHashTable *table, const char *email);
void hash_table_free(UserHashTable *table);

#endif // DATA_STRUCTURES_H
