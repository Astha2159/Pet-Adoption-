# Paw Paradise Backend - API Specification

## API Overview

This document describes all API endpoints available in the Paw Paradise pet adoption system backend.

## Base URL
```
http://localhost:8080/api
```

## Response Format

All responses follow this JSON format:

### Success Response
```json
{
  "success": true,
  "message": "Operation successful",
  "data": {}
}
```

### Error Response
```json
{
  "success": false,
  "message": "Error description",
  "data": null
}
```

---

## PET ENDPOINTS

### GET /pets
Retrieve all pets in the system.

**Request:**
```bash
curl http://localhost:8080/api/pets
```

**Response:**
```json
{
  "success": true,
  "message": "Retrieved 3 pets",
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
      "is_adopted": 0,
      "created_at": 1700000000
    }
  ]
}
```

**Status Codes:**
- 200: OK
- 500: Server Error

---

### GET /pets/available
Retrieve only available (not adopted) pets.

**Request:**
```bash
curl http://localhost:8080/api/pets/available
```

**Response:**
```json
{
  "success": true,
  "message": "Retrieved 3 available pets",
  "data": [...]
}
```

---

### GET /pets/{petId}
Retrieve a specific pet by ID.

**Request:**
```bash
curl http://localhost:8080/api/pets/1
```

**Response:**
```json
{
  "success": true,
  "message": "Pet found",
  "data": {
    "pet_id": 1,
    "name": "Leo",
    ...
  }
}
```

**Status Codes:**
- 200: OK
- 404: Pet not found

---

### POST /pets
Add a new pet to the system. **[ADMIN ONLY]**

**Request:**
```bash
curl -X POST http://localhost:8080/api/pets \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer {admin_token}" \
  -d '{
    "name": "Buddy",
    "type": "Dog",
    "breed": "Labrador",
    "age_years": 2,
    "age_months": 6,
    "gender": "Male",
    "location": "Shelter A",
    "image_url": "https://example.com/buddy.jpg"
  }'
```

**Request Body:**
```json
{
  "name": "string (required)",
  "type": "string (Dog|Cat|Bird|Other)",
  "breed": "string (required)",
  "age_years": "integer (0-30)",
  "age_months": "integer (0-11)",
  "gender": "string (Male|Female)",
  "location": "string",
  "image_url": "string (URL)"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Pet added successfully",
  "data": {
    "pet_id": 4,
    "name": "Buddy",
    ...
  }
}
```

**Status Codes:**
- 201: Created
- 400: Bad Request
- 401: Unauthorized
- 500: Server Error

---

### DELETE /pets/{petId}
Delete a pet from the system. **[ADMIN ONLY]**

**Request:**
```bash
curl -X DELETE http://localhost:8080/api/pets/1 \
  -H "Authorization: Bearer {admin_token}"
```

**Response:**
```json
{
  "success": true,
  "message": "Pet deleted successfully",
  "data": null
}
```

**Status Codes:**
- 200: OK
- 401: Unauthorized
- 404: Pet not found

---

## USER ENDPOINTS

### POST /users/register
Register a new user account.

**Request:**
```bash
curl -X POST http://localhost:8080/api/users/register \
  -H "Content-Type: application/json" \
  -d '{
    "name": "John Doe",
    "email": "john@example.com",
    "phone": "555-1234",
    "password": "SecurePass123!",
    "address": "123 Main St",
    "residence_type": "House"
  }'
```

**Request Body:**
```json
{
  "name": "string (required)",
  "email": "string (required, valid email)",
  "phone": "string",
  "password": "string (required, min 8 chars)",
  "address": "string",
  "residence_type": "string (House|Apartment|Farm|etc)"
}
```

**Response:**
```json
{
  "success": true,
  "message": "User registered successfully",
  "data": {
    "user_id": 1,
    "name": "John Doe",
    "email": "john@example.com",
    "phone": "555-1234",
    "address": "123 Main St",
    "residence_type": "House",
    "is_active": 1,
    "created_at": 1700000000
  }
}
```

