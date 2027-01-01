#include <stdio.h>
#include <string.h>

#define MAX 100
#define FEE_TRIPLE 315.00f
#define FEE_QUAD 210.00f
#define FEE_ITEM 10.00f

struct Resident{
    char studentID[15];
    char name[50];
    char roomNo[10];
    int roomCapacity;
    char applianceType[30];
    char applianceBrand[30];
    int applianceQty;
    float totalFee;
};

struct Resident residents[MAX];
int residentCount = 0;

//function prototypes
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

void clearInputBuffer(void){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

void readLine(char *buffer, int size){
    buffer[0] = '\0';
    if (fgets(buffer, size, stdin) != NULL){
        size_t len = strlen(buffer);
        if(len > 0 && buffer[len - 1] == '\n'){
            buffer[len - 1] = '\0';
        }
        else{
            clearInputBuffer();
        }
    }
}

//value returning function: computes total semester hostel fee
float calculateHostelFee(int roomCapacity, int applianceQty){
    float baseFee = (roomCapacity == 3) ? FEE_TRIPLE : FEE_QUAD;
    return baseFee + (applianceQty * FEE_ITEM);
}

//add new resident record with input validation
void addResident(void){
    if (residentCount >= MAX){
        printf("\n [!] Storage full! Maximum limit of %d residents reached.\n", MAX);
        return;
    }

    struct Resident r;

    printf("\n+-------------------------------------------------------+\n");
    printf("|               ADD NEW RESIDENT RECORD                 |\n");
    printf("+-------------------------------------------------------+\n");

    //1. studentID
    while (1){
        printf("   %-22s : ", "Student ID");
        readLine(r.studentID, sizeof(r.studentID));
        if (strlen(r.studentID) == 0){
            printf("  [!] Student ID cannot be empty. Please try again.\n");
        }
        else if (findResidentIndex(r.studentID) != -1){
            printf("  [!] Student ID '%s' already exists. Enter another ID.\n", r.studentID);
        }
        else{
            break;
        }
    }

    //2. full name
    do{
        printf("   %-22s : ", "Full Name");
        readLine(r.name, sizeof(r.name));
        if (strlen(r.name) == 0){
            printf("  [!] Name cannot be empty. Please try again.\n");
        }
    }
    while(strlen(r.name) == 0);

    //3. rooom number
    do{
        printf("   %-22s : ", "Room No (ex: B-204)");
        readLine(r.roomNo, sizeof(r.roomNo));
        if (strlen(r.roomNo) == 0){
            printf("  [!] Room number cannot be empty. Please try again.\n");
        }
    }
    while(strlen(r.roomNo) == 0);

    //4. room capacity (on;y 3 or 4 allowed)
    while (1){
        printf("  %-22s : ", "Room Type [3/4]");
        if (scanf("%d", &r.roomCapacity) != 1  || (r.roomCapacity != 3 && r.roomCapacity != 4)){
            printf("  [!] Invalid input! Enter 3 (RM315.00) or 4 (RM210.00).\n");
            clearInputBuffer();
        }
        else{
                clearInputBuffer();
                break;
        }
    }

    //5. appliance quantity
    while (1){
        printf("  %-22s : ", "Appliance Quantity");
        if (scanf("%d", &r.applianceQty) != 1  || r.applianceQty < 0){
            printf("  [!] Invalid input! Enter 0 or a positive number.\n");
            clearInputBuffer();
        }
        else{
                clearInputBuffer();
                break;
        }
    }

    //6. appliance type & brand
    if (r.applianceQty == 0){
        strcpy(r.applianceType, "None");
        strcpy(r.applianceBrand, "None");
    }
    else{
        printf("  %-22s : ", "Appliance Type");
        readLine(r.applianceType, sizeof(r.applianceType));
        if(strlen(r.applianceType) == 0) strcpy(r.applianceType, "N/A");

        printf("  %-22s : ", "Appliance Brand");
        readLine(r.applianceBrand, sizeof(r.applianceBrand));
        if(strlen(r.applianceBrand) == 0) strcpy(r.applianceBrand, "N/A");
    }

    //7. calculate fee and store record
    r.totalFee = calculateHostelFee(r.roomCapacity, r.applianceQty);
    residents[residentCount] = r;
    residentCount++;

    float baseFee = (r.roomCapacity == 3) ? FEE_TRIPLE : FEE_QUAD;
    float applianceFee = r.applianceQty * FEE_ITEM;

    printf("\n+------------------------------------------------------+\n");
    printf("|         [OK] RESIDENT REGISTERED SUCCESSFULLY        |\n");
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
    int findResidentIndex(char studentID[]){
        for(int i = 0; i < residentCount; i++){
            if(strcmp(residents[i].studentID, studentID) == 0){
                return i; //found: return the index
            }
        }
        return -1; //not found
    }

    // 9. searchResident()
    void searchResident(void){
        char id[15];

        printf("Enter Student ID to Search : ");
        readLine(id, sizeof(id));

        int i = findResidentIndex(id);

        if(i == -1){
            printf(" [!] Resident not found. \n");
            return;
        }

        printf(" %-22s : %s\n", "Student ID", residents[i].studentID);
        printf(" %-22s : %s\n", "Full Name", residents[i].name);
        printf(" %-22s : %s\n", "Room No", residents[i].roomNo);
        printf(" %-22s : %d-Person\n", "Room Type", residents[i].roomCapacity);
        printf(" %-22s : %d\n", "Appliance Quantity", residents[i].applianceQty);
        printf(" %-22s : %s\n", "Appliance Type", residents[i].applianceType);
        printf(" %-22s : %s\n", "Appliance Brand", residents[i].applianceBrand);
        printf(" %-22s : RM %.2f\n", "Total Fee", residents[i].totalFee);
    }

    // 10. updateResident()
    void updateResident(void){
        char id[15];

        printf("Enter Student ID to update: ");
        readLine(id, sizeof(id));

        //find a match
        int i = findResidentIndex(id);
        if(i == -1){
            printf(" [!] Resident not found.\n");
            return;
        }

        //if students record exist
        int choice = 0;
        printf("\n Updating record of %s\n", residents[i].name);
        printf(" [1] Room Number\n");
        printf(" [2] Room Type\n");
        printf(" [3] Appliance Details\n");
        printf(" Enter choice [1-3] : ");
        if(scanf("%d", &choice) != 1) choice = 0;
        clearInputBuffer();

        // [1] update room number
        if(choice == 1){
            char room[10];
            printf("New Room No : ");
            readLine(room, sizeof(room));
            if(strlen(room) == 0){
                printf("  [!] Room number cannot be empty. Please try again.\n");
                return;
            }
            strcpy(residents[i].roomNo, room);
        }
        // [2] update room capacity
        else if(choice == 2){
            int capacity = 0;
            printf("New Room Type [3/4] : ");
            if(scanf("%d", &capacity) != 1) capacity = 0;
            clearInputBuffer();

            if(capacity != 3 && capacity != 4){
                printf("  [!] Invalid input! Enter 3 (RM315.00) or 4 (RM210.00).\n");
                return;
            }
            residents[i].roomCapacity = capacity;
        }

        // [3] updating appliance details
        else if(choice == 3){
            int qty = -1;
            printf("New Appliance Quantity : ");
            if(scanf("%d", &qty) != 1) qty = -1;
            clearInputBuffer();
            if(qty < 0){
                printf("  [!] Invalid input! Enter 0 or a positive number.\n");
                return;
            }
            residents[i].applianceQty = qty;

            // [3] updating type & brand
            if(qty == 0){
                strcpy(residents[i].applianceType, "None");
                strcpy(residents[i].applianceBrand, "None");
            }
            else{
                printf("New Appliance Type : ");
                readLine(residents[i].applianceType, sizeof(residents[i].applianceType));
                if(strlen(residents[i].applianceType) == 0) strcpy(residents[i].applianceType, "N/A");

                printf("New Appliance Brand : ");
                readLine(residents[i].applianceBrand, sizeof(residents[i].applianceBrand));
                if(strlen(residents[i].applianceBrand) == 0) strcpy(residents[i].applianceBrand, "N/A");
            }
        }
        else{
            //if use input invalid choice
            printf(" [!] Invalid Choice.\n");
            return;
        }

        // [4] re-calculate new total fee
        residents[i].totalFee = calculateHostelFee(residents[i].roomCapacity, residents[i].applianceQty);
        printf(" [OK] Record Updated. New Total Fee : RM %.2f\n", residents[i].totalFee);
    }

    // 11. deleteResident()
    void deleteResident(void){
        char id[15];

        printf("Enter Student ID to delete: ");
        readLine(id, sizeof(id));

        int i = findResidentIndex(id);
        if(i == -1){
            printf(" [!] Resident not found.\n");
            return;
        }

        //input user decision
        char confirm[5];
        printf(" Delete %s (%s)? [Y/N] : ", residents[i].name, residents[i].studentID);
        readLine(confirm, sizeof(confirm));

        //if cancel deletion
        if(confirm[0] != 'Y' && confirm[0] != 'y'){
            printf(" Delete cancelled.\n");
            return;
        }

        //if proceed deletion
        for(int j = i; j < residentCount - 1; j++){
            residents[j] = residents[j + 1];
        }
        residentCount--;

        printf(" [OK] Resident deleted.\n");
    }
    //===========================================================================

    //===========================================================================
    // MIRRAH PART
    // generateReport(), saveToFile(), loadFromFile()
    //===========================================================================
    void generateReport(void){
        if(residentCount == 0){
            printf("\n [!] No resident records available to generate report.\n");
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
        
        for(i=0; i < residentCount; i++){
            if(residents[i].roomCapacity == 3){
                 tripleCount++;
             } else{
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
    }

    void saveToFile(void){
        FILE *file = fopen("residents.txt", "w");
        if(file == NULL){
            printf(" [!] Error: Could not open residents.txt for saving.\n");
            return;
        }

        int i;
        for(i = 0; i < residentCount; i++){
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
        printf("\n [OK] %d Resident records saved to 'residents.txt'.\n", residentCount);
    }

    void loadFromFile(void){
        FILE *file = fopen("residents.txt", "r");
        if(file == NULL){
            printf("\n [!] No existing resident records found. Starting fresh.\n");
            return;
        }

        char line[256];
        residentCount = 0;

        while(fgets(line, sizeof(line), file) != NULL && residentCount < MAX){
            struct Resident r;
            if(sscanf(line, "%14[^|]|%49[^|]|%9[^|]|%d|%29[^|]|%29[^|]|%d|%f",
                   r.studentID,
                   r.name,
                   r.roomNo,
                   &r.roomCapacity,
                   r.applianceType,
                   r.applianceBrand,
                   &r.applianceQty,
                   &r.totalFee) == 8){
                r.totalFee = calculateHostelFee(r.roomCapacity, r.applianceQty); //recalculate fee to ensure consistency
                residents[residentCount] = r;
                residentCount++;
            }
        }

        fclose(file);
        printf("\n [OK] Loaded %d Resident records from 'residents.txt'.\n", residentCount);
    }

int main(void){
    int choice = 0;

    loadFromFile(); //Mirrah's function: auto-load residents.txt

    do{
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

        if(scanf("%d", &choice) != 1){
            printf("\n  [!] Invalid choice! Please enter a number from 1 to 6.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch(choice){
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
                printf("\n  [!] Please select a valid option between 1 and 6.\n");
        }
    }
    while(choice != 6);

    return 0;
}
