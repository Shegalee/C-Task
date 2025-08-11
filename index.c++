#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

class Task {
private:
    std::string description;
    bool completed;
    int id;

public:
    Task(const std::string& desc, int taskId) : description(desc), completed(false), id(taskId) {}
    
    void markComplete() {
        completed = true;
    }
    
    bool isCompleted() const {
        return completed;
    }
    
    std::string getDescription() const {
        return description;
    }
    
    int getId() const {
        return id;
    }
    
    void display() const {
        std::cout << std::setw(3) << id << ". ";
        std::cout << (completed ? "[✓] " : "[ ] ");
        std::cout << description << std::endl;
    }
};

class TaskManager {
private:
    std::vector<Task> tasks;
    int nextId;

public:
    TaskManager() : nextId(1) {}
    
    void addTask(const std::string& description) {
        tasks.emplace_back(description, nextId++);
        std::cout << "Task added successfully!\n" << std::endl;
    }
    
    void displayTasks() const {
        if (tasks.empty()) {
            std::cout << "No tasks available.\n" << std::endl;
            return;
        }
        
        std::cout << "\n=== Your Tasks ===\n";
        for (const auto& task : tasks) {
            task.display();
        }
        std::cout << std::endl;
    }
    
    void completeTask(int id) {
        for (auto& task : tasks) {
            if (task.getId() == id) {
                if (task.isCompleted()) {
                    std::cout << "Task is already completed!\n" << std::endl;
                } else {
                    task.markComplete();
                    std::cout << "Task marked as complete!\n" << std::endl;
                }
                return;
            }
        }
        std::cout << "Task with ID " << id << " not found!\n" << std::endl;
    }
    
    void showStats() const {
        int total = tasks.size();
        int completed = 0;
        
        for (const auto& task : tasks) {
            if (task.isCompleted()) {
                completed++;
            }
        }
        
        std::cout << "\n=== Statistics ===\n";
        std::cout << "Total tasks: " << total << std::endl;
        std::cout << "Completed: " << completed << std::endl;
        std::cout << "Remaining: " << (total - completed) << std::endl;
        if (total > 0) {
            std::cout << "Progress: " << std::fixed << std::setprecision(1) 
                      << (static_cast<double>(completed) / total * 100) << "%\n" << std::endl;
        }
    }
};

void displayMenu() {
    std::cout << "=== Task Manager ===\n";
    std::cout << "1. Add new task\n";
    std::cout << "2. View all tasks\n";
    std::cout << "3. Mark task as complete\n";
    std::cout << "4. Show statistics\n";
    std::cout << "5. Exit\n";
    std::cout << "Choose an option (1-5): ";
}

int main() {
    TaskManager manager;
    int choice;
    std::string taskDescription;
    int taskId;
    
    std::cout << "Welcome to the Simple Task Manager!\n" << std::endl;
    
    while (true) {
        displayMenu();
        std::cin >> choice;
        std::cin.ignore(); // Clear the input buffer
        
        switch (choice) {
            case 1:
                std::cout << "Enter task description: ";
                std::getline(std::cin, taskDescription);
                manager.addTask(taskDescription);
                break;
                
            case 2:
                manager.displayTasks();
                break;
                
            case 3:
                std::cout << "Enter task ID to mark as complete: ";
                std::cin >> taskId;
                manager.completeTask(taskId);
                break;
                
            case 4:
                manager.showStats();
                break;
                
            case 5:
                std::cout << "Thank you for using Task Manager!\n";
                return 0;
                
            default:
                std::cout << "Invalid choice. Please try again.\n" << std::endl;
        }
    }
    
    return 0;
}