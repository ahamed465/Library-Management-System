#include "lms.h"

void read_line(const char *prompt, char *buffer, size_t size)
{
    int ch;
    size_t index = 0;

    printf("%s", prompt);

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (index + 1 < size)
        {
            buffer[index] = (char)ch;
            index++;
        }
    }

    buffer[index] = '\0';
}

int read_int(const char *prompt)
{
    char input[64];
    char *end;
    long value;

    while (1)
    {
        read_line(prompt, input, sizeof(input));

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (input[0] != '\0' && *end == '\0' &&
            value >= -2147483647L - 1 && value <= 2147483647L)
        {
            return (int)value;
        }

        printf("Invalid number. Please try again.\\n");
    }
}

time_t add_days(time_t date, int days)
{
    return date + (time_t)days * 24 * 60 * 60;
}

void print_date(time_t date)
{
    char buffer[32];
    struct tm *date_info;

    if (date == (time_t)0)
    {
        printf("-");
        return;
    }

    date_info = localtime(&date);

    if (date_info == NULL)
    {
        printf("Invalid date");
        return;
    }

    if (strftime(buffer, sizeof(buffer), "%d-%m-%Y", date_info) != 0)
    {
        printf("%s", buffer);
    }
    else
    {
        printf("Invalid date");
    }
}
