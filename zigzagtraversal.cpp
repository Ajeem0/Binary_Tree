#include<iostream>
#include<vector>
#include<queue>
#include<deque>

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

class solution{
public:
    vector<vector<int>> zigzaglevelOrder(BinaryTreeNode* root){
        vector<vector<int>> res;
        if(root == nullptr){
            return res;
        }
        queue<BinaryTreeNode*> q;
        q.push(root);
        q.push(nullptr);  //level delimiter
        bool leftToRight = true;
        // Use deque so we can push_front for right-to-left levels in O(1),
        // avoiding an O(m) reverse() call on every other level.
        deque<int> curr;

        while (!q.empty()) {
            BinaryTreeNode* tmp = q.front();
            q.pop();

            if(tmp != nullptr) {
                if(leftToRight)
                    curr.push_back(tmp->data);   // left-to-right: append
                else
                    curr.push_front(tmp->data);  // right-to-left: prepend (O(1))
                if(tmp->left != nullptr)
                    q.push(tmp->left);
                if(tmp->right != nullptr)
                    q.push(tmp->right);
            } else{
                res.push_back(vector<int>(curr.begin(), curr.end()));
                curr.clear();

                if(!q.empty()) {
                    q.push(nullptr);
                    leftToRight = !leftToRight;
                }
            }
        }
        return res;
    }
};

int main(){
    BinaryTreeNode* root = new BinaryTreeNode(1);
    root->left = new BinaryTreeNode(2);
    root->left->left = new BinaryTreeNode(4);
    root->left->right = new BinaryTreeNode(5);
    root->right = new BinaryTreeNode(3);
    root->right->left = new BinaryTreeNode(6);
    root->right->right = new BinaryTreeNode(7);

    //Hence Tree is
    //        1
    //       / \ 
    //      2   3
    //     / \ / \ 
    //    4  5 6  7
    // And Zig zag traversal is: 1 \n 3 2 \n 4 5 6 7 
    

    solution sol;
    vector<vector<int>> result = sol.zigzaglevelOrder(root);

    for( const auto& level : result){
        for(int val : level){
            cout<<val<<" ";
        }
        cout<< endl;
    }
    return 0;
}