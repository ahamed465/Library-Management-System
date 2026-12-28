#include "lms.h"

static int contains_ignore_case(const char *text, const char *pattern)
{
    size_t text_len = strlen(text);
    size_t pattern_len = strlen(pattern);
    size_t i;
    size_t j;

    if (pattern_len == 0)
    {
        return 1;
    }

    if (pattern_len > text_len)
    {
        return 0;
    }

    for (i = 0; i <= text_len - pattern_len; i++)
    {
        for (j = 0; j < pattern_len; j++)
        {
            if (tolower((unsigned char)text[i + j]) !=
                tolower((unsigned char)pattern[j]))
            {
                break;
            }
        }

        if (j == pattern_len)
        {
            return 1;
        }
    }

    return 0;
}

static void print_book(const Book *book)
{
    printf("\\nBook ID  : %d\\n", book->id);
    printf("Title    : %s\\n", book->title);
    printf("Author   : %s\\n", book->author);
    printf("Quantity : %d\\n", book->quantity);
}

void search_book(void)
{
    int choice;
    int id;
    int i;
    int found = 0;
    char search_text[TITLE_LEN];

    printf("\\n--- Search Book ---\\n");
    printf("1. By Book ID\\n");
    printf("2. By Book Name\\n");
    printf("3. By Author Name\\n");
    printf("4. Back\\n");

    choice = read_int("Enter choice: ");

    if (choice == 1)
    {
        id = read_int("Enter book ID: ");

        for (i = 0; i < book_count; i++)
        {
            if (books[i].id == id)
            {
                print_book(&books[i]);
                found = 1;
                break;
            }
        }
    }
    else if (choice == 2 || choice == 3)
    {
        read_line(choice == 2 ? "Enter book name: " : "Enter author name: ",
                  search_text, sizeof(search_text));

        for (i = 0; i < book_count; i++)
        {
            const char *field = (choice == 2) ? books[i].title : books[i].author;

            if (contains_ignore_case(field, search_text))
            {
                print_book(&books[i]);
                found = 1;
            }
        }
    }
    else
    {
        return;
    }

    if (!found)
    {
        printf("No matching book found.\\n");
    }
}
