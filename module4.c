
#include <stdio.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_DAYS 30

// Structure to store task information
typedef struct {
    int id;
    char subject[30];
    char title[50];
    char type;          // 'E' Exam, 'A' Assignment, 'L' Lab
    int due_day;        // Day number (1..MAX_DAYS)
    int priority;       // 1 = High, 2 = Medium, 3 = Low
    int est_hours;      // Total hours needed
    int planned_hours;  // Hours scheduled so far
} Task;

// Stores whether the last save operation was successful
int saveStatus = 0;


// Function to save tasks into a file
void saveTasksToFile(const Task tasks[], int count,
                     const char *filename)
{
    FILE *fp;

    fp = fopen(filename, "w");

    if (fp == NULL) {
        printf("Error: Unable to open file for saving!\n");
        saveStatus = 0;
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%c|%d|%d|%d|%d\n",
                tasks[i].id,
                tasks[i].subject,
                tasks[i].title,
                tasks[i].type,
                tasks[i].due_day,
                tasks[i].priority,
                tasks[i].est_hours,
                tasks[i].planned_hours);
    }

    fclose(fp);

    saveStatus = 1;
    printf("Tasks saved successfully!\n");
}


// Function to load tasks from a file
int loadTasksFromFile(Task tasks[], int max_tasks,
                      const char *filename)
{
    FILE *fp;
    int count = 0;
    int result;

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("No saved file found. Starting with empty tasks.\n");
        return 0;
    }

    while (count < max_tasks) {

        result = fscanf(fp,
                " %d|%29[^|]|%49[^|]|%c|%d|%d|%d|%d",
                &tasks[count].id,
                tasks[count].subject,
                tasks[count].title,
                &tasks[count].type,
                &tasks[count].due_day,
                &tasks[count].priority,
                &tasks[count].est_hours,
                &tasks[count].planned_hours);

        if (result == EOF) {
            break;
        }

        if (result != 8) {
            printf("Warning: Invalid record found in file.\n");
            break;
        }

        count++;
    }

    fclose(fp);

    printf("%d task(s) loaded successfully!\n", count);

    return count;
}


// Function to export summary report
void exportSummaryReport(const Task tasks[], int count,
                         const char *filename)
{
    FILE *fp;
    int total_estimated = 0;
    int total_planned = 0;

    fp = fopen(filename, "w");

    if (fp == NULL) {
        printf("Error: Unable to create report file!\n");
        return;
    }

    // Calculate total estimated and planned hours
    for (int i = 0; i < count; i++) {
        total_estimated += tasks[i].est_hours;
        total_planned += tasks[i].planned_hours;
    }

    // Write report heading
    fprintf(fp, "====================================\n");
    fprintf(fp, "       TASK SUMMARY REPORT\n");
    fprintf(fp, "====================================\n\n");

    fprintf(fp, "Total Tasks       : %d\n", count);
    fprintf(fp, "Estimated Hours   : %d\n", total_estimated);
    fprintf(fp, "Planned Hours     : %d\n", total_planned);
    fprintf(fp, "Remaining Hours   : %d\n\n",
            total_estimated - total_planned);

    fprintf(fp, "----------- TASK DETAILS -----------\n\n");

    // Write individual task details
    for (int i = 0; i < count; i++) {

        fprintf(fp, "Task ID          : %d\n", tasks[i].id);
        fprintf(fp, "Subject          : %s\n", tasks[i].subject);
        fprintf(fp, "Title            : %s\n", tasks[i].title);
        fprintf(fp, "Task Type        : %c\n", tasks[i].type);
        fprintf(fp, "Due Day          : %d\n", tasks[i].due_day);
        fprintf(fp, "Priority         : %d\n", tasks[i].priority);
        fprintf(fp, "Estimated Hours  : %d\n", tasks[i].est_hours);
        fprintf(fp, "Planned Hours    : %d\n", tasks[i].planned_hours);

        fprintf(fp, "------------------------------------\n");
    }

    fclose(fp);

    printf("Summary report exported successfully!\n");
}


// Function to display main menu
void printMainMenu(void)
{
    printf("\n====================================\n");
    printf("  EXAM / ASSIGNMENT CLASH SCHEDULER\n");
    printf("====================================\n");

    printf("1. Module 1 - Task Management\n");
    printf("2. Module 2 - Deadline Management\n");
    printf("3. Module 3 - Focus Block Scheduling\n");
    printf("4. Module 4 - File & Report Management\n");
    printf("5. Save & Exit\n");
    printf("6. Exit Without Saving\n");

    printf("------------------------------------\n");
    printf("Enter your choice: ");
}


// Module 1 placeholder
void module1(Task tasks[], int *count, int *dirty)
{
    printf("\nModule 1 - Task Management\n");

    // Teammate's task adding, editing and deleting
    // functions can be called here.

    printf("Task Management module is not connected yet.\n");

    (void)tasks;
    (void)count;
    (void)dirty;
}


// Module 2 placeholder
void module2(Task tasks[], int count)
{
    printf("\nModule 2 - Deadline Management\n");

    // Teammate's deadline checking and clash detection
    // functions can be called here.

    printf("Deadline Management module is not connected yet.\n");

    (void)tasks;
    (void)count;
}


// Module 3 placeholder
void module3(Task tasks[], int count)
{
    printf("\nModule 3 - Focus Block Scheduling\n");

    // Teammate's focus block scheduling functions
    // can be called here.

    printf("Focus Block Scheduling module is not connected yet.\n");

    (void)tasks;
    (void)count;
}


// Main function
int main(void)
{
    Task tasks[MAX_TASKS];

    int count = 0;
    int choice;
    int dirty = 0;

    char input[20];

    // Load previously saved tasks at startup
    count = loadTasksFromFile(tasks, MAX_TASKS, "tasks.txt");

    while (1) {

        printMainMenu();

        // Read menu input safely
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nInput ended. Exiting program.\n");
            break;
        }

        // Check whether input is a valid integer
        if (sscanf(input, "%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {

            case 1:
                module1(tasks, &count, &dirty);
                break;

            case 2:
                module2(tasks, count);
                break;

            case 3:
                module3(tasks, count);
                break;

            case 4:

                saveTasksToFile(tasks, count, "tasks.txt");

                if (saveStatus == 1) {
                    exportSummaryReport(tasks, count, "report.txt");
                    dirty = 0;
                }

                break;

            case 5:

                saveTasksToFile(tasks, count, "tasks.txt");

                if (saveStatus == 1) {
                    printf("All tasks saved. Exiting program.\n");
                    return 0;
                }

                printf("Save failed. Returning to main menu.\n");
                break;

            case 6:

                if (dirty == 1) {

                    printf("You have unsaved changes!\n");
                    printf("1. Save and Exit\n");
                    printf("2. Cancel Exit\n");
                    printf("Enter choice: ");

                    if (fgets(input, sizeof(input), stdin) == NULL) {
                        break;
                    }

                    if (sscanf(input, "%d", &choice) != 1) {
                        printf("Invalid input. Returning to menu.\n");
                        break;
                    }

                    if (choice == 1) {

                        saveTasksToFile(tasks, count, "tasks.txt");

                        if (saveStatus == 1) {
                            printf("Tasks saved. Exiting.\n");
                            return 0;
                        }

                        printf("Save failed. Returning to menu.\n");

                    } else {
                        printf("Exit cancelled.\n");
                    }

                } else {
                    printf("Exiting program without saving.\n");
                    return 0;
                }

                break;

            default:
                printf("Invalid menu choice! Enter 1 to 6.\n");
        }
    }

    return 0;
}
