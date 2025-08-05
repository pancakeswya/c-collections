#include "rb_tree.h"

#include "ulility.h"

#include <stdlib.h>
#include <string.h>

typedef enum rbtree_node_color {
    RBTreeNodeColorRed = 0,
    RBTreeNodeColorBlack
} rbtree_node_color_t;

struct rbtree_node {
    rbtree_node_color_t color;
    rbtree_node_t* parent;
    rbtree_node_t* left;
    rbtree_node_t* right;
    void* data;
};

struct rbtree {
    rbtree_compare_func_t compare;
    rbtree_get_key_func_t get_key;

    size_t node_count;
    size_t data_size;

    rbtree_node_t* base;
};

static void rotate_left(const rbtree_t* tree, rbtree_node_t* node) {
    rbtree_node_t* right_child = node->right;
    node->right = right_child->left;
    if (right_child->left) {
        right_child->left->parent = node;
    }
    right_child->parent = node->parent;
    if (node == tree->base->parent) {
        tree->base->parent = right_child;
    } else if (node == node->parent->left) {
        node->parent->left = right_child;
    } else {
        node->parent->right = right_child;
    }
    right_child->left = node;
    node->parent = right_child;
}

static void rotate_right(const rbtree_t* tree, rbtree_node_t* node) {
    rbtree_node_t* left_child = node->left;
    node->left = left_child->right;
    if (left_child->right) {
        left_child->right->parent = node;
    }
    left_child->parent = node->parent;
    if (node == tree->base->parent) {
        tree->base->parent = left_child;
    } else if (node == node->parent->right) {
        node->parent->right = left_child;
    } else {
        node->parent->left = left_child;
    }
    left_child->right = node;
    node->parent = left_child;
}

static rbtree_node_t* get_min_node(rbtree_node_t* root) {
    while (root->left) {
        root = root->left;
    }
    return root;
}
static rbtree_node_t* get_max_node(rbtree_node_t* root) {
    while (root->right) {
        root = root->right;
    }
    return root;
}

static void delete_tree(rbtree_node_t* root) {
    while (root) {
        delete_tree(root->right);
        rbtree_node_t* left = root->left;
        free(root);
        root = left;
    }
}

static void insert_rebalance(const rbtree_t* tree, rbtree_node_t* node) {
    node->color = RBTreeNodeColorRed;
    while (node != tree->base->parent && node->parent->color == RBTreeNodeColorRed) {
        rbtree_node_t* uncle;
        if (node->parent == node->parent->parent->left) {
            uncle = node->parent->parent->right;
            if (uncle && uncle->color == RBTreeNodeColorRed) {
                node->parent->color = RBTreeNodeColorBlack;
                uncle->color = RBTreeNodeColorBlack;
                node->parent->parent->color = RBTreeNodeColorRed;
                node = node->parent->parent;
            } else {
                if (node == node->parent->right) {
                    node = node->parent;
                    rotate_left(tree, node);
                }
                node->parent->color = RBTreeNodeColorBlack;
                node->parent->parent->color = RBTreeNodeColorRed;
                rotate_right(tree, node->parent->parent);
            }
        } else {
            uncle = node->parent->parent->left;
            if (uncle && uncle->color == RBTreeNodeColorRed) {
                node->parent->color = RBTreeNodeColorBlack;
                uncle->color = RBTreeNodeColorBlack;
                node->parent->parent->color = RBTreeNodeColorRed;
                node = node->parent->parent;
            } else {
                if (node == node->parent->left) {
                    node = node->parent;
                    rotate_right(tree, node);
                }
                node->parent->color = RBTreeNodeColorBlack;
                node->parent->parent->color = RBTreeNodeColorRed;
                rotate_left(tree, node->parent->parent);
            }
        }
    }
    tree->base->parent->color = RBTreeNodeColorBlack;
}

