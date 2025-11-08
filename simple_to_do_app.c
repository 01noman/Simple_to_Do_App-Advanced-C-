#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_TASK 100

struct Task {
    int id;
    char title[100];
    int completed;
};

struct Task t[MAX_TASK];
int taskCount = 0;

void addTask();
void viewTask();
void markAsComplete();
void deleteTask();
void loadTask();
void saveTask();

int main() {
    int choice;
    loadTask();

    while (1) {
        printf("=====================================\n");
        printf("   Simple To-Do App\n");
        printf("=====================================\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Mark Task as Completed\n");
        printf("4. Delete Task\n");
        printf("5. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTask(); break;
            case 3: markAsComplete(); break;
            case 4: deleteTask(); break;
            case 5:
                printf("Exiting Program...\n");
                exit(0);
            default:
                printf("Invalid Choice\n");
        }
    }
}

void loadTask() {
    FILE *fp = fopen("task.txt", "r");
    if (!fp) {
        printf("No records found.\n");
        return;
    }

    while (fscanf(fp, "%d|%99[^|]|%d\n",
                  &t[taskCount].id,
                  t[taskCount].title,
                  &t[taskCount].completed) == 3) {
        taskCount++;
    }
    fclose(fp);
}

void saveTask() {
    FILE *fp = fopen("task.txt", "w");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }
    for (int i = 0; i < taskCount; i++) {
        fprintf(fp, "%d|%s|%d\n", t[i].id, t[i].title, t[i].completed);
    }
    fclose(fp);
}

void addTask() {
    if (taskCount >= MAX_TASK) {
        printf("Task list is full.\n");
        return;
    }

    struct Task newTask;
    newTask.id = taskCount + 1;

    printf("Enter Task name: ");
    getchar(); // clear leftover newline
    fgets(newTask.title, sizeof(newTask.title), stdin);
    newTask.title[strcspn(newTask.title, "\n")] = '\0';
    newTask.completed = 0;

    t[taskCount++] = newTask;
    saveTask();
    printf("Task added successfully!\n");
}

void viewTask() {
    if (taskCount == 0) {
        printf("No tasks found.\n");
        return;
    }
    printf("\nID\tTitle\t\tStatus\n");
    printf("------------------------------------\n");
    for (int i = 0; i < taskCount; i++) {
        printf("%d\t%-15s [%c]\n",
               t[i].id,
               t[i].title,
               t[i].completed ? 'X' : ' ');
    }
}

void markAsComplete() {
    int id;
    printf("Enter task ID to mark as completed: ");
    scanf("%d", &id);

    for (int i = 0; i < taskCount; i++) {
        if (t[i].id == id) {
            t[i].completed = 1;
            saveTask();
            printf("Task marked as completed.\n");
            return;
        }
    }
    printf("Task not found.\n");
}

void deleteTask() {
    int id;
    printf("Enter task ID to delete: ");
    scanf("%d", &id);

    int found = 0;
    for (int i = 0; i < taskCount; i++) {
        if (t[i].id == id) found = 1;
        if (found && i < taskCount - 1) {
            t[i] = t[i + 1];
        }
    }

    if (found) {
        taskCount--;
        saveTask();
        printf("Task deleted successfully.\n");
    } else {
        printf("Task not found.\n");
    }
}
