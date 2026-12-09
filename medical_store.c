#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>

#define MAX 200
#define LOW_STOCK 10

#define MEDICINE_FILE "medicines.txt"
#define BILL_FILE "sales_bill.txt"

struct Medicine {
    char name[60];
    char batch[30];
    float price;
    int stock;
    char expiry[15];
};

struct Medicine medicines[MAX];

// Remove newline from input
void readLine(char str[], int size) {
    if (fgets(str, size, stdin) != NULL) {
        str[strcspn(str, "\n")] = '\0';
    }
}

// Clear input buffer
void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Convert DD-MM-YYYY into time
time_t convertDate(char date[]) {
    int d, m, y;

    if (sscanf(date, "%d-%d-%d", &d, &m, &y) != 3)
        return (time_t)-1;

    if (y < 1900 || m < 1 || m > 12 ||
        d < 1 || d > 31)
        return (time_t)-1;

    struct tm t = {0};

    t.tm_mday = d;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_isdst = -1;

    time_t result = mktime(&t);

    if (result == (time_t)-1)
        return (time_t)-1;

    struct tm *check = localtime(&result);

    if (check == NULL ||
        check->tm_mday != d ||
        check->tm_mon != m - 1 ||
        check->tm_year != y - 1900)
        return (time_t)-1;

    return result;
}

// Load medicines from file
int loadMedicines() {
    FILE *fp = fopen(MEDICINE_FILE, "r");

    int count = 0;

    if (fp == NULL)
        return 0;

    while (count < MAX &&
        fscanf(fp, "%59[^|]|%29[^|]|%f|%d|%14[^\n]\n",
        medicines[count].name,
        medicines[count].batch,
        &medicines[count].price,
        &medicines[count].stock,
        medicines[count].expiry) == 5) {

        count++;
    }

    fclose(fp);

    return count;
}

// Save medicines to file
void saveMedicines(int count) {
    FILE *fp = fopen(MEDICINE_FILE, "w");

    if (fp == NULL) {
        printf("Error saving medicine records!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s|%s|%.2f|%d|%s\n",
            medicines[i].name,
            medicines[i].batch,
            medicines[i].price,
            medicines[i].stock,
            medicines[i].expiry);
    }

    fclose(fp);
}

// Add medicine
void addMedicine(int *count) {

    if (*count >= MAX) {
        printf("\nStorage is full!\n");
        return;
    }

    struct Medicine m;

    printf("\nEnter medicine name: ");
    readLine(m.name, sizeof(m.name));

    if (strlen(m.name) == 0 ||
        strchr(m.name, '|') != NULL) {
        printf("Invalid medicine name!\n");
        return;
    }

    printf("Enter batch number: ");
    readLine(m.batch, sizeof(m.batch));

    if (strlen(m.batch) == 0 ||
        strchr(m.batch, '|') != NULL) {
        printf("Invalid batch number!\n");
        return;
    }

    for (int i = 0; i < *count; i++) {
        if (strcasecmp(medicines[i].name, m.name) == 0 &&
            strcasecmp(medicines[i].batch, m.batch) == 0) {

            printf("\nThis medicine batch already exists!\n");
            return;
        }
    }

    printf("Enter price: ");

    if (scanf("%f", &m.price) != 1 || m.price <= 0) {
        printf("Invalid price!\n");
        clearInput();
        return;
    }

    printf("Enter stock quantity: ");

    if (scanf("%d", &m.stock) != 1 || m.stock < 0) {
        printf("Invalid stock!\n");
        clearInput();
        return;
    }

    clearInput();

    printf("Enter expiry date (DD-MM-YYYY): ");
    readLine(m.expiry, sizeof(m.expiry));

    if (convertDate(m.expiry) == (time_t)-1) {
        printf("Invalid expiry date!\n");
        return;
    }

    medicines[*count] = m;
    (*count)++;

    saveMedicines(*count);

    printf("\nMedicine added successfully!\n");
}

// Display medicines
void displayMedicines(int count) {

    printf("\n========== MEDICINE INVENTORY ==========\n");

    if (count == 0) {
        printf("No medicines available!\n");
        return;
    }

    printf("%-20s %-12s %-10s %-8s %-12s\n",
        "Medicine", "Batch", "Price", "Stock", "Expiry");

    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {

        printf("%-20s %-12s %-10.2f %-8d %-12s\n",
            medicines[i].name,
            medicines[i].batch,
            medicines[i].price,
            medicines[i].stock,
            medicines[i].expiry);
    }
}

// Search medicine
void searchMedicine(int count) {

    char name[60];
    int found = 0;

    printf("\nEnter medicine name to search: ");
    readLine(name, sizeof(name));

    for (int i = 0; i < count; i++) {

        if (strcasecmp(medicines[i].name, name) == 0) {

            printf("\nMedicine Found!\n");
            printf("Name: %s\n", medicines[i].name);
            printf("Batch: %s\n", medicines[i].batch);
            printf("Price: Rs. %.2f\n", medicines[i].price);
            printf("Stock: %d\n", medicines[i].stock);
            printf("Expiry: %s\n", medicines[i].expiry);

            found = 1;
        }
    }

    if (!found) {
        printf("\nMedicine not found!\n");
    }
}

