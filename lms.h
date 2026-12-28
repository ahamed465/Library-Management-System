#ifndef LMS_H
#define LMS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_BOOKS 500
#define MAX_ISSUES 1000
#define TITLE_LEN 100
#define AUTHOR_LEN 100
#define USER_NAME_LEN 100
#define BOOK_FILE "books.dat"
#define ISSUE_FILE "issues.dat"
#define FINE_PER_DAY 5.0

typedef struct
{
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int quantity;
} Book;

typedef struct
{
    int issue_id;
    int book_id;
    int user_id;
    char user_name[USER_NAME_LEN];
    time_t issue_date;
    time_t due_date;
    time_t return_date;
    double fine;
    int returned;
} Issue;

extern Book books[MAX_BOOKS];
extern Issue issues[MAX_ISSUES];
extern int book_count;
extern int issue_count;
extern int next_issue_id;

/* Input and date utilities */
void read_line(const char *prompt, char *buffer, size_t size);
int read_int(const char *prompt);
time_t add_days(time_t date, int days);
void print_date(time_t date);

/* File handling */
void load_data(void);
void save_data(void);

/* Book management */
void add_book(void);
void update_book(void);
void remove_book(void);
void view_all_books(void);
Book *find_book_by_id(int id);

/* Search */
void search_book(void);

/* Issue and return */
void issue_book(void);
void return_book(void);
void list_issued_books(void);

/* Menu */
void display_menu(void);

#endif
