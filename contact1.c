#include "contact1.h"

// Function to sort and display all contacts
void listContacts(AddressBook *addressBook, int sortCriteria) {
    if (addressBook->contactCount == 0) {
        printf("Address book is empty.\n");
        return;
    }

    if (sortCriteria < 1 || sortCriteria > 3) {
        printf("Invalid sort choice.\n");
        return;
    }

    int i, j;
    Contact temp;

    // Bubble sort to arrange contacts in ascending order (A to Z / low to high)
    for (i = 0; i < addressBook->contactCount - 1; i++) {
        for (j = 0; j < addressBook->contactCount - i - 1; j++) {
            int cmp = 0;
            if (sortCriteria == 1) {
                cmp = strcasecmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
            } else if (sortCriteria == 2) {
                cmp = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
            } else if (sortCriteria == 3) {
                cmp = strcasecmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
            }

            if (cmp > 0) {
                temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    // Print all sorted contacts line by line
    printf("\n--- Contacts List ---\n");
    for (i = 0; i < addressBook->contactCount; i++) {
        printf("\nContact %d:\n", i + 1);
        printf("Name   : %s\n", addressBook->contacts[i].name);
        printf("Mobile : %s\n", addressBook->contacts[i].phone);
        printf("Email  : %s\n", addressBook->contacts[i].email);
    }
}

// Function to create a new contact with validation
void createContact(AddressBook *addressBook) {
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full!\n");
        return;
    }

    int idx = addressBook->contactCount;
    int i, valid, len, atCount, atIndex, duplicate;

    // Step 1: Take name and check only alphabets and spaces are present
    while (1) {
        printf("Enter valid name: ");
        scanf(" %[^\n]", addressBook->contacts[idx].name);
        valid = 1;
        len = strlen(addressBook->contacts[idx].name);
        if (len == 0) valid = 0;

        for (i = 0; i < len; i++) {
            if (!isalpha(addressBook->contacts[idx].name[i]) && addressBook->contacts[idx].name[i] != ' ') {
                valid = 0;
                break;
            }
        }
        if (valid == 1) break;
        printf("Invalid data entered! Try again.\n");
    }

    // Step 2: Take mobile number, check 10 digits starting with 6-9, and check duplicates
    while (1) {
        printf("Enter valid mobile number (10 digits, starts with 6-9): ");
        scanf(" %[^\n]", addressBook->contacts[idx].phone);
        valid = 1;
        len = strlen(addressBook->contacts[idx].phone);

        if (len != 10 || addressBook->contacts[idx].phone[0] < '6' || addressBook->contacts[idx].phone[0] > '9') {
            valid = 0;
        } else {
            for (i = 0; i < len; i++) {
                if (!isdigit(addressBook->contacts[idx].phone[i])) {
                    valid = 0;
                    break;
                }
            }
        }

        if (valid == 0) {
            printf("Invalid data entered! Try again.\n");
            continue;
        }

        // Check if mobile number already exists
        duplicate = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].phone, addressBook->contacts[idx].phone) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate == 1) {
            printf("Mobile number already exists! Try again.\n");
        } else {
            break;
        }
    }

    // Step 3: Take email, check '@' and strict '.com' ending, and check duplicates
    while (1) {
        printf("Enter valid email: ");
        scanf(" %[^\n]", addressBook->contacts[idx].email);
        valid = 1;
        atCount = 0;
        atIndex = -1;
        len = strlen(addressBook->contacts[idx].email);

        if (len < 7 || strcmp(&addressBook->contacts[idx].email[len - 4], ".com") != 0) {
            valid = 0;
        } else {
            for (i = 0; i < len; i++) {
                if (addressBook->contacts[idx].email[i] == ' ') {
                    valid = 0;
                    break;
                }
                if (addressBook->contacts[idx].email[i] == '@') {
                    if (i == 0) valid = 0;
                    atCount++;
                    atIndex = i;
                }
            }
            if (atCount != 1 || (len - 4) - atIndex <= 1) valid = 0;
        }

        if (valid == 0) {
            printf("Invalid data entered! Try again.\n");
            continue;
        }

        // Check if email already exists
        duplicate = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
            if (strcasecmp(addressBook->contacts[i].email, addressBook->contacts[idx].email) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate == 1) {
            printf("Email already exists! Try again.\n");
        } else {
            break;
        }
    }

    addressBook->contactCount++;
    printf("Contact created successfully!\n");
}

