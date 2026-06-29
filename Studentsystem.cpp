#include <iostream>
#include <string>
using namespace std;

// student class
class Student {
public:
    int id;
    string name;
    float cgpa;
    Student* left;
    Student* right;

    Student(int i, string n, float c) {
        id = i;
        name = n;
        cgpa = c;
        left = NULL;
        right = NULL;
    }
};
// BST class
class BST {
public:
    Student* root;
// insert function
    Student* insert(Student* node, int id, string name, float cgpa) {
        if(node == NULL) {
            return new Student(id, name, cgpa);
        }
        if (id < node->id) {
            node->left = insert(node->left, id, name, cgpa);
        } else if (id > node->id) {
            node->right = insert(node->right, id, name, cgpa);
        } else {
            cout << " Student ID: " << id << " already exists. IDs must be unique." << endl;
        }
        return node;
    }
// search function
    Student* search(Student* node, int id) {
        if(node == NULL || node->id == id) {
            return node;
        }
        if (id < node->id) {
            return search(node->left, id);
        } else {
            return search(node->right, id);
        }
    }
// find minimum node function for deletion
    Student* findMin(Student* node) {
        while (node->left != NULL){
            node = node->left;
        }
        return node;
    }
// delete function
    Student* deleteNode(Student* node, int id) {
        if (node == NULL) {
            cout << " Student ID: " << id << " not found. " << endl;
            return NULL;
        }
        if (id < node->id) {
            node->left = deleteNode(node->left, id);
        }
        else if (id > node->id) { 
            node->right = deleteNode(node->right, id); 
        } else {
            // case 1 no child
            if (node->left == NULL && node->right == NULL) {
                cout << " Deleting leaf node no child detected: " << node->name << endl;
                delete node;
                return NULL;
            }
            // case 2 one child
            else if (node->left == NULL) {
                cout << " Deleting node with one right child: " << node->name << endl;
                Student* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == NULL) {
                cout << " Deleting node with one left child: " << node->name << endl;
                Student* temp = node->left;
                delete node;
                return temp;
            }
            // case 3 two children
            else {
                cout << " Deleting node with two children: " << node->name << endl;
                Student* x = findMin(node->right);
                node->id = x->id;
                node->name = x->name;
                node->cgpa = x->cgpa;
                node->right = deleteNode(node->right, x->id);
            }
        }
        return node;
    }
// traversals
//  inorder traversal
    void inorder(Student* node) {
        if (node == NULL) {
            return;
        }
        inorder(node->left);
        cout << " ID: " << node->id << " Name: " << node->name << " CGPA: " << node->cgpa << endl;
        inorder(node->right);
    }
//  preorder traversal
    void preorder(Student* node) {
        if (node == NULL) {
            return;
        }
        cout << " ID: " << node->id << " Name: " << node->name << " CGPA: " << node->cgpa << endl;
        preorder(node->left);
        preorder(node->right);
    }
// postorder traversal
    void postorder (Student* node) {
        if (node == NULL) {
            return;
        }
        postorder(node->left);
        postorder(node->right);
        cout << " ID: " << node->id << " Name: " << node->name << " CGPA: " << node->cgpa << endl;
    }

    BST() {
        root = NULL;
    }

    void insertStudent(int id, string name, float cgpa) {
        root = insert(root, id, name, cgpa);
        cout << " Student inserted successfully: " << name << endl;
    }

    void searchStudent(int id) {
        Student* found = search(root, id);
        if (found) {
            cout << " Student Found: " << endl;
            cout << " ID: " << found->id << endl;
            cout << " Name: " << found->name << endl;
            cout << " CGPA: " << found->cgpa << endl;
        } else {
            cout << " Student ID: " << id << " not found. " << endl;
        }
    }
// update cgpa
    void updateCGPA(int id, float newCGPA) {
        Student* found = search(root, id);
        if (found) {
            found->cgpa = newCGPA;
            cout << " CGPA updated successfully for " << found->name << endl;
        } else {
            cout << " Student ID: " << id << " not found. " << endl;
        }
    }

    void deleteStudent(int id) {
        root = deleteNode(root, id);
    }

    void showInorder() {
        cout << " Inorder Traversal(sorted by ID)" << endl;
        if(root == NULL) {
            cout << " No students in Tree. " << endl;
        } else {
            inorder(root);
        }
    }

    void showPreorder() {
        cout << " Preorder Traversal " << endl;
        if(root == NULL) {
            cout << " No students in Tree. " << endl;
        } else {
            preorder(root);
        }
    }

    void showPostorder() {
        cout << " Postorder Traversal " << endl;
        if(root == NULL) {
            cout << " No students in Tree. " << endl;
        } else {
            postorder(root);
        }
    }
};

// main
int main () {
    BST tree;
    int choice;

    do {
        cout << " --- MENU --- " << endl;
        cout << " 1. Insert Student " << endl;
        cout << " 2. Search Student " << endl;
        cout << " 3. Update Student " << endl;
        cout << " 4. Delete Student " << endl;
        cout << " 5. Inorder Traversal " << endl;
        cout << " 6. Preorder Traversal " << endl;
        cout << " 7. Postorder Traversal " << endl;
        cout << " 0. Exist. " << endl;
        cout << " Enter Choice:  ";
        cin >> choice;

        if (choice == 1) {
            int id;
            string name;
            float cgpa;
            cout << "Enter Student ID: ";
            cin >> id;
            cout << " Enter Student name: ";
            cin .ignore();
            getline(cin, name);
            cout << " Enter Student CGPA: ";
            cin >> cgpa;
            tree.insertStudent(id, name, cgpa);
        }
        else if (choice == 2) {
            int id;
            cout << " Enter Student ID for search: ";
            cin >> id;
            tree.searchStudent(id);
        }
        else if (choice == 3) {
            int id; float cgpa;
            cout << " Enter Student ID: ";
            cin >> id;
            cout << " Enter new CGPA: ";
            cin >> cgpa;
            tree.updateCGPA(id, cgpa);
        }
        else if (choice == 4) {
            int id; 
            cout << " Enter Student ID to delete: ";
            cin >> id;
            tree.deleteStudent(id);
        }
        else if (choice == 5) {
            tree.showInorder();
        }
        else if (choice == 6) {
            tree.showPreorder();
        }
        else if (choice == 7) {
            tree.showPostorder();
        }
        else if (choice == 0) {
            cout << " Goodbye! " << endl;
        } else {
            cout << " Invalid choice. Try again... " << endl;
        }
    } while (choice != 0);
    return 0;
}