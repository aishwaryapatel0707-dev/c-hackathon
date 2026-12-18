
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DONORS 500
#define MAX_REQUESTS 500

#define DONOR_FILE "donors.dat"
#define REQUEST_FILE "requests.dat"

typedef struct {
    int id;
    char name[50];
    int age;
    char bloodGroup[5];
    char phone[20];
    char location[50];
    char lastDonation[15];
    int available;
    int verified;
    int donationCount;
} Donor;

typedef struct {
    int id;
    char patientName[50];
    char hospital[60];
    char bloodGroup[5];
    char location[50];
    int units;
    int priority;
    char status[25];
    int matchesFound;
} Request;

Donor donors[MAX_DONORS];
Request requests[MAX_REQUESTS];

int donorCount = 0;
int requestCount = 0;

/* ---------- INPUT FUNCTIONS ---------- */

void readLine(const char *message, char *buffer, int size) {
    printf("%s", message);

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
}

int readInt(const char *message, int min, int max) {
    char input[50];
    char extra;
    int value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return min;
        }

        if (sscanf(input, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }

        printf("Invalid input! Enter a number between %d and %d.\n",
               min, max);
    }
}

void normalizeBloodGroup(char *group) {
    int i;

    for (i = 0; group[i]; i++) {
        group[i] = (char)toupper((unsigned char)group[i]);
    }
}

/* ---------- FILE HANDLING ---------- */

void saveDonors() {
    FILE *fp = fopen(DONOR_FILE, "wb");

    if (fp == NULL) {
        printf("Error saving donor database!\n");
        return;
    }

    fwrite(&donorCount, sizeof(int), 1, fp);
    fwrite(donors, sizeof(Donor), donorCount, fp);

    fclose(fp);
}

void saveRequests() {
    FILE *fp = fopen(REQUEST_FILE, "wb");

    if (fp == NULL) {
        printf("Error saving request database!\n");
        return;
    }

    fwrite(&requestCount, sizeof(int), 1, fp);
    fwrite(requests, sizeof(Request), requestCount, fp);

    fclose(fp);
}

void loadDonors() {
    FILE *fp = fopen(DONOR_FILE, "rb");

    if (fp == NULL) return;

    if (fread(&donorCount, sizeof(int), 1, fp) != 1 ||
        donorCount < 0 || donorCount > MAX_DONORS) {
        donorCount = 0;
        fclose(fp);
        return;
    }

    if (fread(donors, sizeof(Donor), donorCount, fp) !=
        (size_t)donorCount) {
        donorCount = 0;
    }

    fclose(fp);
}

void loadRequests() {
    FILE *fp = fopen(REQUEST_FILE, "rb");

    if (fp == NULL) return;

    if (fread(&requestCount, sizeof(int), 1, fp) != 1 ||
        requestCount < 0 || requestCount > MAX_REQUESTS) {
        requestCount = 0;
        fclose(fp);
        return;
    }

    if (fread(requests, sizeof(Request), requestCount, fp) !=
        (size_t)requestCount) {
        requestCount = 0;
    }

    fclose(fp);
}

/* ---------- BLOOD COMPATIBILITY ---------- */

/* Red blood cell ABO/Rh compatibility.
   Final compatibility must be confirmed by a blood bank. */

