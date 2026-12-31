const API_URL = "https://jsonplaceholder.typicode.com/users";

const INDIAN_PROFILES = [
    { name: "Aarav Sharma", city: "Mumbai, Maharashtra", phone: "+91 98201 45612", company: "Tata Consultancy Services" },
    { name: "Priya Patel", city: "Ahmedabad, Gujarat", phone: "+91 98980 23451", company: "Infosys" },
    { name: "Rohan Verma", city: "New Delhi, Delhi", phone: "+91 98111 78903", company: "Wipro" },
    { name: "Ananya Iyer", city: "Chennai, Tamil Nadu", phone: "+91 98400 65432", company: "Zoho Corporation" },
    { name: "Vikram Singh", city: "Jaipur, Rajasthan", phone: "+91 98290 11223", company: "Tech Mahindra" },
    { name: "Neha Gupta", city: "Bengaluru, Karnataka", phone: "+91 99001 33445", company: "Flipkart" },
    { name: "Kabir Nair", city: "Kochi, Kerala", phone: "+91 98470 55667", company: "HCLTech" },
    { name: "Sneha Joshi", city: "Pune, Maharashtra", phone: "+91 98220 77889", company: "Persistent Systems" },
    { name: "Arjun Reddy", city: "Hyderabad, Telangana", phone: "+91 98490 99001", company: "Razorpay" },
    { name: "Meera Kulkarni", city: "Kolkata, West Bengal", phone: "+91 98300 44556", company: "Swiggy" }
];

/**
 * Converts fetched API records into Indian user profiles.
 * @param {Array<Object>} users - Raw user records from the API.
 * @returns {Array<Object>} Formatted Indian user profiles.
 */
function formatIndianUsers(users) {
    return users.map((user, index) => {
        const profile = INDIAN_PROFILES[index % INDIAN_PROFILES.length];
        const emailHandle = profile.name.toLowerCase().replace(/\s+/g, ".");
        return {
            id: user.id ?? index + 1,
            name: profile.name,
            email: `${emailHandle}@example.in`,
            phone: profile.phone,
            city: profile.city,
            company: profile.company
        };
    });
}

/**
 * Renders formatted Indian user cards into the #output container.
 * @param {Array<Object>} users - Formatted Indian user profiles.
 */
function renderUserCards(users) {
    const outputEl = document.getElementById("output");
    if (!outputEl) return;

    outputEl.innerHTML = "";
    users.forEach((user) => {
        const card = document.createElement("div");
        card.className = "card";

        const title = document.createElement("h2");
        title.textContent = user.name;

        const company = document.createElement("div");
        company.className = "company";
        company.textContent = user.company;

        const email = document.createElement("p");
        email.textContent = `Email: ${user.email}`;

        const phone = document.createElement("p");
        phone.textContent = `Phone: ${user.phone}`;

        const city = document.createElement("p");
        city.textContent = `Location: ${user.city}`;

        card.append(title, company, email, phone, city);
        outputEl.appendChild(card);
    });
}

/**
 * Fetches user data from the API, formats it as Indian profiles, and renders it.
 * @param {string} url - The API endpoint URL.
 */
async function fetchIndianData(url) {
    try {
        const response = await fetch(url);

        if (!response.ok) {
            throw new Error(`HTTP error! Status: ${response.status}`);
        }

        const rawData = await response.json();
        const indianUsers = formatIndianUsers(rawData);

        indianUsers.forEach((user) => {
            console.log(`${user.name} | ${user.company} | ${user.city} | ${user.phone} | ${user.email}`);
        });

        if (typeof document !== "undefined") {
            renderUserCards(indianUsers);
        }

        return indianUsers;
    } catch (error) {
        console.error("Failed to fetch data:", error.message);

        if (typeof document !== "undefined") {
            const outputEl = document.getElementById("output");
            if (outputEl) {
                outputEl.innerHTML = `<p class="error">Error: ${error.message}</p>`;
            }
        }
    }
}

if (typeof document !== "undefined") {
    const reloadBtn = document.getElementById("reload-btn");
    if (reloadBtn) {
        reloadBtn.addEventListener("click", () => {
            const outputEl = document.getElementById("output");
            if (outputEl) outputEl.textContent = "Loading...";
            fetchIndianData(API_URL);
        });
    }
}

fetchIndianData(API_URL);
