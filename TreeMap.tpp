// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name: Patrick Quan
// SDSU ID: 133858566
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <stdexcept>

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(Node* node) const {
    if (node == nullptr) {
        return false;
    }

    return node->color == Color::Red;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node*
TreeMap<K, V>::rotateLeft(Node* node) {
    Node* newRoot = node->right;

    node->right = newRoot->left;
    newRoot->left = node;

    newRoot->color = node->color;
    node->color = Color::Red;

    return newRoot;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node*
TreeMap<K, V>::rotateRight(Node* node) {
    Node* newRoot = node->left;

    node->left = newRoot->right;
    newRoot->right = node;

    newRoot->color = node->color;
    node->color = Color::Red;

    return newRoot;
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::flipColors(Node* node) {
    node->color = Color::Red;

    if (node->left != nullptr) {
        node->left->color = Color::Black;
    }

    if (node->right != nullptr) {
        node->right->color = Color::Black;
    }
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::clear(Node* node) {
    if (node == nullptr) {
        return;
    }

    clear(node->left);
    clear(node->right);

    delete node;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node*
TreeMap<K, V>::insert(Node* node, const K& key, const V& value, bool& inserted) {
    //case if we found an empty spot, insert red node
    if (node == nullptr) {
        inserted = true;
        return new Node{
            key,
            value,
            Color::Red,
            nullptr,
            nullptr
        };
    }
    if (key < node->key) {
        //key is smaller than the current node key, so look in left subtree
        node->left = insert(node->left, key, value, inserted);
    } else if (node->key < key) {
        //key is greater than the current node key, so look in right subtree
        node->right = insert(node->right, key, value, inserted);
    } else {
        // key is already in the tree, so replace the old value with the new value
        node->value = value;
        inserted = false;
        return node;
    }

    //right child is red but the left child is not red,
    //the red link is leaning to the right, so rotate left.
    if (isRed(node->right) && !isRed(node->left)) {
        node = rotateLeft(node);
    }
    //left child and the left grandchild are both red,
    //there are two red links in a row, so rotate right.
    if (isRed(node->left) && isRed(node->left->left)) {
        node = rotateRight(node);
    }

    // If both children are red, split the temporary 4-node
    // by flipping the colors.
    if (isRed(node->left) && isRed(node->right)) {
        flipColors(node);
    }

    return node;
}

template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    // TODO
    clear(root_);
}
//two cases
//Insert a new node
//replace existing node
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    bool inserted = false;
    root_ = insert(root_, key, value, inserted);
    root_->color = Color::Black;
    if (inserted) {
        size_++;
    }

    return inserted;
}

template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    // TODO
    (void)key;
    return std::nullopt;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    // TODO
    (void)key;
    return false;
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    return size_ == 0;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    // TODO
    return -1;
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    // TODO
    (void)key;
    return std::nullopt;
}

template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    // TODO
    return {};
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
