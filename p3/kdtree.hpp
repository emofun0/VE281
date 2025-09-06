#include <tuple>
#include <vector>
#include <algorithm>
#include <cassert>
#include <stdexcept>

/**
 * An abstract template base of the KDTree class
 */
template<typename...>
class KDTree;

/**
 * A partial template specialization of the KDTree class
 * The time complexity of functions are based on n and k
 * n is the size of the KDTree
 * k is the number of dimensions
 * @typedef Key         key type
 * @typedef Value       value type
 * @typedef Data        key-value pair
 * @static  KeySize     k (number of dimensions)
 */
template<typename ValueType, typename... KeyTypes>
class KDTree<std::tuple<KeyTypes...>, ValueType> {
public:
    typedef std::tuple<KeyTypes...> Key;
    typedef ValueType Value;
    typedef std::pair<const Key, Value> Data;
    static inline constexpr size_t KeySize = std::tuple_size<Key>::value;
    static_assert(KeySize > 0, "Can not construct KDTree with zero dimension");
protected:
    struct Node {
        Data data;
        Node *parent;
        Node *left = nullptr;
        Node *right = nullptr;

        Node(const Key &key, const Value &value, Node *parent) : data(key, value), parent(parent) {}

        const Key &key() { return data.first; }

        Value &value() { return data.second; }
    };

public:
    /**
     * A bi-directional iterator for the KDTree
     * ! ONLY NEED TO MODIFY increment and decrement !
     */
    class Iterator {
    private:
        KDTree *tree;
        Node *node;

        Iterator(KDTree *tree, Node *node) : tree(tree), node(node) {}

        /**
         * Increment the iterator
         * Time complexity: O(log n)
         */
        void increment() {
            if (this->node->right) {
                this->node = this->node->right;
                while (this->node->left) {
                    this->node = this->node->left;
                }
            } else {
                Node* temp = this->node;
                while (this->node->parent) {
                    this->node = this->node->parent;
                    if (this->node->left == temp) {
                        return;
                    }
                    temp = this->node;
                }
                this->node = nullptr;
            }
        }

        /**
         * Decrement the iterator
         * Time complexity: O(log n)
         */
        void decrement() {
            if (!this->node) {
                this->node = this->tree->root;
                while (this->node->right) {
                    this->node = this->node->right;
                }
            }
            if (this->node->left) {
                this->node = this->node->left;
                while (this->node->right) {
                    this->node = this->node->right;
                }
            } else {
                Node *temp = this->node->parent;
                while (this->node->parent) {
                    this->node = this->node->parent;
                    if (this->node->right == temp) {
                        return;
                    }
                    temp = this->node;
                }
                this->node = nullptr;
            }
        }

    public:
        friend class KDTree;

        Iterator() = delete;

        Iterator(const Iterator &) = default;

        Iterator &operator=(const Iterator &) = default;

        Iterator &operator++() {
            increment();
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            increment();
            return temp;
        }

        Iterator &operator--() {
            decrement();
            return *this;
        }

        Iterator operator--(int) {
            Iterator temp = *this;
            decrement();
            return temp;
        }

        bool operator==(const Iterator &that) const {
            return node == that.node;
        }

        bool operator!=(const Iterator &that) const {
            return node != that.node;
        }

        Data *operator->() {
            return &(node->data);
        }

        Data &operator*() {
            return node->data;
        }
    };

protected:                      // DO NOT USE private HERE!
    Node *root = nullptr;       // root of the tree
    size_t treeSize = 0;        // size of the tree

    /**
     * Find the node with key
     * Time Complexity: O(k log n)
     * @tparam DIM current dimension of node
     * @param key
     * @param node
     * @return the node with key, or nullptr if not found
     */
    template<size_t DIM>
    Node *find(const Key &key, Node *node) {
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        if (!node) { return nullptr; }
        if (node->key() == key) { return node; }
        if (compareKey<DIM, std::less<>>(key, node->key()) and
                std::get<DIM>(key) != std::get<DIM>(node->key())) {
            return find<DIM_NEXT>(key, node->left);
        } else {
            return find<DIM_NEXT>(key, node->right);
        }
    }

    /**
     * Insert the key-value pair, if the key already exists, replace the value only
     * Time Complexity: O(k log n)
     * @tparam DIM current dimension of node
     * @param key
     * @param value
     * @param node
     * @param parent
     * @return whether insertion took place (return false if the key already exists)
     */
    template<size_t DIM>
    bool insert(const Key &key, const Value &value, Node *&node, Node *parent) {
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        if (!node) {
            node = new Node(key, value, parent);
            treeSize++;
            return true;
        }
        if (node->key() == key) {
            node->data.second = value;
            return false;
        }
        if (compareKey<DIM, std::less<>>(key, node->key()) and
                std::get<DIM>(key) != std::get<DIM>(node->key())) {
            return insert<DIM_NEXT>(key, value, node->left, node);
        } else {
            return insert<DIM_NEXT>(key, value, node->right, node);
        }
    }