int isCompatible(const char *donor, const char *patient) {
    int aboCompatible = 0;
    int rhCompatible = 0;

    char donorABO[3] = "";
    char patientABO[3] = "";

    char donorRh;
    char patientRh;

    if (strlen(donor) < 2 || strlen(patient) < 2)
        return 0;

    donorRh = donor[strlen(donor) - 1];
    patientRh = patient[strlen(patient) - 1];

    strncpy(donorABO, donor, strlen(donor) - 1);
    strncpy(patientABO, patient, strlen(patient) - 1);

    donorABO[strlen(donor) - 1] = '\0';
    patientABO[strlen(patient) - 1] = '\0';

    if (strcmp(donorABO, "O") == 0)
        aboCompatible = 1;
    else if (strcmp(donorABO, "A") == 0 &&
             (strcmp(patientABO, "A") == 0 ||
              strcmp(patientABO, "AB") == 0))
        aboCompatible = 1;
    else if (strcmp(donorABO, "B") == 0 &&
             (strcmp(patientABO, "B") == 0 ||
              strcmp(patientABO, "AB") == 0))
        aboCompatible = 1;
    else if (strcmp(donorABO, "AB") == 0 &&
             strcmp(patientABO, "AB") == 0)
        aboCompatible = 1;

    if (donorRh == '-' && (patientRh == '+' || patientRh == '-'))
        rhCompatible = 1;
    else if (donorRh == '+' && patientRh == '+')
        rhCompatible = 1;

    return aboCompatible && rhCompatible;
}

/* ---------- SEARCH FUNCTIONS ---------- */

int findDonor(int id) {
    int i;

    for (i = 0; i < donorCount; i++) {
        if (donors[i].id == id)
            return i;
    }

    return -1;
}

int findRequest(int id) {
    int i;

    for (i = 0; i < requestCount; i++) {
        if (requests[i].id == id)
            return i;
    }

    return -1;
}

