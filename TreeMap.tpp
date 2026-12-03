// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name:
// SDSU ID:
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    std::vector<Node*> nodes;
    //start at root
    if (root_ != nullptr) {
        nodes.push_back(root_);
    }
    //repeat until every node is deleted
    while (!nodes.empty()) {
        Node* current = nodes.back();
        nodes.pop_back();
        //save left and right node
        if (current->left != nullptr) {
            nodes.push_back(current->left);
        }
        if (current->right != nullptr) {
            nodes.push_back(current->right);
        }
        //delete the current node
        delete current;
    }
}

//my helpers
template<std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(Node *node) {
    return node != nullptr && node->color == Color::Red;
}

template<std::totally_ordered K, class V>
typename TreeMap<K, V>::Node *TreeMap<K, V>::rotateLeft(Node *node) {
    Node* right = node->right;
    node->right = right->left;
    right->left = node;
    right->color = node->color;
    node->color = Color::Red;
    return right;
}
template<std::totally_ordered K, class V>
typename TreeMap<K, V>::Node *TreeMap<K, V>::rotateRight(Node *node) {
    Node* left = node->left;
    node->left = left->right;
    left->right = node;
    left->color = node->color;
    node->color = Color::Red;
    return left;
}
template <std::totally_ordered K, class V>
void TreeMap<K, V>::changeColor(Node *node) {
    node->color = (node->color == Color::Red) ? Color::Black : Color::Red;
    if (node->left != nullptr) {
        node->left->color = (node->color == Color::Red) ? Color::Black : Color::Red;
    }
    if (node->right != nullptr) {
        node->right->color = (node->color == Color::Red) ? Color::Black : Color::Red;
    }
}

template<std::totally_ordered K, class V>
int TreeMap<K, V>::getHeight(Node *node) const {
    if (node == nullptr) {
        return -1;
    }
    int leftHeight = getHeight(node->left);
    int rightHeight = getHeight(node->right);
    return 1 + std::max(leftHeight, rightHeight);
}


//code implementation
template<std::totally_ordered K, class V>
typename TreeMap<K, V>::Node *TreeMap<K, V>::insertNode(Node *node, const K &key, const V &value, bool &inserted) {
    if (node == nullptr) {
        inserted = true;
        return new Node(key, value, Color::Red, nullptr, nullptr);
    }
    if (key < node->key) {
        node->left = insertNode(node->left, key, value, inserted);
    } else if (node->key < key) {
        node->right = insertNode(node->right, key, value, inserted);
    } else {
        node->value = value;
        return node;
    }
    if (isRed(node->right) && isRed(node->left)) {
        node = rotateLeft(node);
    }
    if (isRed(node->left) && isRed(node->right)) {
        node = rotateRight(node);
    }
    if (isRed(node->left) && isRed(node->right)) {
        changeColor(node);
    }
    return node;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    bool inserted = false;
    root_ = insertNode(root_, key, value, inserted);

    root_->color = Color::Black;
    if (inserted) {
        size_++;
    }
    return inserted;
}

template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
   Node* current = root_;
    while (current != nullptr) {
            if (key < current->key) {
                current = current->left;
            } else if (current->key < key) {
                current = current->right;
            } else {
                return current -> value;
            }
        }
    return std::nullopt;
    }


template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
  Node* current = root_;
    while (current != nullptr) {
        if (key < current->key) {
            current = current->left;
        } else if (current->key < key) {
            current = current->right;
        } else {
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
    return getHeight(root_);
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    Node* current = root_;
    std::optional<K> floorKey = std::nullopt;
    while (current != nullptr) {
        if (key < current->key) {
            current = current->left;
        }
        else {
            floorKey = current->key;
            if (!(current->key < key)) {
                return floorKey;
            }
            current = current->right;
        }
    }
    return floorKey;
}

template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
   std::vector<K> keys;
    std::vector<Node*> stack;

    Node* current = root_;
    while (current != nullptr || !stack.empty()) {
        while (current != nullptr) {
            stack.push_back(current);
            current = current->left;
        }

        current = stack.back();
        stack.pop_back();
        keys.push_back(current->key);
        current = current->right;
    }
    return keys;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
