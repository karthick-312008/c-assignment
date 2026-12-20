#include <stdio.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_DAYS 30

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


// Function to add a new task
void addTask(Task tasks[], int *count) {

    if (*count >= MAX_TASKS) {
        printf("Task list is full!\n");
        return;
    }

    Task newTask;
    int i;

    printf("\nEnter Task ID: ");
    scanf("%d", &newTask.id);

    // Check for duplicate ID
    for (i = 0; i < *count; i++) {
        if (tasks[i].id == newTask.id) {
            printf("Task ID already exists!\n");
            return;
        }
    }

    printf("Enter Subject: ");
    scanf(" %29[^\n]", newTask.subject);

    printf("Enter Task Title: ");
    scanf(" %49[^\n]", newTask.title);

    printf("Enter Type (E = Exam, A = Assignment, L = Lab): ");
    scanf(" %c", &newTask.type);

    if (newTask.type != 'E' && newTask.type != 'A' && newTask.type != 'L' &&
        newTask.type != 'e' && newTask.type != 'a' && newTask.type != 'l') {
        printf("Invalid task type!\n");
        return;
    }

    // Convert lowercase type to uppercase
    if (newTask.type == 'e') newTask.type = 'E';
    if (newTask.type == 'a') newTask.type = 'A';
    if (newTask.type == 'l') newTask.type = 'L';

    printf("Enter Due Day (1-30): ");
    scanf("%d", &newTask.due_day);

    if (newTask.due_day < 1 || newTask.due_day > MAX_DAYS) {
        printf("Invalid due day! Enter between 1 and 30.\n");
        return;
    }

    printf("Enter Priority (1 = High, 2 = Medium, 3 = Low): ");
    scanf("%d", &newTask.priority);

    if (newTask.priority < 1 || newTask.priority > 3) {
        printf("Invalid priority!\n");
        return;
    }

    printf("Enter Estimated Hours: ");
    scanf("%d", &newTask.est_hours);

    if (newTask.est_hours <= 0) {
        printf("Estimated hours must be greater than zero!\n");
        return;
    }

    newTask.planned_hours = 0;

    tasks[*count] = newTask;
    (*count)++;

    printf("Task added successfully!\n");
}


// Function to display all tasks
void viewTasks(const Task tasks[], int count) {

    int i;

    if (count == 0) {
        printf("\nNo tasks available!\n");
        return;
    }

    printf("\n========== TASK LIST ==========\n");

    for (i = 0; i < count; i++) {

        printf("\nTask ID: %d", tasks[i].id);
        printf("\nSubject: %s", tasks[i].subject);
        printf("\nTitle: %s", tasks[i].title);
        printf("\nType: %c", tasks[i].type);
        printf("\nDue Day: %d", tasks[i].due_day);
        printf("\nPriority: %d", tasks[i].priority);
        printf("\nEstimated Hours: %d", tasks[i].est_hours);
        printf("\nPlanned Hours: %d\n", tasks[i].planned_hours);

        printf("-------------------------------\n");
    }
}


// Function to update an existing task
void updateTask(Task tasks[], int count, int id) {

    int i;

    for (i = 0; i < count; i++) {

        if (tasks[i].id == id) {

            printf("\nTask found! Enter new details.\n");

            printf("Enter Subject: ");
            scanf(" %29[^\n]", tasks[i].subject);

            printf("Enter Task Title: ");
            scanf(" %49[^\n]", tasks[i].title);

            printf("Enter Type (E = Exam, A = Assignment, L = Lab): ");
            scanf(" %c", &tasks[i].type);

            if (tasks[i].type != 'E' && tasks[i].type != 'A' &&
                tasks[i].type != 'L' && tasks[i].type != 'e' &&
                tasks[i].type != 'a' && tasks[i].type != 'l') {
                printf("Invalid task type! Update cancelled.\n");
                return;
            }

            if (tasks[i].type == 'e') tasks[i].type = 'E';
            if (tasks[i].type == 'a') tasks[i].type = 'A';
            if (tasks[i].type == 'l') tasks[i].type = 'L';

            printf("Enter Due Day (1-30): ");
            scanf("%d", &tasks[i].due_day);

            if (tasks[i].due_day < 1 || tasks[i].due_day > MAX_DAYS) {
                printf("Invalid due day! Update cancelled.\n");
                return;
            }

            printf("Enter Priority (1-3): ");
            scanf("%d", &tasks[i].priority);

            if (tasks[i].priority < 1 || tasks[i].priority > 3) {
                printf("Invalid priority! Update cancelled.\n");
                return;
            }

            printf("Enter Estimated Hours: ");
            scanf("%d", &tasks[i].est_hours);

            if (tasks[i].est_hours <= 0) {
                printf("Invalid hours! Update cancelled.\n");
                return;
            }

            printf("Task updated successfully!\n");
            return;
        }
    }

    printf("Task ID not found!\n");
}


// Function to delete a task
void deleteTask(Task tasks[], int *count, int id) {

    int i, j;

    for (i = 0; i < *count; i++) {

        if (tasks[i].id == id) {

            // Shift remaining tasks to the left
            for (j = i; j < *count - 1; j++) {
                tasks[j] = tasks[j + 1];
            }

            (*count)--;

            printf("Task deleted successfully!\n");
            return;
        }
    }

    printf("Task ID not found!\n");
}


// TEST MAIN FUNCTION
int main() {

    Task tasks[MAX_TASKS];
    int count = 0;
    int choice, id;

    do {

        printf("\n===== TASK & DEADLINE MANAGER =====\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Update Task\n");
        printf("4. Delete Task\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addTask(tasks, &count);
                break;

            case 2:
                viewTasks(tasks, count);
                break;

            case 3:
                printf("Enter Task ID to update: ");
                scanf("%d", &id);
                updateTask(tasks, count, id);
                break;

            case 4:
                printf("Enter Task ID to delete: ");
                scanf("%d", &id);
                deleteTask(tasks, &count, id);
                break;

            case 5:
                printf("Exiting Module 1...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
