//root left right
#include<iostream>
using namespace std;

struct Node{
    int data;
    Node* left;
    Node* right;
    Node(int val){
        data = val;
        left = right = NULL;
    }
};

void preorder(Node* root){
    if(root ==NULL){
        return;
    }
    cout<<root->data<<" "; //root
    preorder(root->left);  //left
    preorder(root->right);  //right
}

int main(){
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    preorder(root);
    return 0;
}