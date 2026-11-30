#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

bool check(TreeNode *root, long long low, long long high){
    if(root==NULL){
        return true;
    }
    if (root->val <= low || root->val >= high)
        return false;

    return check(root->left, low, root->val) &&
        check(root->right, root->val, high);
}

bool isValidBST(TreeNode* root) {
    return check(root, LLONG_MIN, LLONG_MAX);
}

int main() {
    TreeNode* root = new TreeNode(2);
    root->left = new TreeNode(1);
    root->right = new TreeNode(3);

    if (isValidBST(root))
        cout << "Valid BST";
    else
        cout << "Not a Valid BST";

    return 0;
}