**Status Codes:**
- 201: Created
- 400: Invalid input
- 409: Email already registered
- 500: Server Error

---

### POST /users/login
Authenticate a user and receive access token.

**Request:**
```bash
curl -X POST http://localhost:8080/api/users/login \
  -H "Content-Type: application/json" \
  -d '{
    "email": "john@example.com",
    "password": "SecurePass123!"
  }'
```

**Request Body:**
```json
{
  "email": "string (required)",
  "password": "string (required)"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Login successful",
  "data": {
    "user_id": 1,
    "name": "John Doe",
    "email": "john@example.com",
    "token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...",
    "expires_in": 86400
  }
}
```

**Status Codes:**
- 200: OK
- 401: Invalid credentials
- 404: User not found
- 500: Server Error

---

### GET /users/{userId}
Get user profile information. **[AUTHENTICATED]**

**Request:**
```bash
curl http://localhost:8080/api/users/1 \
  -H "Authorization: Bearer {user_token}"
```

**Response:**
```json
{
  "success": true,
  "message": "User found",
  "data": {
    "user_id": 1,
    "name": "John Doe",
    "email": "john@example.com",
    ...
  }
}
```

---

### PUT /users/{userId}
Update user profile. **[AUTHENTICATED]**

**Request:**
```bash
curl -X PUT http://localhost:8080/api/users/1 \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer {user_token}" \
  -d '{
    "phone": "555-5678",
    "address": "456 Oak Ave"
  }'
```

**Request Body:**
```json
{
  "phone": "string",
  "address": "string",
  "residence_type": "string"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Profile updated successfully",
  "data": null
}
```

---

## ADMIN ENDPOINTS

### POST /admin/register
Register a new admin account. **[SUPER ADMIN ONLY]**

**Request:**
```bash
curl -X POST http://localhost:8080/api/admin/register \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer {super_admin_token}" \
  -d '{
    "name": "Admin User",
    "email": "admin@example.com",
    "password": "AdminPass123!",
    "role": 0
  }'
```

**Request Body:**
```json
{
  "name": "string (required)",
  "email": "string (required)",
  "password": "string (required)",
  "role": "integer (0=Admin, 1=SuperAdmin)"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Admin registered successfully",
  "data": null
}
```

---

### POST /admin/login
Authenticate an admin user.

**Request:**
```bash
curl -X POST http://localhost:8080/api/admin/login \
  -H "Content-Type: application/json" \
  -d '{
    "email": "admin@example.com",
    "password": "AdminPass123!"
  }'
```

**Response:**
```json
{
  "success": true,
  "message": "Admin login successful",
  "data": {
    "admin_id": 1,
    "name": "Admin User",
    "email": "admin@example.com",
    "role": 0,
    "token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...",
    "expires_in": 86400
  }
}
```

---

## ADOPTION APPLICATION ENDPOINTS

### POST /applications
Submit a new adoption application. **[AUTHENTICATED]**

**Request:**
```bash
curl -X POST http://localhost:8080/api/applications \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer {user_token}" \
  -d '{
    "user_id": 1,
    "pet_id": 1,
    "user_name": "John Doe",
    "user_email": "john@example.com",
    "user_phone": "555-1234",
    "user_address": "123 Main St",
    "residence_type": "House",
    "pet_ownership": 0,
    "pet_care_plan": "I will provide a loving home with lots of attention and proper care."
  }'
```

**Request Body:**
```json
{
  "user_id": "integer (required)",
  "pet_id": "integer (required)",
  "user_name": "string (required)",
  "user_email": "string (required)",
  "user_phone": "string",
  "user_address": "string (required)",
  "residence_type": "string (required)",
  "pet_ownership": "integer (0=First time, 1=Experienced)",
  "pet_care_plan": "string (required)"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Application submitted successfully",
  "data": {
    "application_id": 1,
    "user_id": 1,
    "pet_id": 1,
    "status": 0,
    "submitted_at": 1700000000,
    ...
  }
}
```

