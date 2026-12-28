#include "lms.h"

static int equal_ignore_case(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0')
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
        {
            return 0;
        }
        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

Book *find_book_by_id(int id)
{
    int i;

    for (i = 0; i < book_count; i++)
    {
        if (books[i].id == id)
        {
            return &books[i];
        }
    }

    return NULL;
}

void add_book(void)
{
    Book new_book;
    char input[TITLE_LEN];

    if (book_count >= MAX_BOOKS)
    {
        printf("Book storage is full.\\n");
        return;
    }

    printf("\\n--- Add New Book ---\\n");

    new_book.id = read_int("Enter book ID: ");

    if (new_book.id <= 0 || find_book_by_id(new_book.id) != NULL)
    {
        printf("Invalid or duplicate book ID.\\n");
        return;
    }

    read_line("Enter book title: ", input, sizeof(input));
    if (input[0] == '\0')
    {
        printf("Title cannot be empty.\\n");
        return;
    }
    snprintf(new_book.title, sizeof(new_book.title), "%s", input);

    read_line("Enter author name: ", input, sizeof(input));
    if (input[0] == '\0')
    {
        printf("Author name cannot be empty.\\n");
        return;
    }
    snprintf(new_book.author, sizeof(new_book.author), "%s", input);

    new_book.quantity = read_int("Enter quantity: ");

    if (new_book.quantity < 0)
    {
        printf("Quantity cannot be negative.\\n");
        return;
    }

    books[book_count] = new_book;
    book_count++;

    save_data();
    printf("Book added successfully.\\n");
}

void update_book(void)
{
    int choice;
    int id;
    int i;
    char search_text[TITLE_LEN];
    Book *book = NULL;

    printf("\\n--- Update Book Details ---\\n");
    printf("1. By Book ID\\n");
    printf("2. By Book Name\\n");
    printf("3. Back\\n");

    choice = read_int("Enter choice: ");

    if (choice == 1)
    {
        id = read_int("Enter book ID: ");
        book = find_book_by_id(id);
    }
    else if (choice == 2)
    {
        read_line("Enter book name: ", search_text, sizeof(search_text));

        for (i = 0; i < book_count; i++)
        {
            if (equal_ignore_case(books[i].title, search_text))
            {
                book = &books[i];
                break;
            }
        }
    }
    else
    {
        return;
    }

    if (book == NULL)
    {
        printf("Book not found.\\n");
        return;
    }

    printf("Current title: %s\\n", book->title);
    read_line("Enter new title: ", search_text, sizeof(search_text));
    if (search_text[0] != '\0')
    {
        snprintf(book->title, sizeof(book->title), "%s", search_text);
    }

    printf("Current author: %s\\n", book->author);
    read_line("Enter new author: ", search_text, sizeof(search_text));
    if (search_text[0] != '\0')
    {
        snprintf(book->author, sizeof(book->author), "%s", search_text);
    }

    printf("Current quantity: %d\\n", book->quantity);
    id = read_int("Enter new quantity (-1 to keep current): ");

    if (id != -1)
    {
        int issued_count = 0;

        if (id < 0)
        {
            printf("Quantity cannot be negative.\\n");
            return;
        }

        for (i = 0; i < issue_count; i++)
        {
            if (issues[i].book_id == book->id && !issues[i].returned)
            {
                issued_count++;
            }
        }

        if (id < issued_count)
        {
            printf("Quantity cannot be less than the number of currently issued copies (%d).\\n",
                   issued_count);
            return;
        }

        book->quantity = id;
    }

    save_data();
    printf("Book details updated successfully.\\n");
}

void remove_book(void)
{
    int choice;
    int id;
    int i;
    int index = -1;
    int active_issue = 0;
    char search_text[TITLE_LEN];

    printf("\\n--- Remove Book ---\\n");
    printf("1. By Book ID\\n");
    printf("2. By Book Name\\n");
    printf("3. Back\\n");

    choice = read_int("Enter choice: ");

    if (choice == 1)
    {
        id = read_int("Enter book ID: ");

        for (i = 0; i < book_count; i++)
        {
            if (books[i].id == id)
            {
                index = i;
                break;
            }
        }
    }
    else if (choice == 2)
    {
        read_line("Enter book name: ", search_text, sizeof(search_text));

        for (i = 0; i < book_count; i++)
        {
            if (equal_ignore_case(books[i].title, search_text))
            {
                index = i;
                break;
            }
        }
    }
    else
    {
        return;
    }

    if (index == -1)
    {
        printf("Book not found.\\n");
        return;
    }

    for (i = 0; i < issue_count; i++)
    {
        if (issues[i].book_id == books[index].id && !issues[i].returned)
        {
            active_issue = 1;
            break;
        }
    }

    if (active_issue)
    {
        printf("Cannot remove this book because one or more copies are currently issued.\\n");
        return;
    }

    printf("Remove '%s'? (1 = Yes, 0 = No): ", books[index].title);
    choice = read_int("");

    if (choice != 1)
    {
        printf("Removal cancelled.\\n");
        return;
    }

    for (i = index; i < book_count - 1; i++)
    {
        books[i] = books[i + 1];
    }

    book_count--;
    save_data();

    printf("Book removed successfully.\\n");
}

void view_all_books(void)
{
    int i;

    printf("\\n-------------------- BOOK LIST --------------------\\n");

    if (book_count == 0)
    {
        printf("No books available.\\n");
        return;
    }

    printf("%-8s %-30s %-25s %-10s\\n",
           "Book ID", "Title", "Author", "Quantity");
    printf("--------------------------------------------------------------------------\\n");

    for (i = 0; i < book_count; i++)
    {
        printf("%-8d %-30.30s %-25.25s %-10d\\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].quantity);
    }
}
