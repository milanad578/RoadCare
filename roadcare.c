#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX 200
#define FILE_NAME "complaints.dat"

typedef struct
{
    int id;
    char name[50];
    char location[80];
    int hazardType;
    char description[150];
    int severity;
    int status;
    int priority;
    char date[30];

} Complaint;

Complaint complaints[MAX];

int count = 0;
int nextID = 101;

// Function declarations
void loadComplaints();
void saveComplaints();
void displayMenu();
void reportHazard();
void viewComplaints();
void searchComplaint();
void updateComplaint();
void viewPriorityRanking();
void displayStatistics();
int calculatePriority(int hazard, int severity);
int findComplaint(int id);
void readText(const char *message, char *buffer, int size);
int readNumber(const char *message, int min, int max);
const char* hazardName(int type);
const char* statusName(int status);
void showComplaint(Complaint c);

// Read text safely
void readText(const char *message, char *buffer, int size)
{
    printf("%s", message);

    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    if (strchr(buffer, '\0') != NULL)
    {
        // Newline is removed above.
    }
}

// Read and validate numbers
int readNumber(const char *message, int min, int max)
{
    char input[100];
    char *end;1
    
    long value;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
            return min;

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (end != input && *end == '\0' &&
            value >= min && value <= max)
        {
            return (int)value;
        }

        printf("Invalid input! Enter a number between %d and %d.\n",
               min, max);
    }
}

// Get hazard name
const char* hazardName(int type)
{
    switch (type)
    {
        case 1: return "Pothole";
        case 2: return "Damaged Road";
        case 3: return "Waterlogging";
        case 4: return "Missing Road Sign";
        case 5: return "Open Manhole";
        default: return "Unknown";
    }
}

// Get status name
const char* statusName(int status)
{
    switch (status)
    {
        case 1: return "Pending";
        case 2: return "In Progress";
        case 3: return "Resolved";
        default: return "Unknown";
    }
}

// Calculate priority score
int calculatePriority(int hazard, int severity)
{
    int riskPoints = 0;
    int severityPoints = severity * 10;

    switch (hazard)
    {
        case 1: riskPoints = 15; break;
        case 2: riskPoints = 8;  break;
        case 3: riskPoints = 10; break;
        case 4: riskPoints = 5;  break;
        case 5: riskPoints = 20; break;
    }

    return severityPoints + riskPoints;
}

// Find complaint by ID
int findComplaint(int id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (complaints[i].id == id)
            return i;
    }

    return -1;
}