**Status Codes:**
- 201: Created
- 400: Bad Request
- 401: Unauthorized
- 500: Server Error

---

### GET /applications
Get all applications. **[ADMIN ONLY]**

**Request:**
```bash
curl http://localhost:8080/api/applications \
  -H "Authorization: Bearer {admin_token}"
```

**Response:**
```json
{
  "success": true,
  "message": "Retrieved 5 applications",
  "data": [
    {
      "application_id": 1,
      "user_id": 1,
      "pet_id": 1,
      "user_name": "John Doe",
      "status": 0,
      "submitted_at": 1700000000,
      ...
    }
  ]
}
```

---

### GET /applications/user/{userId}
Get applications for specific user. **[AUTHENTICATED]**

**Request:**
```bash
curl http://localhost:8080/api/applications/user/1 \
  -H "Authorization: Bearer {user_token}"
```

**Response:**
```json
{
  "success": true,
  "message": "Retrieved 2 applications",
  "data": [...]
}
```

---

### PUT /applications/{applicationId}/status
Update application status. **[ADMIN ONLY]**

**Request:**
```bash
curl -X PUT http://localhost:8080/api/applications/1/status \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer {admin_token}" \
  -d '{
    "status": 1,
    "notes": "Application approved. Please contact the shelter to finalize adoption."
  }'
```

**Request Body:**
```json
{
  "status": "integer (0=Pending, 1=Approved, 2=Rejected, 3=Completed)",
  "notes": "string (optional)"
}
```

**Response:**
```json
{
  "success": true,
  "message": "Application status updated",
  "data": null
}
```

---

### DELETE /applications/{applicationId}
Delete an application. **[ADMIN ONLY]**

**Request:**
```bash
curl -X DELETE http://localhost:8080/api/applications/1 \
  -H "Authorization: Bearer {admin_token}"
```

**Response:**
```json
{
  "success": true,
  "message": "Application deleted successfully",
  "data": null
}
```

---

## DASHBOARD ENDPOINTS

### GET /dashboard/stats
Get system statistics. **[ADMIN ONLY]**

**Request:**
```bash
curl http://localhost:8080/api/dashboard/stats \
  -H "Authorization: Bearer {admin_token}"
```

**Response:**
```json
{
  "success": true,
  "message": "Dashboard stats",
  "data": {
    "total_pets": 10,
    "available_pets": 7,
    "adopted_pets": 3,
    "total_users": 15,
    "total_applications": 8,
    "pending_applications": 3,
    "approved_applications": 4
  }
}
```

---

## ERROR CODES

| Code | Message | Description |
|------|---------|-------------|
| 400 | Bad Request | Invalid input or missing required fields |
| 401 | Unauthorized | Missing or invalid authentication token |
| 403 | Forbidden | Insufficient permissions for this operation |
| 404 | Not Found | Resource does not exist |
| 409 | Conflict | Resource already exists (e.g., duplicate email) |
| 500 | Server Error | Internal server error |

---

## Authentication

Most endpoints require authentication via Bearer token in the Authorization header:

```
Authorization: Bearer {token}
```

Tokens are obtained through `/users/login` or `/admin/login` endpoints.

Token format: JWT (JSON Web Token)
Expiration: 24 hours (86400 seconds)

---

## Rate Limiting

- Standard endpoints: 100 requests per minute per user
- Login endpoints: 10 attempts per minute per IP
- Admin endpoints: 50 requests per minute per admin

---

## Implementation Notes

Currently, the backend is implemented as a CLI application with simulated JSON responses. To integrate with a real HTTP server:

1. Use a library like `libmicrohttpd` or `tiny_web_server`
2. Create HTTP request handlers for each endpoint
3. Implement JWT token generation and validation
4. Add request parsing and validation
5. Return proper HTTP status codes

See the main.c file for the current CLI-based implementation of these endpoints.
