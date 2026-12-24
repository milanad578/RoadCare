/* =====================================
   ROADCARE - JAVASCRIPT
===================================== */

const STORAGE_KEY = "roadcare_complaints";

const hazardNames = {
    1: "Pothole",
    2: "Damaged Road",
    3: "Waterlogging",
    4: "Missing Road Sign",
    5: "Open Manhole"
};

const statusNames = {
    1: "Pending",
    2: "In Progress",
    3: "Resolved"
};


// =====================================
// LOAD SAVED COMPLAINTS
// =====================================

function loadComplaints() {
    try {
        const saved = localStorage.getItem(STORAGE_KEY);

        if (!saved) {
            return [];
        }

        const data = JSON.parse(saved);

        if (!Array.isArray(data)) {
            return [];
        }

        return data.filter(item =>
            item &&
            typeof item.id === "string" &&
            Number.isInteger(item.hazardType) &&
            Number.isInteger(item.severity) &&
            Number.isInteger(item.status)
        );

    } catch (error) {
        console.error("Unable to load complaints:", error);
        return [];
    }
}


let complaints = loadComplaints();


// =====================================
// SAVE COMPLAINTS
// =====================================

function saveComplaints() {
    try {
        localStorage.setItem(
            STORAGE_KEY,
            JSON.stringify(complaints)
        );

        return true;

    } catch (error) {
        console.error("Unable to save complaints:", error);
        return false;
    }
}


// =====================================
// GENERATE COMPLAINT ID
// =====================================

function generateComplaintID() {

    let highestID = 1000;

    complaints.forEach(complaint => {

        const number = Number(
            complaint.id.replace("RC-", "")
        );

        if (Number.isInteger(number) && number > highestID) {
            highestID = number;
        }

    });

    return "RC-" + (highestID + 1);
}


// =====================================
// CALCULATE PRIORITY
// Same scoring formula as RoadCare C program
// =====================================

function calculatePriority(hazard, severity) {

    const riskPoints = {
        1: 15,
        2: 8,
        3: 10,
        4: 5,
        5: 20
    };

    return (severity * 10) + (riskPoints[hazard] || 0);
}


// =====================================
// PRIORITY LABEL
// =====================================

function getPriorityLabel(score) {

    if (score >= 45) {
        return "Critical";
    }

    if (score >= 30) {
        return "High";
    }

    if (score >= 20) {
        return "Medium";
    }

    return "Low";
}


// =====================================
// REPORT A ROAD HAZARD
// =====================================

const reportForm = document.getElementById("reportForm");

reportForm.addEventListener("submit", function(event) {

    event.preventDefault();

    const name = document.getElementById("reporterName")
        .value.trim();

    const location = document.getElementById("location")
        .value.trim();

    const hazardType = Number(
        document.getElementById("hazardType").value
    );

    const severity = Number(
        document.getElementById("severity").value
    );

    const description = document.getElementById("description")
        .value.trim();

    const message = document.getElementById("formMessage");


    // Input validation

    if (
        !name ||
        !location ||
        !description ||
        !Number.isInteger(hazardType) ||
        !Number.isInteger(severity) ||
        !hazardNames[hazardType] ||
        severity < 1 ||
        severity > 3
    ) {
        message.textContent =
            "Please complete all fields correctly.";

        message.className = "message error";
        return;
    }


    // Create complaint record

    const complaint = {

        id: generateComplaintID(),

        name: name,

        location: location,

        hazardType: hazardType,

        hazard: hazardNames[hazardType],

        severity: severity,

        description: description,

        priority: calculatePriority(hazardType, severity),

        priorityLabel: getPriorityLabel(
            calculatePriority(hazardType, severity)
        ),

        status: 1,

        date: new Date().toLocaleString("en-IN")

    };


    complaints.push(complaint);


    // Save data

    if (!saveComplaints()) {

        complaints.pop();

        message.textContent =
            "Unable to save the complaint. Please try again.";

        message.className = "message error";
        return;
    }


    // Display confirmation

    message.textContent =
        "Complaint registered successfully! Your ID is " +
        complaint.id +
        ". Priority: " +
        complaint.priorityLabel +
        " (" + complaint.priority + "/50).";

    message.className = "message success";


    // Clear form

    reportForm.reset();


    // Refresh website information

    updateStatistics();
    displayRecentReports();

});


