#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

struct AvlSet {
    Node *root;
};

//создание узла
static Node *create_node(int32_t key){
    Node *cur_node = malloc(sizeof(Node));
    
    if (cur_node == NULL){
        return NULL;
    }

    cur_node->key = key;
    cur_node->left = NULL;
    cur_node->right = NULL;
    cur_node->height = 1;

    return cur_node;
}


static void free_tree(Node *node){
    if (node == NULL){
        return;
    }
    else{
        free_tree(node->left);
        free_tree(node->right);
        free(node);
    }
}

//вычисление высоты узла
static int get_height(const Node *node){
    if (node == NULL) return 0;
    return node->height;
}

static int max_int(int a, int b){
    return (a > b) ? a : b;
}

//обновление высоты узла
static void update_height(Node *node){
    node->height = 1 + max_int(get_height(node->left), get_height(node->right));
}

//вычисление баланса узла
static int get_balance(const Node *node){
    if (node == NULL) return 0;
    return get_height(node->left) - get_height(node->right);
}

//правый поворот
static Node *rotate_right(Node *y){
    Node *x = y->left;
    Node *t2 = x->right;
    x->right = y;
    y->left = t2;
    update_height(y);
    update_height(x);
    return x;
}

//левый поворот
static Node *rotate_left(Node *x){
    Node *y = x->right;
    Node *t2 = y->left;
    y->left = x;
    x->right = t2;
    update_height(x);
    update_height(y);
    return y;
}

//ребалансировка дерева
static Node *rebalance(Node *node){
    update_height(node);
    int bf = get_balance(node);
    if (bf > 1){
        if (get_balance(node->left) < 0) node->left = rotate_left(node->left);
        return rotate_right(node);
    }
    if (bf < -1){
        if (get_balance(node->right) > 0) node->right = rotate_right(node->right);
        return rotate_left(node);
    }
    return node;
}

//добавление узла
static Node *insert_node(Node *node, int32_t key){
    if (node == NULL) return create_node(key);
    if (key < node->key) node->left = insert_node(node->left, key);
    else if (key > node->key) node->right = insert_node(node->right, key);

    return rebalance(node);
}

//поиск минимального узла
static Node *find_min(Node *node){
    while (node->left != NULL) node = node->left;
    return node;
}

//удаление узла
static Node *delete_node(Node *node, int32_t key){
    if (node == NULL) return NULL;
    if (key < node->key) node->left = delete_node(node->left, key);
    else if (key > node->key) node->right = delete_node(node->right, key);
    else{
        if (node->left == NULL){
            Node *temp = node->right;
            free(node);
            return temp;
        }
        if (node->right == NULL){
            Node *temp = node->left;
            free(node);
            return temp;
        }
        Node *succ = find_min(node->right);
        node->key = succ->key;
        node->right = delete_node(node->right, succ->key);
    }
    return rebalance(node);
}


//создает пустое начальное мн-во дерева
AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

//освобождает все узлы дерева (зануляет дерево, root = NULL)
void avlset_clear(AvlSet *set) {
    if (!set){
        return;
    }
    free_tree(set->root);
    set->root = NULL;
}

//полностью осовбождает дерево, включая root
void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

//добавляет key в мн-во
void avlset_insert(AvlSet *set, int32_t key) {
    if (!set) return;
    else set->root = insert_node(set->root, key);
}

//удаляет key из мн-ва
void avlset_delete(AvlSet *set, int32_t key) {
    if (!set) return;
    set->root = delete_node(set->root, key);
}

//возвращает 1, если key есть, иначе 0
bool avlset_exists(const AvlSet *set, int32_t key) {
    if (!set){
        return false;
    }

    const Node* cur = set->root;
    while (cur != NULL){
        if (key < cur->key) cur = cur->left;
        else if (key > cur->key) cur = cur->right;
        else return true;
    }
    return false;
}

//ищет минимальный элемент >key
bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set || !result) return false;

    const Node *cur = set->root;
    const Node *best = NULL;
    
    while (cur != NULL){
        if (cur->key > key){
            best = cur;
            cur = cur->left;
        }
        else cur = cur->right;
    }

    if (best != NULL){
        *result = best->key;
        return true;
    }
    else return false;
}

//ищет максимальный элемент <key
bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
        if (!set || !result) return false;

    const Node *cur = set->root;
    const Node *best = NULL;
    
    while (cur != NULL){
        if (cur->key < key){
            best = cur;
            cur = cur->right;
        }
        else cur = cur->left;
    }

    if (best != NULL){
        *result = best->key;
        return true;
    }
    else return false;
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
