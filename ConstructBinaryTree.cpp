#include<iostream>
#include<vector>
#include<unordered_map>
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

class Solution {
public:
    BinaryTreeNode* buildBinaryTree(vector<int>& preorder, vector<int>& inorder){
        if(preorder.empty() || preorder.size() != inorder.size()){
            return nullptr;
        }
        // Precompute inorder indices for O(1) lookup instead of O(n) linear scan
        unordered_map<int, int> inorderIndex;
        for(int i = 0; i < (int)inorder.size(); i++){
            inorderIndex[inorder[i]] = i;
        }
        return buildBT(preorder, 0, preorder.size()-1, 0, inorderIndex);
    }
private:
    // Time: O(n)  — each node visited once with O(1) map lookup
    BinaryTreeNode* buildBT(vector<int>& preorder, int preStart, int preEnd,
                            int inStart, unordered_map<int, int>& inorderIndex){
        if(preStart > preEnd)
            return nullptr;
        int data = preorder[preStart];
        BinaryTreeNode* cur = new BinaryTreeNode(data);

        int offset = inorderIndex[data];  // O(1) lookup replaces O(n) linear scan
        int leftSize = offset - inStart;
        cur->left = buildBT(preorder, preStart + 1, preStart + leftSize, inStart, inorderIndex);
        cur->right = buildBT(preorder, preStart + leftSize + 1, preEnd, offset + 1, inorderIndex);

        return cur;
    }
};

//Print the inorder of the constructed tree
void printInorder(BinaryTreeNode* root){
    if(!root) return;
    printInorder(root->left);
    cout<<root->data<<" ";
    printInorder(root->right);
}



int main(){
    Solution sol;

    vector<int> preorder = {3, 9, 20, 15, 7};
    vector<int> inorder = {9, 3, 15, 20, 7};

    BinaryTreeNode* root = sol.buildBinaryTree(preorder,inorder);

    cout<< "Inorder Traversal of Constructed Tree: ";
    printInorder(root);  //Should print 9 3 15 20 7
    cout<<endl;

    

    return 0;

}