int sameLocation(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

/* ---------- DONOR REGISTRATION ---------- */

void registerDonor() {
    Donor d;

    if (donorCount >= MAX_DONORS) {
        printf("Donor database is full!\n");
        return;
    }

    printf("\n========== DONOR REGISTRATION ==========\n");

    d.id = donorCount == 0 ? 1 : donors[donorCount - 1].id + 1;

    printf("Donor ID: %d\n", d.id);

    readLine("Enter donor name: ", d.name, sizeof(d.name));

    d.age = readInt("Enter age: ", 1, 120);

    readLine("Enter blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ",
             d.bloodGroup, sizeof(d.bloodGroup));

    normalizeBloodGroup(d.bloodGroup);

    readLine("Enter phone number: ", d.phone, sizeof(d.phone));

    readLine("Enter city/area: ", d.location, sizeof(d.location));

    readLine("Enter last donation date (DD-MM-YYYY or NONE): ",
             d.lastDonation, sizeof(d.lastDonation));

    d.available = readInt("Available for contact? (1=Yes, 0=No): ", 0, 1);

    d.verified = 0;
    d.donationCount = 0;

    donors[donorCount++] = d;

    saveDonors();

    printf("\nDonor registered successfully!\n");
    printf("Your Donor ID is: %d\n", d.id);
    printf("Eligibility verification is pending with the blood bank.\n");
}

/* ---------- VIEW DONORS ---------- */

void viewDonors() {
    int i;

    printf("\n================ DONOR DATABASE ================\n");

    if (donorCount == 0) {
        printf("No donors registered yet.\n");
        return;
    }

    printf("%-5s %-20s %-7s %-7s %-18s %-12s %-12s\n",
           "ID", "NAME", "AGE", "GROUP", "LOCATION",
           "AVAILABLE", "VERIFIED");

    for (i = 0; i < donorCount; i++) {
        printf("%-5d %-20s %-7d %-7s %-18s %-12s %-12s\n",
               donors[i].id,
               donors[i].name,
               donors[i].age,
               donors[i].bloodGroup,
               donors[i].location,
               donors[i].available ? "YES" : "NO",
               donors[i].verified ? "YES" : "PENDING");
    }
}

/* ---------- EMERGENCY REQUEST ---------- */

void createRequest() {
    Request r;

    if (requestCount >= MAX_REQUESTS) {
        printf("Request database is full!\n");
        return;
    }

    printf("\n========== EMERGENCY BLOOD REQUEST ==========\n");

    r.id = requestCount == 0 ? 1 :
           requests[requestCount - 1].id + 1;

    printf("Request ID: %d\n", r.id);

    readLine("Enter patient name/reference: ",
             r.patientName, sizeof(r.patientName));

    readLine("Enter hospital name: ",
             r.hospital, sizeof(r.hospital));

    readLine("Enter required blood group: ",
             r.bloodGroup, sizeof(r.bloodGroup));

    normalizeBloodGroup(r.bloodGroup);

    readLine("Enter hospital location: ",
             r.location, sizeof(r.location));

    r.units = readInt("Enter required units: ", 1, 100);

    printf("\nEmergency Priority:\n");
    printf("1. Critical\n");
    printf("2. High\n");
    printf("3. Normal\n");

    r.priority = readInt("Select priority: ", 1, 3);

    strcpy(r.status, "PENDING");
    r.matchesFound = 0;

    requests[requestCount++] = r;

    saveRequests();

    printf("\nEmergency request registered successfully!\n");
    printf("Request ID: %d\n", r.id);
}

/* ---------- SMART MATCHING ---------- */

int calculateScore(int donorIndex, int requestIndex) {
    int score = 0;

    Donor d = donors[donorIndex];
    Request r = requests[requestIndex];

    if (strcmp(d.bloodGroup, r.bloodGroup) == 0)
        score += 30;

    if (sameLocation(d.location, r.location))
        score += 25;

    if (d.available)
        score += 20;

    if (d.verified)
        score += 25;

    return score;
}

void findMatchingDonors() {
    int requestId;
    int rIndex;
    int indices[MAX_DONORS];
    int scores[MAX_DONORS];
    int count = 0;
    int i, j, temp;
    int compatibleCount = 0;

    printf("\n========== SMART BLOOD MATCHING ==========\n");

    if (requestCount == 0 || donorCount == 0) {
        printf("No requests or donors available.\n");
        return;
    }

    requestId = readInt("Enter emergency request ID: ", 1, 1000000);

    rIndex = findRequest(requestId);

    if (rIndex == -1) {
        printf("Request not found!\n");
        return;
    }

    printf("\nSearching compatible donors for %s...\n",
           requests[rIndex].bloodGroup);

    for (i = 0; i < donorCount; i++) {

        if (isCompatible(donors[i].bloodGroup,
                         requests[rIndex].bloodGroup)) {

            compatibleCount++;

            if (donors[i].available) {
                indices[count] = i;
                scores[count] = calculateScore(i, rIndex);
                count++;
            }
        }
    }

    /* Sort donors by descending coordination score */

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {

            if (scores[j] > scores[i]) {
                temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;

                temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }
        }
    }

    requests[rIndex].matchesFound = count;
    saveRequests();

    printf("\n========== MATCHING RESULTS ==========\n");

    printf("Total compatible registered donors: %d\n",
           compatibleCount);

    printf("Available potential matches: %d\n", count);

    if (count == 0) {
        printf("\nNo available potential matches found.\n");
        printf("Escalate this request to a verified blood bank.\n");
        return;
    }

    printf("\n%-5s %-20s %-8s %-18s %-10s %-12s %-10s\n",
           "ID", "NAME", "GROUP", "LOCATION",
           "SCORE", "VERIFIED", "STATUS");

    for (i = 0; i < count; i++) {
        Donor d = donors[indices[i]];

        printf("%-5d %-20s %-8s %-18s %-10d %-12s %-10s\n",
               d.id,
               d.name,
               d.bloodGroup,
               d.location,
               scores[i],
               d.verified ? "YES" : "PENDING",
               d.verified ? "REVIEW" : "VERIFY");
    }

    printf("\nIMPORTANT: Scores are coordination rankings only.\n");
    printf("A blood bank must confirm donor eligibility and\n");
    printf("compatibility before any transfusion.\n");
}

/* ---------- DONOR AVAILABILITY ---------- */

void updateAvailability() {
    int id, index;

    printf("\n========== UPDATE DONOR AVAILABILITY ==========\n");

    id = readInt("Enter donor ID: ", 1, 1000000);

    index = findDonor(id);

    if (index == -1) {
        printf("Donor not found!\n");
        return;
    }

    printf("Current availability: %s\n",
           donors[index].available ? "YES" : "NO");

    donors[index].available =
        readInt("Set availability (1=Yes, 0=No): ", 0, 1);

    saveDonors();

    printf("Donor availability updated successfully!\n");
}

