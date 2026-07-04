#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100

struct Book
{
    int id;
    char title[100];
    char author[100];
    int available;
};

struct Book books[MAX];
int count = 0;

void loadBooks()
{
    FILE *fp = fopen("library.dat", "rb");

    if (fp == NULL)
        return;

    while (fread(&books[count], sizeof(struct Book), 1, fp))
    {
        count++;
    }

    fclose(fp);
}

void saveBooks()
{
    FILE *fp = fopen("library.dat", "wb");

    if (fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    fwrite(books, sizeof(struct Book), count, fp);
    fclose(fp);
}

void addBook()
{
    if (count >= MAX)
    {
        printf("Library is full!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &books[count].id);
    getchar();

    printf("Enter Book Title: ");
    fgets(books[count].title, sizeof(books[count].title), stdin);
    books[count].title[strcspn(books[count].title, "\n")] = '\0';

    printf("Enter Author Name: ");
    fgets(books[count].author, sizeof(books[count].author), stdin);
    books[count].author[strcspn(books[count].author, "\n")] = '\0';

    books[count].available = 1;
    count++;

    saveBooks();

    printf("Book added successfully!\n");
}

void displayBooks()
{
    if (count == 0)
    {
        printf("No books available.\n");
        return;
    }

    printf("\n----- Book List -----\n");

    for (int i = 0; i < count; i++)
    {
        printf("ID: %d\n", books[i].id);
        printf("Title: %s\n", books[i].title);
        printf("Author: %s\n", books[i].author);
        printf("Status: %s\n\n",
               books[i].available ? "Available" : "Issued");
    }
}

void searchBook()
{
    int id;
    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            printf("\nBook Found\n");
            printf("ID: %d\n", books[i].id);
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Status: %s\n",
                   books[i].available ? "Available" : "Issued");
            return;
        }
    }

    printf("Book not found!\n");
}

void issueBook()
{
    int id;

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            if (books[i].available)
            {
                books[i].available = 0;
                saveBooks();
                printf("Book issued successfully!\n");
            }
            else
            {
                printf("Book already issued!\n");
            }
            return;
        }
    }

    printf("Book not found!\n");
}

void returnBook()
{
    int id;

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            if (!books[i].available)
            {
                books[i].available = 1;
                saveBooks();
                printf("Book returned successfully!\n");
            }
            else
            {
                printf("Book is already available!\n");
            }
            return;
        }
    }

    printf("Book not found!\n");
}

int main()
{
    int choice;

    loadBooks();

    while (1)
    {
        printf("\n===== Library Management System =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            issueBook();
            break;

        case 5:
            returnBook();
            break;

        case 6:
            printf("Exiting...\n");
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
