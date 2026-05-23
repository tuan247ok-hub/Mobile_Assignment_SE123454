#include <stdio.h>
#include <string.h>

struct Book
{
    char id[10];
    char name[100];
    char author[100];
};

struct Book books[100];
int count = 0;

void addBook()
{
    printf("\n===== ADD BOOK =====\n");

    printf("Enter Book ID: ");
    scanf("%s", books[count].id);

    getchar();

    printf("Enter Book Name: ");
    gets(books[count].name);

    printf("Enter Author: ");
    gets(books[count].author);

    count++;

    printf("Added successfully!\n");
}

void displayBooks()
{
    int i;

    printf("\n===== BOOK LIST =====\n");

    if(count == 0)
    {
        printf("No books available\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        printf("\nBook %d\n", i + 1);
        printf("ID: %s\n", books[i].id);
        printf("Name: %s\n", books[i].name);
        printf("Author: %s\n", books[i].author);
    }
}

void searchBook()
{
    char searchId[10];
    int i;
    int found = 0;

    printf("\nEnter Book ID to search: ");
    scanf("%s", searchId);

    for(i = 0; i < count; i++)
    {
        if(strcmp(searchId, books[i].id) == 0)
        {
            printf("\n===== BOOK FOUND =====\n");
            printf("ID: %s\n", books[i].id);
            printf("Name: %s\n", books[i].name);
            printf("Author: %s\n", books[i].author);

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("Book not found\n");
    }
}

void deleteBook()
{
    char deleteId[10];
    int i;
    int j;
    int found = 0;

    printf("\nEnter Book ID to delete: ");
    scanf("%s", deleteId);

    for(i = 0; i < count; i++)
    {
        if(strcmp(deleteId, books[i].id) == 0)
        {
            for(j = i; j < count - 1; j++)
            {
                books[j] = books[j + 1];
            }

            count--;

            found = 1;

            printf("Deleted successfully!\n");
            break;
        }
    }

    if(found == 0)
    {
        printf("Book not found\n");
    }
}

void editBook()
{
    char editId[10];
    int i;
    int found = 0;

    printf("\nEnter Book ID to edit: ");
    scanf("%s", editId);

    getchar();

    for(i = 0; i < count; i++)
    {
        if(strcmp(editId, books[i].id) == 0)
        {
            printf("Enter New Book Name: ");
            gets(books[i].name);

            printf("Enter New Author: ");
            gets(books[i].author);

            printf("Updated successfully!\n");

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("Book not found\n");
    }
}

void saveToFile()
{
    FILE *f;
    int i;

    f = fopen("books.txt", "w");

    if(f == NULL)
    {
        printf("Cannot open file\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        fprintf(f,
                "%s | %s | %s\n",
                books[i].id,
                books[i].name,
                books[i].author);
    }

    fclose(f);

    printf("Saved to books.txt successfully!\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n========== MENU ==========\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Edit Book\n");
        printf("6. Save To File\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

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
                deleteBook();
                displayBooks();
                break;

            case 5:
                editBook();
                displayBooks();
                break;

            case 6:
                saveToFile();
                break;

            case 0:
                printf("Exit program\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 0);

    return 0;
}