/* ---------- BLOOD BANK VERIFICATION ---------- */

void verifyDonor() {
    int id, index;

    printf("\n========== BLOOD BANK VERIFICATION ==========\n");

    id = readInt("Enter donor ID: ", 1, 1000000);

    index = findDonor(id);

    if (index == -1) {
        printf("Donor not found!\n");
        return;
    }

    printf("Donor: %s\n", donors[index].name);

    printf("1. Mark verification confirmed\n");
    printf("2. Mark verification pending\n");

    donors[index].verified =
        readInt("Select option: ", 1, 2) == 1 ? 1 : 0;

    saveDonors();

    printf("Verification status updated.\n");
    printf("Only authorized blood bank personnel should perform this action.\n");
}

/* ---------- REQUEST TRACKING ---------- */

void trackRequest() {
    int id, index;

    printf("\n========== REQUEST TRACKING ==========\n");

    id = readInt("Enter request ID: ", 1, 1000000);

    index = findRequest(id);

    if (index == -1) {
        printf("Request not found!\n");
        return;
    }

    printf("\nRequest ID: %d\n", requests[index].id);
    printf("Patient: %s\n", requests[index].patientName);
    printf("Hospital: %s\n", requests[index].hospital);
    printf("Blood group: %s\n", requests[index].bloodGroup);
    printf("Units required: %d\n", requests[index].units);
    printf("Priority: %s\n",
           requests[index].priority == 1 ? "CRITICAL" :
           requests[index].priority == 2 ? "HIGH" : "NORMAL");

    printf("Potential matches found: %d\n",
           requests[index].matchesFound);

    printf("Current status: %s\n", requests[index].status);

    printf("\nUpdate request status:\n");
    printf("1. PENDING\n");
    printf("2. DONORS CONTACTED\n");
    printf("3. DONOR CONFIRMED\n");
    printf("4. COMPLETED\n");
    printf("5. UNFULFILLED\n");

    switch (readInt("Select status: ", 1, 5)) {
        case 1:
            strcpy(requests[index].status, "PENDING");
            break;
        case 2:
            strcpy(requests[index].status, "CONTACTED");
            break;
        case 3:
            strcpy(requests[index].status, "CONFIRMED");
            break;
        case 4:
            strcpy(requests[index].status, "COMPLETED");
            break;
        case 5:
            strcpy(requests[index].status, "UNFULFILLED");
            break;
    }

    saveRequests();

    printf("Request status updated successfully!\n");
}

/* ---------- RARE BLOOD GROUP ASSISTANCE ---------- */

void rareBloodAssistance() {
    int i;
    int found = 0;

    printf("\n========== RARE BLOOD GROUP ASSISTANCE ==========\n");

    for (i = 0; i < requestCount; i++) {

        if (strcmp(requests[i].bloodGroup, "AB-") == 0 ||
            strcmp(requests[i].bloodGroup, "B-") == 0 ||
            strcmp(requests[i].bloodGroup, "O-") == 0) {

            if (strcmp(requests[i].status, "COMPLETED") != 0) {

                printf("\nRequest ID: %d\n", requests[i].id);
                printf("Patient: %s\n", requests[i].patientName);
                printf("Hospital: %s\n", requests[i].hospital);
                printf("Blood group: %s\n", requests[i].bloodGroup);
                printf("Location: %s\n", requests[i].location);
                printf("Status: %s\n", requests[i].status);

                found = 1;
            }
        }
    }

    if (!found)
        printf("No open requests for selected less-common blood groups.\n");

    printf("\nAll unmet requests should be escalated to blood banks.\n");
}

/* ---------- SOCIAL IMPACT REPORT ---------- */

