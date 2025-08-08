#include <iostream>

#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

// Vector to store tasks
vector<string> tasks;

// Save tasks to file
void saveTasksToFile() {
    ofstream file("tasks.txt");
    for (const auto& task : tasks) {
        file << task << endl;
    }
    file.close();
}

// Load tasks from file
void loadTasksFromFile() {
    ifstream file("tasks.txt");
    string line;
    tasks.clear();
    while (getline(file, line)) {
        tasks.push_back(line);
    }
    file.close();
}

// Display all tasks
void showTasks() {
    cout << "\nCurrent tasks:\n";
    if (tasks.empty()) {
        cout << "No tasks yet.\n";
        return;
    }
    for (size_t i = 0; i < tasks.size(); ++i) {
        cout << i + 1 << ". " << tasks[i] << "\n";
    }
}

// Add new task
void addTask() {
    cout << "Enter new task description: ";
    string task;
    getline(cin, task);
    tasks.push_back(task);
    saveTasksToFile();
    cout << "Task added successfully.\n";
}

// Edit existing task
void editTask() {
    if (tasks.empty()) {
        cout << "No tasks to edit.\n";
        return;
    }

    showTasks();
    cout << "Enter the number of the task to edit: ";
    int index;
    cin >> index;
    cin.ignore();

    if (index < 1 || index > (int)tasks.size()) {
        cout << "Invalid task number.\n";
        return;
    }

    cout << "Enter new description: ";
    string newTask;
    getline(cin, newTask);

    tasks[index - 1] = newTask;
    saveTasksToFile();
    cout << "Task updated successfully.\n";
}

// Delete a task
void deleteTask() {
    if (tasks.empty()) {
        cout << "No tasks to delete.\n";
        return;
    }

    showTasks();
    cout << "Enter the number of the task to delete: ";
    int index;
    cin >> index;
    cin.ignore();

    if (index < 1 || index > (int)tasks.size()) {
        cout << "Invalid task number.\n";
        return;
    }

    tasks.erase(tasks.begin() + index - 1);
    saveTasksToFile();
    cout << "Task deleted successfully.\n";
}

int main() {
    loadTasksFromFile();

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Show tasks\n";
        cout << "2. Add task\n";
        cout << "3. Edit task\n";
        cout << "4. Delete task\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";

        int choice;
        cin >> choice;
        cin.ignore(); // To consume newline character after number input

        switch (choice) {
            case 1:
                showTasks();
                break;
            case 2:
                addTask();
                break;
            case 3:
                editTask();
                break;
            case 4:
                deleteTask();
                break;
            case 5:
                cout << "Exiting program. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    }
}
