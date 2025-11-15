# Paw Paradise Pet Adoption - Backend Documentation

## Overview

This is a comprehensive C backend for the Paw Paradise pet adoption system. It uses modular design with separate modules for data structures, pet management, user management, and adoption applications.

## Architecture

### Module Structure

```
backend/
├── data_structures.h      # Core data structure definitions
├── data_structures.c      # Data structure implementations
├── pet_manager.h          # Pet CRUD operations
├── pet_manager.c          # Pet management implementation
├── user_manager.h         # User authentication & registration
├── user_manager.c         # User management implementation
├── application_manager.h  # Adoption application handling
├── application_manager.c  # Application management implementation
├── utils.h                # Utility functions (JSON, validation, etc.)
├── utils.c                # Utility implementation
├── main.c                 # Main program with API endpoints
└── Makefile               # Build configuration
```

## Data Structures

### 1. Pet Structure
```c
typedef struct {
    int pet_id;              // Unique identifier
    char name[100];
    char type[50];           // Dog, Cat, Bird, Other
    char breed[100];
    int age_years;
    int age_months;
    char gender[20];         // Male, Female
    char location[100];      // Shelter/Foster home location
    char image_url[300];
    int is_adopted;          // 0 = Available, 1 = Adopted
    time_t created_at;
    time_t updated_at;
} Pet;
```

### 2. User Structure
```c
typedef struct {
    int user_id;
    char name[100];
    char email[150];
    char phone[20];
    char password_hash[100];
    char address[200];
    char residence_type[50]; // House, Apartment, etc.
    int is_active;
    time_t created_at;
    time_t last_login;
} User;
```

### 3. AdminUser Structure
```c
typedef struct {
    int admin_id;
    char name[100];
    char email[150];
    char password_hash[100];
    int role;                // 0 = Regular Admin, 1 = Super Admin
    int is_active;
    time_t created_at;
    time_t last_login;
} AdminUser;
```

### 4. AdoptionApplication Structure
```c
typedef struct {
    int application_id;
    int user_id;
    int pet_id;
    char user_name[100];
    char user_email[150];
    char user_phone[20];
    char user_address[200];
    char residence_type[50];
    int pet_ownership;       // 0 = First time, 1 = Experienced
    char pet_care_plan[500];
    int status;              // 0 = Pending, 1 = Approved, 2 = Rejected, 3 = Completed
    time_t submitted_at;
    time_t updated_at;
    char status_notes[300];
} AdoptionApplication;
```

## Core Modules

### 1. data_structures.c/h
Implements dynamic arrays and other collection structures:
- **PetList** - Dynamic array for pets with add, find, remove operations
- **UserList** - Dynamic array for users with auto-resizing
- **ApplicationList** - Dynamic array for adoption applications
- **ApplicationQueue** - Queue data structure for processing applications (FIFO)
- **UserHashTable** - Hash table for O(1) email lookups

**Key Functions:**
- `pet_list_create()` - Initialize pet list
- `user_list_add()` - Add user to list
- `app_list_find_by_id()` - Find application by ID
- `queue_enqueue()` - Add to queue
- `hash_table_insert()` - Insert user into hash table

### 2. pet_manager.c/h
Manages all pet-related operations:

**Functions:**
- `pet_add_new()` - Add new pet to system
- `pet_get_by_id()` - Retrieve pet by ID
- `pet_get_by_name()` - Search pet by name
- `pet_delete()` - Remove pet from system
- `pet_mark_adopted()` - Mark pet as adopted
- `pet_load_from_file()` - Load pets from persistent storage
- `pet_save_to_file()` - Save pets to disk
- `pet_get_available()` - Filter available pets
- `pet_filter_by_type()` - Filter by pet type
- `pet_filter_by_breed()` - Filter by breed

**File Storage:** `data/pets.dat` (Binary format)

### 3. user_manager.c/h
Handles user registration, authentication, and profiles:

**User Functions:**
- `user_register()` - Register new user with validation
- `user_login()` - Authenticate user
- `user_get_by_email()` - Find user by email
- `user_update_profile()` - Update user information
- `user_load_from_file()` - Load from persistent storage
- `user_save_to_file()` - Save to disk

**Admin Functions:**
- `admin_register()` - Register admin user
- `admin_login()` - Authenticate admin
- `admin_get_by_email()` - Find admin by email

**Security:**
- `hash_password()` - Hash password using simple algorithm
- `verify_password()` - Verify plaintext against hash
- Email format validation
- Duplicate email checking

**File Storage:**
- `data/users.dat` - Regular users
- `data/admins.dat` - Admin users

### 4. application_manager.c/h
Manages adoption applications:

**Functions:**
- `application_submit()` - Submit new adoption application
- `application_get_by_id()` - Find application by ID
- `application_get_by_user()` - Get all apps for user
- `application_get_by_pet()` - Get all apps for pet
- `application_get_by_status()` - Filter by status
- `application_update_status()` - Update application status
- `application_delete()` - Remove application
- `application_load_from_file()` - Load from storage
- `application_save_to_file()` - Save to storage

**Status Codes:**
- 0 = Pending
- 1 = Approved
- 2 = Rejected
- 3 = Completed

**File Storage:** `data/applications.dat`

### 5. utils.c/h
Utility functions for various operations:

**JSON Generation:**
- `pet_to_json()` - Convert pet to JSON
- `user_to_json()` - Convert user to JSON
- `application_to_json()` - Convert application to JSON
- `pet_list_to_json()` - Convert pet array to JSON
- `application_list_to_json()` - Convert application array to JSON

**Validation:**
- `is_valid_email()` - Email format validation
- `is_strong_password()` - Password strength checking
- `trim_whitespace()` - String trimming

**Time Utilities:**
- `time_to_string()` - Convert timestamp to readable format
- `string_to_time()` - Parse time string to timestamp

**File Operations:**
- `create_directory_if_not_exists()` - Create data directory
- `file_exists()` - Check if file exists

**Debugging:**
- `print_pet()` - Display pet information
- `print_user()` - Display user information
- `print_application()` - Display application information

## API Endpoints

The main.c file implements the following API endpoints (currently via CLI, easily adaptable to HTTP):

### Pet Management
```
GET /api/pets              - List all pets
GET /api/pets/available    - Get available pets
POST /api/pets             - Add new pet
DELETE /api/pets/{id}      - Delete pet
```

### User Management
```
POST /api/users/register   - Register new user
POST /api/users/login      - Authenticate user
GET /api/users/{id}        - Get user profile
PUT /api/users/{id}        - Update user profile
```

### Admin Management
```
POST /api/admin/register   - Register admin
POST /api/admin/login      - Authenticate admin
```

### Applications
```
POST /api/applications     - Submit adoption application
GET /api/applications      - List all applications
PUT /api/applications/{id} - Update application status
```

### Dashboard
```
GET /api/stats             - Get system statistics
```

## Building the Project

### Prerequisites
- GCC compiler (gcc)
- Make utility
- Standard C library

### Build Commands
```bash
# Build the project
make

# Run the program
make run

# Debug build
make debug

# Clean build artifacts
make clean

# Show help
make help
```

### Windows Build (MinGW)
```bash
# Install MinGW and make
gcc -Wall -Wextra -std=c99 -o paw_paradise.exe *.c

# Or use:
mingw32-make
```

## File I/O and Persistence

All data is persisted to binary files in the `data/` directory:

- **data/pets.dat** - Pet records (binary format)
- **data/users.dat** - User accounts
- **data/admins.dat** - Administrator accounts
- **data/applications.dat** - Adoption applications

### Loading Data
On startup, the system automatically loads all data from these files using:
- `pet_load_from_file()`
- `user_load_from_file()`
- `admin_load_from_file()`
- `application_load_from_file()`

### Saving Data
On shutdown (or manual call), data is written to files using:
- `pet_save_to_file()`
- `user_save_to_file()`
- `admin_save_to_file()`
- `application_save_to_file()`

## Example Usage

