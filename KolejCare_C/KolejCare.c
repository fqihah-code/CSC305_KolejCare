#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FEE_TRIPLE 315.00f
#define FEE_QUAD 210.00f
#define FEE_ITEM 10.00f

// Terminal colours
#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"

struct Resident {
    char studentID[15];
    char name[50];
    char roomNo[10];
    int roomCapacity;
    char applianceType[100];
    char applianceBrand[100];
    int applianceQty;
    float totalFee;
};

struct Resident residents[MAX];
int residentCount = 0;

// Function prototypes
void clearInputBuffer(void);
void readLine(char *buffer, int size);
float calculateHostelFee(int roomCapacity, int applianceQty);
void addResident(void);

int findResidentIndex(char studentID[]);
void searchResident(void);
void updateResident(void);
void deleteResident(void);

void generateReport(void);
void saveToFile(void);
void loadFromFile(void);

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void readLine(char *buffer, int size) {
    buffer[0] = '\0';
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            clearInputBuffer();
        }
    }
}

// Value-returning function: computes total semester hostel fee
float calculateHostelFee(int roomCapacity, int applianceQty) {
    float baseFee = (roomCapacity == 3) ? FEE_TRIPLE : FEE_QUAD;
    return baseFee + (applianceQty * FEE_ITEM);
}

// Add new resident record with input validation
void addResident(void) {
    if (residentCount >= MAX) {
        printf("\n" RED "  [!] Storage full! Maximum limit of %d residents reached." RESET "\n\n", MAX);
        return;
    }

    struct Resident r;

    printf("\n+-------------------------------------------------------+\n");
    printf("|               ADD NEW RESIDENT RECORD                 |\n");
    printf("+-------------------------------------------------------+\n");

    // 1. Student ID
    while (1) {
        printf("  %-22s : ", "Student ID");
        readLine(r.studentID, sizeof(r.studentID));
        if (strlen(r.studentID) == 0) {
            printf("\n" RED "  [!] Student ID cannot be empty. Please try again." RESET "\n\n");
        } else if (findResidentIndex(r.studentID) != -1) {
            printf("\n" RED "  [!] Student ID '%s' already exists. Enter another ID." RESET "\n\n", r.studentID);
        } else {
            break;
        }
    }

    // 2. Full Name
    do {
        printf("  %-22s : ", "Full Name");
        readLine(r.name, sizeof(r.name));
        if (strlen(r.name) == 0) {
            printf("\n" RED "  [!] Name cannot be empty. Please try again." RESET "\n\n");
        }
    } while (strlen(r.name) == 0);

    // 3. Room Number
    do {
        printf("  %-22s : ", "Room No (ex: B-204)");
        readLine(r.roomNo, sizeof(r.roomNo));
        if (strlen(r.roomNo) == 0) {
            printf("\n" RED "  [!] Room number cannot be empty. Please try again." RESET "\n\n");
        }
    } while (strlen(r.roomNo) == 0);

    // 4. Room Capacity (only 3 or 4 allowed)
    while (1) {
        printf("  %-22s : ", "Room Type [3/4]");
        if (scanf("%d", &r.roomCapacity) != 1 || (r.roomCapacity != 3 && r.roomCapacity != 4)) {
            printf("\n" RED "  [!] Invalid input! Enter 3 (RM315.00) or 4 (RM210.00)." RESET "\n\n");
            clearInputBuffer();
        } else {
            clearInputBuffer();
            break;
        }
    }

    // 5. Appliance Quantity
    while (1) {
        printf("  %-22s : ", "Appliance Quantity");
        if (scanf("%d", &r.applianceQty) != 1 || r.applianceQty < 0) {
            printf("\n" RED "  [!] Invalid input! Enter 0 or a positive number." RESET "\n\n");
            clearInputBuffer();
        } else {
            clearInputBuffer();
            break;
        }
    }

    // 6. Appliance Type & Brand (loops once per appliance)
    if (r.applianceQty == 0) {
        strcpy(r.applianceType, "None");
        strcpy(r.applianceBrand, "None");
    } else {
        char tempType[30], tempBrand[30];
        int a;
        r.applianceType[0] = '\0';
        r.applianceBrand[0] = '\0';

        for (a = 0; a < r.applianceQty; a++) {
            printf("\n  --- Appliance %d of %d ---\n", a + 1, r.applianceQty);

            printf("  %-22s : ", "Appliance Type");
            readLine(tempType, sizeof(tempType));
            if (strlen(tempType) == 0) strcpy(tempType, "N/A");

            printf("  %-22s : ", "Appliance Brand");
            readLine(tempBrand, sizeof(tempBrand));
            if (strlen(tempBrand) == 0) strcpy(tempBrand, "N/A");

            if (a > 0) {
                strncat(r.applianceType, ", ", sizeof(r.applianceType) - strlen(r.applianceType) - 1);
                strncat(r.applianceBrand, ", ", sizeof(r.applianceBrand) - strlen(r.applianceBrand) - 1);
            }
            strncat(r.applianceType, tempType, sizeof(r.applianceType) - strlen(r.applianceType) - 1);
            strncat(r.applianceBrand, tempBrand, sizeof(r.applianceBrand) - strlen(r.applianceBrand) - 1);
        }
    }

    // 7. Calculate fee and store record
    r.totalFee = calculateHostelFee(r.roomCapacity, r.applianceQty);
    residents[residentCount] = r;
    residentCount++;

    float baseFee = (r.roomCapacity == 3) ? FEE_TRIPLE : FEE_QUAD;
    float applianceFee = r.applianceQty * FEE_ITEM;

    printf("\n+------------------------------------------------------+\n");
    printf(GREEN "|         [OK] RESIDENT REGISTERED SUCCESSFULLY        |" RESET "\n");
    printf("+------------------------------------------------------+\n");
    printf("  %-22s : %s\n", "Student ID", r.studentID);
    printf("  %-22s : %s\n", "Full Name", r.name);
    printf("  %-22s : %s (%d-Person Room)\n", "Room Allocation", r.roomNo, r.roomCapacity);
    printf("  %-22s : %s (%s) x %d\n", "Electrical Appliance", r.applianceType, r.applianceBrand, r.applianceQty);
    printf("  ------------------------------------------------------\n");
    printf("  %-22s : RM %7.2f\n", "Base Room Fee", baseFee);
    printf("  %-22s : RM %7.2f (%d x RM10.00)\n", "Appliance Charge", applianceFee, r.applianceQty);
    printf("  %-22s : RM %7.2f\n", "TOTAL SEMESTER FEE", r.totalFee);
    printf("+------------------------------------------------------+\n");
}

