# Data Structures Used - Detailed Guide

## Overview

This document explains all the data structures and algorithms used in the Paw Paradise backend.

## 1. Dynamic Arrays (Vector)

### Concept
A growable array that starts with a fixed capacity and doubles in size when full.

### Implementation
```c
typedef struct {
    Pet *items;      // Pointer to array of items
    int count;       // Number of items currently stored
    int capacity;    // Total space allocated
} PetList;
```

### Operations

#### Create
```c
PetList* list = pet_list_create();
// Allocates: capacity=100, count=0
// Memory: 100 * sizeof(Pet) bytes
```

#### Add
```c
void pet_list_add(PetList *list, Pet pet) {
    if (list->count >= list->capacity) {
        // Resize: capacity *= 2
        // Reallocate memory
    }
    list->items[list->count++] = pet;
}
```

**Time Complexity:** O(1) amortized
**Space Complexity:** O(n)

#### Search
```c
Pet* pet_list_find_by_id(PetList *list, int pet_id) {
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].pet_id == pet_id) {
            return &list->items[i];
        }
    }
    return NULL;
}
```

**Time Complexity:** O(n)
**Space Complexity:** O(1)

#### Remove
```c
void pet_list_remove(PetList *list, int pet_id) {
    // Find index of item
    // Shift remaining items left
    // Decrement count
}
```

**Time Complexity:** O(n)
**Space Complexity:** O(1)

### Use Cases
- **PetList** - Store all pets
- **UserList** - Store all users
- **ApplicationList** - Store all applications

### Advantages
✓ Fast random access: O(1)
✓ Cache-friendly (contiguous memory)
✓ No extra overhead per item

### Disadvantages
✗ Removal is O(n) (need to shift items)
✗ Memory waste when capacity >> count

---

## 2. Linked List (Queue)

### Concept
A chain of nodes where each node points to the next. Used for queue to maintain FIFO order.

### Implementation
```c
typedef struct ApplicationQueueNode {
    AdoptionApplication data;  // Actual data
    struct ApplicationQueueNode *next;  // Pointer to next node
} ApplicationQueueNode;

typedef struct {
    ApplicationQueueNode *front;  // First node
    ApplicationQueueNode *rear;   // Last node
    int count;
} ApplicationQueue;
```

### Visual Representation
```
Queue: [App1] → [App2] → [App3] → NULL
        ↑                  ↑
       front              rear
```

### Operations

#### Enqueue (Add to rear)
```c
void queue_enqueue(ApplicationQueue *queue, AdoptionApplication app) {
    ApplicationQueueNode *new = malloc(sizeof(ApplicationQueueNode));
    new->data = app;
    new->next = NULL;
    
    if (queue->rear == NULL) {
        queue->front = new;
    } else {
        queue->rear->next = new;
    }
    queue->rear = new;
    queue->count++;
}
```

**Time Complexity:** O(1)
**Space Complexity:** O(1)

#### Dequeue (Remove from front)
```c
AdoptionApplication* queue_dequeue(ApplicationQueue *queue) {
    if (queue->front == NULL) return NULL;
    
    ApplicationQueueNode *temp = queue->front;
    AdoptionApplication *app = malloc(sizeof(AdoptionApplication));
    *app = temp->data;
    
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    
    free(temp);
    queue->count--;
    return app;
}
```

**Time Complexity:** O(1)
**Space Complexity:** O(1)

### Use Case
**ApplicationQueue** - Process applications in order (FIFO)

### Advantages
✓ Efficient insertion/deletion at ends: O(1)
✓ No wasted memory allocation
✓ Natural FIFO ordering

### Disadvantages
✗ No random access (must traverse)
✗ Extra memory for pointers
✗ Cache unfriendly (scattered memory)

---

## 3. Hash Table

### Concept
Maps keys to values using a hash function. Provides O(1) average lookup.

### Implementation
```c
#define HASH_TABLE_SIZE 101

typedef struct {
    User user;
    int is_used;
} HashEntry;

typedef struct {
    HashEntry entries[HASH_TABLE_SIZE];
} UserHashTable;
```

### Hash Function
```c
unsigned int hash_function(const char *str) {
    unsigned int hash = 5381;  // djb2 algorithm
    int c;
    
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c
    }
    
    return hash % HASH_TABLE_SIZE;
}
```

### Visual Representation
```
Hash Table (size = 7):

Index  Entry
0      [NULL]
1      [user@email.com]
2      [NULL]
3      [john@email.com] → [jane@email.com] (collision)
4      [NULL]
5      [bob@email.com]
6      [NULL]
```

### Operations

#### Insert
```c
void hash_table_insert(UserHashTable *table, User user) {
    unsigned int index = hash_function(user.email);
    
    // Linear probing for collision resolution
    while (table->entries[index].is_used) {
        index = (index + 1) % HASH_TABLE_SIZE;
    }
    
    table->entries[index].user = user;
    table->entries[index].is_used = 1;
}
```

**Time Complexity:** O(1) average, O(n) worst case

