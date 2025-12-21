//============================================================================
// Name        : BinarySearchTree.cpp
// Author      : Anthony Ashcroft
// Version     : 1.0
// Copyright   : 
// Description : Project Two
//============================================================================

# include <iostream>
# include <iomanip>
# include <string>
# include <vector>
# include <sstream>
# include <fstream>

using namespace std;

/*
    Course Structure Details
*/
struct Course {
    string courseNum;
    string courseName;

    vector<string> prereqs;

    bool vaildCourse = true;

    // Default Constructor
    Course() {};

    //Constructor requiring course number, name and prereqs
    Course(string courseNum, string courseName, vector<string> prereqs) {
        this->courseNum = courseNum;
        this->courseName = courseName;
        this->prereqs = prereqs;
    }
};

/*
    Node Structure used to store address of course 
*/
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Default Constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Constructor with course information
    Node(Course course) : Node() {
        this->course = course;
    }
};

/*
    Binary Search Tree Class with necessary functions to complete Project requirments
*/
class BST {

private:
    Node* root;
    
    // Private function for adding nodes to the BST
    void addNode(Course course, Node* node) {

        if (node->course.courseNum.compare(course.courseNum) > 0) { // Course number is larger than current node's course Number
            if (node->left == nullptr) { // If there is no left node
                node->left = new Node(course); // Assign course to current node's left node
            }
            else {
                this->addNode(course, node->left); // Call addNode function on current node's left node
            }
        }
        else { // Course number is smaller than the curren't nodes course number
            if (node->right == nullptr) { // If there is no right node
                node->right = new Node(course); // Assign course to current node's right node
            }
            else {
                this->addNode(course, node->right); // Call addNode function on current node's right node
            }
        }
    };
    
    // Function used to validate course prerequisites
    void validatePrereqs(Node* node) {
        Node* current; // Create current node for navigation and assign to root

        if (node->course.prereqs.size() > 0) { // Check size for prereqs vector
            for (int i = 0; i < node->course.prereqs.size(); i++) { // Size of prereqs vector is greater than 0
                current = root; // Start from top of tree

                node->course.vaildCourse = false; // Assume course is not valid until prereq has been found     

                while (current != nullptr) { // While node is not null
                    if (node->course.prereqs[i] == current->course.courseNum) { // If node's course number is the same as the prereq number
                        node->course.vaildCourse = true; // Assign course as valid
                        current = nullptr; // Set to null pointer to break out of loop
                    }
                    else if (node->course.prereqs[i].compare(current->course.courseNum) > 0) { // Course is greater than current node courseNumber
                        current = current->right; // Move to node's left node
                    }
                    else if (node->course.prereqs[i].compare(current->course.courseNum) < 0) { // Course is less than current node courseNumber
                        current = current->left; // Move to node's right node
                    }
                }
            }
        }
    };

    // Private function for displaying Course details in order
    void inOrder(Node* node) {

        if (node != nullptr) { // Node is not null
            inOrder(node->left); // Navigate down tree's left side to ensure smallest item is printed first
            if (node->course.vaildCourse == true) {
                cout << node->course.courseNum << ", " << node->course.courseName << endl; // Print course number and name
            }
            inOrder(node->right); // Navigate down tree's right side to ensure largest item is printed last
        }
    };

    // Private function for displaying searched course number
    void printCourse(Node* node, string courseNum) {
        while (node != nullptr) { // While node is not null
            if (node->course.courseNum.compare(courseNum) == 0) { // If course number matcches searched course
                if (node->course.vaildCourse == true) {
                    cout << node->course.courseNum << ", " << node->course.courseName << endl; // Print course number and name
                    if (node->course.prereqs.size() > 0) { // Check to see if prereqs exist for course
                        cout << "Prerequisite(s): "; // Print prerequisite header
                        for (int i = 0; i < node->course.prereqs.size(); ++i) { // Loop for all prereqs
                            cout << node->course.prereqs[i];
                            if (i == node->course.prereqs.size() - 1) { // Check for last prereq
                                cout << endl; // End line
                            }
                            else {
                                cout << ", "; // Add a comma for next prereq
                            }
                        }
                    }
                }
                else {
                    cout << "The course was found in the list but is not considered a valid entry as it's prerequistes do not exist." << endl;
                }
                return;
            }

            else if (node->course.courseNum.compare(courseNum) > 0) { // If searched course number is smaller than current course number
                node = node->left; // Navigate to current node's left node
            }

            else if (node->course.courseNum.compare(courseNum) < 0) { // If searched course number is smaller than current course number
                node = node->right; // Navigate to current node's right node
            }
        }
        cout << "The course was not found in the current list of courses." << endl;
    };

