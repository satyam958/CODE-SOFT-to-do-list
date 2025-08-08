#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Task {
    string description;
    bool completed;
};

void showMenu() {
    cout << "\n--- To-Do List Manager ---\n";
    cout << "1. Add Task\n";
    cout << "2. View Tasks\n";
    cout << "3. Mark Task as Completed\n";
    cout << "4. Delete Task\n";
    cout << "5. Exit\n";
    cout << "Choose an option: ";
}

void addTask(vector<Task>& tasks) {
    cout << "Enter the task: ";
    string taskDesc;
    getline(cin >> ws, taskDesc);
    tasks.push_back({taskDesc, false});
    cout << "Task added!\n";
}

void viewTasks(const vector<Task>& tasks) {
    cout << "\n--- Your Tasks ---\n";
    if (tasks.empty()) {
        cout << "No tasks found.\n";
        return;
    }
    for (size_t i = 0; i < tasks.size(); ++i) {
        cout << i + 1 << ". [" << (tasks[i].completed ? "X" : " ") << "] " << tasks[i].description;
        cout << " (" << (tasks[i].completed ? "Completed" : "Pending") << ")\n";
    }
}

void markTaskCompleted(vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "No tasks to mark as completed.\n";
        return;
    }
    viewTasks(tasks);
    cout << "Enter the task number to mark as completed: ";
    int num;
    cin >> num;
    if (cin.fail() || num < 1 || num > (int)tasks.size()) {
        cout << "Invalid task number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    if (tasks[num - 1].completed) {
        cout << "Task is already completed.\n";
    } else {
        tasks[num - 1].completed = true;
        cout << "Task marked as completed!\n";
    }
}

void deleteTask(vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "No tasks to delete.\n";
        return;
    }
    viewTasks(tasks);
    cout << "Enter the task number to delete: ";
    int num;
    cin >> num;
    if (cin.fail() || num < 1 || num > (int)tasks.size()) {
        cout << "Invalid task number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    tasks.erase(tasks.begin() + num - 1);
    cout << "Task deleted!\n";
}

int main() {
    vector<Task> tasks;
    int choice;
    while (true) {
        showMenu();
        cin >> choice;
        cin.ignore(); // To consume the newline after the number
        switch (choice) {
            case 1:
                addTask(tasks);
                break;
            case 2:
                viewTasks(tasks);
                break;
            case 3:
                markTaskCompleted(tasks);
                break;
            case 4:
                deleteTask(tasks);
                break;
            case 5:
                cout << "Exiting... Goodbye!\n";
                return 0;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    }
    return 0;
}
