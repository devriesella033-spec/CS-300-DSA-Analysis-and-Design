/*
* Author: Ella De Vries
* Date: 12/13/2026
* Project: CS-300 Project Two - Advising Assistance Program
* Description: This program uses a Binary Search Tree (BST) to store and organize course information for ABCU.
* It allows academic advisors to load course data, display courses in alphanumeric order, and search
* for individual courses and their prerequisites.
*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Stores information about a course.
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

//Represents one node in the BST (Binary Search Tree).
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
    }
};


    class BinarySearchTree {
    private:
        Node* root;

        // Insert a course into the correct position in the BST.
        Node* insertNode(Node* node, const Course& course) {
            if (node == nullptr) {
                return new Node(course);
            }

            if (course.courseNumber < node->course.courseNumber) {
                node->left = insertNode(node->left, course);
            }
            else if (course.courseNumber > node->course.courseNumber) {
                node->right = insertNode(node->right, course);
            }

            return node;
        }

        // Prints all courses in alphanumeric order without any additional sorting.
        void printInOrder(Node* node) const {
            if (node == nullptr) {
                return;
            }

            printInOrder(node->left);

            cout << node->course.courseNumber << ", "
                << node->course.courseTitle << endl;

            printInOrder(node->right);
        }

        // Delete nodes to free allocated memory.
        void deleteTree(Node* node) {
            if (node == nullptr) {
                return;
            }

            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }

    public:
        // Initialize an empty BST.
        BinarySearchTree() {
            root = nullptr;
        }

        // Free memory when the BST is destroyed.
        ~BinarySearchTree() {
            deleteTree(root);
        }

        // Add a course to the BST.
        void Insert(const Course& course) {
            root = insertNode(root, course);
        }

        // Search for a course by its course number.
        const Course* Search(const string& courseNumber) const {
            Node* current = root;

            while (current != nullptr) {
                if (courseNumber == current->course.courseNumber) {
                    return &current->course;
                }
                else if (courseNumber < current->course.courseNumber) {
                    current = current->left;
                }
                else {
                    current = current->right;
                }
            }

            return nullptr;
        }

        // Display the complete course list.
        void PrintCourseList() const {
            cout << "\nHere is a sample schedule:\n" << endl;
            printInOrder(root);
        }

        // Remove all courses when loading a new file.
        void Clear() {
            deleteTree(root);
            root = nullptr;
        }
    };


    // Remove extra spaces from the beginning and end.
    string trim(const string& text) {
        size_t start = text.find_first_not_of(" \t\r\n");

        if (start == string::npos) {
            return "";
        }

        size_t end = text.find_last_not_of(" \t\r\n");
        return text.substr(start, end - start + 1);
    }

    // Check whether a course number exists in the course list.
    bool courseExists(const vector<Course>& courses,
        const string& courseNumber) {
        for (const Course& course : courses) {
            if (course.courseNumber == courseNumber) {
                return true;
            }
        }

        return false;
    }

    // Read the CSV file and load valid courses into the BST.
    bool loadCourses(const string& filename,
        BinarySearchTree& bst) {
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "Error: Could not open file: " << filename << endl;
            return false;
        }

        vector<Course> allCourses;
        string line;

        // Read every course before checking prerequisites 
        while (getline(file, line)) {
            if (trim(line).empty()) {
                continue;
            }

            stringstream ss(line);
            string field;
            Course course;

            // Read the course number and title.
            if (!getline(ss, field, ',')) {
                continue;
            }
            course.courseNumber = trim(field);

            if (!getline(ss, field, ',')) {
                continue;
            }
            course.courseTitle = trim(field);

            // Skip missing information or duplicate numbers.
            if (course.courseNumber.empty() ||
                course.courseTitle.empty() ||
                courseExists(allCourses, course.courseNumber)) {
                cout << "Skipping invalid or duplicate course: "
                    << course.courseNumber << endl;
                continue;
            }

            // Read any prerequisites.
            while (getline(ss, field, ',')) {
                string prerequisite = trim(field);

                if (!prerequisite.empty()) {
                    course.prerequisites.push_back(prerequisite);
                }
            }

            allCourses.push_back(course);
        }

        file.close();

        // Clear previous data after opening the file successfully.
        bst.Clear();

        int loadedCount = 0;

        // Check prerequisites before inserting each course.
        for (const Course& course : allCourses) {
            bool valid = true;

            for (const string& prerequisite : course.prerequisites) {
                if (!courseExists(allCourses, prerequisite)) {
                    cout << "Skipping " << course.courseNumber
                        << ": missing prerequisite "
                        << prerequisite << endl;
                    valid = false;
                    break;
                }
            }

            if (valid) {
                bst.Insert(course);
                loadedCount++;
            }
        }

        cout << "\nLoaded " << loadedCount
            << " courses successfully." << endl;

        return true;
    }



    // Display a course and its prerequisites.
    void printCourse(const BinarySearchTree& bst,
        string courseNumber) {

        // Convert lowercase letters to uppercase.
        for (char& letter : courseNumber) {
            if (letter >= 'a' && letter <= 'z') {
                letter = letter - 'a' + 'A';
            }
        }

        // Search for the requested course.
        const Course* course = bst.Search(courseNumber);

        if (course == nullptr) {
            cout << "Course not found: "
                << courseNumber << endl;
            return;
        }

        // Display the course number and title.
        cout << "\n" << course->courseNumber << ", "
            << course->courseTitle << endl;

        // Check whether the course has prerequisites.
        if (course->prerequisites.empty()) {
            cout << "Prerequisites: None" << endl;
            return;
        }

        cout << "Prerequisites: ";

        // Display each prerequisite number and title.
        for (size_t i = 0; i < course->prerequisites.size(); i++) {
            string prerequisiteNumber = course->prerequisites[i];

            const Course* prerequisite =
                bst.Search(prerequisiteNumber);

            cout << prerequisiteNumber;

            if (prerequisite != nullptr) {
                cout << " (" << prerequisite->courseTitle << ")";
            }

            if (i < course->prerequisites.size() - 1) {
                cout << ", ";
            }
        }

        cout << endl;
    }



    // Main function - displays the advising program menu.
    int main() {
        BinarySearchTree bst;
        int choice = 0;
        bool dataLoaded = false;

        cout << "Welcome to the course planner." << endl;

        // Continue displaying the menu until the user exits.
        while (choice != 9) {
            cout << "\n1. Load Data Structure" << endl;
            cout << "2. Print Course List" << endl;
            cout << "3. Print Course" << endl;
            cout << "9. Exit" << endl;
            cout << "\nWhat would you like to do? ";

            // Validate menu input.
            if (!(cin >> choice)) {
                cout << "Invalid input. Please enter a menu number."
                    << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            switch (choice) {
            case 1: {
                string filename;

                cout << "Enter the course file name: ";
                cin >> filename;

                // Load course information from the CSV file.
                dataLoaded = loadCourses(filename, bst);
                break;
            }

            case 2:
                if (!dataLoaded) {
                    cout << "Please load the course data first."
                        << endl;
                }
                else {
                    bst.PrintCourseList();
                }
                break;

            case 3: {
                if (!dataLoaded) {
                    cout << "Please load the course data first."
                        << endl;
                }
                else {
                    string courseNumber;

                    cout << "What course do you want to know about? ";
                    cin >> courseNumber;

                    printCourse(bst, courseNumber);
                }
                break;
            }

            case 9:
                cout << "Thank you for using the course planner!"
                    << endl;
                break;

            default:
                cout << choice << " is not a valid option."
                    << endl;
                break;
            }
        }

        return 0;
    }

