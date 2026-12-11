/*
NAME: Kuncham Harika
START DATE: 21/11/26
END DATE: 4/12/26
PROJECT NAME: AddressBook.
DESCRIPTION:A menu-driven C Address Book application with CSV file persistence ("database.csv") that supports validated contact creation, duplicate phone/email checks, prefix search, line-by-line editing, multi-match selection and deletion with array shifting, and ascending bubble-sort listing by name, phone, or email.
*/


#include <stdio.h>
#include "contact1.h"

int main() {
    int choice;
    AddressBook addressBook;
    addressBook.contactCount = 0;

    load_contact_to_file(&addressBook);

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5: {
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
            }
            case 6:
                save_contact_to_file(&addressBook);
                printf("Contacts saved. Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

