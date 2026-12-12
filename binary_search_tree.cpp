#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Node {
    int key;
    Node* left;
    Node* right;

    explicit Node(int key) : key(key), left(nullptr), right(nullptr) {}
};

enum class RemovalCase {
    NotFound,
    Leaf,
    OneChild,
    TwoChildren
};

class BinarySearchTree {
public:
    ~BinarySearchTree() {
        clear(root);
    }

    bool insert(int key) {
        bool inserted = false;
        root = insert(root, key, inserted);
        return inserted;
    }

    bool search(int key) const {
        Node* current = root;

        while (current != nullptr) {
            if (key == current->key) {
                return true;
            }

            current = key < current->key ? current->left : current->right;
        }

        return false;
    }

    RemovalCase remove(int key) {
        Node* target = findNode(key);
        if (target == nullptr) {
            return RemovalCase::NotFound;
        }

        RemovalCase result;
        if (target->left == nullptr && target->right == nullptr) {
            result = RemovalCase::Leaf;
        } else if (target->left == nullptr || target->right == nullptr) {
            result = RemovalCase::OneChild;
        } else {
            result = RemovalCase::TwoChildren;
        }

        root = remove(root, key);
        return result;
    }

    std::vector<int> inorder() const {
        std::vector<int> values;
        inorder(root, values);
        return values;
    }

    std::vector<int> preorder() const {
        std::vector<int> values;
        preorder(root, values);
        return values;
    }

    std::vector<int> postorder() const {
        std::vector<int> values;
        postorder(root, values);
        return values;
    }

    int height() const {
        return height(root);
    }

private:
    Node* root = nullptr;

    static Node* insert(Node* node, int key, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(key);
        }

        if (key < node->key) {
            node->left = insert(node->left, key, inserted);
        } else if (key > node->key) {
            node->right = insert(node->right, key, inserted);
        }

        return node;
    }

    Node* findNode(int key) const {
        Node* current = root;

        while (current != nullptr) {
            if (key == current->key) {
                return current;
            }

            current = key < current->key ? current->left : current->right;
        }

        return nullptr;
    }

    static Node* remove(Node* node, int key) {
        if (node == nullptr) {
            return nullptr;
        }

        if (key < node->key) {
            node->left = remove(node->left, key);
        } else if (key > node->key) {
            node->right = remove(node->right, key);
        } else {
            if (node->left == nullptr) {
                Node* replacement = node->right;
                delete node;
                return replacement;
            }

            if (node->right == nullptr) {
                Node* replacement = node->left;
                delete node;
                return replacement;
            }

            Node* successor = node->right;
            while (successor->left != nullptr) {
                successor = successor->left;
            }

            node->key = successor->key;
            node->right = remove(node->right, successor->key);
        }

        return node;
    }

    static void inorder(Node* node, std::vector<int>& values) {
        if (node == nullptr) {
            return;
        }

        inorder(node->left, values);
        values.push_back(node->key);
        inorder(node->right, values);
    }

    static void preorder(Node* node, std::vector<int>& values) {
        if (node == nullptr) {
            return;
        }

        values.push_back(node->key);
        preorder(node->left, values);
        preorder(node->right, values);
    }

    static void postorder(Node* node, std::vector<int>& values) {
        if (node == nullptr) {
            return;
        }

        postorder(node->left, values);
        postorder(node->right, values);
        values.push_back(node->key);
    }

    static int height(Node* node) {
        if (node == nullptr) {
            return 0;
        }

        return 1 + std::max(height(node->left), height(node->right));
    }

    static void clear(Node* node) {
        if (node == nullptr) {
            return;
        }

        clear(node->left);
        clear(node->right);
        delete node;
    }
};

std::string removalCaseName(RemovalCase result) {
    switch (result) {
        case RemovalCase::Leaf:
            return "leaf";
        case RemovalCase::OneChild:
            return "one child";
        case RemovalCase::TwoChildren:
            return "two children";
        case RemovalCase::NotFound:
            return "not found";
    }

    return "unknown";
}

void printValues(const std::string& label, const std::vector<int>& values) {
    std::cout << label;
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

bool isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

void removeAndVerify(BinarySearchTree& tree, int key) {
    RemovalCase result = tree.remove(key);
    std::vector<int> values = tree.inorder();

    std::cout << "\nRemove " << key << " (" << removalCaseName(result) << ")\n";
    printValues("Inorder: ", values);
    std::cout << "Sorted: " << (isSorted(values) ? "yes" : "no") << '\n';
}

int main() {
    BinarySearchTree tree;
    const std::vector<int> keys{50, 30, 70, 20, 40, 60, 80, 65, 75, 85};

    for (int key : keys) {
        tree.insert(key);
    }

    std::cout << "Initial tree\n";
    printValues("Inorder: ", tree.inorder());
    printValues("Preorder: ", tree.preorder());
    printValues("Postorder: ", tree.postorder());
    std::cout << "Height: " << tree.height() << '\n';

    std::cout << "\nSearch 75: " << (tree.search(75) ? "found" : "not found") << '\n';
    std::cout << "Search 42: " << (tree.search(42) ? "found" : "not found") << '\n';

    removeAndVerify(tree, 40);
    removeAndVerify(tree, 60);
    removeAndVerify(tree, 50);
}
