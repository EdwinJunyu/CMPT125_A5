#include "assignment5.h"
//===============Q1==================
//helper function: go over the BT by in-order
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

//===============Q2==================
min_max BST_min_max(BST_t* bst) {
  min_max res;
  res.min = 0;
  res.max = 0;
  if (bst == NULL || bst->root == NULL) {
        return res;
  }
  //Minimum value: It must be at the lowest left node
  BTnode_t* cur = bst->root;
  while (cur->left != NULL)
  {
    cur = cur->left;
  }
  res.min = cur->value;
  cur = bst->root;
  //Maximum value: It must be at the lowest right node
  while (cur->right != NULL) {
        cur = cur->right;
    }
  res.max = cur->value;
  return res;
}
//===============Q3==================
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
//===============Q4==================
void insert_middle(int* ar, int low, int high, BST_t* tree) {
  if (low > high) return;
  int mid = (low + high) / 2;
  BST_insert(tree, ar[mid]);

  insert_middle(ar, low, mid - 1, tree);
  insert_middle(ar, mid + 1, high, tree);
}

BST_t* sorted_array_to_BST(int* ar, int n) {
  if (ar == NULL || n<=0)
  {
    return NULL;
  }
  
  BST_t* bst = BST_create();
  if (bst==NULL || n<=0)
  {
    return NULL;
  }
  insert_middle(ar,0,n-1,bst);
  return bst;
}
//===============Q5==================
BTnode_t* insert_BST(BTnode_t* root, int value) {
    if (root == NULL) {
        return create_node(value);
    }
    if (value < root->value) {
        root->left = insert_BST(root->left, value);
    } else {
        root->right = insert_BST(root->right, value);
    }
    return root;
}

BST_t* preorder_to_BST(int* preorder, int n) {
    BST_t* tree = BST_create();
    if (tree == NULL) return NULL;
    tree->root = NULL;

    for (int i = 0; i < n; i++) {
        BST_insert(tree, preorder[i]);
    }

    return tree;
}