### Adding a Pet
```c
pet_id = pet_add_new(pets, "Leo", "Dog", "Golden Retriever", 2, 0, 
                     "Male", "Shelter A", "https://example.com/leo.jpg");
```

### Registering a User
```c
user_id = user_register(users, "John Doe", "john@example.com", "555-1234",
                        "password123", "123 Main St", "House");
```

### Submitting an Application
```c
app_id = application_submit(applications, user_id, pet_id, "John Doe",
                           "john@example.com", "555-1234", "123 Main St",
                           "House", 0, "I will provide a loving home...");
```

### Logging In
```c
User *user = user_login(users, "john@example.com", "password123");
if (user != NULL) {
    printf("Login successful! User ID: %d\n", user->user_id);
}
```

## Memory Management

The system uses dynamic memory allocation:
- Arrays are automatically resized when full (capacity doubled)
- All allocated memory is properly freed on shutdown
- No memory leaks with proper error handling

**Important:** Always call `cleanup_system()` before exit to save data and free memory.

## Error Handling

Functions return error codes:
- **> 0** - Success (often returns created ID)
- **-1** - Invalid parameters or operation failed
- **-2** - Duplicate email/already exists
- **-3** - Invalid format
- **-4** - Weak password
- **-5 to -8** - Various not found errors

Use `get_error_message()` to get human-readable error descriptions.

## Security Considerations

⚠️ **Important:** This is a demo implementation. For production:

1. **Password Hashing** - Use bcrypt or Argon2 instead of the simple hash
2. **Input Validation** - Add more comprehensive input sanitization
3. **SQL Injection** - If using database, use prepared statements
4. **Authentication** - Implement JWT tokens or session management
5. **HTTPS** - Use SSL/TLS for HTTP communication
6. **Rate Limiting** - Implement request rate limiting
7. **Access Control** - Add role-based access control (RBAC)

## Extending the System

### Adding a New Feature
1. Create new `.h` header file with function declarations
2. Implement in corresponding `.c` file
3. Include header in `main.c`
4. Add API endpoint in `main.c`
5. Update Makefile if needed

### Integrating with HTTP Server
To integrate with a web server:
1. Use a library like `libhttp` or `mongoose`
2. Create HTTP handler functions
3. Parse incoming requests
4. Call backend functions
5. Return JSON responses

Example library: `tiny_web_server`, `libmicrohttpd`, or embedded HTTP server

## Testing

### Running the Interactive Menu
The program provides an interactive menu for testing:
1. Build: `make`
2. Run: `make run`
3. Select options from the menu
4. Data is automatically saved on exit

### Sample Test Workflow
1. Add Pet (Option 1)
2. Register User (Option 4)
3. Login User (Option 5)
4. Submit Application (Option 6)
5. View Applications (Option 7)
6. Update Application Status (Option 12)

## Limitations & Future Improvements

### Current Limitations
- No HTTP server integration (CLI only)
- Simple password hashing
- No database (binary file storage)
- Single-threaded
- Limited error recovery

### Future Enhancements
1. HTTP REST API using `libmicrohttpd`
2. SQLite database integration
3. JWT authentication tokens
4. Multi-threading for concurrent requests
5. Email notifications
6. Advanced search and filtering
7. Transaction support
8. Backup and restore functionality
9. User profile pictures
10. Pet adoption history

## Troubleshooting

### Build Issues
```bash
# If compilation fails:
# 1. Check gcc is installed: gcc --version
# 2. Clear previous builds: make clean
# 3. Rebuild: make

# On Windows with MinGW:
# Set PATH to include MinGW/bin
```

### Runtime Issues
```bash
# Data not persisting:
# - Check data/ directory exists
# - Check file permissions
# - Run cleanup_system() before exit

# Memory issues:
# - Check for NULL pointers
# - Verify list capacity management
# - Use valgrind for leak detection: valgrind ./paw_paradise
```

## License

This educational implementation is provided as-is for learning purposes.

---

**For Integration with Frontend:** See the included HTML files for the web interface. This backend can serve as a REST API for those frontend components.
