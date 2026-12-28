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
    // findResidentIndex(), searchResident(), updateResident(), deleteResident()
    //===========================================================================

    //===========================================================================
    // MIRRAH PART
    // generateReport(), saveToFile(), loadFromFile()
    //===========================================================================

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