#### Lookup
```c
User* hash_table_lookup(UserHashTable *table, const char *email) {
    unsigned int index = hash_function(email);
    
    while (table->entries[index].is_used) {
        if (strcmp(table->entries[index].user.email, email) == 0) {
            return &table->entries[index].user;
        }
        index = (index + 1) % HASH_TABLE_SIZE;
    }
    
    return NULL;
}
```

**Time Complexity:** O(1) average, O(n) worst case

### Use Case
**UserHashTable** - Fast email lookup for user verification

### Advantages
✓ Very fast lookup: O(1) average
✓ Good for exact match queries

### Disadvantages
✗ Bad for range queries
✗ Requires good hash function
✗ Collision handling overhead
✗ Fixed size table

---

## 4. Binary File Storage

### Concept
Serialize structures directly to disk for persistence.

### Implementation
```c
int pet_save_to_file(PetList *list) {
    FILE *file = fopen(PET_DATA_FILE, "wb");
    
    for (int i = 0; i < list->count; i++) {
        fwrite(&list->items[i], sizeof(Pet), 1, file);
    }
    
    fclose(file);
    return list->count;
}
```

### File Format
```
[Pet 1: 512 bytes] | [Pet 2: 512 bytes] | [Pet 3: 512 bytes] | ...
```

### Advantages
✓ Fast I/O (binary format)
✓ Simple implementation
✓ Compact storage

### Disadvantages
✗ Not human-readable
✗ No built-in query capabilities
✗ Entire file must be loaded into memory
✗ No transaction support

---

## Complexity Analysis Table

| Operation | Data Structure | Time | Space |
|-----------|---|------|-------|
| Add Pet | Dynamic Array | O(1)* | O(n) |
| Find by ID | Dynamic Array | O(n) | O(1) |
| Delete Pet | Dynamic Array | O(n) | O(1) |
| Find by Email | Hash Table | O(1)* | O(n) |
| Process App (FIFO) | Queue | O(1) | O(n) |
| Load from File | File I/O | O(n) | O(n) |
| Save to File | File I/O | O(n) | O(1) |

*Amortized/Average case

---

## Memory Layout Example

### Pet List in Memory
```
Address   Content
0x1000    count = 3
0x1004    capacity = 100
0x1008    items[0] → 0x2000
           │
           ├─→ pet_id: 1
           ├─→ name: "Leo"
           ├─→ type: "Dog"
           └─→ ...
           
0x2200    items[1] → (next pet)
0x2400    items[2] → (next pet)
...
0x4000    items[99] → (unused space)
```

### User Hash Table in Memory
```
Address   Content
0x1000    entries[0] (unused)
0x1100    entries[1] (john@example.com)
0x1200    entries[2] (unused)
0x1300    entries[3] (jane@example.com)
           │
           ├─→ user_id: 5
           ├─→ name: "Jane"
           └─→ ...
...
0x1500    entries[100] (unused)
```

---

## Algorithm Examples

### Filtering Available Pets
```c
Pet** pet_get_available(PetList *list, int *count) {
    // Linear scan to find all items matching criteria
    Pet **results = malloc(...);
    
    *count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].is_adopted == 0) {
            results[*count++] = &list->items[i];
        }
    }
    
    return results;
}
```
**Time Complexity:** O(n)
**Space Complexity:** O(k) where k = number of results

### Finding User by Email (Linear)
```c
User* user_list_find_by_email(UserList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].email, email) == 0) {
            return &list->items[i];
        }
    }
    return NULL;
}
```
**Time Complexity:** O(n)

### Finding User by Email (Hash Table - Optimized)
```c
User* hash_table_lookup(UserHashTable *table, const char *email) {
    unsigned int index = hash_function(email);
    while (table->entries[index].is_used) {
        if (strcmp(table->entries[index].user.email, email) == 0) {
            return &table->entries[index].user;
        }
        index = (index + 1) % HASH_TABLE_SIZE;
    }
    return NULL;
}
```
**Time Complexity:** O(1) average

---

## Scalability Considerations

### Current Implementation (Good for small/medium data)
- ✓ All data in memory
- ✓ Simple persistence
- ✓ Fast operations
- ✗ Limited by RAM
- ✗ No concurrent access

### For Production (Improvements needed)
1. **Database**: Use SQLite for better querying
2. **Indexing**: Add B-tree indices for faster searches
3. **Pagination**: Don't load all data at once
4. **Caching**: Cache frequently accessed items
5. **Concurrency**: Add thread-safety with locks
6. **Compression**: Compress data files
7. **Partitioning**: Split data by date/status

---

## Choosing the Right Data Structure

| Use Case | Best Structure | Reason |
|----------|---|---------|
| Store all items | Dynamic Array | Fast access, simple |
| FIFO processing | Queue | Natural ordering |
| Fast lookups | Hash Table | O(1) average |
| Range queries | Sorted Array/Tree | Efficient scanning |
| Persistence | Binary Files | Fast I/O |
| Large data | Database | Scalable |

---

This guide provides the foundation for understanding and extending the data structures in the Paw Paradise backend.
