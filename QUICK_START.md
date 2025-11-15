# Paw Paradise Backend - Quick Start Guide

## Installation & Setup

### Prerequisites
- **Windows**: MinGW (GCC compiler)
- **Linux/Mac**: gcc, make
- Basic familiarity with C programming

### Step 1: Download & Navigate
```bash
cd "c:\Users\adity\OneDrive\Desktop\Pet adoption\backend"
```

### Step 2: Build the Project

#### On Windows:
```bash
# Option 1: Using the provided batch script (easiest)
build.bat

# Option 2: Using MinGW directly
gcc -Wall -Wextra -std=c99 -o paw_paradise.exe *.c -lm

# Option 3: Using make (if installed)
mingw32-make
```

#### On Linux/Mac:
```bash
# Option 1: Using the provided shell script
chmod +x build.sh
./build.sh

# Option 2: Using make
make

# Option 3: Compile manually
gcc -Wall -Wextra -std=c99 -o paw_paradise *.c -lm
```

### Step 3: Run the Program

#### Windows:
```bash
paw_paradise.exe
```

#### Linux/Mac:
```bash
./paw_paradise
```

## First Run

On startup, the program will:
1. Create a `data/` directory for storing data
2. Load existing data from files (if available)
3. Add 3 sample pets for demonstration
4. Display an interactive menu

## Main Menu Options

```
1. Add Pet                      - Add a new pet to the system
2. View All Pets                - List all pets
3. View Available Pets          - List only available (not adopted) pets
4. Register User                - Create a new user account
5. Login User                   - Authenticate a user
6. Submit Adoption Application  - Apply to adopt a pet
7. View All Applications        - List all adoption applications
8. Register Admin               - Create admin account (demo)
9. Login Admin                  - Authenticate admin (demo)
10. View Dashboard Stats        - View system statistics
11. Delete Pet                  - Remove a pet from system
12. Update Application Status   - Change application status (admin)
0. Exit                         - Save and close program
```

## Sample Workflow

### 1. Adding a Pet (As Admin would do)
```
Menu Option: 1
Enter pet name: Buddy
[System adds sample pet automatically on startup]
```

### 2. Register a User
```
Menu Option: 4
Enter name: John Smith
Enter email: john@example.com
Enter password: MyPassword123
[User registered successfully]
```

### 3. Login
```
Menu Option: 5
Enter email: john@example.com
Enter password: MyPassword123
[Login successful]
```

### 4. Submit Application
```
Menu Option: 6
Enter user ID: 1
Enter pet ID: 1
Enter applicant name: John Smith
Enter email: john@example.com
Enter care plan: I will give Buddy lots of love and attention...
[Application submitted]
```

### 5. View Applications (As Admin)
```
Menu Option: 7
[Displays all submitted applications in JSON format]
```

### 6. Update Application Status
```
Menu Option: 12
Enter application ID: 1
Enter new status: 1 (1=Approved, 0=Pending, 2=Rejected)
Enter notes: Approved! Contact shelter to finalize.
[Status updated]
```

## File Structure

After running, you'll have:
```
backend/
├── *.c, *.h          (Source files)
├── paw_paradise      (Compiled executable - Linux/Mac)
├── paw_paradise.exe  (Compiled executable - Windows)
├── data/
│   ├── pets.dat      (Pet data - binary)
│   ├── users.dat     (User data - binary)
│   ├── admins.dat    (Admin data - binary)
│   └── applications.dat  (Application data - binary)
└── *.o              (Object files - can be deleted)
```

## Data Persistence

- **Automatic Save**: Data is automatically saved to disk when you exit (Option 0)
- **Automatic Load**: Data is automatically loaded from disk on startup
- **Data Format**: Binary files for efficiency
- **Location**: All data is stored in the `data/` subdirectory

## Testing the System

### Quick Test (5 minutes)
```
1. Run the program: paw_paradise.exe
2. View All Pets (Option 2) - See 3 sample pets
3. Register User (Option 4) - Create account
4. Login (Option 5) - Test authentication
5. Exit (Option 0)
```

### Full Test (15 minutes)
```
1. Add Pet (Option 1)
2. Register User (Option 4)
3. Login (Option 5)
4. Submit Application (Option 6)
5. View Applications (Option 7)
6. Register Admin (Option 8)
7. Update Application Status (Option 12)
8. View Dashboard Stats (Option 10)
9. Exit (Option 0)
```

## Common Issues & Solutions

### Issue: "gcc not found" or "command not recognized"
**Solution:**
- **Windows**: Install MinGW from https://www.mingw-w64.org/
- **Linux**: `sudo apt-get install build-essential` (Ubuntu/Debian)
- **Mac**: `brew install gcc`

### Issue: Compilation errors with "undefined reference"
**Solution:**
```bash
# Make sure all source files are in the same directory
# Recompile: 
gcc -Wall -Wextra -std=c99 -o paw_paradise *.c -lm
#                                                  ^^^ Don't forget -lm flag
```

### Issue: Data not saving
**Solution:**
- Ensure `data/` directory exists and is writable
- Make sure you select Option 0 (Exit) to save properly
- Check file permissions on the data directory

### Issue: Application crashes
**Solution:**
- Run in debug mode to see errors
- Check that you're entering valid data
- Verify the `data/` directory exists

## Code Architecture

```
Main Program (main.c)
    ↓
API Layer (main.c functions)
    ↓
Business Logic Modules:
  ├── pet_manager.c (Pet CRUD)
  ├── user_manager.c (Auth & Users)
  ├── application_manager.c (Applications)
  ├── utils.c (JSON, validation, helpers)
  └── data_structures.c (Collections)
    ↓
Data Layer (File I/O)
    ↓
Persistent Storage (data/*.dat)
```

## Advanced: Integrating with Web Server

To use this backend with a web server:

1. **Add HTTP Library**: `libmicrohttpd` or similar
2. **Create Request Handlers**: Wrap API functions in HTTP handlers
3. **Parse JSON Input**: Use a JSON library
4. **Return JSON Output**: Use the existing `pet_to_json()` functions
5. **Add Authentication**: Implement JWT tokens
6. **Error Handling**: Map error codes to HTTP status codes

Example handler structure:
```c
void http_handler(struct MHD_Connection *connection, const char *url) {
    if (strcmp(url, "/api/pets") == 0) {
        api_get_pets();
        // Return JSON response
    } else if (strcmp(url, "/api/users/register") == 0) {
        // Parse JSON body
        // Call api_register_user()
        // Return JSON response
    }
}
```

## Next Steps

1. **Explore the Code**: Read through the `.h` files to understand data structures
2. **Study the Modules**: Each `.c` file has clear comments
3. **Extend Features**: Add new functions in the appropriate module
4. **Integration**: Connect to a web framework when ready
5. **Database**: Consider migrating from binary files to SQLite

## Documentation Files

- **README.md** - Comprehensive documentation
- **API_SPECIFICATION.md** - Detailed API endpoints
- **This file** - Quick start guide

## Support

For questions or issues:
1. Check README.md for detailed explanations
2. Review API_SPECIFICATION.md for endpoint details
3. Read function comments in the source code
4. Test with the interactive menu first

## License

Educational implementation provided as-is.

---

**Happy adopting! 🐾**