static bool insert(rbtree_t* tree, const rbtree_node_t* curr_node, rbtree_node_t* prev_node, const void* data) {
    rbtree_node_t* new_node = (rbtree_node_t*)malloc(sizeof(rbtree_node_t) + tree->data_size);
    if (!new_node) {
        return false;
    }
    memset(new_node, 0, sizeof(rbtree_node_t));
    new_node->data = (void*)(new_node + 1);
    memcpy(new_node->data, data, tree->data_size);

    if (prev_node == tree->base || curr_node ||
        tree->compare(tree->get_key(data), tree->get_key(prev_node->data)) < 0) {
        prev_node->left = new_node;
        if (prev_node == tree->base) {
            tree->base->parent = new_node;
            tree->base->right = new_node;
        } else if (prev_node == tree->base->left) {
            tree->base->left = new_node;
        }
    } else {
        prev_node->right = new_node;
        if (prev_node == tree->base->right) {
            tree->base->right = new_node;
        }
    }
    new_node->parent = prev_node;
    new_node->left = new_node->right = NULL;
    insert_rebalance(tree, new_node);
    ++tree->node_count;
    return true;
}

static rbtree_node_t* erase_rebalance(const rbtree_t* tree, rbtree_node_t* node) {
    rbtree_node_t* curr_node = node;
    rbtree_node_t* prev_node;
    rbtree_node_t* pv_parent;
    if (!curr_node->left) {
        prev_node = curr_node->right;
    } else {
        if (!curr_node->right) {
            prev_node = curr_node->left;
        } else {
            curr_node = get_min_node(curr_node->right);
            prev_node = curr_node->right;
        }
    }
    if (curr_node != node) {
        node->left->parent = curr_node;
        curr_node->left = node->left;
        if (curr_node != node->right) {
            pv_parent = curr_node->parent;
            if (prev_node) {
                curr_node->parent = curr_node->parent;
            }
            curr_node->parent->left = prev_node;
            curr_node->right = node->right;
            node->right->parent = curr_node;
        } else {
            pv_parent = curr_node;
        }
        if (tree->base->parent == node) {
            tree->base->parent = curr_node;
        } else if (node->parent->left == node) {
            node->parent->left = curr_node;
        } else {
            node->parent->right = curr_node;
        }
        curr_node->parent = node->parent;

        SWAP(rbtree_node_color_t, curr_node->color, node->color);

        curr_node = node;
    } else {
        pv_parent = curr_node->parent;
        if (prev_node) {
            prev_node->parent = curr_node->parent;
        }
        if (tree->base->parent == node) {
            tree->base->parent = prev_node;
        } else {
            if (node->parent->left == node) {
                node->parent->left = prev_node;
            } else {
                node->parent->right = prev_node;
            }
        }
        if (tree->base->left == node) {
            if (!node->right) {
                tree->base->left = node->parent;
            } else {
                tree->base->left = get_min_node(prev_node);
            }
        }
        if (tree->base->right == node) {
            if (!node->left) {
                tree->base->right = node->parent;
            } else {
                tree->base->right = get_max_node(prev_node);
            }
        }
    }
    if (curr_node->color != RBTreeNodeColorRed) {
        while (prev_node != tree->base->parent &&
               (!prev_node || prev_node->color == RBTreeNodeColorBlack)) {
            rbtree_node_t* uncle;
            if (prev_node == pv_parent->left) {
                uncle = pv_parent->right;
                if (uncle->color == RBTreeNodeColorRed) {
                    uncle->color = RBTreeNodeColorBlack;
                    pv_parent->color = RBTreeNodeColorRed;
                    rotate_left(tree, pv_parent);
                    uncle = pv_parent->right;
                }
                if ((!uncle->left || uncle->left->color == RBTreeNodeColorBlack) &&
                    (!uncle->right || uncle->right->color == RBTreeNodeColorBlack)) {
                    uncle->color = RBTreeNodeColorRed;
                    prev_node = pv_parent;
                    pv_parent = pv_parent->parent;
                } else {
                    if (!uncle->right || uncle->right->color == RBTreeNodeColorBlack) {
                        if (uncle->left) {
                            uncle->left->color = RBTreeNodeColorBlack;
                        }
                        uncle->color = RBTreeNodeColorRed;
                        rotate_right(tree, uncle);
                        uncle = pv_parent->right;
                    }
                    uncle->color = pv_parent->color;
                    pv_parent->color = RBTreeNodeColorBlack;
                    if (uncle->right) {
                        uncle->right->color = RBTreeNodeColorBlack;
                    }
                    rotate_left(tree, pv_parent);
                    break;
                }
            } else {
                uncle = pv_parent->left;
                if (uncle->color == RBTreeNodeColorRed) {
                    uncle->color = RBTreeNodeColorBlack;
                    pv_parent->color = RBTreeNodeColorRed;
                    rotate_right(tree, pv_parent);
                    uncle = pv_parent->left;
                }
                if ((!uncle->right || uncle->right->color == RBTreeNodeColorBlack) &&
                    (!uncle->left || uncle->left->color == RBTreeNodeColorBlack)) {
                    uncle->color = RBTreeNodeColorRed;
                    prev_node = pv_parent;
                    pv_parent = pv_parent->parent;
                } else {
                    if (!uncle->left || uncle->left->color == RBTreeNodeColorBlack) {
                        if (uncle->right) {
                            uncle->right->color = RBTreeNodeColorBlack;
                        }
                        uncle->color = RBTreeNodeColorRed;
                        rotate_left(tree, uncle);
                        uncle = pv_parent->left;
                    }
                    uncle->color = pv_parent->color;
                    pv_parent->color = RBTreeNodeColorBlack;
                    if (uncle->left) {
                        uncle->left->color = RBTreeNodeColorBlack;
                    }
                    rotate_right(tree, pv_parent);
                    break;
                }
            }
        }
        if (prev_node) {
            prev_node->color = RBTreeNodeColorBlack;
        }
    }
    return curr_node;
}