//===========================================================================
// HARRIS PART
// 8. findResidentIndex()
int findResidentIndex(char studentID[]) {
    int i;
    for (i = 0; i < residentCount; i++) {
        if (strcmp(residents[i].studentID, studentID) == 0) {
            return i; // found: return the index
        }
    }
    return -1; // not found
}

// 9. searchResident()
void searchResident(void) {
    char id[15];

    printf("\n  Enter Student ID to Search : ");
    readLine(id, sizeof(id));

    int i = findResidentIndex(id);

    if (i == -1) {
        printf("\n" RED "  [!] Resident not found." RESET "\n");
        return;
    }

    printf("\n  %-22s : %s\n", "Student ID", residents[i].studentID);
    printf("  %-22s : %s\n", "Full Name", residents[i].name);
    printf("  %-22s : %s\n", "Room No", residents[i].roomNo);
    printf("  %-22s : %d-Person\n", "Room Type", residents[i].roomCapacity);
    printf("  %-22s : %d\n", "Appliance Quantity", residents[i].applianceQty);
    printf("  %-22s : %s\n", "Appliance Type", residents[i].applianceType);
    printf("  %-22s : %s\n", "Appliance Brand", residents[i].applianceBrand);
    printf("  %-22s : RM %.2f\n", "Total Fee", residents[i].totalFee);
}

