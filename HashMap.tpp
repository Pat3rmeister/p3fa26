// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Patrick Quan
// SDSU ID: 133858566
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

#include "HashMap.h"

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {

}

//second constructor
//set every node to null bc when map is first created, it has no nodes, so therefore everything is null
template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) {
    buckets_.resize(initialBuckets, nullptr);
    size_ = 0;
}
// *POINTERS deconstructor, just delete any dynamically allocated memory in the map
template <class V>
HashMap<V>::~HashMap() {
    for (std::size_t i = 0; i < buckets_.size(); i++) {
        Node* current = buckets_[i];

        while (current != nullptr) { //while there is a node
            Node* next = current->next; //save the next node
            delete current; //delete the current node
            current = next; //go to the next node that got saved
        }
    }
}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    // TODO
    // need to handle two situations: Key exists, then replace value and if the key and value dont exist, then create new node and insert

    std::size_t index = hashString(key) % buckets_.size(); //want to find the correct bucket
    Node* current = buckets_[index];
    while (current != nullptr) {
        if (current->key == key) {
            current->value = value;
            return false;
        }
        current = current->next;
    }

    Node* newNode = new Node{key, value, buckets_[index]};
    buckets_[index] = newNode;
    size_++;
    if (loadFactor() > 2.0) {
        rehash(buckets_.size() * 2);
    }

    return true;
}

//get function similar to put function in terms of accessing the bucket, except just return the value
template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    std::size_t index = hashString(key) % buckets_.size(); //want to find the correct bucket
    Node* current = buckets_[index];
    while (current != nullptr) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    return std::nullopt;
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    std::size_t index = hashString(key) % buckets_.size(); //similar to the above functions with the accessing a bucket index
    Node* current = buckets_[index];
    while (current != nullptr) {
        if (current->key == key) {
            return true;
        }
        current = current->next;
    }
    return false;
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    std::size_t index = hashString(key) % buckets_.size();
    Node* current = buckets_[index];
    Node* previous = nullptr; //need to keep track of previous to preserve singly linked list
    while (current != nullptr) {
        if (current->key == key) {
            if (previous == nullptr) { //if there is no other nodes in the list
                buckets_[index] = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            size_--;
            return true;
        }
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
    return static_cast<double>(size_) / buckets_.size(); //casting it to a double due to integer division
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    std::size_t longest = 0;
    for  (std::size_t x = 0; x < buckets_.size(); x++) {
        std::size_t count = 0;
        Node* current = buckets_[x];

        while (current != nullptr) {
            count++;
            current = current->next;
        }
        if (count > longest) {
            longest = count;
        }
    }

    return longest;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    // TODO: design your own hash function. Do not call std::hash.
    // Justify your choice in your report.
    std::size_t hash = 0;
    for (char c : s) {
        hash = hash * 31 + c;
    }
    return hash;
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    // TODO
    std::vector<Node*> newBuckets(newBucketCount, nullptr);
    for (std::size_t i = 0; i < buckets_.size(); i++) {
        Node* current = buckets_[i];
        while (current != nullptr) {
            Node* next = current->next;

            std::size_t index = hashString(current->key) % newBuckets.size();
            current->next = newBuckets[index];
            newBuckets[index] = current;
            current = next;
        }

    }
    buckets_ = newBuckets;
}
