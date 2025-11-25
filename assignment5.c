#include "assignment5.h"

//helper function
//go over the BT by in-order
bool is_BST_inorder(BTnode_t* node, BTnode_t** prev){
  if (node == NULL)
  {
    return true;
  }

  if (!is_BST_inorder(node->left, prev))
  {
    return false;
  }
  
  if (*prev != NULL && (*prev)->value >= node->value)
  {
    return false;
  }
  
  *prev = node;
  return is_BST_inorder(node->right, prev);
}

bool is_BST(BTnode_t* root) {
  BTnode_t* prev = NULL;
  return is_BST_inorder(root, &prev);
}


min_max BST_min_max(BST_t* bst) {
  min_max res;
  res.min = 0;
  res.max = 0;

  if (!is_BST) return res;
  //Minimum value: It must be at the lowest left node
  BTnode_t* cur = bst->root;
  while (cur->left != NULL)
  {
    cur = cur->left;
  }
  res.min = cur->value;
  //Maximum value: It must be at the lowest right node
  while (cur->right != NULL) {
        cur = cur->right;
    }
  res.max = cur->value;
  return res;
}
//writing a helper function that reordering tree by in-order.
void refill_inorder(BTnode_t* node, int* arr, int* idx){
  if (node == NULL)
  {
    return;
  }
  refill_inorder(node->left,arr,idx);
  arr[*idx] = node->value;
  (*idx)++;
  refill_inorder(node->right,arr,idx);
}
int* BST_to_array(BST_t* bst) {
  int* res = (int*)malloc(sizeof(int)*BST_size(bst));
  int idx = 0;
  refill_inorder(bst->root,res,&idx);
  return res;
}

BTnode_t* sort_tree(int* ar, int low, int high){
  if (low>high)
  {
    return NULL;
  }
  int mid = (low + high) / 2;
  BTnode_t* node = (BTnode_t*)malloc(sizeof(BTnode_t));
  if (node == NULL)
  {
    return NULL;
  }
  node->value = ar[mid];
  node->left = sort_tree(ar, low, mid - 1);
  node->right = sort_tree(ar, low, mid + 1);
  return node;
}

BST_t* sorted_array_to_BST(int* ar, int n) {
  if (ar == NULL || n<=0)
  {
    return NULL;
  }
  BST_t* bst = (BST_t*)malloc(sizeof(BST_t));
  if ((bst==NULL))
  {
    return NULL;
  }
  bst->root = sort_tree(ar,0,n-1);
  bst->size = n;
  return bst;
}

BTnode_t* build_from_preorder(int* preorder, int n, int* index, int min, int max) {
    if (*index >= n) {
        return NULL;
    }

    int val = preorder[*index];

    /* out of the interval */
    if (val < min || val > max) {
        return NULL;
    }

    BTnode_t* node = (BTnode_t*)malloc(sizeof(BTnode_t));
    if (node == NULL) {
        return NULL;
    }

    node->value = val;
    node->left = NULL;
    node->right = NULL;

    (*index)++;

    node->left = build_from_preorder(preorder, n, index, min, val - 1);

    node->right = build_from_preorder(preorder, n, index, val + 1, max);

    return node;
}

/* helper function：to create a pre-order tree */
BTnode_t* build_preorder_subtree(int* preorder, int start, int end) {
    if (start > end) {
        return NULL;
    }

    int root_val = preorder[start];

    BTnode_t* root = (BTnode_t*)malloc(sizeof(BTnode_t));
    if (root == NULL) {
        return NULL;
    }
    root->value = root_val;
    root->left  = NULL;
    root->right = NULL;

    int split = start + 1;
    while (split <= end && preorder[split] < root_val) {
        split++;
    }

    root->left  = build_preorder_subtree(preorder, start + 1, split - 1);
    root->right = build_preorder_subtree(preorder, split, end);

    return root;
}

BST_t* preorder_to_BST(int* preorder, int n) {
    BST_t* bst = (BST_t*)malloc(sizeof(BST_t));
    if (bst == NULL) {
        return NULL;
    }

    bst->root = build_preorder_subtree(preorder, 0, n - 1);
    bst->size = n;

    return bst;
}