rbtree_node_t* rbtree_begin(const rbtree_t* tree) {
    return tree->base->left;
}

rbtree_node_t* rbtree_end(const rbtree_t* tree) {
    return tree->base;
}

rbtree_node_t* rbtree_node_next(rbtree_node_t* node) {
    if (node->right) {
        node = node->right;
        while (node->left) {
            node = node->left;
        }
    } else {
        rbtree_node_t* tmp = node->parent;
        while (node == tmp->right) {
            node = tmp;
            tmp = tmp->parent;
        }
        if (node->right != tmp) {
            node = tmp;
        }
    }
    return node;
}

rbtree_node_t* rbtree_node_prev(rbtree_node_t* node) {
    if (node->color == RBTreeNodeColorRed &&
        node->parent->parent == node) {
        node = node->right;
        } else if (node->left) {
            rbtree_node_t* tmp = node->left;
            while (tmp->right) {
                tmp = tmp->right;
            }
            node = tmp;
        } else {
            rbtree_node_t* tmp = node->parent;
            while (node == tmp->left) {
                node = tmp;
                tmp = tmp->parent;
            }
            node = tmp;
        }
    return node;
}

void* rbtree_node_data(const rbtree_node_t* node) {
    return node->data;
}

rbtree_t* rbtree_create(const size_t data_size, const rbtree_compare_func_t compare, const rbtree_get_key_func_t get_key) {
    rbtree_t* tree = (rbtree_t*)malloc(sizeof(rbtree_t) + sizeof(rbtree_node_t));
    if (tree == NULL) {
        return NULL;
    }
    tree->data_size = data_size;
    tree->compare = compare;
    tree->get_key = get_key;
    tree->node_count = 0;
    tree->base = (rbtree_node_t*)(tree + 1);
    memset(tree->base, 0, sizeof(rbtree_node_t));
    tree->base->parent = NULL;
    tree->base->left = tree->base->right = tree->base;

    return tree;
}

void rbtree_destroy(rbtree_t* tree) {
    rbtree_clear(tree);
    free(tree);
}