// Sell medicine and generate bill
void sellMedicine(int count) {

    char name[60];
    char batch[30];

    int quantity;
    int found = -1;

    printf("\nEnter medicine name: ");
    readLine(name, sizeof(name));

    printf("Enter batch number: ");
    readLine(batch, sizeof(batch));

    for (int i = 0; i < count; i++) {

        if (strcasecmp(medicines[i].name, name) == 0 &&
            strcasecmp(medicines[i].batch, batch) == 0) {

            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("\nMedicine not found! Check name and batch number.\n");
        return;
    }

    time_t expiry = convertDate(medicines[found].expiry);
    time_t now = time(NULL);

    struct tm today = *localtime(&now);
    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;

    time_t todayStart = mktime(&today);

    if (expiry < todayStart) {
        printf("\nCannot sell expired medicine!\n");
        return;
    }

    if (medicines[found].stock == 0) {
        printf("\nMedicine is out of stock!\n");
        return;
    }

    printf("Available stock: %d\n", medicines[found].stock);

    printf("Enter quantity: ");

    if (scanf("%d", &quantity) != 1 || quantity <= 0) {
        printf("Invalid quantity!\n");
        clearInput();
        return;
    }

    clearInput();

    if (quantity > medicines[found].stock) {
        printf("\nInsufficient stock!\n");
        return;
    }

    float total = quantity * medicines[found].price;

    FILE *bill = fopen(BILL_FILE, "a");

    if (bill == NULL) {
        printf("Unable to create bill!\n");
        return;
    }

    medicines[found].stock -= quantity;

    saveMedicines(count);

    time_t current = time(NULL);
    char *date = ctime(&current);

    printf("\n========== CUSTOMER BILL ==========\n");

    printf("Date: %s", date);
    printf("Medicine: %s\n", medicines[found].name);
    printf("Batch: %s\n", medicines[found].batch);
    printf("Quantity: %d\n", quantity);
    printf("Price: Rs. %.2f\n", medicines[found].price);

    printf("-----------------------------------\n");

    printf("TOTAL AMOUNT: Rs. %.2f\n", total);

    printf("===================================\n");

    fprintf(bill,
        "Medicine: %s | Batch: %s | Quantity: %d | Total: Rs. %.2f\n",
        medicines[found].name,
        medicines[found].batch,
        quantity,
        total);

    fclose(bill);

    printf("Stock updated successfully!\n");
}

// Low stock alert
void lowStock(int count) {

    int found = 0;

    printf("\n========== LOW STOCK ALERT ==========\n");

    for (int i = 0; i < count; i++) {

        if (medicines[i].stock <= LOW_STOCK) {

            printf("Medicine: %s\n", medicines[i].name);
            printf("Batch: %s\n", medicines[i].batch);
            printf("Available stock: %d\n\n", medicines[i].stock);

            found = 1;
        }
    }

    if (!found) {
        printf("No low stock medicines!\n");
    }
}

// Expiry alert within next 30 days
void expiryAlert(int count) {

    time_t now = time(NULL);

    struct tm today = *localtime(&now);

    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;

    time_t start = mktime(&today);
    time_t end = start + (30 * 24 * 60 * 60);

    int found = 0;

    printf("\n========== EXPIRY ALERT ==========\n");

    for (int i = 0; i < count; i++) {

        time_t expiry = convertDate(medicines[i].expiry);

        if (expiry != (time_t)-1 &&
            expiry >= start &&
            expiry <= end) {

            printf("Medicine: %s\n", medicines[i].name);
            printf("Batch: %s\n", medicines[i].batch);
            printf("Expiry date: %s\n\n", medicines[i].expiry);

            found = 1;
        }
    }

    if (!found) {
        printf("No medicines expiring within the next 30 days!\n");
    }
}

// Main function
int main() {

    int count = loadMedicines();
    int choice;

    printf("\n========================================\n");
    printf("       MEDICAL STORE MANAGEMENT\n");
    printf("========================================\n");

    do {

        printf("\n--------------- MAIN MENU ---------------\n");

        printf("1. Add Medicine\n");
        printf("2. Display All Medicines\n");
        printf("3. Search Medicine\n");
        printf("4. Sell Medicine / Generate Bill\n");
        printf("5. Low Stock Alert\n");
        printf("6. Expiry Alert (Next 30 Days)\n");
        printf("7. Exit\n");

        printf("-----------------------------------------\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("Invalid input! Enter a number.\n");
            clearInput();
            continue;
        }

        clearInput();

        switch (choice) {

            case 1:
                addMedicine(&count);
                break;

            case 2:
                displayMedicines(count);
                break;

            case 3:
                searchMedicine(count);
                break;

            case 4:
                sellMedicine(count);
                break;

            case 5:
                lowStock(count);
                break;

            case 6:
                expiryAlert(count);
                break;

            case 7:
                printf("\nThank you for using Medical Store Management!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 7);

    return 0;
}