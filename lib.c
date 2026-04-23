#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char name[50];
    char author[50];
    int issued;
    char student[50];
    int days; // days since issued
    struct Book* next;
};

struct Book* head = NULL;

// Add Book
void addBook() {
    struct Book* newBook = (struct Book*)malloc(sizeof(struct Book));

    printf("Enter Book ID: ");
    scanf("%d", &newBook->id);
    printf("Enter Book Name: ");
    scanf("%s", newBook->name);
    printf("Enter Author Name: ");
    scanf("%s", newBook->author);

    newBook->issued = 0;
    strcpy(newBook->student, "None");
    newBook->days = 0;

    newBook->next = head;
    head = newBook;

    printf("Book added successfully!\n");
}

// Display Books
void displayBooks() {
    struct Book* temp = head;

    if (!temp) {
        printf("No books available.\n");
        return;
    }

    while (temp) {
        printf("ID:%d | %s | %s | %s",
               temp->id,
               temp->name,
               temp->author,
               temp->issued ? "Issued" : "Available");

        if (temp->issued) {
            printf(" | Student: %s | Days: %d", temp->student, temp->days);
        }

        printf("\n");
        temp = temp->next;
    }
}

// Issue Book
void issueBook() {
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);

    struct Book* temp = head;

    while (temp) {
        if (temp->id == id) {
            if (temp->issued) {
                printf("Already issued!\n");
            } else {
                temp->issued = 1;
                printf("Enter Student Name: ");
                scanf("%s", temp->student);
                printf("Enter number of days: ");
                scanf("%d", &temp->days);
                printf("Book issued!\n");
            }
            return;
        }
        temp = temp->next;
    }

    printf("Book not found.\n");
}

// Return Book with Fine
void returnBook() {
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);

    struct Book* temp = head;

    while (temp) {
        if (temp->id == id) {
            if (!temp->issued) {
                printf("Book not issued!\n");
            } else {
                int fine = 0;
                if (temp->days > 7) {
                    fine = (temp->days - 7) * 5;//fine value here.
                }

                printf("Returned by %s\n", temp->student);
                printf("Fine = ₹%d\n", fine);

                temp->issued = 0;
                strcpy(temp->student, "None");
                temp->days = 0;
            }
            return;
        }
        temp = temp->next;
    }

    printf("Book not found.\n");
}

// Save to File
void saveToFile() {
    FILE *fp = fopen("library.txt", "w");
    struct Book* temp = head;

    while (temp) {
        fprintf(fp, "%d %s %s %d %s %d\n",
                temp->id,
                temp->name,
                temp->author,
                temp->issued,
                temp->student,
                temp->days);
        temp = temp->next;
    }

    fclose(fp);
}

// Load from File
void loadFromFile() {
    FILE *fp = fopen("library.txt", "r");

    if (!fp) return;

    while (!feof(fp)) {
        struct Book* newBook = (struct Book*)malloc(sizeof(struct Book));

        if (fscanf(fp, "%d %s %s %d %s %d",
                   &newBook->id,
                   newBook->name,
                   newBook->author,
                   &newBook->issued,
                   newBook->student,
                   &newBook->days) != 6) {
            free(newBook);
            break;
        }

        newBook->next = head;
        head = newBook;
    }

    fclose(fp);
}

// Main
int main() {
    int choice;

    loadFromFile();

    while (1) {
        printf("\n--- Library System ---\n");
        printf("1.Add Book\n2.Display\n3.Issue\n4.Return\n5.Save\n6.Exit\n");

        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: saveToFile(); printf("Saved!\n"); break;
            case 6: saveToFile(); exit(0);
            default: printf("Invalid!\n");
        }
    }
}