#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Codec {
public:
    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string out;
        serializeDFS(root, out);
        return out;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        stringstream ss(data);
        return deserializeDFS(ss);
    }

private:
    void serializeDFS(TreeNode* node, string& out) {
        if (!node) {
            out += "# ";
            return;
        }
        out += to_string(node->val) + " ";
        serializeDFS(node->left, out);
        serializeDFS(node->right, out);
    }

    TreeNode* deserializeDFS(stringstream& ss) {
        string token;
        if (!(ss >> token) || token == "#") {
            return nullptr;
        }
        TreeNode* node = new TreeNode(stoi(token));
        node->left = deserializeDFS(ss);
        node->right = deserializeDFS(ss);
        return node;
    }
};

// Helper: print preorder traversal to verify reconstructed tree
void printPreorder(TreeNode* root) {
    if (!root) {
        cout << "# ";
        return;
    }
    cout << root->val << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

// Helper: free allocated memory to avoid leaks in local runs
void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Codec ser, deser;

    // Test Case 1: Example tree [1, 2, 3, null, null, 4, 5]
    TreeNode* root1 = new TreeNode(1);
    root1->left = new TreeNode(2);
    root1->right = new TreeNode(3);
    root1->right->left = new TreeNode(4);
    root1->right->right = new TreeNode(5);

    string encoded1 = ser.serialize(root1);
    TreeNode* decoded1 = deser.deserialize(encoded1);

    cout << "Test 1 Serialized:   " << encoded1 << "\n";
    cout << "Test 1 Deserialized: ";
    printPreorder(decoded1);
    cout << "\n\n";

    // Test Case 2: Empty tree
    TreeNode* root2 = nullptr;
    string encoded2 = ser.serialize(root2);
    TreeNode* decoded2 = deser.deserialize(encoded2);

    cout << "Test 2 Serialized:   " << encoded2 << "\n";
    cout << "Test 2 Deserialized: ";
    printPreorder(decoded2);
    cout << "\n";

    deleteTree(root1);
    deleteTree(decoded1);
    deleteTree(decoded2);

    return 0;
}