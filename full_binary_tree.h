#ifndef FULL_BINARY_TREE_H
#define FULL_BINARY_TREE_H

#include <string>
#include <vector>

// Узел бинарного дерева поиска
typedef struct TreeNode {
    std::string data;           // Значение узла - строка
    struct TreeNode* left;      // Левый потомок (значения меньше корня)
    struct TreeNode* right;     // Правый потомок (значения больше корня)
} TreeNode;

typedef struct {
    TreeNode* root; 
} FullBinaryTree;

// Инициализация дерева
void fbt_init(FullBinaryTree* tree);

// Вставка по правилу BST: left < root < right
TreeNode* fbt_insert(TreeNode* root, const std::string& value);

// Поиск
bool fbt_search(TreeNode* root, const std::string& value);

bool fbt_is_full(TreeNode* root);

void fbt_print_inorder(TreeNode* root);

void fbt_print_tree(TreeNode* root);

void fbt_collect_preorder(TreeNode* root, std::vector<std::string>& values);

void fbt_free(TreeNode* root);

#endif