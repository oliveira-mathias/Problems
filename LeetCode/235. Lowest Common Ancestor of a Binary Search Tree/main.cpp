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
    // Space: O(n)
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if(!root || !p || !q) return nullptr;
        // Lets assume p is on the left of q
        if(p->val > q->val) {
            swap(p, q);
        }
        const auto LCARec = [](this auto&& LCARec, TreeNode* root, TreeNode* p, TreeNode* q) -> TreeNode* {
            // The other node must be in some subtree of root
            if(root == p || root == q) return root;

            bool isPOnLeft = (root->val > p->val);
            bool isQOnRight = (root->val < q->val);

            if(isPOnLeft) {
                // Here the root must be the LCA
                if(isQOnRight) return root;
                // Otherwise, both nodes are on the left subtree
                return LCARec(root->left, p, q);
            }
            else {
                // Here both nodes are on the right subtree
                return LCARec(root->right, p, q);
            }
        };
        return LCARec(root, p, q);
    }
};
