#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long ull;

typedef struct {
    char name[100];
    ull ISBN;
    char author[100];
    char genre[100];
    int year_of_release;
} Book;

void loadBooks(Book **books, int *size, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return;
    }

    while (!feof(file)) {
        Book book;
        if (fscanf(file, "%s %llu %s %s %d", book.name, &book.ISBN, book.author, book.genre, &book.year_of_release) == 5) {
            (*size)++;
            *books = realloc(*books, (*size) * sizeof(Book));
            (*books)[(*size) - 1] = book;
        }
    }

    fclose(file);
}

void saveBooks(Book *books, int size, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        fprintf(file, "%s %llu %s %s %d\n", books[i].name, books[i].ISBN, books[i].author, books[i].genre, books[i].year_of_release);
    }

    fclose(file);
}

void inputBook(Book **books, int *size) {
    Book book;

    printf("Enter book name: ");
    scanf("%s", book.name);

    printf("Enter author name: ");
    scanf("%s", book.author);

    printf("Enter genre: ");
    scanf("%s", book.genre);

    printf("Enter year of release: ");
    scanf("%d", &book.year_of_release);

    printf("Enter ISBN: ");
    scanf("%llu", &book.ISBN);

    (*size)++;
    *books = realloc(*books, (*size) * sizeof(Book));
    (*books)[(*size) - 1] = book;
}

void showBooks(Book *books, int size) {
    for (int i = 0; i < size; i++) {
        printf("Book %d:\n", i + 1);
        printf("  Name: %s\n", books[i].name);
        printf("  Author: %s\n", books[i].author);
        printf("  Genre: %s\n", books[i].genre);
        printf("  Year of release: %d\n", books[i].year_of_release);
        printf("  ISBN: %llu\n", books[i].ISBN);
    }
}

void deleteBook(Book **books, int *size, ull isbn) {
    int index = -1;
    for (int i = 0; i < *size; i++) {
        if ((*books)[i].ISBN == isbn) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    for (int i = index; i < (*size) - 1; i++) {
        (*books)[i] = (*books)[i + 1];
    }

    (*size)--;
    *books = realloc(*books, (*size) * sizeof(Book));
}

int main() {
    Book *books = NULL;
    int size = 0;
    char file[] = "books.txt";

    loadBooks(&books, &size, file);

    while (1) {
        printf("Options:\n");
        printf("1. Add new book\n");
        printf("2. Show all books\n");
        printf("3. Delete book by ISBN\n");
        printf("4. Save changes to file\n");
        printf("5. Exit\n");

        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                inputBook(&books, &size);
                break;
            case 2:
                showBooks(books, size);
                break;
            case 3: {
                ull isbn;
                printf("Enter ISBN of the book to delete: ");
                scanf("%llu", &isbn);
                deleteBook(&books, &size, isbn);
                break;
            }
            case 4:
                saveBooks(books, size, file);
                break;
            case 5:
                free(books);
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}