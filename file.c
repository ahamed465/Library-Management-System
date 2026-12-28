#include "lms.h"

void load_data(void)
{
    FILE *fp;

    fp = fopen(BOOK_FILE, "rb");

    if (fp != NULL)
    {
        size_t count = fread(books, sizeof(Book), MAX_BOOKS, fp);
        book_count = (int)count;
        fclose(fp);
    }

    fp = fopen(ISSUE_FILE, "rb");

    if (fp != NULL)
    {
        size_t count = fread(issues, sizeof(Issue), MAX_ISSUES, fp);
        issue_count = (int)count;
        fclose(fp);
    }

    next_issue_id = 1;

    for (int i = 0; i < issue_count; i++)
    {
        if (issues[i].issue_id >= next_issue_id)
        {
            next_issue_id = issues[i].issue_id + 1;
        }
    }
}

void save_data(void)
{
    FILE *fp;

    fp = fopen(BOOK_FILE, "wb");

    if (fp == NULL)
    {
        perror("Unable to save book data");
        return;
    }

    if (fwrite(books, sizeof(Book), (size_t)book_count, fp) != (size_t)book_count)
    {
        perror("Error writing book data");
    }

    fclose(fp);

    fp = fopen(ISSUE_FILE, "wb");

    if (fp == NULL)
    {
        perror("Unable to save issue data");
        return;
    }

    if (fwrite(issues, sizeof(Issue), (size_t)issue_count, fp) != (size_t)issue_count)
    {
        perror("Error writing issue data");
    }

    fclose(fp);
}