void rbtree_clear(rbtree_t* tree) {
    if (tree->node_count != 0) {
        delete_tree(tree->base->parent);
        tree->base->parent = NULL;
        tree->base->left = tree->base->right = tree->base;
        tree->node_count = 0;
    }
}

size_t rbtree_size(const rbtree_t* tree) {
    return tree->node_count;
}

bool rbtree_empty(const rbtree_t* tree) {
    return tree->node_count == 0;
}

void rbtree_tree_erase_iter(rbtree_t* tree, rbtree_node_t* node) {
    rbtree_node_t* node_to_delete = erase_rebalance(tree, node);
    free(node_to_delete);
    --tree->node_count;
}

void rbtree_erase(rbtree_t* tree, const void* key) {
    rbtree_node_t* end;
    rbtree_node_t* begin = rbtree_equal_range(tree, key, &end);
    if (begin == rbtree_begin(tree) && end == rbtree_end(tree)) {
        rbtree_clear(tree);
    } else {
        for(rbtree_node_t* node = begin; node != end;) {
            rbtree_node_t* next = rbtree_node_next(node);
            rbtree_tree_erase_iter(tree, node);
            node = next;
        }
    }
}

bool rbtree_insert_unique(rbtree_t* tree, const void* data) {
    rbtree_node_t* curr_node = tree->base->parent;
    rbtree_node_t* prev_node = tree->base;
    bool cmp = true;
    while (curr_node) {
        prev_node = curr_node;
        cmp = tree->compare(tree->get_key(data), tree->get_key(curr_node->data)) < 0;
        curr_node = cmp ? curr_node->left : curr_node->right;
    }
    rbtree_node_t* node = prev_node;
    if (cmp) {
        if (node == rbtree_begin(tree)) {
            return insert(tree, curr_node, prev_node, data);
        }
        node = rbtree_node_prev(node);
    }
    if (tree->compare(tree->get_key(node->data), tree->get_key(data)) < 0) {
        return insert(tree, curr_node, prev_node, data);
    }
    return true;
}

bool rbtree_insert_equal(rbtree_t* tree, const void* data) {
    rbtree_node_t* prev_node = tree->base;
    rbtree_node_t* curr_node = tree->base->parent;
    while (curr_node) {
        prev_node = curr_node;
        curr_node = tree->compare(tree->get_key(data), tree->get_key(curr_node->data)) < 0
                        ? curr_node->left
                        : curr_node->right;
    }
    return insert(tree,curr_node, prev_node, data);
}

rbtree_node_t* rbtree_find(const rbtree_t* tree, const void* key) {
    rbtree_node_t* found_node = rbtree_lower_bound(tree, key);
    if (found_node == tree->base || tree->compare(key, tree->get_key(found_node->data)) < 0) {
        return tree->base;
    }
    return found_node;
}

rbtree_node_t* rbtree_equal_range(const rbtree_t* tree, const void* key, rbtree_node_t** end) {
    *end = rbtree_upper_bound(tree, key);
    return rbtree_lower_bound(tree, key);
}

rbtree_node_t* rbtree_upper_bound(const rbtree_t* tree, const void* key) {
    rbtree_node_t* prev_node = tree->base;
    rbtree_node_t* curr_node = tree->base->parent;
    while (curr_node) {
        if (tree->compare(key, tree->get_key(curr_node->data)) < 0) {
            prev_node = curr_node;
            curr_node = curr_node->left;
        } else {
            curr_node = curr_node->right;
        }
    }
    return prev_node;
}

rbtree_node_t* rbtree_lower_bound(const rbtree_t* tree, const void* key) {
    rbtree_node_t* prev_node = tree->base;
    rbtree_node_t* curr_node = tree->base->parent;
    while (curr_node) {
        if (tree->compare(tree->get_key(curr_node->data), key) >= 0) {
            prev_node = curr_node;
            curr_node = curr_node->left;
        } else {
            curr_node = curr_node->right;
        }
    }
    return prev_node;
}