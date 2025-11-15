// Paw Paradise - Frontend to Backend API Integration
// Use this code in your HTML files to connect to the HTTP server on port 5500

// ============================================================================
// CONFIGURATION
// ============================================================================

const API_BASE_URL = 'http://localhost:5500/api';

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

/**
 * Make API request to backend
 * @param {string} endpoint - API endpoint (e.g., /pets, /users/register)
 * @param {string} method - HTTP method (GET, POST, PUT, DELETE)
 * @param {object} data - Request body data (for POST/PUT)
 * @returns {Promise} - Response data
 */
async function makeAPIRequest(endpoint, method = 'GET', data = null) {
    try {
        const options = {
            method: method,
            headers: {
                'Content-Type': 'application/json',
            }
        };
        
        if (data && (method === 'POST' || method === 'PUT')) {
            options.body = JSON.stringify(data);
        }
        
        const response = await fetch(`${API_BASE_URL}${endpoint}`, options);
        const responseData = await response.json();
        
        return {
            status: response.status,
            data: responseData
        };
    } catch (error) {
        console.error('API Request Error:', error);
        return {
            status: 0,
            data: {
                success: false,
                message: `Error: ${error.message}`,
                data: null
            }
        };
    }
}

// ============================================================================
// PET API FUNCTIONS
// ============================================================================

/**
 * Get all pets from the system
 */
async function getPets() {
    return await makeAPIRequest('/pets', 'GET');
}

/**
 * Get available (not adopted) pets
 */
async function getAvailablePets() {
    return await makeAPIRequest('/pets/available', 'GET');
}

/**
 * Add a new pet (Admin only)
 */
async function addPet(petData) {
    /*
    petData format:
    {
        name: "Leo",
        type: "Dog",
        breed: "Golden Retriever",
        age_years: 2,
        age_months: 0,
        gender: "Male",
        location: "Shelter A",
        image_url: "https://example.com/leo.jpg"
    }
    */
    return await makeAPIRequest('/pets', 'POST', petData);
}

/**
 * Delete a pet from the system (Admin only)
 */
async function deletePet(petId) {
    return await makeAPIRequest(`/pets/${petId}`, 'DELETE');
}

// ============================================================================
// USER API FUNCTIONS
// ============================================================================

/**
 * Register a new user
 */
async function registerUser(userData) {
    /*
    userData format:
    {
        name: "John Doe",
        email: "john@example.com",
        phone: "555-1234",
        password: "SecurePass123!",
        address: "123 Main St",
        residence_type: "House"
    }
    */
    return await makeAPIRequest('/users/register', 'POST', userData);
}

/**
 * Login user
 */
async function loginUser(email, password) {
    return await makeAPIRequest('/users/login', 'POST', {
        email: email,
        password: password
    });
}

// ============================================================================
// ADOPTION APPLICATION API FUNCTIONS
// ============================================================================

/**
 * Submit an adoption application
 */
async function submitAdoptionApplication(appData) {
    /*
    appData format:
    {
        user_id: 1,
        pet_id: 1,
        user_name: "John Doe",
        user_email: "john@example.com",
        user_phone: "555-1234",
        user_address: "123 Main St",
        residence_type: "House",
        pet_ownership: 0,
        pet_care_plan: "I will provide..."
    }
    */
    return await makeAPIRequest('/applications', 'POST', appData);
}

/**
 * Get all applications (Admin only)
 */
async function getApplications() {
    return await makeAPIRequest('/applications', 'GET');
}

/**
 * Update application status (Admin only)
 */
async function updateApplicationStatus(appId, status, notes) {
    return await makeAPIRequest(`/applications/${appId}/status`, 'PUT', {
        status: status,
        notes: notes
    });
}

// ============================================================================
// DASHBOARD API FUNCTIONS
// ============================================================================

/**
 * Get dashboard statistics
 */
async function getDashboardStats() {
    return await makeAPIRequest('/stats', 'GET');
}

// ============================================================================
// UI UPDATE FUNCTIONS
// ============================================================================

/**
 * Display pets in a grid (for adopt.html)
 */