// 10. updateResident()
void updateResident(void) {
    char id[15];

    printf("\n  Enter Student ID to update: ");
    readLine(id, sizeof(id));

    // Find a match
    int i = findResidentIndex(id);
    if (i == -1) {
        printf("\n" RED "  [!] Resident not found." RESET "\n");
        return;
    }

    // If student's record exists
    int choice = 0;
    printf("\n  Updating record of %s\n", residents[i].name);
    printf("  [1] Room Number\n");
    printf("  [2] Room Type\n");
    printf("  [3] Appliance Details\n");
    printf("  Enter choice [1-3] : ");
    if (scanf("%d", &choice) != 1) choice = 0;
    clearInputBuffer();

    // [1] Update room number
    if (choice == 1) {
        char room[10];
        printf("\n  New Room No : ");
        readLine(room, sizeof(room));
        if (strlen(room) == 0) {
            printf("\n" RED "  [!] Room number cannot be empty. Please try again." RESET "\n");
            return;
        }
        strcpy(residents[i].roomNo, room);
    }
    // [2] Update room capacity
    else if (choice == 2) {
        int capacity = 0;
        printf("\n  New Room Type [3/4] : ");
        if (scanf("%d", &capacity) != 1) capacity = 0;
        clearInputBuffer();

        if (capacity != 3 && capacity != 4) {
            printf("\n" RED "  [!] Invalid input! Enter 3 (RM315.00) or 4 (RM210.00)." RESET "\n");
            return;
        }
        residents[i].roomCapacity = capacity;
    }
    // [3] Update appliance details
    else if (choice == 3) {
        int qty = -1;
        printf("\n  New Appliance Quantity : ");
        if (scanf("%d", &qty) != 1) qty = -1;
        clearInputBuffer();
        if (qty < 0) {
            printf("\n" RED "  [!] Invalid input! Enter 0 or a positive number." RESET "\n");
            return;
        }
        residents[i].applianceQty = qty;

        if (qty == 0) {
            strcpy(residents[i].applianceType, "None");
            strcpy(residents[i].applianceBrand, "None");
        } else {
            char tempType[30], tempBrand[30];
            int a;
            residents[i].applianceType[0] = '\0';
            residents[i].applianceBrand[0] = '\0';

            for (a = 0; a < qty; a++) {
                printf("\n  --- Appliance %d of %d ---\n", a + 1, qty);

                printf("  %-22s : ", "New Appliance Type");
                readLine(tempType, sizeof(tempType));
                if (strlen(tempType) == 0) strcpy(tempType, "N/A");

                printf("  %-22s : ", "New Appliance Brand");
                readLine(tempBrand, sizeof(tempBrand));
                if (strlen(tempBrand) == 0) strcpy(tempBrand, "N/A");

                if (a > 0) {
                    strncat(residents[i].applianceType, ", ", sizeof(residents[i].applianceType) - strlen(residents[i].applianceType) - 1);
                    strncat(residents[i].applianceBrand, ", ", sizeof(residents[i].applianceBrand) - strlen(residents[i].applianceBrand) - 1);
                }
                strncat(residents[i].applianceType, tempType, sizeof(residents[i].applianceType) - strlen(residents[i].applianceType) - 1);
                strncat(residents[i].applianceBrand, tempBrand, sizeof(residents[i].applianceBrand) - strlen(residents[i].applianceBrand) - 1);
            }
        }
    } else {
        printf("\n" RED "  [!] Invalid Choice." RESET "\n");
        return;
    }

    // Re-calculate new total fee
    residents[i].totalFee = calculateHostelFee(residents[i].roomCapacity, residents[i].applianceQty);
    printf("\n" GREEN "  [OK] Record Updated. New Total Fee : RM %.2f" RESET "\n", residents[i].totalFee);
}

// 11. deleteResident()
void deleteResident(void) {
    char id[15];

    printf("\n  Enter Student ID to delete: ");
    readLine(id, sizeof(id));

    int i = findResidentIndex(id);
    if (i == -1) {
        printf("\n" RED "  [!] Resident not found." RESET "\n");
        return;
    }

    char confirm[5];
    printf("\n  Delete %s (%s)? [Y/N] : ", residents[i].name, residents[i].studentID);
    readLine(confirm, sizeof(confirm));

    if (confirm[0] != 'Y' && confirm[0] != 'y') {
        printf("\n  Delete cancelled.\n");
        return;
    }

    int j;
    for (j = i; j < residentCount - 1; j++) {
        residents[j] = residents[j + 1];
    }
    residentCount--;

    printf("\n" GREEN "  [OK] Resident deleted." RESET "\n");
}
//===========================================================================

