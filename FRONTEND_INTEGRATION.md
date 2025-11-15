# Frontend-Backend Integration Guide

## Overview
This guide explains how to connect your HTML frontend to the C backend HTTP server running on port 5500.

---

## Quick Start

### 1. Start the Backend Server
```bash
cd backend
build_http_server.bat
# Server will start and display: "Server listening on port 5500"
```

### 2. Include the API Integration Script
Add this to your HTML files (after the closing `</body>` tag or in your `<head>`):

```html
<script src="backend/api-integration.js"></script>
```

### 3. Update API Calls
Replace your existing API calls with the new functions provided in `api-integration.js`.

---

## API Functions Reference

### Getting Started with API Calls

The main function is `makeAPIRequest()`:

```javascript
// Basic syntax
const response = await makeAPIRequest('/endpoint', 'METHOD', dataObject);

// Response format
{
    status: 200,  // HTTP status code
    data: {
        success: true,
        message: "Success message",
        data: { ... }  // Actual response data
    }
}
```

---

## Available API Functions

### Pet Functions

#### Get All Pets
```javascript
const response = await getPets();
// Returns: Array of all pets in system
```

#### Get Available Pets (not adopted)
```javascript
const response = await getAvailablePets();
// Returns: Array of available pets
```

#### Add New Pet (Admin only)
```javascript
const response = await addPet({
    name: "Leo",
    type: "Dog",
    breed: "Golden Retriever",
    age_years: 2,
    age_months: 0,
    gender: "Male",
    location: "Shelter A",
    image_url: "https://example.com/leo.jpg"
});
```

#### Delete Pet (Admin only)
```javascript
const response = await deletePet(petId);
```

---

### User Functions

#### Register New User
```javascript
const response = await registerUser({
    name: "John Doe",
    email: "john@example.com",
    phone: "555-1234",
    password: "SecurePass123!",
    address: "123 Main St",
    residence_type: "House"  // "House", "Apartment", etc.
});
```

#### Login User
```javascript
const response = await loginUser("email@example.com", "password");

// On success, user info is automatically stored in localStorage:
// - user_id
// - user_email
// - user_token
```

---

### Adoption Application Functions

#### Submit Adoption Application
```javascript
const response = await submitAdoptionApplication({
    user_id: 1,
    pet_id: 1,
    user_name: "John Doe",
    user_email: "john@example.com",
    user_phone: "555-1234",
    user_address: "123 Main St",
    residence_type: "House",
    pet_ownership: 0,  // 0=No, 1=Yes
    pet_care_plan: "I will provide..."
});
```

#### Get All Applications (Admin only)
```javascript
const response = await getApplications();
// Returns: Array of all applications
```

#### Update Application Status (Admin only)
```javascript
const response = await updateApplicationStatus(appId, status, notes);
// status: 0=Pending, 1=Approved, 2=Rejected, 3=Completed
// notes: Optional admin notes
```

---

### Dashboard Functions

#### Get Dashboard Statistics
```javascript
const response = await getDashboardStats();
// Returns:
// {
//     total_pets: 15,
//     available_pets: 8,
//     total_users: 25,
//     pending_applications: 3,
//     approved_applications: 5
// }
```

---

## Complete Integration Examples

### Example 1: Add Pet Display to adopt.html

**HTML (in the container where you want pets displayed):**
```html
<div id="pet-list-grid" class="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-6">
    <!-- Pets will be loaded here by JavaScript -->
</div>
```

**JavaScript (in your script):**
```javascript
// Function will automatically load and display available pets
displayPets();
```

---

### Example 2: Add Login/Registration Form

**HTML (in login.html):**
```html
<form id="login-form" onsubmit="handleUserLogin(event)">
    <input type="email" id="login-email" placeholder="Email" required>
    <input type="password" id="login-password" placeholder="Password" required>
    <button type="submit">Login</button>
</form>

<form id="signup-form" style="display:none;" onsubmit="handleUserRegistration(event)">
    <input type="text" id="signup-name" placeholder="Full Name" required>
    <input type="email" id="signup-email" placeholder="Email" required>
    <input type="phone" id="signup-phone" placeholder="Phone">
    <input type="password" id="signup-password" placeholder="Password" required>
    <input type="text" id="signup-address" placeholder="Address">
    <select id="signup-residence">
        <option value="House">House</option>
        <option value="Apartment">Apartment</option>
        <option value="Condo">Condo</option>
    </select>
    <button type="submit">Register</button>
</form>
```

---

### Example 3: Add Adoption Application Form

**HTML (in form.html):**
```html
<form id="adoption-form" onsubmit="handleAdoptionSubmit(event)">
    <input type="text" id="name" placeholder="Your Name" required>
    <input type="email" id="email" placeholder="Your Email" required>
    <input type="phone" id="phone" placeholder="Your Phone" required>
    <input type="text" id="address" placeholder="Your Address" required>
    <select id="residenceType" required>
        <option value="House">House</option>
        <option value="Apartment">Apartment</option>
    </select>
    <select id="ownership" required>
        <option value="0">No prior pet ownership</option>
        <option value="1">I have owned pets before</option>
    </select>
    <textarea id="petCarePlan" placeholder="Describe your pet care plan" required></textarea>
    <button type="submit">Submit Application</button>
</form>
```

