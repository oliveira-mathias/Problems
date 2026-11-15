/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */

class Solution {
public:
    // Time: O(n)
    // Space: O(1)
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if(!root || !p || !q) return nullptr;
        // Lets assume p is on the left of q
        if(p->val > q->val) {
            swap(p, q);
        }
        while(root != p && root != q) {
            bool isPOnLeft = (root->val > p->val);
            bool isQOnRight = (root->val < q->val);

            if(isPOnLeft && isQOnRight) break;
            // Here both the nodes are on the same side
            if(isPOnLeft) root = root->left;
            else root = root->right;
        }
        return root;
    }
};