void impactReport() {
    int i;
    int available = 0;
    int verified = 0;
    int completed = 0;
    int pending = 0;
    int unfulfilled = 0;

    printf("\n========== BLOODCONNECT IMPACT REPORT ==========\n");

    for (i = 0; i < donorCount; i++) {
        if (donors[i].available)
            available++;

        if (donors[i].verified)
            verified++;
    }

    for (i = 0; i < requestCount; i++) {
        if (strcmp(requests[i].status, "COMPLETED") == 0)
            completed++;
        else if (strcmp(requests[i].status, "UNFULFILLED") == 0)
            unfulfilled++;
        else
            pending++;
    }

    printf("\nTotal registered donors: %d\n", donorCount);
    printf("Available donors: %d\n", available);
    printf("Verification confirmed: %d\n", verified);

    printf("\nTotal emergency requests: %d\n", requestCount);
    printf("Completed requests: %d\n", completed);
    printf("Pending requests: %d\n", pending);
    printf("Unfulfilled requests: %d\n", unfulfilled);

    printf("\n============================================\n");
    printf("BLOODCONNECT - CONNECTING DONORS, SAVING LIVES\n");
    printf("============================================\n");
}

/* ---------- VIEW REQUESTS ---------- */

void viewRequests() {
    int i;

    printf("\n========== ALL EMERGENCY REQUESTS ==========\n");

    if (requestCount == 0) {
        printf("No emergency requests registered.\n");
        return;
    }

    for (i = 0; i < requestCount; i++) {
        printf("\nRequest ID: %d\n", requests[i].id);
        printf("Patient: %s\n", requests[i].patientName);
        printf("Hospital: %s\n", requests[i].hospital);
        printf("Blood group: %s\n", requests[i].bloodGroup);
        printf("Units: %d\n", requests[i].units);
        printf("Location: %s\n", requests[i].location);
        printf("Priority: %s\n",
               requests[i].priority == 1 ? "CRITICAL" :
               requests[i].priority == 2 ? "HIGH" : "NORMAL");
        printf("Status: %s\n", requests[i].status);
    }
}

/* ---------- MAIN MENU ---------- */

int main() {
    int choice;

    loadDonors();
    loadRequests();

    printf("\n");
    printf("===============================================\n");
    printf("              BLOODCONNECT\n");
    printf("       EMERGENCY BLOOD FINDER SYSTEM\n");
    printf("===============================================\n");

    printf("\nWelcome to BloodConnect!\n");
    printf("Registered donors: %d\n", donorCount);
    printf("Registered requests: %d\n", requestCount);

    do {
        printf("\n\n============== MAIN MENU ==============\n");

        printf("1. Register New Blood Donor\n");
        printf("2. View All Donors\n");
        printf("3. Register Emergency Blood Request\n");
        printf("4. Smart Blood Donor Matching\n");
        printf("5. Update Donor Availability\n");
        printf("6. Blood Bank Verification\n");
        printf("7. Track Emergency Request\n");
        printf("8. Rare Blood Group Assistance\n");
        printf("9. View All Emergency Requests\n");
        printf("10. Generate Social Impact Report\n");
        printf("0. Exit\n");

        printf("=======================================\n");

        choice = readInt("Enter your choice: ", 0, 10);

        switch (choice) {
            case 1:
                registerDonor();
                break;

            case 2:
                viewDonors();
                break;

            case 3:
                createRequest();
                break;

            case 4:
                findMatchingDonors();
                break;

            case 5:
                updateAvailability();
                break;

            case 6:
                verifyDonor();
                break;

            case 7:
                trackRequest();
                break;

            case 8:
                rareBloodAssistance();
                break;

            case 9:
                viewRequests();
                break;

            case 10:
                impactReport();
                break;

            case 0:
                saveDonors();
                saveRequests();

                printf("\nThank you for using BLOODCONNECT!\n");
                printf("Every Second Counts. Every Donor Matters.\n");
                break;
        }

    } while (choice != 0);

    return 0;
}