//===========================================================================
// MIRRAH PART
// generateReport(), saveToFile(), loadFromFile()
//===========================================================================
void generateReport(void) {
    if (residentCount == 0) {
    printf("\n" RED "  [!] No resident records available to generate report." RESET "\n");

    FILE *ftxt = fopen("report.txt", "w");
    if (ftxt != NULL) {
        fprintf(ftxt, "KOLEJCARE COLLEGE SUMMARY REPORT\n");
        fprintf(ftxt, "No resident records available.\n");
        fclose(ftxt);
    }
    return;
}

    int i;
    int tripleCount = 0;
    int quadCount = 0;
    int totalAppliance = 0;
    float totalRevenue = 0.0f;

    printf("\n+----------------------------------------------------------------------------------------------+\n");
    printf("|                              KOLEJCARE COLLEGE SUMMARY REPORT                                |\n");
    printf("+----------------------------------------------------------------------------------------------+\n");
    printf("| %-12s | %-20s | %-8s | %-6s | %-15s | %-3s | %-10s |\n",
           "Student ID", "Full Name", "Room No", "Type", "Appliance", "Qty", "Total Fee");
    printf("+----------------------------------------------------------------------------------------------+\n");

    for (i = 0; i < residentCount; i++) {
        if (residents[i].roomCapacity == 3) {
            tripleCount++;
        } else {
            quadCount++;
        }
        totalAppliance += residents[i].applianceQty;
        totalRevenue += residents[i].totalFee;

        printf("| %-12s | %-20.20s | %-8s | %d-Pax  | %-15.15s | %-3d | RM %7.2f |\n",
               residents[i].studentID,
               residents[i].name,
               residents[i].roomNo,
               residents[i].roomCapacity,
               residents[i].applianceType,
               residents[i].applianceQty,
               residents[i].totalFee);
    }

    printf("+----------------------------------------------------------------------------------------------+\n");
    printf("  Total Residents             : %d\n", residentCount);
    printf("  Triple Room Residents (315) : %d\n", tripleCount);
    printf("  Quad Room Residents (210)   : %d\n", quadCount);
    printf("  Total Appliances            : %d\n", totalAppliance);
    printf("  Total Revenue               : RM %.2f\n", totalRevenue);
    printf("+----------------------------------------------------------------------------------------------+\n");

    char saveChoice;
    printf("\nSave this report to report.txt? (Y/N): ");
    scanf(" %c", &saveChoice);
    clearInputBuffer();

    if (saveChoice == 'Y' || saveChoice == 'y') {
        FILE *ftxt = fopen("report.txt", "w");
        if (ftxt == NULL) {
            printf("\n" RED "  [!] Error: Could not save report.txt." RESET "\n");
        } else {
            fprintf(ftxt, "+----------------------------------------------------------------------------------------------+\n");
            fprintf(ftxt, "|                              KOLEJCARE COLLEGE SUMMARY REPORT                                |\n");
            fprintf(ftxt, "+----------------------------------------------------------------------------------------------+\n");
            fprintf(ftxt, "| %-12s | %-20s | %-8s | %-6s | %-15s | %-3s | %-10s |\n",
                    "Student ID", "Full Name", "Room No", "Type", "Appliance", "Qty", "Total Fee");
            fprintf(ftxt, "+----------------------------------------------------------------------------------------------+\n");

            for (i = 0; i < residentCount; i++) {
                fprintf(ftxt, "| %-12s | %-20.20s | %-8s | %d-Pax  | %-15.15s | %-3d | RM %7.2f |\n",
                        residents[i].studentID,
                        residents[i].name,
                        residents[i].roomNo,
                        residents[i].roomCapacity,
                        residents[i].applianceType,
                        residents[i].applianceQty,
                        residents[i].totalFee);
            }

            fprintf(ftxt, "+----------------------------------------------------------------------------------------------+\n");
            fprintf(ftxt, "  Total Residents             : %d\n", residentCount);
            fprintf(ftxt, "  Triple Room Residents (315) : %d\n", tripleCount);
            fprintf(ftxt, "  Quad Room Residents (210)   : %d\n", quadCount);
            fprintf(ftxt, "  Total Appliances            : %d\n", totalAppliance);
            fprintf(ftxt, "  Total Revenue               : RM %.2f\n", totalRevenue);
            fprintf(ftxt, "+----------------------------------------------------------------------------------------------+\n");

            fclose(ftxt);
            printf("\n" GREEN "  [OK] Summary report saved to 'report.txt'." RESET "\n");
        }
    }
}