// =====================================
// TRACK COMPLAINT
// =====================================

const trackForm = document.getElementById("trackForm");

trackForm.addEventListener("submit", function(event) {

    event.preventDefault();

    const enteredID = document.getElementById("complaintId")
        .value.trim().toUpperCase();

    const result = document.getElementById("trackResult");

    const complaint = complaints.find(item =>
        item.id.toUpperCase() === enteredID
    );


    result.replaceChildren();


    if (!complaint) {

        const error = document.createElement("p");

        error.className = "track-error";

        error.textContent =
            "No complaint found with ID " + enteredID + ".";

        result.appendChild(error);

        return;
    }


    // Create result card safely

    const card = document.createElement("div");

    card.className = "track-result";

    const heading = document.createElement("h3");

    heading.textContent = "Complaint Details";

    card.appendChild(heading);


    const details = [

        ["Complaint ID", complaint.id],

        ["Location", complaint.location],

        ["Hazard", complaint.hazard],

        ["Severity", ["", "Low", "Medium", "High"][complaint.severity]],

        ["Priority Score", complaint.priority + "/50"],

        ["Priority Level", complaint.priorityLabel],

        ["Status", statusNames[complaint.status]],

        ["Reported On", complaint.date]

    ];


    details.forEach(([label, value]) => {

        const paragraph = document.createElement("p");

        const strong = document.createElement("strong");

        strong.textContent = label + ": ";

        paragraph.appendChild(strong);

        paragraph.appendChild(
            document.createTextNode(String(value))
        );

        card.appendChild(paragraph);

    });


    result.appendChild(card);

});


// =====================================
// UPDATE STATISTICS
// =====================================

function updateStatistics() {

    const total = complaints.length;

    const pending = complaints.filter(
        item => item.status === 1
    ).length;

    const progress = complaints.filter(
        item => item.status === 2
    ).length;

    const resolved = complaints.filter(
        item => item.status === 3
    ).length;


    document.getElementById("totalReports")
        .textContent = total;

    document.getElementById("pendingReports")
        .textContent = pending;

    document.getElementById("progressReports")
        .textContent = progress;

    document.getElementById("resolvedReports")
        .textContent = resolved;

}


// =====================================
// DISPLAY RECENT COMPLAINTS
// =====================================

function displayRecentReports() {

    const container = document.getElementById("recentReports");

    container.replaceChildren();


    if (complaints.length === 0) {

        const empty = document.createElement("p");

        empty.className = "empty-state";

        empty.textContent =
            "No reports have been registered yet.";

        container.appendChild(empty);

        return;
    }


    const recent = [...complaints].reverse().slice(0, 5);


    recent.forEach(complaint => {

        const card = document.createElement("div");

        card.className = "recent-item";


        const information = document.createElement("div");

        const heading = document.createElement("h3");

        heading.textContent =
            complaint.hazard + " - " + complaint.id;

        const location = document.createElement("p");

        location.textContent =
            "Location: " + complaint.location;

        const priority = document.createElement("p");

        priority.textContent =
            "Priority: " + complaint.priorityLabel +
            " (" + complaint.priority + "/50)";


        information.appendChild(heading);
        information.appendChild(location);
        information.appendChild(priority);


        const status = document.createElement("span");

        status.className = "status-badge";

        status.textContent = statusNames[complaint.status];


        card.appendChild(information);
        card.appendChild(status);

        container.appendChild(card);

    });

}


// =====================================
// MOBILE NAVIGATION
// =====================================

const menuToggle = document.getElementById("menuToggle");

const navigation = document.getElementById("navigation");


menuToggle.addEventListener("click", function() {

    const isOpen = navigation.classList.toggle("show");

    menuToggle.setAttribute(
        "aria-expanded",
        String(isOpen)
    );

});


document.querySelectorAll(".nav-link").forEach(link => {

    link.addEventListener("click", function() {

        navigation.classList.remove("show");

        menuToggle.setAttribute("aria-expanded", "false");

        document.querySelectorAll(".nav-link").forEach(item => {
            item.classList.remove("active");
        });

        this.classList.add("active");

    });

});


// =====================================
// INITIALISE WEBSITE
// =====================================

function initialiseRoadCare() {

    updateStatistics();

    displayRecentReports();

}

initialiseRoadCare();