// Function to search a contact by name, mobile number, or email
// Function to search contacts by starting letters/digits (case-insensitive)
void searchContact(AddressBook *addressBook) {
    if (addressBook->contactCount == 0) {
        printf("Address book is empty.\n");
        return;
    }

    int choice, i, valid, len, found = 0;
    char query[50];

    printf("\nHow would you like to search?\n1. Name\n2. Mobile Number\n3. Email\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        while (1) {
            printf("Enter name (full or starting letters): ");
            scanf(" %[^\n]", query);
            valid = 1;
            len = strlen(query);
            if (len == 0) valid = 0;
            for (i = 0; i < len; i++) {
                if (!isalpha(query[i]) && query[i] != ' ') {
                    valid = 0;
                    break;
                }
            }
            if (valid == 1) break;
            printf("Invalid data entered! Try again.\n");
        }
    } else if (choice == 2) {
        while (1) {
            printf("Enter mobile number (full or starting digits): ");
            scanf(" %[^\n]", query);
            valid = 1;
            len = strlen(query);
            if (len == 0 || len > 10 || query[0] < '6' || query[0] > '9') {
                valid = 0;
            } else {
                for (i = 0; i < len; i++) {
                    if (!isdigit(query[i])) {
                        valid = 0;
                        break;
                    }
                }
            }
            if (valid == 1) break;
            printf("Invalid data entered! Try again.\n");
        }
    } else if (choice == 3) {
        while (1) {
            printf("Enter email (full or starting letters): ");
            scanf(" %[^\n]", query);
            valid = 1;
            len = strlen(query);
            if (len == 0) valid = 0;
            for (i = 0; i < len; i++) {
                if (query[i] == ' ') {
                    valid = 0;
                    break;
                }
            }
            if (valid == 1) break;
            printf("Invalid data entered! Try again.\n");
        }
    } else {
        printf("Invalid choice.\n");
        return;
    }

    // Compare starting characters and print exact contact position (i + 1)
    printf("\n--- Search Results ---\n");
    for (i = 0; i < addressBook->contactCount; i++) {
        int match = 0;
        if (choice == 1 && strncasecmp(addressBook->contacts[i].name, query, strlen(query)) == 0) {
            match = 1;
        } else if (choice == 2 && strncmp(addressBook->contacts[i].phone, query, strlen(query)) == 0) {
            match = 1;
        } else if (choice == 3 && strncasecmp(addressBook->contacts[i].email, query, strlen(query)) == 0) {
            match = 1;
        }

        if (match == 1) {
            printf("\nContact %d:\n", i + 1);
            printf("Name   : %s\n", addressBook->contacts[i].name);
            printf("Mobile : %s\n", addressBook->contacts[i].phone);
            printf("Email  : %s\n", addressBook->contacts[i].email);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Contact not found.\n");
    }
}

