#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "tickets.dat"

struct Ticket {
    int id;
    char name[50];
    char issue[100];
    char status[20];
};


void createTicket() {
    FILE *fp = fopen(FILE_NAME, "ab");
    struct Ticket t;

    printf("Enter Ticket ID: ");
    scanf("%d", &t.id);
    getchar();

    printf("Enter Customer Name: ");
    fgets(t.name, sizeof(t.name), stdin);

    printf("Enter Issue: ");
    fgets(t.issue, sizeof(t.issue), stdin);

    strcpy(t.status, "Open");

    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);

    printf("Ticket created successfully!\n");
}


void viewTickets() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Ticket t;

    if (!fp) {
        printf("No tickets found.\n");
        return;
    }

    while (fread(&t, sizeof(t), 1, fp)) {
        printf("\nID: %d", t.id);
        printf("Name: %s", t.name);
        printf("Issue: %s", t.issue);
        printf("Status: %s\n", t.status);
    }

    fclose(fp);
}


void updateTicket() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    struct Ticket t;
    int id, found = 0;

    printf("Enter Ticket ID to update: ");
    scanf("%d", &id);

    while (fread(&t, sizeof(t), 1, fp)) {
        if (t.id == id) {
            found = 1;
            printf("Enter new status: ");
            scanf("%s", t.status);

            fseek(fp, -sizeof(t), SEEK_CUR);
            fwrite(&t, sizeof(t), 1, fp);

            printf("Ticket updated!\n");
            break;
        }
    }

    if (!found)
        printf("Ticket not found.\n");

    fclose(fp);
}


void deleteTicket() {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Ticket t;
    int id, found = 0;

    printf("Enter Ticket ID to delete: ");
    scanf("%d", &id);

    while (fread(&t, sizeof(t), 1, fp)) {
        if (t.id != id) {
            fwrite(&t, sizeof(t), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found)
        printf("Ticket deleted successfully!\n");
    else
        printf("Ticket not found.\n");
}


int main() {
    int choice;

    while (1) {
        printf("\n--- Customer Support Ticket System ---\n");
        printf("1. Create Ticket\n");
        printf("2. View Tickets\n");
        printf("3. Update Ticket\n");
        printf("4. Delete Ticket\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1: createTicket(); break;
            case 2: viewTickets(); break;
            case 3: updateTicket(); break;
            case 4: deleteTicket(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}
