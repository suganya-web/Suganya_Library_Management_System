#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKS 1000

#define FILE_NAME "books.dat"

struct Book
{
    int id;
    char title[100];
    char author[60];
    char category[40];
    int isIssued;
    char issuedTo[60];
};

struct Book books[MAX_BOOKS];

int bookCount = 0;


// Function declarations

void loadBooks();
void saveBooks();

void addBook();
void displayBooks();
void searchBook();
void updateBook();
void deleteBook();

void issueBook();
void returnBook();

int findBook(int id);

void readString(char str[], int size);
int readInteger(const char message[]);

int containsIgnoreCase(const char str[], const char key[]);


// MAIN FUNCTION

int main()
{
    int choice;

    loadBooks();

    while(1)
    {
        printf("\n====================================\n");
        printf("     LIBRARY MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Update Book\n");
        printf("5. Delete Book\n");
        printf("6. Issue Book\n");
        printf("7. Return Book\n");
        printf("8. Exit\n");

        printf("====================================\n");

        choice = readInteger("Enter your choice: ");

        switch(choice)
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
                updateBook();
                break;

            case 5:
                deleteBook();
                break;

            case 6:
                issueBook();
                break;

            case 7:
                returnBook();
                break;

            case 8:
                saveBooks();

                printf("\nData saved successfully.\n");
                printf("Thank you for using Library Management System.\n");

                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}


// READ STRING FUNCTION

void readString(char str[], int size)
{
    size_t len;

    if(fgets(str, size, stdin) == NULL)
    {
        printf("Input error.\n");
        exit(1);
    }

    len = strlen(str);

    if(len > 0 && str[len - 1] == '\n')
    {
        str[len - 1] = '\0';
    }
    else
    {
        int ch;

        while((ch = getchar()) != '\n' && ch != EOF);
    }
}


// READ INTEGER FUNCTION

int readInteger(const char message[])
{
    char buffer[100];
    char *end;
    long value;

    while(1)
    {
        printf("%s", message);

        readString(buffer, sizeof(buffer));

        value = strtol(buffer, &end, 10);

        if(end == buffer)
        {
            printf("Please enter a valid number.\n");
            continue;
        }

        while(isspace((unsigned char)*end))
        {
            end++;
        }

        if(*end != '\0' || value < 0 || value > 2147483647L)
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        return (int)value;
    }
}


// LOAD BOOKS FROM FILE

void loadBooks()
{
    FILE *fp;

    fp = fopen(FILE_NAME, "rb");

    if(fp == NULL)
    {
        bookCount = 0;
        return;
    }

    bookCount = (int)fread(books, sizeof(struct Book),
                           MAX_BOOKS, fp);

    fclose(fp);

    printf("\n%d book records loaded successfully.\n",
           bookCount);
}


// SAVE BOOKS TO FILE

void saveBooks()
{
    FILE *fp;

    fp = fopen(FILE_NAME, "wb");

    if(fp == NULL)
    {
        printf("Unable to save data.\n");
        return;
    }

    if(fwrite(books, sizeof(struct Book),
              bookCount, fp) != (size_t)bookCount)
    {
        printf("Error while writing data.\n");
    }
    else
    {
        printf("Book records saved successfully.\n");
    }

    fclose(fp);
}


// FIND BOOK USING ID

int findBook(int id)
{
    int i;

    for(i = 0; i < bookCount; i++)
    {
        if(books[i].id == id)
        {
            return i;
        }
    }

    return -1;
}


// ADD BOOK

void addBook()
{
    int id;

    if(bookCount >= MAX_BOOKS)
    {
        printf("\nLibrary storage is full.\n");
        return;
    }

    printf("\n========== ADD BOOK ==========\n");

    id = readInteger("Enter Book ID: ");

    if(findBook(id) != -1)
    {
        printf("\nBook ID already exists.\n");
        return;
    }

    books[bookCount].id = id;

    printf("Enter Book Title: ");
    readString(books[bookCount].title, 100);

    printf("Enter Author Name: ");
    readString(books[bookCount].author, 60);

    printf("Enter Category: ");
    readString(books[bookCount].category, 40);

    books[bookCount].isIssued = 0;

    strcpy(books[bookCount].issuedTo, "None");

    bookCount++;

    saveBooks();

    printf("\nBook added successfully!\n");
}


// DISPLAY ALL BOOKS

void displayBooks()
{
    int i;

    printf("\n========== BOOK DETAILS ==========\n");

    if(bookCount == 0)
    {
        printf("\nNo books available.\n");
        return;
    }

    printf("\n%-8s %-25s %-20s %-15s %-12s\n",
           "ID", "TITLE", "AUTHOR", "CATEGORY", "STATUS");

    printf("--------------------------------------------------------------------------\n");

    for(i = 0; i < bookCount; i++)
    {
        printf("%-8d %-25s %-20s %-15s %-12s\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].category,
               books[i].isIssued ? "Issued" : "Available");
    }
}


// CASE-INSENSITIVE STRING SEARCH

int containsIgnoreCase(const char str[], const char key[])
{
    int i, j;

    if(key[0] == '\0')
        return 1;

    for(i = 0; str[i] != '\0'; i++)
    {
        for(j = 0; key[j] != '\0' &&
             str[i + j] != '\0'; j++)
        {
            if(tolower((unsigned char)str[i + j]) !=
               tolower((unsigned char)key[j]))
            {
                break;
            }
        }

        if(key[j] == '\0')
        {
            return 1;
        }
    }

    return 0;
}


// SEARCH BOOK

void searchBook()
{
    int choice, id, index, i, found = 0;
    char key[100];

    printf("\n========== SEARCH BOOK ==========\n");

    printf("1. Search by ID\n");
    printf("2. Search by Title\n");
    printf("3. Search by Author\n");

    choice = readInteger("Enter choice: ");

    if(choice == 1)
    {
        id = readInteger("Enter Book ID: ");

        index = findBook(id);

        if(index == -1)
        {
            printf("\nBook not found.\n");
            return;
        }

        i = index;
        found = 1;
    }
    else if(choice == 2 || choice == 3)
    {
        printf("Enter search text: ");
        readString(key, sizeof(key));
    }
    else
    {
        printf("\nInvalid choice.\n");
        return;
    }

    if(choice == 1)
    {
        printf("\nID       : %d\n", books[i].id);
        printf("Title    : %s\n", books[i].title);
        printf("Author   : %s\n", books[i].author);
        printf("Category : %s\n", books[i].category);
        printf("Status   : %s\n",
               books[i].isIssued ? "Issued" : "Available");
        printf("Issued To: %s\n", books[i].issuedTo);

        return;
    }

    for(i = 0; i < bookCount; i++)
    {
        if((choice == 2 &&
            containsIgnoreCase(books[i].title, key)) ||
           (choice == 3 &&
            containsIgnoreCase(books[i].author, key)))
        {
            printf("\nID       : %d\n", books[i].id);
            printf("Title    : %s\n", books[i].title);
            printf("Author   : %s\n", books[i].author);
            printf("Category : %s\n", books[i].category);
            printf("Status   : %s\n",
                   books[i].isIssued ? "Issued" : "Available");

            found = 1;
        }
    }

    if(!found)
    {
        printf("\nNo matching book found.\n");
    }
}


// UPDATE BOOK

void updateBook()
{
    int id, index;

    printf("\n========== UPDATE BOOK ==========\n");

    id = readInteger("Enter Book ID: ");

    index = findBook(id);

    if(index == -1)
    {
        printf("\nBook not found.\n");
        return;
    }

    if(books[index].isIssued)
    {
        printf("\nCannot update an issued book.\n");
        return;
    }

    printf("Enter New Title: ");
    readString(books[index].title, 100);

    printf("Enter New Author: ");
    readString(books[index].author, 60);

    printf("Enter New Category: ");
    readString(books[index].category, 40);

    saveBooks();

    printf("\nBook updated successfully!\n");
}


// DELETE BOOK

void deleteBook()
{
    int id, index, i;

    printf("\n========== DELETE BOOK ==========\n");

    id = readInteger("Enter Book ID: ");

    index = findBook(id);

    if(index == -1)
    {
        printf("\nBook not found.\n");
        return;
    }

    if(books[index].isIssued)
    {
        printf("\nCannot delete an issued book.\n");
        return;
    }

    for(i = index; i < bookCount - 1; i++)
    {
        books[i] = books[i + 1];
    }

    bookCount--;

    saveBooks();

    printf("\nBook deleted successfully!\n");
}


// ISSUE BOOK

void issueBook()
{
    int id, index;

    printf("\n========== ISSUE BOOK ==========\n");

    id = readInteger("Enter Book ID: ");

    index = findBook(id);

    if(index == -1)
    {
        printf("\nBook not found.\n");
        return;
    }

    if(books[index].isIssued)
    {
        printf("\nBook is already issued.\n");
        return;
    }

    printf("Enter Student Name: ");

    readString(books[index].issuedTo, 60);

    if(books[index].issuedTo[0] == '\0')
    {
        strcpy(books[index].issuedTo, "None");
        printf("\nStudent name cannot be empty.\n");
        return;
    }

    books[index].isIssued = 1;

    saveBooks();

    printf("\nBook issued successfully!\n");
}


// RETURN BOOK

void returnBook()
{
    int id, index;

    printf("\n========== RETURN BOOK ==========\n");

    id = readInteger("Enter Book ID: ");

    index = findBook(id);

    if(index == -1)
    {
        printf("\nBook not found.\n");
        return;
    }

    if(!books[index].isIssued)
    {
        printf("\nThis book is not issued.\n");
        return;
    }

    printf("\nBook issued to: %s\n", books[index].issuedTo);

    books[index].isIssued = 0;

    strcpy(books[index].issuedTo, "None");

    saveBooks();

    printf("\nBook returned successfully!\n");
}
