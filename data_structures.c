#include "data_structures.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// ============================================================================
// PET LIST IMPLEMENTATION
// ============================================================================

PetList* pet_list_create() {
    PetList *list = (PetList *)malloc(sizeof(PetList));
    if (list == NULL) return NULL;
    
    list->capacity = 100;
    list->count = 0;
    list->items = (Pet *)malloc(sizeof(Pet) * list->capacity);
    
    if (list->items == NULL) {
        free(list);
        return NULL;
    }
    return list;
}

void pet_list_add(PetList *list, Pet pet) {
    if (list == NULL) return;
    
    // Resize if necessary
    if (list->count >= list->capacity) {
        list->capacity *= 2;
        Pet *new_items = (Pet *)realloc(list->items, sizeof(Pet) * list->capacity);
        if (new_items == NULL) return;
        list->items = new_items;
    }
    
    list->items[list->count++] = pet;
}

Pet* pet_list_find_by_id(PetList *list, int pet_id) {
    if (list == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].pet_id == pet_id) {
            return &list->items[i];
        }
    }
    return NULL;
}

void pet_list_remove(PetList *list, int pet_id) {
    if (list == NULL) return;
    
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].pet_id == pet_id) {
            // Shift remaining items
            for (int j = i; j < list->count - 1; j++) {
                list->items[j] = list->items[j + 1];
            }
            list->count--;
            return;
        }
    }
}

void pet_list_free(PetList *list) {
    if (list == NULL) return;
    if (list->items != NULL) {
        free(list->items);
    }
    free(list);
}

// ============================================================================
// USER LIST IMPLEMENTATION
// ============================================================================

UserList* user_list_create() {
    UserList *list = (UserList *)malloc(sizeof(UserList));
    if (list == NULL) return NULL;
    
    list->capacity = 50;
    list->count = 0;
    list->items = (User *)malloc(sizeof(User) * list->capacity);
    
    if (list->items == NULL) {
        free(list);
        return NULL;
    }
    return list;
}

void user_list_add(UserList *list, User user) {
    if (list == NULL) return;
    
    if (list->count >= list->capacity) {
        list->capacity *= 2;
        User *new_items = (User *)realloc(list->items, sizeof(User) * list->capacity);
        if (new_items == NULL) return;
        list->items = new_items;
    }
    
    list->items[list->count++] = user;
}

User* user_list_find_by_email(UserList *list, const char *email) {
    if (list == NULL || email == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].email, email) == 0) {
            return &list->items[i];
        }
    }
    return NULL;
}

User* user_list_find_by_id(UserList *list, int user_id) {
    if (list == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].user_id == user_id) {
            return &list->items[i];
        }
    }
    return NULL;
}

void user_list_free(UserList *list) {
    if (list == NULL) return;
    if (list->items != NULL) {
        free(list->items);
    }
    free(list);
}

// ============================================================================
// APPLICATION LIST IMPLEMENTATION
// ============================================================================

ApplicationList* app_list_create() {
    ApplicationList *list = (ApplicationList *)malloc(sizeof(ApplicationList));
    if (list == NULL) return NULL;
    
    list->capacity = 100;
    list->count = 0;
    list->items = (AdoptionApplication *)malloc(sizeof(AdoptionApplication) * list->capacity);
    
    if (list->items == NULL) {
        free(list);
        return NULL;
    }
    return list;
}

void app_list_add(ApplicationList *list, AdoptionApplication app) {
    if (list == NULL) return;
    
    if (list->count >= list->capacity) {
        list->capacity *= 2;
        AdoptionApplication *new_items = (AdoptionApplication *)realloc(list->items, sizeof(AdoptionApplication) * list->capacity);
        if (new_items == NULL) return;
        list->items = new_items;
    }
    
    list->items[list->count++] = app;
}

AdoptionApplication* app_list_find_by_id(ApplicationList *list, int app_id) {
    if (list == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].application_id == app_id) {
            return &list->items[i];
        }
    }
    return NULL;
}

void app_list_free(ApplicationList *list) {
    if (list == NULL) return;
    if (list->items != NULL) {
        free(list->items);
    }
    free(list);
}

// ============================================================================
// APPLICATION QUEUE IMPLEMENTATION
// ============================================================================

ApplicationQueue* queue_create() {
    ApplicationQueue *queue = (ApplicationQueue *)malloc(sizeof(ApplicationQueue));
    if (queue == NULL) return NULL;
    
    queue->front = NULL;
    queue->rear = NULL;
    queue->count = 0;
    return queue;
}

void queue_enqueue(ApplicationQueue *queue, AdoptionApplication app) {
    if (queue == NULL) return;
    
    ApplicationQueueNode *new_node = (ApplicationQueueNode *)malloc(sizeof(ApplicationQueueNode));
    if (new_node == NULL) return;
    
    new_node->data = app;
    new_node->next = NULL;
    
    if (queue->rear == NULL) {
        queue->front = new_node;
        queue->rear = new_node;
    } else {
        queue->rear->next = new_node;
        queue->rear = new_node;
    }
    queue->count++;
}

AdoptionApplication* queue_dequeue(ApplicationQueue *queue) {
    if (queue == NULL || queue->front == NULL) return NULL;
    
    ApplicationQueueNode *temp = queue->front;
    AdoptionApplication *app = (AdoptionApplication *)malloc(sizeof(AdoptionApplication));
    
    *app = temp->data;
    queue->front = queue->front->next;
    
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    
    free(temp);
    queue->count--;
    return app;
}

void queue_free(ApplicationQueue *queue) {
    if (queue == NULL) return;
    
    ApplicationQueueNode *current = queue->front;
    while (current != NULL) {
        ApplicationQueueNode *temp = current;
        current = current->next;
        free(temp);
    }
    free(queue);
}

// ============================================================================
// USER HASH TABLE IMPLEMENTATION
// ============================================================================

// Simple hash function using djb2 algorithm
static unsigned int hash_function(const char *str) {
    unsigned int hash = 5381;
    int c;
    
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    
    return hash % HASH_TABLE_SIZE;
}

UserHashTable* hash_table_create() {
    UserHashTable *table = (UserHashTable *)malloc(sizeof(UserHashTable));
    if (table == NULL) return NULL;
    
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        table->entries[i].is_used = 0;
    }
    return table;
}

void hash_table_insert(UserHashTable *table, User user) {
    if (table == NULL) return;
    
    unsigned int index = hash_function(user.email);
    
    // Linear probing for collision resolution
    while (table->entries[index].is_used) {
        index = (index + 1) % HASH_TABLE_SIZE;
    }
    
    table->entries[index].user = user;
    table->entries[index].is_used = 1;
}

User* hash_table_lookup(UserHashTable *table, const char *email) {
    if (table == NULL || email == NULL) return NULL;
    
    unsigned int index = hash_function(email);
    
    // Linear probing lookup
    while (table->entries[index].is_used) {
        if (strcmp(table->entries[index].user.email, email) == 0) {
            return &table->entries[index].user;
        }
        index = (index + 1) % HASH_TABLE_SIZE;
    }
    
    return NULL;
}

void hash_table_free(UserHashTable *table) {
    if (table == NULL) return;
    free(table);
}