// Function to search matching contacts by starting letters/digits and edit selected contact
void editContact(AddressBook *addressBook) {
    if (addressBook->contactCount == 0) {
        printf("Address book is empty.\n");
        return;
    }

    int searchChoice, i, valid, len, atCount, atIndex, duplicate, matchCount = 0;
    int matchedIndices[MAX_CONTACTS];
    char searchText[50];

    printf("\nSearch contact to edit by:\n1. Name\n2. Mobile Number\n3. Email\nEnter your choice: ");
    scanf("%d", &searchChoice);

    if (searchChoice == 1) printf("Enter the name: ");
    else if (searchChoice == 2) printf("Enter the mobile number: ");
    else if (searchChoice == 3) printf("Enter the email: ");
    else {
        printf("Invalid choice.\n");
        return;
    }
    scanf(" %[^\n]", searchText);

    // Find all contacts starting with searchText and show exact position (i + 1)
    printf("\n--- Matching Contacts ---\n");
    for (i = 0; i < addressBook->contactCount; i++) {
        char *target = NULL;
        if (searchChoice == 1) target = addressBook->contacts[i].name;
        else if (searchChoice == 2) target = addressBook->contacts[i].phone;
        else if (searchChoice == 3) target = addressBook->contacts[i].email;

        if (target != NULL && strncasecmp(target, searchText, strlen(searchText)) == 0) {
            matchedIndices[matchCount] = i;
            printf("\n%d. (Contact %d)\n", matchCount + 1, i + 1);
            printf("Name   : %s\n", addressBook->contacts[i].name);
            printf("Mobile : %s\n", addressBook->contacts[i].phone);
            printf("Email  : %s\n", addressBook->contacts[i].email);
            matchCount++;
        }
    }

    if (matchCount == 0) {
        printf("No matching contacts found.\n");
        return;
    }

    int select;
    printf("\nSelect contact number to edit (1 to %d): ", matchCount);
    scanf("%d", &select);
    if (select < 1 || select > matchCount) {
        printf("Invalid selection.\n");
        return;
    }

    int targetIndex = matchedIndices[select - 1];

    // Print selected contact details
    printf("\nContact Details (Contact %d):\n", targetIndex + 1);
    printf("Name   : %s\n", addressBook->contacts[targetIndex].name);
    printf("Mobile : %s\n", addressBook->contacts[targetIndex].phone);
    printf("Email  : %s\n", addressBook->contacts[targetIndex].email);

    // Ask which field to edit and validate new value
    int editChoice;
    printf("\nHow would you like to edit?\n1. Name\n2. Mobile Number\n3. Email\nEnter your choice: ");
    scanf("%d", &editChoice);

    if (editChoice == 1) {
        while (1) {
            printf("Enter valid new name: ");
            scanf(" %[^\n]", addressBook->contacts[targetIndex].name);
            valid = 1;
            len = strlen(addressBook->contacts[targetIndex].name);
            if (len == 0) valid = 0;
            for (i = 0; i < len; i++) {
                if (!isalpha(addressBook->contacts[targetIndex].name[i]) && addressBook->contacts[targetIndex].name[i] != ' ') {
                    valid = 0;
                    break;
                }
            }
            if (valid == 1) break;
            printf("Invalid data entered! Try again.\n");
        }
    } else if (editChoice == 2) {
        while (1) {
            printf("Enter valid new mobile number (10 digits, starts with 6-9): ");
            scanf(" %[^\n]", addressBook->contacts[targetIndex].phone);
            valid = 1;
            len = strlen(addressBook->contacts[targetIndex].phone);

            if (len != 10 || addressBook->contacts[targetIndex].phone[0] < '6' || addressBook->contacts[targetIndex].phone[0] > '9') {
                valid = 0;
            } else {
                for (i = 0; i < len; i++) {
                    if (!isdigit(addressBook->contacts[targetIndex].phone[i])) {
                        valid = 0;
                        break;
                    }
                }
            }

            if (valid == 0) {
                printf("Invalid data entered! Try again.\n");
                continue;
            }

            // Check duplicate mobile number excluding current contact
            duplicate = 0;
            for (i = 0; i < addressBook->contactCount; i++) {
                if (i != targetIndex && strcmp(addressBook->contacts[i].phone, addressBook->contacts[targetIndex].phone) == 0) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate == 1) {
                printf("Mobile number already exists! Try again.\n");
            } else {
                break;
            }
        }
    } else if (editChoice == 3) {
        while (1) {
            printf("Enter valid new email: ");
            scanf(" %[^\n]", addressBook->contacts[targetIndex].email);
            valid = 1;
            atCount = 0;
            atIndex = -1;
            len = strlen(addressBook->contacts[targetIndex].email);

            if (len < 7 || strcmp(&addressBook->contacts[targetIndex].email[len - 4], ".com") != 0) {
                valid = 0;
            } else {
                for (i = 0; i < len; i++) {
                    if (addressBook->contacts[targetIndex].email[i] == ' ') {
                        valid = 0;
                        break;
                    }
                    if (addressBook->contacts[targetIndex].email[i] == '@') {
                        if (i == 0) valid = 0;
                        atCount++;
                        atIndex = i;
                    }
                }
                if (atCount != 1 || (len - 4) - atIndex <= 1) valid = 0;
            }

            if (valid == 0) {
                printf("Invalid data entered! Try again.\n");
                continue;
            }

            // Check duplicate email excluding current contact
            duplicate = 0;
            for (i = 0; i < addressBook->contactCount; i++) {
                if (i != targetIndex && strcasecmp(addressBook->contacts[i].email, addressBook->contacts[targetIndex].email) == 0) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate == 1) {
                printf("Email already exists! Try again.\n");
            } else {
                break;
            }
        }
    } else {
        printf("Invalid choice.\n");
        return;
    }

    printf("Contact updated successfully!\n");
}

