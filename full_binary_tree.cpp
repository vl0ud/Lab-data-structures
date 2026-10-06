#include "full_binary_tree.h"
#include <iostream>
#include <string>
#include <vector>

// Инициализация дерева
void fbt_init(FullBinaryTree* tree){
    tree->root = nullptr;
}

// находящимся на уровне currentDepth.
// Возвращает true, если вставка удалась.
// На каждом уровне обход идёт слева направо (левое поддерево раньше правого).
bool fbt_try_insert_at_depth(TreeNode* node, int targetDepth, int currentDepth, TreeNode* newNode){
    if (!node) return false;
    if (currentDepth + 1 == targetDepth){   // Дети текущего узла находятся на уровне currentDepth + 1.
        if (!node->left){
            node->left = newNode;
            return true;
        }
        if (!node->right){
            node->right = newNode;
            return true;
        }
        return false;                    // оба заняты — на этом уровне мимо
    }

    if (currentDepth + 1 > targetDepth) return false;  

    if (fbt_try_insert_at_depth(node->left,  targetDepth, currentDepth + 1, newNode)) return true;
    if (fbt_try_insert_at_depth(node->right, targetDepth, currentDepth + 1, newNode)) return true;

    return false;
}

TreeNode* fbt_insert(TreeNode* root, const std::string& value){
    TreeNode* newNode = new TreeNode{value, nullptr, nullptr};

    if (!root){
        return newNode;                  // первая вставка — корень
    }

    // Пробуем уровни 1, 2, 3, ... — пока где-нибудь не найдётся свободный слот.
    for (int depth = 1; ; ++depth){
        if (fbt_try_insert_at_depth(root, depth, 0, newNode)){
            return root;
        }
    }
}

// Поиск в BST
bool fbt_search(TreeNode* root, const std::string& value){
    if (!root) return false;
    if (root->data == value) return true;

    if (value < root->data){
        return fbt_search(root->left, value);
    }
    else {
        return fbt_search(root->right, value);
    }
}

// Проверка, является ли дерево полным бинарным
bool fbt_is_full(TreeNode* root){
    if (!root) return true;                        // пустое дерево — полное
    if (!root->left && !root->right) return true;  // лист — полное
    if (root->left && root->right){                // оба ребёнка — проверяем поддеревья
        return fbt_is_full(root->left) && fbt_is_full(root->right);
    }
    return false;                                  // ровно один ребёнок — не полное
}

static void inorder_traverse(TreeNode* node){
    if (!node) return;
    inorder_traverse(node->left);
    std::cout << node->data << " ";
    inorder_traverse(node->right);
}

void fbt_print_inorder(TreeNode* root){
    if (!root){
        std::cout << "Дерево пустое" << std::endl;
        return;
    }

    std::cout << "Симметричный обход (inorder): ";
    inorder_traverse(root);
    std::cout << std::endl;
}

static void print_tree_vertical(TreeNode* node, const std::string& prefix, bool is_left){
    if (!node) return;

    std::cout << prefix;
    std::cout << (is_left ? "├── " : "└── ");
    std::cout << node->data << std::endl;

    std::string new_prefix = prefix + (is_left ? "│   " : "    ");

    bool has_left = (node->left != nullptr);
    bool has_right = (node->right != nullptr);

    if (has_left && has_right){
        print_tree_vertical(node->left, new_prefix, true);
        print_tree_vertical(node->right, new_prefix, false);
    }
    else if (has_left){
        print_tree_vertical(node->left, new_prefix, false);
    }
    else if (has_right){
        print_tree_vertical(node->right, new_prefix, false);
    }
}

void fbt_print_tree(TreeNode* root){
    if (!root){
        std::cout << "Дерево пустое" << std::endl;
        return;
    }

    std::cout << "Структура дерева (BST):" << std::endl;
    std::cout << root->data << std::endl;

    bool has_left = (root->left != nullptr);
    bool has_right = (root->right != nullptr);

    if (has_left && has_right){
        print_tree_vertical(root->left, "", true);
        print_tree_vertical(root->right, "", false);
    }
    else if (has_left){
        print_tree_vertical(root->left, "", false);
    }
    else if (has_right){
        print_tree_vertical(root->right, "", false);
    }
}

void fbt_collect_preorder(TreeNode* root, std::vector<std::string>& values){
    if (!root) return;
    values.push_back(root->data);               // Сначала корень
    fbt_collect_preorder(root->left, values);    // Потом левое поддерево
    fbt_collect_preorder(root->right, values);   // Потом правое поддерево
}

// Освобождение памяти дерева (постфиксный обход)
void fbt_free(TreeNode* root){
    if (root){
        fbt_free(root->left);
        fbt_free(root->right);
        delete root;
    }
}