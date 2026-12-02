#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
#include <errno.h>

#define FILEPATH "api_data/expenses.txt"

void input(char *str, int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

void write_all(int fd, const char *data, size_t len)
{
    while (len > 0) {
        ssize_t n = write(fd, data, len);
        if (n <= 0) {
            perror("Write failed");
            return;
        }
        data += n;
        len -= n;
    }
}

int read_data(char *buffer, int size)
{
    int fd = open(FILEPATH, O_RDONLY);

    if (fd < 0) {
        perror("Open failed");
        return -1;
    }

    int total = 0;
    ssize_t n;

    while (total < size - 1 &&
           (n = read(fd, buffer + total, size - 1 - total)) > 0) {
        total += n;
    }

    if (n < 0) {
        perror("Read failed");
        close(fd);
        return -1;
    }

    buffer[total] = '\0';
    close(fd);
    return total;
}

void add_expense()
{
    char date[30], category[40], desc[80], amount[20];
    char record[200];

    printf("Enter Date: ");
    input(date, sizeof(date));

    printf("Enter Category: ");
    input(category, sizeof(category));

    printf("Enter Description: ");
    input(desc, sizeof(desc));

    printf("Enter Amount: ");
    input(amount, sizeof(amount));

    char *end;
    double value = strtod(amount, &end);

    if (end == amount || *end != '\0' || value <= 0) {
        printf("Invalid amount!\n");
        return;
    }

    int fd = open(FILEPATH, O_WRONLY | O_APPEND);

    if (fd < 0) {
        perror("Open failed");
        return;
    }

    int len = snprintf(record, sizeof(record),
        "%s,%s,%s,%.2f\n", date, category, desc, value);

    write_all(fd, record, len);
    close(fd);

    printf("Expense added successfully!\n");
}

void view_expenses()
{
    char buffer[8192];

    int n = read_data(buffer, sizeof(buffer));

    if (n > 0) {
        printf("\n--- ALL EXPENSES ---\n");
        printf("%s", buffer);
    } else if (n == 0) {
        printf("No expenses found.\n");
    }
}

void search_expense()
{
    char buffer[8192];
    char category[40];

    printf("Enter category to search: ");
    input(category, sizeof(category));

    int n = read_data(buffer, sizeof(buffer));

    if (n < 0) return;

    int found = 0;
    char *saveptr;
    char *line = strtok_r(buffer, "\n", &saveptr);

    while (line != NULL) {
        if (strstr(line, category) != NULL) {
            printf("%s\n", line);
            found = 1;
        }
        line = strtok_r(NULL, "\n", &saveptr);
    }

    if (!found)
        printf("No matching expense found.\n");
}

void total_expenses()
{
    char buffer[8192];
    int n = read_data(buffer, sizeof(buffer));

    if (n < 0) return;

    double sum = 0;
    char *saveptr;
    char *line = strtok_r(buffer, "\n", &saveptr);

    while (line != NULL) {
        char *p = strrchr(line, ',');
        if (p != NULL)
            sum += atof(p + 1);

        line = strtok_r(NULL, "\n", &saveptr);
    }

    printf("Total Expenses: Rs. %.2f\n", sum);
}

void count_expenses()
{
    char buffer[8192];
    int n = read_data(buffer, sizeof(buffer));

    if (n < 0) return;

    int count = 0;

    for (int i = 0; i < n; i++) {
        if (buffer[i] == '\n')
            count++;
    }

    printf("Number of Expenses: %d\n", count);
}

void show_directory()
{
    char cwd[1024];

    if (getcwd(cwd, sizeof(cwd)) != NULL)
        printf("Current Directory: %s\n", cwd);
    else
        perror("getcwd failed");
}

void list_files()
{
    DIR *dir = opendir(".");

    if (dir == NULL) {
        perror("opendir failed");
        return;
    }

    struct dirent *entry;

    printf("\nProject Files:\n");

    while ((entry = readdir(dir)) != NULL)
        printf("%s\n", entry->d_name);

    closedir(dir);
}

int main()
{
    if (mkdir("api_data", 0755) < 0 && errno != EEXIST) {
        perror("mkdir failed");
        return 1;
    }

    if (access(FILEPATH, F_OK) != 0) {
        int fd = creat(FILEPATH, 0644);

        if (fd < 0) {
            perror("creat failed");
            return 1;
        }

        close(fd);
    }

    int choice;
    char line[20];

    while (1) {
        printf("\n===== PERSONAL EXPENSE TRACKER =====\n");
        printf("1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Search Expense\n");
        printf("4. Calculate Total\n");
        printf("5. Count Expenses\n");
        printf("6. Current Directory\n");
        printf("7. List Project Files\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        input(line, sizeof(line));
        choice = atoi(line);

        switch (choice) {
            case 1: add_expense(); break;
            case 2: view_expenses(); break;
            case 3: search_expense(); break;
            case 4: total_expenses(); break;
            case 5: count_expenses(); break;
            case 6: show_directory(); break;
            case 7: list_files(); break;
            case 8:
                printf("Thank you!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
