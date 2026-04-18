#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// =========================
// Task Structure
// =========================
struct Task {
    int id;
    string title;
    bool isDone;
};

// =========================
// Load tasks from file
// =========================
void loadTasks(vector<Task>& tasks, int& nextId) {
    ifstream file("tasks.txt");

    if (!file) return;

    Task t;
    while (file >> t.id) {
        file.ignore();
        getline(file, t.title);
        file >> t.isDone;
        file.ignore();

        tasks.push_back(t);
        if (t.id >= nextId) nextId = t.id + 1;
    }

    file.close();
}

// =========================
// Save tasks to file
// =========================
void saveTasks(const vector<Task>& tasks) {
    ofstream file("tasks.txt");

    for (const auto& t : tasks) {
        file << t.id << endl;
        file << t.title << endl;
        file << t.isDone << endl;
    }

    file.close();
}

// =========================
// Add Task
// =========================
void addTask(vector<Task>& tasks, int& nextId) {
    Task t;
    t.id = nextId++;
    t.isDone = false;

    cout << "Enter task title: ";
    cin.ignore();
    getline(cin, t.title);

    tasks.push_back(t);

    cout << "Task added successfully!\n";
}

// =========================
// View Tasks
// =========================
void viewTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "No tasks available.\n";
        return;
    }

    cout << "\n===== YOUR TASKS =====\n";

    for (const auto& t : tasks) {
        cout << "ID: " << t.id
             << " | " << t.title
             << " | " << (t.isDone ? "Done" : "Not Done")
             << endl;
    }
}

// =========================
// Mark task as done
// =========================
void markTaskDone(vector<Task>& tasks) {
    int id;
    cout << "Enter task ID to mark as done: ";
    cin >> id;

    for (auto& t : tasks) {
        if (t.id == id) {
            t.isDone = true;
            cout << "Task marked as done!\n";
            return;
        }
    }

    cout << "Task not found!\n";
}

// =========================
// Delete task
// =========================
void deleteTask(vector<Task>& tasks) {
    int id;
    cout << "Enter task ID to delete: ";
    cin >> id;

    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->id == id) {
            tasks.erase(it);
            cout << "Task deleted successfully!\n";
            return;
        }
    }

    cout << "Task not found!\n";
}

// =========================
// Main Menu
// =========================
int main() {
    vector<Task> tasks;
    int nextId = 1;

    loadTasks(tasks, nextId);

    int choice;

    do {
        cout << "\n=========================\n";
        cout << "      TO-DO LIST APP     \n";
        cout << "=========================\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Mark Task as Done\n";
        cout << "4. Delete Task\n";
        cout << "5. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addTask(tasks, nextId);
                saveTasks(tasks);
                break;

            case 2:
                viewTasks(tasks);
                break;

            case 3:
                markTaskDone(tasks);
                saveTasks(tasks);
                break;

            case 4:
                deleteTask(tasks);
                saveTasks(tasks);
                break;

            case 5:
                saveTasks(tasks);
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
