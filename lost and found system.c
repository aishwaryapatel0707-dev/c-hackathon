#include <stdio.h>
#include <string.h>

#define MAX 100

struct Item {
    int id;
    char name[50];
    char category[30];
    char description[100];
    char location[50];
    char contact[20];
    char status[15];
};

struct Item items[MAX];
int count = 0;

// Report a lost or found item
void reportItem(char status[]) {

    if (count >= MAX) {
        printf("\nStorage is full!\n");
        return;
    }

    struct Item *item = &items[count];

    item->id = count + 1;

    printf("\nEnter item name: ");
    scanf(" %49[^\n]", item->name);

    printf("Enter category (Electronics/Books/ID Cards/Others): ");
    scanf(" %29[^\n]", item->category);

    printf("Enter description: ");
    scanf(" %99[^\n]", item->description);

    printf("Enter location: ");
    scanf(" %49[^\n]", item->location);

    printf("Enter contact number: ");
    scanf(" %19s", item->contact);

    strcpy(item->status, status);

    count++;

    printf("\nItem reported successfully!");
    printf("\nYour Item ID is: %d\n", item->id);
}

// Display items
void displayItems(char status[]) {

    int found = 0;

    printf("\n========== %s ITEMS ==========\n", status);

    for (int i = 0; i < count; i++) {

        if (strcmp(items[i].status, status) == 0) {

            printf("\nItem ID     : %d", items[i].id);
            printf("\nName        : %s", items[i].name);
            printf("\nCategory    : %s", items[i].category);
            printf("\nDescription : %s", items[i].description);
            printf("\nLocation    : %s", items[i].location);
            printf("\nContact     : %s", items[i].contact);
            printf("\nStatus      : %s\n", items[i].status);

            found = 1;
        }
    }

    if (!found) {
        printf("\nNo items found!\n");
    }
}

// Search by item name
void searchItem() {

    char searchName[50];
    int found = 0;

    printf("\nEnter item name to search: ");
    scanf(" %49[^\n]", searchName);

    for (int i = 0; i < count; i++) {

        if (strstr(items[i].name, searchName) != NULL) {

            printf("\nItem ID  : %d", items[i].id);
            printf("\nName     : %s", items[i].name);
            printf("\nLocation : %s", items[i].location);
            printf("\nStatus   : %s\n", items[i].status);

            found = 1;
        }
    }

    if (!found) {
        printf("\nNo matching item found!\n");
    }
}

// Search by location
void searchLocation() {

    char searchPlace[50];
    int found = 0;

    printf("\nEnter location to search: ");
    scanf(" %49[^\n]", searchPlace);

    for (int i = 0; i < count; i++) {

        if (strstr(items[i].location, searchPlace) != NULL) {

            printf("\nItem ID  : %d", items[i].id);
            printf("\nName     : %s", items[i].name);
            printf("\nLocation : %s", items[i].location);
            printf("\nStatus   : %s\n", items[i].status);

            found = 1;
        }
    }

    if (!found) {
        printf("\nNo items found at this location!\n");
    }
}

// Mark an item as returned
void returnItem() {

    int id, found = 0;

    printf("\nEnter Item ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {

        if (items[i].id == id &&
            strcmp(items[i].status, "Found") == 0) {

            strcpy(items[i].status, "Returned");

            printf("\nItem marked as returned successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nInvalid ID or item is not available for return!\n");
    }
}

// Main function
int main() {

    int choice;

    do {

        printf("\n\n================================");
        printf("\n   COLLEGE LOST AND FOUND SYSTEM");
        printf("\n================================");

        printf("\n1. Report Lost Item");
        printf("\n2. Report Found Item");
        printf("\n3. View Lost Items");
        printf("\n4. View Found Items");
        printf("\n5. Search Item by Name");
        printf("\n6. Search Item by Location");
        printf("\n7. Mark Item as Returned");
        printf("\n8. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                reportItem("Lost");
                break;

            case 2:
                reportItem("Found");
                break;

            case 3:
                displayItems("Lost");
                break;

            case 4:
                displayItems("Found");
                break;

            case 5:
                searchItem();
                break;

            case 6:
                searchLocation();
                break;

            case 7:
                returnItem();
                break;

            case 8:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 8);

    return 0;
}