    /**
     * Compare two keys on a dimension
     * Time Complexity: O(1)
     * @tparam DIM comparison dimension
     * @tparam Compare
     * @param a
     * @param b
     * @param compare
     * @return relationship of two keys on a dimension with the compare function
     */
    template<size_t DIM, typename Compare>
    static bool compareKey(const Key &a, const Key &b, Compare compare = Compare()) {
        if (std::get<DIM>(a) != std::get<DIM>(b)){
            return compare(std::get<DIM>(a), std::get<DIM>(b));
        }
        return compare(a, b);
    }

    /**
     * Compare two nodes on a dimension
     * Time Complexity: O(1)
     * @tparam DIM comparison dimension
     * @tparam Compare
     * @param a
     * @param b
     * @param compare
     * @return the minimum / maximum of two nodes
     */
    template<size_t DIM, typename Compare>
    static Node *compareNode(Node *a, Node *b, Compare compare = Compare()) {
        if (!a) return b;
        if (!b) return a;
        return compareKey<DIM, Compare>(a->key(), b->key(), compare) ? a : b;
    }

    template<size_t DIM>
    static bool compareVec(const std::pair<Key, Value>& a, const std::pair<Key, Value>& b) {
        return compareKey<DIM, std::less<>>(a.first, b.first);
    }

    /**
     * Find the minimum node on a dimension
     * Time Complexity: ?
     * @tparam DIM_CMP comparison dimension
     * @tparam DIM current dimension of node
     * @param node
     * @return the minimum node on a dimension
     */
    template<size_t DIM_CMP, size_t DIM>
    Node *findMin(Node *node) {
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        if (!node) { return nullptr; }
        if (DIM == DIM_CMP) {
            return compareNode<DIM_CMP, std::less<>>(node, findMin<DIM_CMP, DIM_NEXT>(node->left));
        } else {
            Node *bestChild = compareNode<DIM_CMP, std::less<>>(findMin<DIM_CMP, DIM_NEXT>(node->left),
                                                                findMin<DIM_CMP, DIM_NEXT>(node->right));
            return compareNode<DIM_CMP, std::less<>>(node, bestChild);
        }
    }

    /**
     * Find the maximum node on a dimension
     * Time Complexity: ?
     * @tparam DIM_CMP comparison dimension
     * @tparam DIM current dimension of node
     * @param node
     * @return the maximum node on a dimension
     */
    template<size_t DIM_CMP, size_t DIM>
    Node *findMax(Node *node) {
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        if (!node) { return nullptr; }
        if (DIM == DIM_CMP) {
            return compareNode<DIM_CMP, std::greater<>>(node, findMax<DIM_CMP, DIM_NEXT>(node->right));
        } else {
            Node *bestChild = compareNode<DIM_CMP, std::greater<>>(findMax<DIM_CMP, DIM_NEXT>(node->left),
                                                                   findMax<DIM_CMP, DIM_NEXT>(node->right));
            return compareNode<DIM_CMP, std::greater<>>(node, bestChild);
        }
    }

    template<size_t DIM>
    Node *findMinDynamic(size_t dim) {
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        if (dim >= KeySize) {
            dim %= KeySize;
        }
        if (dim == DIM) return findMin<DIM, 0>(root);
        return findMinDynamic<DIM_NEXT>(dim);
    }

    template<size_t DIM>
    Node *findMaxDynamic(size_t dim) {
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        if (dim >= KeySize) {
            dim %= KeySize;
        }
        if (dim == DIM) return findMax<DIM, 0>(root);
        return findMaxDynamic<DIM_NEXT>(dim);
    }

    /**
     * Erase a node with key (check the pseudocode in project description)
     * Time Complexity: max{O(k log n), O(findMin)}
     * @tparam DIM current dimension of node
     * @param node
     * @param key
     * @return nullptr if node is erased, else the (probably) replaced node
     */
    template<size_t DIM>
    Node *erase(Node *node, const Key &key) {
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        if (!node) return nullptr;
        if (key == node->key()) {
            if (!node->left and !node->right) {
                if (node == root) {
                    root = nullptr;
                }
                if (node->parent) {
                    if (node->parent->left == node) {
                        node->parent->left = nullptr;
                    } else if (node->parent->right == node) {
                        node->parent->right = nullptr;
                    }
                }
                delete node;
                treeSize--;
                return nullptr;
            } else if (node->right) {
                Node *minNode = findMin<DIM, DIM_NEXT>(node->right);
                Node *newNode = new Node(minNode->key(), minNode->value(), node->parent);
                Node *temp = node;
                node = newNode;
                node->left = temp->left;
                node->right = temp->right;
                if (node->left) node->left->parent = node;
                if (node->right) node->right->parent = node;
                if (node->parent) {
                    if (node->parent->left == temp) {
                        node->parent->left = node;
                    } else {
                        node->parent->right = node;
                    }
                }
                if (temp == root) {
                    root = node;
                }
                delete temp;
                node->right = erase<DIM_NEXT>(node->right, node->key());
            } else if (node->left) {
                Node *maxNode = findMax<DIM, DIM_NEXT>(node->left);
                Node *newNode = new Node(maxNode->key(), maxNode->value(), node->parent);
                Node *temp = node;
                node = newNode;
                node->left = temp->left;
                node->right = temp->right;
                if (node->left) node->left->parent = node;
                if (node->right) node->right->parent = node;
                if (node->parent){
                    if (node->parent->left == temp) {
                        node->parent->left = node;
                    } else {
                        node->parent->right = node;
                    }
                }
                if (temp == root) {
                    root = node;
                }
                delete temp;
                node->left = erase<DIM_NEXT>(node->left, node->key());
            }
        }else{
            if (compareKey<DIM, std::less<>>(key, node->key()) and
                    std::get<DIM>(key) != std::get<DIM>(node->key())) {
                node->left = erase<DIM_NEXT>(node->left, key);
            } else {
                node->right = erase<DIM_NEXT>(node->right, key);
            }
        }
        return node;
    }

