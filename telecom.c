#include <stdio.h>
#include <string.h>

#define FILE_NAME "records.txt"

typedef struct {
    int id;
    char name[30];
    float amount;
} Record;

void addRecord();
void viewRecords();
void searchRecord();
void deleteRecord();
void modifyRecord();
void viewPayments();
void adminMenu();
void operatorMenu();

int main() {

    int option;
    char password[20];

    while (1) {
        printf("\n=== TELECOM BILLING SYSTEM ===\n");
        printf("1. Admin\n");
        printf("2. Operator\n");
        printf("3. Exit\n");
        scanf("%d", &option);

        if (option == 1) {
            printf("Enter Password: ");
            scanf("%s", password);

            if (strcmp(password, "admin") == 0)
                adminMenu();
            else
                printf("Invalid Password.\n");
        }

        else if (option == 2) {
            printf("Enter Password: ");
            scanf("%s", password);

            if (strcmp(password, "operator") == 0)
                operatorMenu();
            else
                printf("Invalid Password.\n");
        }

        else if (option == 3) {
            printf("Exiting System...\n");
            break;
        }

        else {
            printf("Invalid Option.\n");
        }
    }

    return 0;
}

//ADMIN Function
void adminMenu() {
    int option;

    while (1) {
        printf("\n== ADMIN MENU ==\n");

        printf("\n== Enter Option ==\n");
        printf("1. Add Record\n");
        printf("2. View Records\n");
        printf("3. Modify Record\n");
        printf("4. Delete Record\n");
        printf("5. Search Record\n");
        printf("6. View Payments\n");
        printf("7. Logout\n");

        scanf("%d", &option);

        if (option == 1){
             addRecord();
        }else if(option == 2){
             viewRecords();
        } else if (option == 3){ 
            modifyRecord();
        }else if (option == 4){
             deleteRecord();
        }else if (option == 5){
             searchRecord();
        }else if (option == 6){
             viewPayments();
        }else if (option == 7){
                break;
        } else{
             printf("Invalid Option.\n");
        }
    }
}

//OPARETOR FUNCTION
void operatorMenu() {
    int option;

    while (1) {
        printf("\n--- Operator Menu ---\n");
        printf("1. View Records\n");
        printf("2. View Payments\n");
        printf("3. Search Record\n");
        printf("4. Logout\n");
        printf("Enter Option: ");
        scanf("%d", &option);

        if (option == 1) {
            viewRecords();
        }else if (option == 2){
             viewPayments();
        }else if (option == 3){
             searchRecord();
        } else if (option == 4){
             break;
        }else {
            printf("Invalid Option.\n");
        }    
    }
}

void addRecord() {
    FILE *fp = fopen("Record.txt", "a");
    Record r;

    printf("Enter ID: \n");
    scanf("%d", &r.id);
    printf("Enter Name: \n");
    scanf("%s", r.name);
    printf("Enter Amount: \n");
    scanf("%f", &r.amount);

    fprintf(fp, "%d %s %.2f\n", r.id, r.name, r.amount);
    fclose(fp);

    printf("Record Added Successfully.\n");
}

void viewRecords() {
    FILE *fp = fopen("Record.txt", "r");
    Record r;

    if (fp == NULL) {
        printf("No Records Found.\n");
        return;
    }

    printf("\n== RECORDS ==\n");
    while (fscanf(fp, "%d %s %f", &r.id, r.name, &r.amount) != EOF) {
        printf("ID: %d | Name: %s | Amount: %.2f\n", r.id, r.name, r.amount);
    }

    fclose(fp);
}

void searchRecord() {
    FILE *fp = fopen("Record.txt", "r");
    Record r;
    int id, found = 0;

    printf("Enter ID to Search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %f", &r.id, r.name, &r.amount) != EOF) {
        if (r.id == id) {
            printf("Found -> ID:%d Name:%s Amount:%.2f\n", r.id, r.name, r.amount);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Record Not Found.\n");

    fclose(fp);
}

void deleteRecord() {
    FILE *fp = fopen("Record.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    Record r;
    int id;
    int found = 0;

    printf("Enter ID to Delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %f", &r.id, r.name, &r.amount) != EOF) {
        if (r.id != id){
            fprintf(temp, "%d %s %.2f\n", r.id, r.name, r.amount);
         } else{
            found = 1;
        }    
    }

    fclose(fp);
    fclose(temp);

    remove("Record.txt");
    rename("temp.txt","Record.txt");

    if (found)
        printf("Record Deleted Successfully.\n");
    else
        printf("Record Not Found.\n");
}

void modifyRecord() {
    FILE *fp = fopen("Record.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    Record r;
    int id;
    int found = 0;

    printf("Enter ID to Modify: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %f", &r.id, r.name, &r.amount) != EOF) {
        if (r.id == id) {
            printf("Enter New Name: ");
            scanf("%s", r.name);
            printf("Enter New Amount: ");
            scanf("%f", &r.amount);
            found = 1;
        }
        fprintf(temp, "%d %s %.2f\n", r.id, r.name, r.amount);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        printf("Record Modified Successfully.\n");
    else
        printf("Record Not Found.\n");
}

void viewPayments() {
    FILE *fp = fopen(FILE_NAME, "r");
    Record r;
    float total = 0;

    while (fscanf(fp, "%d %s %f", &r.id, r.name, &r.amount) != EOF) {
        total += r.amount;
    }

    fclose(fp);

    printf("Total Payments: %.2f\n", total);
}