    // Traverse each course to apply validity flag
    void startValidate(Node* node) {
        if (node != nullptr) { // Node is not null
            validatePrereqs(node); // Validate current node
            startValidate(node->left); // Navigate down tree's left side
            startValidate(node->right); // Navigate down tree's right side
        }
    };
     /*
        Remove a bid from some node (recursive)
     */
    Node* removeNode(Node* node, string courseNum) {
        // If node = nullptr return node
        if (node == nullptr) {
            return node;
        }

        // (otherwise recurse down the left subtree)
        // check for match and if so, remove left node using recursive call
        else if (node->course.courseNum > courseNum) {
            node->left = removeNode(node->left, courseNum);
        }

        // (otherwise recurse down the right subtree)
        // check for match and if so, remove right node using recursive call
        else if (node->course.courseNum < courseNum) {
            node->right = removeNode(node->right, courseNum);
        }

        // (otherwise no children so node is a leaf node)
        else {
            // if left node = nullptr && right node = nullptr delete node
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                node = nullptr;
            }

            // (otherwise check one child to the left)
            // if left node != nullptr && right node = nullptr delete node
            else if (node->left != nullptr && node->right == nullptr) {
                Node* temp = node;
                node = node->left;
                delete temp;
                temp = nullptr;
            }

            // (otherwise check one child to the right)
            // if left node = nullptr && right node != nullptr delete node
            else if (node->left == nullptr && node->right != nullptr) {
                Node* temp = node;
                node = node->right;
                delete temp;
                temp = nullptr;
            }

            // (otherwise more than one child so find the minimum)
            else {
                // create temp node to right
                Node* temp = node->right;

                // while left node is not nullptr keep moving temp left
                while (temp->left != nullptr) {
                    temp = temp->left;
                }

                // make node course (right) equal to temp course (left)
                node->course = temp->course;

                // remove right node using recursive call
                node->right = removeNode(node->right, temp->course.courseNum);
            }
        }

        // return node
        return node;
    };

public:

    // Default constructor for Binary Search Tree
    BST() {
        root = nullptr;
    }
    
    ~BST() {
        while (root != nullptr) {
            root = removeNode(root, root->course.courseNum);
        }
    }

    // Function used to send root address to private inOrder function for processing
    void InOrder() {
        this->inOrder(root);
    };

    // Function used to send the root address and course number to the printCourse function for processing
    void PrintCourse(string courseNum) {
        this->printCourse(root, courseNum);
    };

    // Fucntion used to insert a course into the BST
    void insert(Course course) {

        // If root is null create a new course node and assign to root
        if (root == nullptr) {
            root = new Node(course);
        }

        // If root is not null call addNode function with course and root
        else {
            this->addNode(course, root);
        }
    };

    // Function used to read all course details from file and create BST
    bool loadCourses() {

        // Use ifstream to attempt opening file
        ifstream file;
        file.open("CS 300 ABCU_Advising_Program_Input.csv");


        if (file.is_open()) { // If file has been opened
            while (!file.eof()) {  // While not end of file
                vector<string> courseInfo; // Create a vector of containing course details
                vector<string> coursePrereqs; // Create a vector for storing prereqs
                string line; // Create a string to store line
                string del = ","; // Delimter for string parsing

                getline(file, line); // Get next line from file

                auto pos = line.find(del); // Find location of comma used to separate course details

                // Attempt to parse line by commas to find number, name, and prereqs if any
                while (pos != string::npos ) { // While there is a comma in the string
                    if (line.substr(0, pos) != "") {
                        courseInfo.push_back(line.substr(0, pos)); // Add item to courseInfo vector
                    }
                    line.erase(0, pos + del.length()); // Delete the information parsed into courseInfo vector for reuse
                    pos = line.find(del); // Find next delimiter location
                }
                courseInfo.push_back(line); // Add last item to courseInfo

                if (courseInfo.size() >= 2) {
                    Course course; // Create Course object to add to BST

                    course.courseNum = courseInfo[0]; // Add course number
                    course.courseName = courseInfo[1]; // Add course name

                    // Add rest of vector to course PreReqs
                    for (unsigned int i = 2; i < courseInfo.size(); i++) { // Start from third courseInfo vector item
                        if (courseInfo[i] != ""){
                            coursePrereqs.push_back(courseInfo[i]);
                        }
                    }

                    course.prereqs = coursePrereqs;

                    // Add course into BST
                    insert(course);
                }
            }
            return true; // File could and has been processed 
        }
        if (!file) { // File could not be opened
            cout << "Could not open file for processing." << endl;
            return false;
        }
        file.close();
    };

    void StartValidate() {
        startValidate(root);
    };
};

int main() // The one and only
{
    BST* bst = new BST(); // Create new Binary Search Tree for processing
    string courseNum; // Create string course search option
    int choice = 0; // Create menu choice option

    cout << "Welcome to the course planner!" << endl << endl; // Output welcome line
    
    // Display menu for making selections
    while (choice != 9) { // If input is 9 the program will exit
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl << endl;
        cout << "What would you like to do? ";
        cin >> choice;

        switch (choice) { // Switch to process menu selections
            
        case 1: // Load courses from provided file
            bst->loadCourses(); // Execute loadCourses function to read data from file
            bst->StartValidate(); // Begin flagging courses for validation
            cout << endl<< endl; // Make room to display menu again
            break;
            
        case 2: // Print courses in ascending order
            cout << "Here is a sample schedule:" << endl << endl;
            bst->InOrder(); // Call InOrder public function
            cout << endl << endl; // Make room to display menu again
            break;
            
        case 3: // Search for course by number
            cout << "What course do you want to know about? ";
            cin >> courseNum; // Read course number
            
            for (int i = 0; i < courseNum.length(); i++) { // Convert input to uppercase for uniformity
                courseNum[i] = toupper(courseNum[i]);
            }

            bst->PrintCourse(courseNum); // Attempt to locate and print course details
            cout << endl << endl; // Make room to display menu again
            break;

        case 9:
            cout << "Thank you for using the course planner!"; // Print exit message
            break;
            
        default: // Selection was not valid
            cout << choice << " is not a valid option." << endl << endl;
            cin.clear();
            cin.ignore(100, '\n'); // Clears input in case alpha has been entered
        }
    }
    return 0;
}