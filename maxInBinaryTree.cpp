#include<iostream>
#include<algorithm>
#include<climits>
using namespace std;

class BinaryTreeNode{
    public:
    int data;
    BinaryTreeNode* left;
    BinaryTreeNode* right;

    BinaryTreeNode(int val){
        data = val;
        left = nullptr;
        right = nullptr;
    }

};

class BinaryTree{
public:
BinaryTreeNode* root;
BinaryTree(){
    root = nullptr;
}
int maxInBinaryTree(BinaryTreeNode* node){
    if(node == nullptr)
        return INT_MIN;

    int left_max  = maxInBinaryTree(node->left);   // traverse left subtree
    int right_max = maxInBinaryTree(node->right);  // traverse right subtree

    return max({node->data, left_max, right_max});
}

};

int main(){
    BinaryTree tree;
    
    tree.root = new BinaryTreeNode(10);
    tree.root->left = new BinaryTreeNode(20);
    tree.root->right = new BinaryTreeNode(30);
    tree.root->left->right = new BinaryTreeNode(50);
    tree.root->left->left = new BinaryTreeNode(40);

    cout<<"MAximum Value is : "<<tree.maxInBinaryTree(tree.root) << endl;

    return 0;

}