    template<size_t DIM>
    Node *eraseDynamic(Node *node, size_t dim) {
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        if (dim >= KeySize) {
            dim %= KeySize;
        }
        if (dim == DIM) return erase<DIM>(node, node->key());
        return eraseDynamic<DIM_NEXT>(node, dim);
    }

    template<size_t DIM>
    static Node* buildTree(const typename std::vector<std::pair<Key, Value>>::iterator start,
                           const typename std::vector<std::pair<Key, Value>>::iterator end,
                           Node* parent) {
        if (start >= end) return nullptr;
        constexpr size_t DIM_NEXT = (DIM + 1) % KeySize;
        auto median = start + (end - start) / 2;
        std::nth_element(start, median, end, compareVec<DIM>);
        Node* n = new Node(median->first, median->second, parent);
        n->left = buildTree<DIM_NEXT>(start, median, n);
        n->right = buildTree<DIM_NEXT>(median + 1, end, n);
        return n;
    }

    Node* copyNode(Node *that, Node *parent) {
        if (!that) { return nullptr; }
        Node *node = new Node(that->key(), that->value(), parent);
        node->left = copyNode(that->left, node);
        node->right = copyNode(that->right, node);
        return node;
    }

    void deleteNode(Node *node) {
        if (!node) { return; }
        deleteNode(node->left);
        deleteNode(node->right);
        delete node;
    }

public:
    KDTree() = default;
    /**
     * Time complexity: O(kn log n)
     * @param v we pass by value here because v need to be modified
     */
    explicit KDTree(std::vector<std::pair<Key, Value>> v) {
        if (v.empty()) { root = nullptr; treeSize = 0; return; }
        std::stable_sort(v.begin(), v.end(), [](const Data& a, const Data& b){return a.first < b.first;});
        v.erase(v.begin(),
                std::unique(v.rbegin(), v.rend(), [](const Data& a, const Data& b){return a.first == b.first;}).base());
        treeSize = v.size();
        root = buildTree<0>(v.begin(), v.end(), nullptr);
    }
    /**
     * Time complexity: O(n)
     */
    KDTree(const KDTree &that) {
        root = copyNode(that.root, nullptr);
        treeSize = that.treeSize;
    }

    /**
     * Time complexity: O(n)
     */
    KDTree &operator=(const KDTree &that) {
        if (this != &that) {
            deleteNode(root);
            root = copyNode(that.root, nullptr);
            treeSize = that.treeSize;
        }
        return *this;
    }

    /**
     * Time complexity: O(n)
     */
    ~KDTree() {
        deleteNode(root);
    }

    Iterator begin() {
        if (!root) return end();
        auto node = root;
        while (node->left) node = node->left;
        return Iterator(this, node);
    }

    Iterator end() {
        return Iterator(this, nullptr);
    }

    Iterator find(const Key &key) {
        return Iterator(this, find<0>(key, root));
    }

    void insert(const Key &key, const Value &value) {
        insert<0>(key, value, root, nullptr);
    }

    template<size_t DIM>
    Iterator findMin() {
        return Iterator(this, findMin<DIM, 0>(root));
    }

    Iterator findMin(size_t dim) {
        return Iterator(this, findMinDynamic<0>(dim));
    }

    template<size_t DIM>
    Iterator findMax() {
        return Iterator(this, findMax<DIM, 0>(root));
    }

    Iterator findMax(size_t dim) {
        return Iterator(this, findMaxDynamic<0>(dim));
    }

    bool erase(const Key &key) {
        auto prevSize = treeSize;
        erase<0>(root, key);
        return prevSize > treeSize;
    }

    Iterator erase(Iterator it) {
        if (it == end()) return it;
        auto node = it.node;
        if (!it.node->left && !it.node->right) {
            it.node = it.node->parent;
        }
        size_t depth = 0;
        auto temp = node->parent;
        while (temp) {
            temp = temp->parent;
            ++depth;
        }
        eraseDynamic<0>(node, depth % KeySize);
        return it;
    }

    size_t size() const { return treeSize; }
};
