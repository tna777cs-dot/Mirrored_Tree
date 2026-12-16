#include <iostream>
#include <stdexcept>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

class BinaryTree {
    private:
        Node* root;

        Node* createNode() {
            int value;

            while (true) {
                try {
                    cout << "Enter value: ";

                    if (!(cin >> value)) {
                        throw invalid_argument("Invalid value!");
                    }

                    break;
                }
                catch (const exception& e) {
                    if (cin.eof()) {
                        throw;
                    }

                    cout << e.what() << endl;
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
            }

            return new Node(value);
        }

        Node* buildTree() {
            Node* node = createNode();

            char choice;

            try {
                while (true) {
                    try {
                        cout << "Does " << node->data << " have left child? (y/n): ";

                        if (!(cin >> choice)) {
                            throw invalid_argument("Invalid input!");
                        }

                        cin.ignore(1000, '\n');

                        if (choice != 'y' && choice != 'n') {
                            throw invalid_argument("Invalid choice!");
                        }

                        break;
                    }

                    catch (const exception& e) {
                        if (cin.eof()) {
                            throw;
                        }

                        cout << e.what() << endl;
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }
                }

                if (choice == 'y') {
                    node->left = buildTree();
                }

                while (true) {
                    try {
                        cout << "Does " << node->data << " have right child? (y/n): ";

                        if (!(cin >> choice)) {
                            throw invalid_argument("Invalid input!");
                        }

                        cin.ignore(1000, '\n');

                        if (choice != 'y' && choice != 'n') {
                            throw invalid_argument("Invalid choice!");
                        }

                        break;
                    }

                    catch (const exception& e) {
                        if (cin.eof()) {
                            throw;
                        }

                        cout << e.what() << endl;
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }
                }

                if (choice == 'y') {
                    node->right = buildTree();
                }

                return node;
            }
            
            catch (...) {
                destroyTree(node);
                throw;
            }
        }

        void destroyTree(Node* node) {
            if (!node) {
                return;
            }

            destroyTree(node->left);
            destroyTree(node->right);

            delete node;
        }

    public:
        BinaryTree() : root(nullptr) {}

        Node* getRoot() const {
            return root;
        }

        void build() {
            destroyTree(root);
            root = nullptr;
            root = buildTree();
        }

        ~BinaryTree() {
            destroyTree(root);
        }
};

class SwapTree {
    public:
        void swapping(Node* node) {
            if (!node) {
                return;
            }

            Node* temp = node->left;
            node->left = node->right;
            node->right = temp;

            swapping(node->left);
            swapping(node->right);
        }
};

class ShowTree {
    public:
        void inorder(Node* node) {
            if (!node) {
                return;
            }

            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
};

int main() {
    try {
        BinaryTree tree;
        tree.build();

        ShowTree show;

        cout << "\nOrginalTree(Inorder): ";
        show.inorder(tree.getRoot());

        SwapTree mirror;

        cout << "\nMirrored Tree(Inorder): ";
        mirror.swapping(tree.getRoot());
        show.inorder(tree.getRoot());
    }

    catch (const exception& e) {
        cout << "Error: " << e.what();
    }

    return 0;
}