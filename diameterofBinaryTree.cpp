#include<iostream>
#include<algorithm>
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

class BinaryTree
{
private:
    int diameterValue = 0;
public:
    // Approach 1: Efficient method with class variable
    int diameterOfTree(BinaryTreeNode* root){
        calculateDiameter(root);
        return diameterValue;
    }
    int calculateDiameter(BinaryTreeNode* root){
        if(root == nullptr)
            return 0;
        int left = calculateDiameter(root->left);
        int right = calculateDiameter(root->right);

        diameterValue = max(diameterValue, left + right);
        return max(left, right) + 1;
    }

    //Approach 2: Alternative method without using class/global variable
    // Uses a helper that returns {diameter, height} in a single O(n) pass,
    // avoiding the O(n²) cost of calling height() separately at every node.
    int diameter(BinaryTreeNode* root){
        return diameterAndHeight(root).first;
    }

private:
    // Returns {diameter, height} for the subtree rooted at root
    pair<int,int> diameterAndHeight(BinaryTreeNode* root){
        if(root == nullptr)
            return {0, 0};

        auto [leftDia,  leftH]  = diameterAndHeight(root->left);
        auto [rightDia, rightH] = diameterAndHeight(root->right);

        int dia    = max({leftH + rightH, leftDia, rightDia});
        int height = max(leftH, rightH) + 1;
        return {dia, height};
    }
};


int main(){
    BinaryTree tree;
    BinaryTreeNode* root = new BinaryTreeNode(1);
    root->left = new BinaryTreeNode(2);
    root->right = new BinaryTreeNode(3);
    root->left->left = new BinaryTreeNode(4);
    root->left->right = new BinaryTreeNode(5);
    root->right->right = new BinaryTreeNode(6);

    //Approach 1
    int dia1 = tree.diameterOfTree(root);
    cout<< "Diameter (Approach 1): "<<dia1 << endl;

    //Approach 2
    int dia2 = tree.diameter(root);
    cout<< "Diameter (Approach 2): "<<dia2<<endl;

    return 0;
}

//output is: 
// Diameter (Approach 1): 4
// Diameter (Approach 2): 4


