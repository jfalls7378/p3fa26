// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name:
// SDSU ID:
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) {
    buckets_.resize(initialBuckets, nullptr);
    size_ = 0;
}

template <class V>
HashMap<V>::~HashMap() {
    for (std::size_t index = 0; index < buckets_.size(); index++) {
        Node* current = buckets_[index];
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    std::size_t index = hashString(key) % buckets_.size(); //find bucket
    Node* current = buckets_[index];
    while (current != nullptr) {
        if (current->key == key) { //check for existing key, if does replace value
            current->value = value;
            return false;
        }
        current = current->next;
    }
    //insert new node
    Node* newNode = new Node(key, value, buckets_[index]);
    buckets_[index] = newNode;

    size_++;
    //resize with a load factor as 1.5
    if (loadFactor() > 1.5) {
        rehash(buckets_.size()*2);
    }
    return true;
}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    std::size_t index = hashString(key) % buckets_.size();
    Node* current = buckets_[index];
    while (current != nullptr) {
        //check if key matches
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    //key not found
    return std::nullopt;
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    std::size_t index = hashString(key) % buckets_.size();
    Node* current = buckets_[index];
    while (current != nullptr) {
       //check if contains key
        if (current->key == key) {
            return true;
        }
    }
    return false;
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    std::size_t index = hashString(key) % buckets_.size();
    Node* current = buckets_[index];
    Node* previous = nullptr;
    //search the list
    while (current != nullptr) {
        if (current->key == key) {
            //remove first node
            if (previous == nullptr) {
                buckets_[index] = current->next;
            }
            else {
                //reassign middle or last node
                previous->next = current->next;
            }
            //delete remove node, free space
            delete current;
            //update size
            size_--;

            return true;
        }
        //move pointers forward
        previous = current;
        current = current->next;
    }
    return false;
}

template <class V>
std::size_t HashMap<V>::size() const {
    return size_;
}

template <class V>
bool HashMap<V>::empty() const {
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const {
    return buckets_.size();
}

template <class V>
double HashMap<V>::loadFactor() const {
    return static_cast<double>(size_)/buckets_.size();
    //size is an integer so cast to a double so decimal values are not removed
    return 0.0;
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    //track longest chain
    std::size_t longest = 0;
    //visit all buckets
    for (std::size_t index = 0; index < buckets_.size(); index++) {
        std::size_t count = 0;
        Node* current = buckets_[index];
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        //update longest chain
        if (count > longest) {
            longest = count;
        }
    }
    return longest;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    std::size_t hash = 0; // starts at zero
    for (unsigned c : s) {
        hash = hash * 31 + c; //spreads strings across hash values(balance) to reducing collisions
        //multiplies the hash by 31 and adds the values of the current character. ascii based
        //uses the number 31 because it is an odd prime number and allows for fast optimization
    }
    return hash;
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
   //bucket count can't be zero
    if (newBucketCount == 0) {
        newBucketCount = 1;
    }

    //new bucket array
    std::vector<Node*> newBuckets(newBucketCount, nullptr);
    //visit all previous buckets
    for (std::size_t index = 0; index < buckets_.size(); index++) {
        Node* current = buckets_[index];
        while (current != nullptr) {
            Node* nextNode = current->next;
            //calculate new bucket index
            std::size_t newIndex = hashString(current->key) % newBucketCount;
            //move the node to the new bucket
            current->next = newBuckets[newIndex];
            newBuckets[newIndex] = current;
            //continue to next node
            current = nextNode;
        }
    }
    //replace the old bucket array
    buckets_.resize(newBucketCount);
}