// Save data permanently
void saveComplaints()
{
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL)
    {
        printf("Error saving data!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(complaints, sizeof(Complaint), count, fp);

    fclose(fp);
}

// Load previously saved data
void loadComplaints()
{
    FILE *fp = fopen(FILE_NAME, "rb");
    int i;
    int storedCount = 0;

    if (fp == NULL)
        return;

    if (fread(&storedCount, sizeof(int), 1, fp) != 1 ||
        storedCount < 0 || storedCount > MAX)
    {
        printf("Could not read saved records. Starting fresh.\n");
        fclose(fp);
        return;
    }

    if (fread(complaints, sizeof(Complaint),
              storedCount, fp) != (size_t)storedCount)
    {
        printf("Saved data is incomplete. Starting fresh.\n");
        count = 0;
        fclose(fp);
        return;
    }

    count = storedCount;

    for (i = 0; i < count; i++)
    {
        if (complaints[i].id >= nextID)
            nextID = complaints[i].id + 1;
    }

    fclose(fp);
}

// Display one complaint
void showComplaint(Complaint c)
{
    printf("\n----------------------------------\n");
    printf("Complaint ID : %d\n", c.id);
    printf("Reporter     : %s\n", c.name);
    printf("Location     : %s\n", c.location);
    printf("Hazard       : %s\n", hazardName(c.hazardType));
    printf("Description  : %s\n", c.description);
    printf("Severity     : %d\n", c.severity);
    printf("Priority     : %d / 50\n", c.priority);
    printf("Status       : %s\n", statusName(c.status));
    printf("Reported on  : %s\n", c.date);
    printf("----------------------------------\n");
}

// Report a new road hazard
void reportHazard()
{
    Complaint c;
    int choice;

    if (count >= MAX)
    {
        printf("Complaint storage is full!\n");
        return;
    }

    printf("\n========== REPORT ROAD HAZARD ==========\n");

    c.id = nextID++;

    readText("Enter reporter name: ", c.name, sizeof(c.name));
    readText("Enter location: ", c.location, sizeof(c.location));

    printf("\nSelect hazard type:\n");
    printf("1. Pothole\n");
    printf("2. Damaged Road\n");
    printf("3. Waterlogging\n");
    printf("4. Missing Road Sign\n");
    printf("5. Open Manhole\n");

    c.hazardType = readNumber("Enter choice: ", 1, 5);

    readText("Enter short description: ",
             c.description, sizeof(c.description));

    printf("\nSelect severity:\n");
    printf("1. Low\n");
    printf("2. Medium\n");
    printf("3. High\n");

    c.severity = readNumber("Enter severity: ", 1, 3);

    c.priority = calculatePriority(c.hazardType, c.severity);
    c.status = 1;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    if (t != NULL)
        strftime(c.date, sizeof(c.date), "%d-%m-%Y %H:%M", t);
    else
        strcpy(c.date, "Date unavailable");

    complaints[count] = c;
    count++;

    saveComplaints();

    printf("\nComplaint registered successfully!\n");
    printf("Your Complaint ID is: %d\n", c.id);
    printf("Priority Score: %d / 50\n", c.priority);

    if (c.priority >= 45)
        printf("Priority: CRITICAL\n");
    else if (c.priority >= 30)
        printf("Priority: HIGH\n");
    else if (c.priority >= 20)
        printf("Priority: MEDIUM\n");
    else
        printf("Priority: LOW\n");
}

// View all complaints
void viewComplaints()
{
    int i;

    if (count == 0)
    {
        printf("\nNo complaints registered yet.\n");
        return;
    }

    printf("\n========== ALL COMPLAINTS ==========\n");

    for (i = 0; i < count; i++)
        showComplaint(complaints[i]);
}

// Search complaint by ID
void searchComplaint()
{
    int id, index;

    id = readNumber("Enter Complaint ID: ", 1, 999999);

    index = findComplaint(id);

    if (index == -1)
    {
        printf("Complaint not found!\n");
        return;
    }

    printf("\nComplaint found!\n");
    showComplaint(complaints[index]);
}

// Update complaint status
void updateComplaint()
{
    int id, index, status;

    id = readNumber("Enter Complaint ID: ", 1, 999999);

    index = findComplaint(id);

    if (index == -1)
    {
        printf("Complaint not found!\n");
        return;
    }

    printf("\n1. Pending\n");
    printf("2. In Progress\n");
    printf("3. Resolved\n");

    status = readNumber("Select new status: ", 1, 3);

    complaints[index].status = status;

    saveComplaints();

    printf("\nComplaint status updated successfully!\n");
}

// Display highest priority complaints first
void viewPriorityRanking()
{
    int order[MAX];
    int i, j, temp, maxIndex;

    if (count == 0)
    {
        printf("No complaints available.\n");
        return;
    }

    for (i = 0; i < count; i++)
        order[i] = i;

    // Selection sort
    for (i = 0; i < count - 1; i++)
    {
        maxIndex = i;

        for (j = i + 1; j < count; j++)
        {
            if (complaints[order[j]].priority >
                complaints[order[maxIndex]].priority)
            {
                maxIndex = j;
            }
        }

        temp = order[i];
        order[i] = order[maxIndex];
        order[maxIndex] = temp;
    }

    printf("\n======= PRIORITY RANKING =======\n");

    for (i = 0; i < count; i++)
    {
        printf("\nRank %d | ", i + 1);
        printf("ID: %d | ",
               complaints[order[i]].id);
        printf("Hazard: %s | ",
               hazardName(complaints[order[i]].hazardType));
        printf("Priority: %d | ",
               complaints[order[i]].priority);
        printf("Status: %s\n",
               statusName(complaints[order[i]].status));
    }
}

// Display statistics
void displayStatistics()
{
    int i;
    int pending = 0, progress = 0, resolved = 0;
    int hazardCount[6] = {0};
    int highest = -1;
    int totalPriority = 0;

    if (count == 0)
    {
        printf("No statistics available yet.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (complaints[i].status == 1)
            pending++;
        else if (complaints[i].status == 2)
            progress++;
        else if (complaints[i].status == 3)
            resolved++;

        hazardCount[complaints[i].hazardType]++;
        totalPriority += complaints[i].priority;

        if (highest == -1 ||
            complaints[i].priority > complaints[highest].priority)
        {
            highest = i;
        }
    }

    printf("\n========== ROADCARE STATISTICS ==========\n");

    printf("Total Complaints : %d\n", count);
    printf("Pending          : %d\n", pending);
    printf("In Progress      : %d\n", progress);
    printf("Resolved         : %d\n", resolved);

    printf("Resolution Rate  : %.2f%%\n",
           (resolved * 100.0) / count);

    printf("Average Priority : %.2f\n",
           (double)totalPriority / count);

    printf("\nHazard Breakdown:\n");

    for (i = 1; i <= 5; i++)
        printf("%-20s : %d\n",
               hazardName(i), hazardCount[i]);

    printf("\nHighest Priority Complaint:\n");
    showComplaint(complaints[highest]);
}

// Main menu
void displayMenu()
{
    printf("\n\n");
    printf("====================================\n");
    printf("             ROADCARE               \n");
    printf("   Road Safety Management System    \n");
    printf("====================================\n");
    printf("1. Report Road Hazard\n");
    printf("2. View All Complaints\n");
    printf("3. Search Complaint by ID\n");
    printf("4. Update Complaint Status\n");
    printf("5. View Priority Ranking\n");
    printf("6. View Statistics\n");
    printf("7. Exit\n");
    printf("====================================\n");
}

// Main function
int main()
{
    int choice;

    loadComplaints();

    printf("\nWelcome to ROADCARE!\n");
    printf("Previously saved complaints: %d\n", count);

    do
    {
        displayMenu();

        choice = readNumber("Enter your choice: ", 1, 7);

        switch (choice)
        {
            case 1:
                reportHazard();
                break;

            case 2:
                viewComplaints();
                break;

            case 3:
                searchComplaint();
                break;

            case 4:
                updateComplaint();
                break;

            case 5:
                viewPriorityRanking();
                break;

            case 6:
                displayStatistics();
                break;

            case 7:
                saveComplaints();
                printf("\nThank you for using ROADCARE!\n");
                printf("Stay safe on the roads!\n");
                break;
        }

    } while (choice != 7);

    return 0;
}