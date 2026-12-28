#include "lms.h"

Book books[MAX_BOOKS];
Issue issues[MAX_ISSUES];
int book_count = 0;
int issue_count = 0;
int next_issue_id = 1;

int main(void)
{
    int choice;

    load_data();

    do
    {
        display_menu();
        choice = read_int("Enter your choice: ");

        switch (choice)
        {
            case 1:
                add_book();
                break;

            case 2:
                update_book();
                break;

            case 3:
                remove_book();
                break;

            case 4:
                search_book();
                break;

            case 5:
                view_all_books();
                break;

            case 6:
                issue_book();
                break;

            case 7:
                return_book();
                break;

            case 8:
                list_issued_books();
                break;

            case 9:
                save_data();
                printf("Data saved successfully.\\n");
                break;

            case 10:
                save_data();
                printf("Data saved. Exiting Library Management System.\\n");
                break;

            default:
                printf("Invalid choice. Please select 1 to 10.\\n");
                break;
        }

    } while (choice != 10);

    return 0;
}

void display_menu(void)
{
    printf("\\n==========================================\\n");
    printf("          LIBRARY MANAGEMENT SYSTEM       \\n");
    printf("==========================================\\n");
    printf("1.  Add New Book\\n");
    printf("2.  Update Book Details\\n");
    printf("3.  Remove Book\\n");
    printf("4.  Search Book\\n");
    printf("5.  View All Books\\n");
    printf("6.  Issue Book\\n");
    printf("7.  Return Book\\n");
    printf("8.  List Issued Books\\n");
    printf("9.  Save\\n");
    printf("10. Exit\\n");
    printf("==========================================\\n");
}
