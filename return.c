#include "lms.h"

void return_book(void)
{
    int book_id;
    int user_id;
    int i;
    int index = -1;
    time_t now;
    double late_days = 0.0;

    printf("\\n--- Return Book ---\\n");

    book_id = read_int("Enter book ID: ");
    user_id = read_int("Enter user ID: ");

    for (i = 0; i < issue_count; i++)
    {
        if (issues[i].book_id == book_id &&
            issues[i].user_id == user_id &&
            !issues[i].returned)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("No active issue record found for the given book and user IDs.\\n");
        return;
    }

    now = time(NULL);
    issues[index].return_date = now;
    issues[index].returned = 1;

    if (now > issues[index].due_date)
    {
        double seconds_late = difftime(now, issues[index].due_date);
        late_days = (double)((long)(seconds_late / (24.0 * 60.0 * 60.0)));

        if (late_days < 1.0)
        {
            late_days = 1.0;
        }
    }

    issues[index].fine = late_days * FINE_PER_DAY;

    save_data();

    printf("\\nBook returned successfully.\\n");
    printf("Return date : ");
    print_date(issues[index].return_date);
    printf("\\nLate days   : %.0f\\n", late_days);
    printf("Fine amount : Rs. %.2f\\n", issues[index].fine);
}

void list_issued_books(void)
{
    int i;
    Book *book;
    int found = 0;

    printf("\\n-------------------- ISSUE HISTORY --------------------\\n");

    if (issue_count == 0)
    {
        printf("No issue records available.\\n");
        return;
    }

    printf("%-8s %-8s %-8s %-18s %-12s %-12s %-12s %-10s %-10s\\n",
           "IssueID", "BookID", "UserID", "User Name",
           "Issue Date", "Due Date", "Return Date", "Fine", "Status");
    printf("---------------------------------------------------------------------------------------------------------------\\n");

    for (i = 0; i < issue_count; i++)
    {
        book = find_book_by_id(issues[i].book_id);

        printf("%-8d %-8d %-8d %-18.18s ",
               issues[i].issue_id,
               issues[i].book_id,
               issues[i].user_id,
               issues[i].user_name);

        print_date(issues[i].issue_date);
        printf("   ");
        print_date(issues[i].due_date);
        printf("   ");
        print_date(issues[i].return_date);

        printf("   %-10.2f %-10s",
               issues[i].fine,
               issues[i].returned ? "Returned" : "Issued");

        if (book == NULL)
        {
            printf("  [Book removed]");
        }

        printf("\\n");
        found = 1;
    }

    if (!found)
    {
        printf("No issue records available.\\n");
    }
}
