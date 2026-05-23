#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
private:
    unordered_map<int, int> in_map;
    int pre_idx = 0;

    void buildAndPostorder(vector<int>& preorder, int in_start, int in_end, vector<int>& postorder_res) {
        if (in_start > in_end) return;

        int root_val = preorder[pre_idx++];

        int root_in_idx = in_map[root_val];

        buildAndPostorder(preorder, in_start, root_in_idx - 1, postorder_res);

        buildAndPostorder(preorder, root_in_idx + 1, in_end, postorder_res);

        postorder_res.push_back(root_val);
    }

public:
    vector<int> getPostorder(vector<int>& preorder, vector<int>& inorder) {
        in_map.clear();
        pre_idx = 0;
        vector<int> postorder_res;

        // fill in-order elements to map, for quick search
        for (int i = 0; i < inorder.size(); i++) {
            in_map[inorder[i]] = i;
        }

        buildAndPostorder(preorder, 0, inorder.size() - 1, postorder_res);

        return postorder_res;
    }
};

// testing code
int main() {
    Solution solver;
    vector<int> preorder = {1, 2, 4, 5, 3, 6};
    vector<int> inorder = {4, 2, 5, 1, 3, 6};

    vector<int> result = solver.getPostorder(preorder, inorder);

    cout << "Post-order: ";
    for (int num : result) {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}