---

### Example 4: Admin Dashboard

**HTML (in admin_dashboard.html):**
```html
<div class="dashboard">
    <div class="stat-card">
        <h3>Total Pets</h3>
        <p id="total-pets">0</p>
    </div>
    <div class="stat-card">
        <h3>Available Pets</h3>
        <p id="available-pets">0</p>
    </div>
    <div class="stat-card">
        <h3>Total Users</h3>
        <p id="total-users">0</p>
    </div>
    <div class="stat-card">
        <h3>Pending Applications</h3>
        <p id="pending-apps">0</p>
    </div>
    <div class="stat-card">
        <h3>Approved Applications</h3>
        <p id="approved-apps">0</p>
    </div>
</div>
```

**JavaScript:**
```javascript
// Dashboard stats will load automatically on page load
// Stats refresh every 5 seconds
loadDashboardStats();
```

---

## Handling User Sessions

### Get Current User Info
```javascript
const user = getUserInfo();
console.log(user.user_id);      // User's ID
console.log(user.user_email);   // User's email
console.log(user.token);        // Auth token
```

### Logout User
```javascript
logout();  // Clears user data and redirects to login.html
```

---

## Error Handling

All API functions return responses with this structure:

```javascript
const response = await someAPIFunction();

if (response.data.success) {
    // Success - access data with response.data.data
    const data = response.data.data;
} else {
    // Error - message in response.data.message
    console.error(response.data.message);
}
```

### Using Modal for Error Messages
```javascript
const response = await registerUser(userData);

if (response.data.success) {
    showModal('Success', 'Account created!', false);
} else {
    showModal('Error', response.data.message, true);
}
```

---

## Troubleshooting

### Issue: "Failed to fetch" error
**Solution:** Make sure backend server is running:
```bash
cd backend
build_http_server.bat
```

### Issue: CORS errors
**Solution:** The server is configured with CORS headers. If errors persist:
1. Check console for exact error message
2. Verify endpoint path is correct
3. Ensure request method is correct (GET, POST, etc.)

### Issue: Login not working
**Solution:** Common causes:
1. User email doesn't exist - register first
2. Password is incorrect - check registration email/password
3. Backend not returning user_id - check backend logs

### Issue: Database appears empty
**Solution:** 
1. First time users - system auto-initializes with demo data
2. Check `backend/data/` folder exists
3. Restart backend server to reload data

---

## Customization

### Change Server Port
If you want to use a different port:

1. Edit `http_server.c` (line with `#define PORT 5500`)
2. Change to desired port (e.g., `#define PORT 3000`)
3. Recompile: `build_http_server.bat`
4. Update `api-integration.js` line: `const API_BASE_URL = 'http://localhost:5500/api';`

### Add New Endpoints
The backend supports these endpoints. To add more:

1. Edit `http_server.c` in the `handle_api_request()` function
2. Add new endpoint route
3. Implement handler function
4. Add corresponding function in `api-integration.js`
5. Recompile and test

---

## Response Examples

### Success Response (Get Pets)
```json
{
    "success": true,
    "message": "Pets retrieved successfully",
    "data": [
        {
            "pet_id": 1,
            "name": "Leo",
            "type": "Dog",
            "breed": "Golden Retriever",
            "age_years": 2,
            "age_months": 0,
            "gender": "Male",
            "location": "Shelter A",
            "image_url": "https://example.com/leo.jpg",
            "is_adopted": 0
        }
    ]
}
```

### Success Response (Register)
```json
{
    "success": true,
    "message": "User registered successfully",
    "data": {
        "user_id": 1,
        "email": "john@example.com",
        "token": "demo-token"
    }
}
```

### Error Response
```json
{
    "success": false,
    "message": "Invalid email format",
    "data": null
}
```

---

## Testing the Integration

### Test with cURL (Command Line)

Get all pets:
```bash
curl http://localhost:5500/api/pets
```

Register user:
```bash
curl -X POST http://localhost:5500/api/users/register \
  -H "Content-Type: application/json" \
  -d "{\"name\":\"John\",\"email\":\"john@test.com\",\"password\":\"Pass123!\"}"
```

Get dashboard stats:
```bash
curl http://localhost:5500/api/stats
```

### Test with Postman
1. Download Postman
2. Import these endpoints
3. Set base URL: `http://localhost:5500/api`
4. Create requests for each endpoint
5. Test with sample data

---

## Security Notes

⚠️ **IMPORTANT:**
- This system uses basic password hashing (demo-only)
- For production, implement:
  - bcrypt password hashing
  - JWT tokens with expiration
  - HTTPS/TLS encryption
  - Input validation on backend
  - Rate limiting

---

## Next Steps

1. ✅ Start backend server
2. ✅ Include `api-integration.js` in your HTML
3. ✅ Update form IDs to match your HTML
4. ✅ Test each function in browser console
5. ✅ Integrate into your pages
6. ✅ Test full workflow: Register → Login → Adopt

---

## Support

For issues or questions:
1. Check server logs in terminal
2. Open browser DevTools (F12) → Console
3. Check network tab for API responses
4. Refer to API_SPECIFICATION.md for endpoint details
