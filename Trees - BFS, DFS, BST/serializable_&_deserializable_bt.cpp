#include <iostream>
#include <string>
#include <queue>
#include <sstream>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = NULL;
        right = NULL;
    }
};

class Codec {
public:

    // SERIALIZATION: Tree to String
    string serialize(TreeNode* root) {

        if (!root) return "";

        string s = "";
        queue<TreeNode*> q;

        q.push(root);

        while (!q.empty()) {

            TreeNode* curNode = q.front();
            q.pop();

            if (curNode == NULL)
                s.append("#,");
            else
                s.append(to_string(curNode->val) + ",");

            if (curNode != NULL) {
                q.push(curNode->left);
                q.push(curNode->right);
            }
        }

        return s;
    }

    // DESERIALIZATION: String to Tree
    TreeNode* deserialize(string data) {

        if (data.size() == 0) return NULL;

        stringstream s(data);
        string str;

        getline(s, str, ',');

        TreeNode* root = new TreeNode(stoi(str));  //str to int

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {

            TreeNode* node = q.front();
            q.pop();

            // Construct left child
            getline(s, str, ',');

            if (str == "#") {
                node->left = NULL;
            }
            else {
                TreeNode* leftNode = new TreeNode(stoi(str));
                node->left = leftNode;
                q.push(leftNode);
            }

            // Construct right child
            getline(s, str, ',');

            if (str == "#") {
                node->right = NULL;
            }
            else {
                TreeNode* rightNode = new TreeNode(stoi(str));
                node->right = rightNode;
                q.push(rightNode);
            }
        }

        return root;
    }
};

// Display tree using level order traversal
void display(TreeNode* root) {

    if (!root) {
        cout << "Empty tree";
        return;
    }

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {

        TreeNode* node = q.front();
        q.pop();

        if (node == NULL) {
            cout << "# ";
            continue;
        }

        cout << node->val << " ";

        q.push(node->left);
        q.push(node->right);
    }
}

int main() {

    // Creating the original binary tree
    TreeNode* root = new TreeNode(1);

    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    Codec obj;

    // Serialization
    string data = obj.serialize(root);

    cout << "Serialized String: " << data << endl;

    // Deserialization
    TreeNode* newRoot = obj.deserialize(data);

    cout << "\nReconstructed Tree (Level Order): ";
    display(newRoot);

    return 0;
}