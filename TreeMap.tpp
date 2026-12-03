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
    if (node->color == Color::Red) {
        node->color = Color::Black;
    } else {
        node->color = Color::Red;
    }

    if (node->left != nullptr) {
        if (node->left->color == Color::Red) {
            node->left->color = Color::Black;
        } else {
            node->left->color = Color::Red;
        }
    }

    if (node->right != nullptr) {
        if (node->right->color == Color::Red) {
            node->right->color = Color::Black;
        } else {
            node->right->color = Color::Red;
        }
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
int TreeMap<K, V>::treeHeight(const Node* node) const {
    if (node == nullptr) {
        return -1;
    }

    int leftHeight = treeHeight(node->left);
    int rightHeight = treeHeight(node->right);

    if (leftHeight > rightHeight) {
        return leftHeight + 1;
    } else {
        return rightHeight + 1;
    }
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::collectKeys(
    const Node* node,
    std::vector<K>& result) const {

    if (node == nullptr) {
        return;
    }

    collectKeys(node->left, result);
    result.push_back(node->key);
    collectKeys(node->right, result);
}

template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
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
    const Node* current = root_;

    while (current != nullptr) {
        if (key < current->key) {
            current = current->left;
        } else if (current->key < key) {
            current = current->right;
        } else {
            return current->value;
        }
    }

    return std::nullopt;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    const Node* current = root_;
    while (current != nullptr) {
        if (key < current->key) {
            current = current->left;
        }
        else if (current->key < key) {
            current = current->right;
        }
        else {
            return true;
        }
    }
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
    return treeHeight(root_);
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    const Node* current = root_;
    std::optional<K> result;

    while (current != nullptr) {
        if (current->key == key) {
            return current->key;
        } else if (current->key < key) {
            result = current->key;
            current = current->right;
        } else {
            current = current->left;
        }
    }
    return result;
}

template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    std::vector<K> result;

    collectKeys(root_, result);

    return result;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