async function displayPets() {
    try {
        const response = await getAvailablePets();
        
        if (response.data.success && response.data.data.length > 0) {
            const petGrid = document.getElementById('pet-list-grid');
            petGrid.innerHTML = '';
            
            response.data.data.forEach(pet => {
                const petCard = createPetCard(pet);
                petGrid.appendChild(petCard);
            });
        } else {
            const petGrid = document.getElementById('pet-list-grid');
            petGrid.innerHTML = '<p class="col-span-full text-center text-gray-500">No pets available</p>';
        }
    } catch (error) {
        console.error('Error displaying pets:', error);
    }
}

/**
 * Create a pet card element
 */
function createPetCard(pet) {
    const card = document.createElement('div');
    card.className = 'bg-white rounded-lg shadow-lg overflow-hidden hover:shadow-xl transition';
    
    card.innerHTML = `
        <img src="${pet.image_url}" alt="${pet.name}" class="w-full h-48 object-cover">
        <div class="p-4">
            <h3 class="text-lg font-bold text-havana-blue">${pet.name}</h3>
            <p class="text-gray-600">${pet.breed}</p>
            <p class="text-sm text-gray-500">${pet.type} • ${pet.gender}</p>
            <p class="text-sm text-gray-500">Age: ${pet.age_years}y ${pet.age_months}m</p>
            <button onclick="adoptPet(${pet.pet_id})" class="mt-3 w-full bg-accent-orange text-white py-2 rounded hover:bg-yellow-500 transition">
                Adopt ${pet.name}
            </button>
        </div>
    `;
    
    return card;
}

/**
 * Handle adoption button click
 */
function adoptPet(petId) {
    // Redirect to form with pet ID
    window.location.href = `./form.html?pet_id=${petId}`;
}

/**
 * Load and display dashboard stats
 */
async function loadDashboardStats() {
    try {
        const response = await getDashboardStats();
        
        if (response.data.success) {
            const stats = response.data.data;
            
            // Update dashboard elements
            document.getElementById('total-pets').textContent = stats.total_pets || 0;
            document.getElementById('available-pets').textContent = stats.available_pets || 0;
            document.getElementById('total-users').textContent = stats.total_users || 0;
            document.getElementById('pending-apps').textContent = stats.pending_applications || 0;
            document.getElementById('approved-apps').textContent = stats.approved_applications || 0;
        }
    } catch (error) {
        console.error('Error loading dashboard stats:', error);
    }
}

// ============================================================================
// FORM SUBMISSION HANDLERS
// ============================================================================

/**
 * Handle user registration form submission (from login.html)
 */
async function handleUserRegistration(event) {
    event.preventDefault();
    
    const userData = {
        name: document.getElementById('signup-name').value,
        email: document.getElementById('signup-email').value,
        phone: document.getElementById('signup-phone').value || '',
        password: document.getElementById('signup-password').value,
        address: document.getElementById('signup-address').value || '',
        residence_type: document.getElementById('signup-residence').value || 'House'
    };
    
    try {
        const response = await registerUser(userData);
        
        if (response.data.success) {
            showModal('Success', 'User registered successfully! Please login.', false);
            setTimeout(() => {
                document.getElementById('signup-form').reset();
                toggleForm('login');
            }, 2000);
        } else {
            showModal('Error', response.data.message, true);
        }
    } catch (error) {
        showModal('Error', `Registration failed: ${error.message}`, true);
    }
}

/**
 * Handle user login form submission (from login.html)
 */
async function handleUserLogin(event) {
    event.preventDefault();
    
    const email = document.getElementById('login-email').value;
    const password = document.getElementById('login-password').value;
    
    try {
        const response = await loginUser(email, password);
        
        if (response.data.success) {
            // Store user info in localStorage
            localStorage.setItem('user_id', response.data.data.user_id);
            localStorage.setItem('user_email', response.data.data.email);
            localStorage.setItem('user_token', response.data.data.token || 'demo-token');
            
            showModal('Success', 'Login successful!', false);
            setTimeout(() => {
                window.location.href = './adopt.html';
            }, 1500);
        } else {
            showModal('Error', 'Invalid email or password', true);
        }
    } catch (error) {
        showModal('Error', `Login failed: ${error.message}`, true);
    }
}

