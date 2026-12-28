#include "lms.h"

void issue_book(void)
{
    int book_id;
    int i;
    int active_count = 0;
    Book *book;
    Issue new_issue;
    time_t now;

    printf("\\n--- Issue Book ---\\n");

    if (issue_count >= MAX_ISSUES)
    {
        printf("Issue record storage is full.\\n");
        return;
    }

    book_id = read_int("Enter book ID: ");
    book = find_book_by_id(book_id);

    if (book == NULL)
    {
        printf("Book not found.\\n");
        return;
    }

    for (i = 0; i < issue_count; i++)
    {
        if (issues[i].book_id == book_id && !issues[i].returned)
        {
            active_count++;
        }
    }

    if (book->quantity - active_count <= 0)
    {
        printf("No available copies of this book.\\n");
        return;
    }

    new_issue.user_id = read_int("Enter user ID: ");

    if (new_issue.user_id <= 0)
    {
        printf("Invalid user ID.\\n");
        return;
    }

    read_line("Enter user name: ", new_issue.user_name, sizeof(new_issue.user_name));

    if (new_issue.user_name[0] == '\0')
    {
        printf("User name cannot be empty.\\n");
        return;
    }

    now = time(NULL);

    new_issue.issue_id = next_issue_id++;
    new_issue.book_id = book_id;
    new_issue.issue_date = now;
    new_issue.due_date = add_days(now, 7);
    new_issue.return_date = (time_t)0;
    new_issue.fine = 0.0;
    new_issue.returned = 0;

    issues[issue_count] = new_issue;
    issue_count++;

    save_data();

    printf("\\nBook issued successfully.\\n");
    printf("Issue ID : %d\\n", new_issue.issue_id);
    printf("Issue date: ");
    print_date(new_issue.issue_date);
    printf("\\nDue date  : ");
    print_date(new_issue.due_date);
    printf("\\n");
}