void saveToFile(void) {
    FILE *file = fopen("residents.txt", "w");
    if (file == NULL) {
        printf("\n" RED "  [!] Error: Could not open residents.txt for saving." RESET "\n");
        return;
    }

    fprintf(file, "StudentID|Name|RoomNo|RoomCapacity|ApplianceType|ApplianceBrand|ApplianceQty|TotalFee\n");

    int i;
    for (i = 0; i < residentCount; i++) {
        fprintf(file, "%s|%s|%s|%d|%s|%s|%d|%.2f\n",
                residents[i].studentID,
                residents[i].name,
                residents[i].roomNo,
                residents[i].roomCapacity,
                residents[i].applianceType,
                residents[i].applianceBrand,
                residents[i].applianceQty,
                residents[i].totalFee);
    }

    fclose(file);
    printf("\n" GREEN "  [OK] %d Resident records saved to 'residents.txt'." RESET "\n", residentCount);
}

void loadFromFile(void) {
    FILE *file = fopen("residents.txt", "r");
    if (file == NULL) {
        printf("\n" RED "  [!] No existing resident records found. Starting fresh." RESET "\n");
        return;
    }

    char line[350];
    residentCount = 0;

    while (fgets(line, sizeof(line), file) != NULL && residentCount < MAX) {
        if (strncmp(line, "StudentID|", 10) == 0) {
            continue; // skip header row
        }

        struct Resident r;
        if (sscanf(line, "%14[^|]|%49[^|]|%9[^|]|%d|%99[^|]|%99[^|]|%d|%f",
                   r.studentID,
                   r.name,
                   r.roomNo,
                   &r.roomCapacity,
                   r.applianceType,
                   r.applianceBrand,
                   &r.applianceQty,
                   &r.totalFee) == 8) {
            if ((r.roomCapacity == 3 || r.roomCapacity == 4) && r.applianceQty >= 0) {
                r.totalFee = calculateHostelFee(r.roomCapacity, r.applianceQty);
                residents[residentCount] = r;
                residentCount++;
            }
        }
    }

    fclose(file);
    printf("\n" GREEN "  [OK] Loaded %d Resident records from 'residents.txt'." RESET "\n", residentCount);
}

int main(void) {
    int choice = 0;

    system(""); // lets the Windows terminal show colours
    loadFromFile(); // Auto-load residents.txt

    do {
        printf("\n========================================================\n");
        printf("       KOLEJCARE: RESIDENTIAL COLLEGE SYSTEM (C)        \n");
        printf("========================================================\n");
        printf("  [1] Add New Resident\n");
        printf("  [2] Search Resident by Student ID\n");
        printf("  [3] Update Resident Record\n");
        printf("  [4] Delete Resident Record\n");
        printf("  [5] Generate College Summary Report\n");
        printf("  [6] Save & Exit\n");
        printf("========================================================\n");
        printf("  Enter your choice [1-6]: ");

        if (scanf("%d", &choice) != 1) {
            printf("\n" RED "  [!] Invalid choice! Please enter a number from 1 to 6." RESET "\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addResident();    break;
            case 2: searchResident(); break;
            case 3: updateResident(); break;
            case 4: deleteResident(); break;
            case 5: generateReport(); break;
            case 6:
                saveToFile();
                printf("\n  Thank you for using KolejCare. Goodbye!\n\n");
                break;
            default:
                printf("\n" RED "  [!] Please select a valid option between 1 and 6." RESET "\n");
        }
    } while (choice != 6);

    return 0;
}
