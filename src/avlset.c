#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

struct AvlSet {
    /* TODO: Выбрать представление и инварианты. */
    Node *root;
    unsigned char placeholder;
};

static int height(const Node *n) {
    if (!n) {
        return 0;
    }
    return n->height;
}

static void update_height(Node *n) {
    int hl = height(n->left);
    int hr = height(n->right);
    if (hl > hr) {
        n->height = hl + 1;
    } else {
        n->height = hr + 1;
    }
}

static void free_tree(Node *n) {
    if (!n) {
        return;
    }
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}

static Node *rotate_right(Node *y) {
    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    update_height(y);
    update_height(x);
    return x;
}

static Node *rotate_left(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    y->left = x;
    update_height(x);
    update_height(y);
    return y;
}

static Node *balance(Node *n) {
    update_height(n);
    int bf = height(n->left) - height(n->right);

    if (bf == 2) {
        if (height(n->left->left) < height(n->left->right)) {
            n->left = rotate_left(n->left);
        }
        return rotate_right(n);
    }
    if (bf == -2) {
        if (height(n->right->right) < height(n->right->left)) {
            n->right = rotate_right(n->right);
        }
        return rotate_left(n);
    }
    return n;
}

static Node *insert_node(Node *n, int32_t key) {
    if (!n) {
        Node *node = malloc(sizeof(Node));
        if (!node) {
            return NULL;
        }
        node->key = key;
        node->height = 1;
        node->left = NULL;
        node->right = NULL;
        return node;
    }
    if (key < n->key) {
        n->left = insert_node(n->left, key);
    } else if (key > n->key) {
        n->right = insert_node(n->right, key);
    } else {
        return n;
    }
    return balance(n);
}

static Node *delete_node(Node *n, int32_t key) {
    if (!n) {
        return NULL;
    }

    if (key < n->key) {
        n->left = delete_node(n->left, key);
    } else if (key > n->key) {
        n->right = delete_node(n->right, key);
    } else {
        if (!n->left) {
            Node *right = n->right;
            free(n);
            return right;
        }
        if (!n->right) {
            Node *left = n->left;
            free(n);
            return left;
        }
        Node *min = n->right;
        while (min->left) {
            min = min->left;
        }
        n->key = min->key;
        n->right = delete_node(n->right, min->key);
    }
    return balance(n);
}


AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (!set) {
        return;
    }
    free_tree(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set) {
        return;
    }
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (set) {
        set->root = insert_node(set->root, key);
    }
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (set) {
        set->root = delete_node(set->root, key);
    }
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (!set) {
        return false;
    }
    const Node *n = set->root;
    while (n) {
        if (key == n->key) {
            return true;
        }
        if (key < n->key) {
            n = n->left;
        } else {
            n = n->right;
        }
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set) {
        return false;
    }
    const Node *n = set->root;
    const Node *best = NULL;
    while (n) {
        if (n->key > key) {
            best = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (!best) {
        return false;
    }
    if (result) {
        *result = best->key;
    }
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set) {
        return false;
    }
    const Node *n = set->root;
    const Node *best = NULL;
    while (n) {
        if (n->key < key) {
            best = n;
            n = n->right;
        } else {
            n = n->left;
        }
    }
    if (!best) {
        return false;
    }
    if (result) {
        *result = best->key;
    }
    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false; /* TODO */
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0; /* TODO */
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0; /* TODO */
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0; /* TODO */
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right; /* TODO */
}