/**
 * Handle adoption application form submission (from form.html)
 */
async function handleAdoptionSubmit(event) {
    event.preventDefault();
    
    const userId = localStorage.getItem('user_id') || 1;
    const petId = new URLSearchParams(window.location.search).get('pet_id') || 1;
    
    const appData = {
        user_id: parseInt(userId),
        pet_id: parseInt(petId),
        user_name: document.getElementById('name').value,
        user_email: document.getElementById('email').value,
        user_phone: document.getElementById('phone').value,
        user_address: document.getElementById('address').value,
        residence_type: document.getElementById('residenceType').value,
        pet_ownership: parseInt(document.getElementById('ownership').value || 0),
        pet_care_plan: document.getElementById('petCarePlan').value
    };
    
    try {
        const response = await submitAdoptionApplication(appData);
        
        if (response.data.success) {
            showModal('Success', 'Application submitted successfully!', false);
            setTimeout(() => {
                document.getElementById('adoption-form').reset();
                window.location.href = './adopt.html';
            }, 2000);
        } else {
            showModal('Error', response.data.message, true);
        }
    } catch (error) {
        showModal('Error', `Application submission failed: ${error.message}`, true);
    }
}

// ============================================================================
// INITIALIZATION
// ============================================================================

/**
 * Initialize page when DOM is loaded
 */
document.addEventListener('DOMContentLoaded', () => {
    // Check current page and initialize accordingly
    const currentPage = window.location.pathname;
    
    if (currentPage.includes('adopt.html')) {
        displayPets();
    } else if (currentPage.includes('admin_dashboard.html')) {
        loadDashboardStats();
        // Refresh stats every 5 seconds
        setInterval(loadDashboardStats, 5000);
    }
    
    // Set up form handlers if they exist
    const signupForm = document.getElementById('signup-form');
    if (signupForm) {
        signupForm.addEventListener('submit', handleUserRegistration);
    }
    
    const loginForm = document.getElementById('login-form');
    if (loginForm) {
        loginForm.addEventListener('submit', handleUserLogin);
    }
    
    const adoptionForm = document.getElementById('adoption-form');
    if (adoptionForm) {
        adoptionForm.addEventListener('submit', handleAdoptionSubmit);
    }
});

// ============================================================================
// HELPER FUNCTIONS
// ============================================================================

/**
 * Show notification modal
 */
function showModal(title, message, isError = false) {
    const modal = document.getElementById('custom-modal');
    if (modal) {
        document.getElementById('modal-title').textContent = title;
        document.getElementById('modal-message').textContent = message;
        modal.classList.remove('hidden');
        modal.classList.add('flex');
    } else {
        // Fallback to alert
        alert(`${title}: ${message}`);
    }
}

/**
 * Close notification modal
 */
function hideModal() {
    const modal = document.getElementById('custom-modal');
    if (modal) {
        modal.classList.add('hidden');
        modal.classList.remove('flex');
    }
}

/**
 * Toggle between login and signup forms
 */
function toggleForm(formType) {
    const loginForm = document.getElementById('login-form');
    const signupForm = document.getElementById('signup-form');
    
    if (formType === 'login') {
        loginForm.classList.remove('hidden');
        signupForm.classList.add('hidden');
    } else {
        loginForm.classList.add('hidden');
        signupForm.classList.remove('hidden');
    }
}

/**
 * Get stored user info from localStorage
 */
function getUserInfo() {
    return {
        user_id: localStorage.getItem('user_id'),
        user_email: localStorage.getItem('user_email'),
        token: localStorage.getItem('user_token')
    };
}

/**
 * Clear user info from localStorage (logout)
 */
function logout() {
    localStorage.removeItem('user_id');
    localStorage.removeItem('user_email');
    localStorage.removeItem('user_token');
    window.location.href = 'login.html';
}