// Function to delete a contact and shift remaining contacts forward
void deleteContact(AddressBook *addressBook) {
    if (addressBook->contactCount == 0) {
        printf("Address book is empty.\n");
        return;
    }

    int choice, i, valid, len, atCount, atIndex;
    char query[50];
    printf("\nBy what value do you want to delete?\n1. Name\n2. Mobile Number\n3. Email\nEnter your choice: ");
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        printf("Invalid choice.\n");
        return;
    }

    if (choice == 1) {
        while (1) {
            printf("Enter valid name: ");
            scanf(" %[^\n]", query);
            valid = 1;
            len = strlen(query);
            if (len == 0) valid = 0;
            for (i = 0; i < len; i++) {
                if (!isalpha((unsigned char)query[i]) && query[i] != ' ') {
                    valid = 0;
                    break;
                }
            }
            if (valid == 1) break;
            printf("Invalid data entered! Try again.\n");
        }
    } else if (choice == 2) {
        while (1) {
            printf("Enter valid mobile number (10 digits, starts with 6-9): ");
            scanf(" %[^\n]", query);
            valid = 1;
            len = strlen(query);
            if (len != 10 || query[0] < '6' || query[0] > '9') {
                valid = 0;
            } else {
                for (i = 0; i < len; i++) {
                    if (!isdigit((unsigned char)query[i])) {
                        valid = 0;
                        break;
                    }
                }
            }
            if (valid == 1) break;
            printf("Invalid data entered! Try again.\n");
        }
    } else if (choice == 3) {
        while (1) {
            printf("Enter valid email: ");
            scanf(" %[^\n]", query);
            valid = 1;
            atCount = 0;
            atIndex = -1;
            len = strlen(query);

            if (len < 7 || strcmp(&query[len - 4], ".com") != 0) {
                valid = 0;
            } else {
                for (i = 0; i < len; i++) {
                    if (query[i] == ' ') {
                        valid = 0;
                        break;
                    }
                    if (query[i] == '@') {
                        if (i == 0) valid = 0;
                        atCount++;
                        atIndex = i;
                    }
                }
                if (atCount != 1 || (len - 4) - atIndex <= 1) valid = 0;
            }
            if (valid == 1) break;
            printf("Invalid data entered! Try again.\n");
        }
    } else {
        printf("Invalid choice.\n");
        return;
    }

    int matches[addressBook->contactCount];
    int matchCount = 0;

    for (i = 0; i < addressBook->contactCount; i++) {
        if ((choice == 1 && strcasecmp(addressBook->contacts[i].name, query) == 0) ||
            (choice == 2 && strcmp(addressBook->contacts[i].phone, query) == 0) ||
            (choice == 3 && strcasecmp(addressBook->contacts[i].email, query) == 0)) {
            matches[matchCount++] = i;
        }
    }

    if (matchCount == 0) {
        printf("Contact not found.\n");
        return;
    }

    int deleteIndex = -1;

    if (matchCount == 1) {
        deleteIndex = matches[0];
    } else {
        printf("\nMatching contacts found:\n");
        for (i = 0; i < matchCount; i++) {
            int idx = matches[i];
            printf("\n--- Contact %d ---\n", i + 1);
            printf("Name  : %s\n", addressBook->contacts[idx].name);
            printf("Phone : %s\n", addressBook->contacts[idx].phone);
            printf("Email : %s\n", addressBook->contacts[idx].email);
        }

        int pick = 0;
        while (1) {
            printf("\nChoose a contact to delete (1-%d, 0 to cancel): ", matchCount);
            if (scanf("%d", &pick) == 1 && pick >= 0 && pick <= matchCount) {
                break;
            }
            while (getchar() != '\n');
            printf("Invalid selection! Enter a number between 0 and %d.\n", matchCount);
        }

        if (pick == 0) {
            printf("Deletion cancelled.\n");
            return;
        }

        deleteIndex = matches[pick - 1];
    }

    for (i = deleteIndex; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    printf("Contact deleted successfully!\n");
}
// Function to save all contacts to database.csv file
void save_contact_to_file(AddressBook *addressBook) {
    FILE *fptr = fopen("database.csv", "w");
    if (fptr == NULL) {
        printf("Unable to open file\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fptr);
}

// Function to load saved contacts from database.csv file
void load_contact_to_file(AddressBook *addressBook) {
    FILE *fptr = fopen("database.csv", "r");
    int contactCount = 0;
    if (fptr == NULL) {
        addressBook->contactCount = 0;
        return;
    }

    while (contactCount < MAX_CONTACTS &&
           fscanf(fptr, " %[^,],%[^,],%[^\n]",
                  addressBook->contacts[contactCount].name,
                  addressBook->contacts[contactCount].phone,
                  addressBook->contacts[contactCount].email) == 3) {
        contactCount++;
    }

    addressBook->contactCount = contactCount;
    fclose(fptr);
}

        
