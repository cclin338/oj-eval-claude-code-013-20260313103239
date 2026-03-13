/**
 * implement a container like std::map
 */
#ifndef SJTU_MAP_HPP
#define SJTU_MAP_HPP

// only for std::less<T>
#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {

template<
    class Key,
    class T,
    class Compare = std::less<Key>
> class map {
public:
    typedef pair<const Key, T> value_type;

private:
    enum Color { RED, BLACK };

    struct Node {
        value_type *data;
        Node *left;
        Node *right;
        Node *parent;
        Color color;

        Node(const value_type &val, Color c = RED)
            : data(new value_type(val)), left(nullptr), right(nullptr), parent(nullptr), color(c) {}

        Node(const Key &key, const T &value, Color c = RED)
            : data(new value_type(key, value)), left(nullptr), right(nullptr), parent(nullptr), color(c) {}

        ~Node() {
            if (data) delete data;
        }
    };

    Node *root;
    Node *header; // dummy node for end()
    size_t elem_count;
    Compare comp;

    void rotate_left(Node *x) {
        Node *y = x->right;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rotate_right(Node *x) {
        Node *y = x->left;
        x->left = y->right;
        if (y->right) y->right->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    void insert_fixup(Node *z) {
        while (z != root && z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node *y = z->parent->parent->right;
                if (y && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotate_left(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotate_right(z->parent->parent);
                }
            } else {
                Node *y = z->parent->parent->left;
                if (y && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotate_right(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotate_left(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(Node *u, Node *v) {
        if (!u->parent) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if (v) v->parent = u->parent;
    }

    Node* minimum(Node *x) const {
        while (x->left) x = x->left;
        return x;
    }

    Node* maximum(Node *x) const {
        while (x->right) x = x->right;
        return x;
    }

    void delete_fixup(Node *x, Node *x_parent) {
        while (x != root && (!x || x->color == BLACK)) {
            if (x == x_parent->left) {
                Node *w = x_parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x_parent->color = RED;
                    rotate_left(x_parent);
                    w = x_parent->right;
                }
                if ((!w->left || w->left->color == BLACK) &&
                    (!w->right || w->right->color == BLACK)) {
                    w->color = RED;
                    x = x_parent;
                    x_parent = x->parent;
                } else {
                    if (!w->right || w->right->color == BLACK) {
                        if (w->left) w->left->color = BLACK;
                        w->color = RED;
                        rotate_right(w);
                        w = x_parent->right;
                    }
                    w->color = x_parent->color;
                    x_parent->color = BLACK;
                    if (w->right) w->right->color = BLACK;
                    rotate_left(x_parent);
                    x = root;
                    break;
                }
            } else {
                Node *w = x_parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x_parent->color = RED;
                    rotate_right(x_parent);
                    w = x_parent->left;
                }
                if ((!w->right || w->right->color == BLACK) &&
                    (!w->left || w->left->color == BLACK)) {
                    w->color = RED;
                    x = x_parent;
                    x_parent = x->parent;
                } else {
                    if (!w->left || w->left->color == BLACK) {
                        if (w->right) w->right->color = BLACK;
                        w->color = RED;
                        rotate_left(w);
                        w = x_parent->left;
                    }
                    w->color = x_parent->color;
                    x_parent->color = BLACK;
                    if (w->left) w->left->color = BLACK;
                    rotate_right(x_parent);
                    x = root;
                    break;
                }
            }
        }
        if (x) x->color = BLACK;
    }

    void clear_tree(Node *node) {
        if (!node) return;
        clear_tree(node->left);
        clear_tree(node->right);
        delete node;
    }

    Node* copy_tree(Node *node, Node *parent) {
        if (!node) return nullptr;
        Node *new_node = new Node(*(node->data), node->color);
        new_node->parent = parent;
        new_node->left = copy_tree(node->left, new_node);
        new_node->right = copy_tree(node->right, new_node);
        return new_node;
    }

    Node* find_node(const Key &key) const {
        Node *current = root;
        while (current) {
            if (comp(key, current->data->first)) {
                current = current->left;
            } else if (comp(current->data->first, key)) {
                current = current->right;
            } else {
                return current;
            }
        }
        return nullptr;
    }

public:
    class const_iterator;
    class iterator {
    private:
        Node *node;
        const map *container;

        friend class map;
        friend class const_iterator;

        iterator(Node *n, const map *m) : node(n), container(m) {}

    public:
        iterator() : node(nullptr), container(nullptr) {}

        iterator(const iterator &other) : node(other.node), container(other.container) {}

        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        iterator& operator++() {
            if (!node || node == container->header) {
                throw invalid_iterator();
            }
            if (node->right) {
                node = container->minimum(node->right);
            } else {
                Node *p = node->parent;
                while (p && node == p->right) {
                    node = p;
                    p = p->parent;
                }
                if (!p) {
                    node = container->header;
                } else {
                    node = p;
                }
            }
            return *this;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }

        iterator& operator--() {
            if (!node) {
                throw invalid_iterator();
            }
            if (node == container->header) {
                if (!container->root) {
                    throw invalid_iterator();
                }
                node = container->maximum(container->root);
            } else if (node->left) {
                node = container->maximum(node->left);
            } else {
                Node *p = node->parent;
                while (p && node == p->left) {
                    node = p;
                    p = p->parent;
                }
                if (!p) {
                    throw invalid_iterator();
                }
                node = p;
            }
            return *this;
        }

        value_type& operator*() const {
            if (!node || node == container->header) {
                throw invalid_iterator();
            }
            return *(node->data);
        }

        bool operator==(const iterator &rhs) const {
            return node == rhs.node && container == rhs.container;
        }

        bool operator==(const const_iterator &rhs) const {
            return node == rhs.node && container == rhs.container;
        }

        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }

        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }

        value_type* operator->() const noexcept {
            return node->data;
        }
    };

    class const_iterator {
    private:
        Node *node;
        const map *container;

        friend class map;
        friend class iterator;

        const_iterator(Node *n, const map *m) : node(n), container(m) {}

    public:
        const_iterator() : node(nullptr), container(nullptr) {}

        const_iterator(const const_iterator &other) : node(other.node), container(other.container) {}

        const_iterator(const iterator &other) : node(other.node), container(other.container) {}

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        const_iterator& operator++() {
            if (!node || node == container->header) {
                throw invalid_iterator();
            }
            if (node->right) {
                node = container->minimum(node->right);
            } else {
                Node *p = node->parent;
                while (p && node == p->right) {
                    node = p;
                    p = p->parent;
                }
                if (!p) {
                    node = container->header;
                } else {
                    node = p;
                }
            }
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator tmp = *this;
            --(*this);
            return tmp;
        }

        const_iterator& operator--() {
            if (!node) {
                throw invalid_iterator();
            }
            if (node == container->header) {
                if (!container->root) {
                    throw invalid_iterator();
                }
                node = container->maximum(container->root);
            } else if (node->left) {
                node = container->maximum(node->left);
            } else {
                Node *p = node->parent;
                while (p && node == p->left) {
                    node = p;
                    p = p->parent;
                }
                if (!p) {
                    throw invalid_iterator();
                }
                node = p;
            }
            return *this;
        }

        const value_type& operator*() const {
            if (!node || node == container->header) {
                throw invalid_iterator();
            }
            return *(node->data);
        }

        bool operator==(const iterator &rhs) const {
            return node == rhs.node && container == rhs.container;
        }

        bool operator==(const const_iterator &rhs) const {
            return node == rhs.node && container == rhs.container;
        }

        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }

        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }

        const value_type* operator->() const noexcept {
            return node->data;
        }
    };

    map() : root(nullptr), header(nullptr), elem_count(0) {
        // Create header without initializing value_type to avoid requiring default constructor
        header = (Node*)::operator new(sizeof(Node));
        header->data = nullptr;
        header->left = nullptr;
        header->right = nullptr;
        header->parent = nullptr;
        header->color = BLACK;
    }

    map(const map &other) : root(nullptr), header(nullptr), elem_count(other.elem_count), comp(other.comp) {
        // Create header without initializing value_type
        header = (Node*)::operator new(sizeof(Node));
        header->data = nullptr;
        header->left = nullptr;
        header->right = nullptr;
        header->parent = nullptr;
        header->color = BLACK;
        root = copy_tree(other.root, nullptr);
    }

    map& operator=(const map &other) {
        if (this != &other) {
            clear();
            root = copy_tree(other.root, nullptr);
            elem_count = other.elem_count;
            comp = other.comp;
        }
        return *this;
    }

    ~map() {
        clear_tree(root);
        if (header) {
            ::operator delete(header);
        }
    }

    T& at(const Key &key) {
        Node *node = find_node(key);
        if (!node) throw index_out_of_bound();
        return node->data->second;
    }

    const T& at(const Key &key) const {
        Node *node = find_node(key);
        if (!node) throw index_out_of_bound();
        return node->data->second;
    }

    T& operator[](const Key &key) {
        Node *node = find_node(key);
        if (node) return node->data->second;

        // Insert with default value
        auto result = insert(value_type(key, T()));
        return result.first.node->data->second;
    }

    const T& operator[](const Key &key) const {
        Node *node = find_node(key);
        if (!node) throw index_out_of_bound();
        return node->data->second;
    }

    iterator begin() {
        if (!root) return iterator(header, this);
        return iterator(minimum(root), this);
    }

    const_iterator cbegin() const {
        if (!root) return const_iterator(header, this);
        return const_iterator(minimum(root), this);
    }

    iterator end() {
        return iterator(header, this);
    }

    const_iterator cend() const {
        return const_iterator(header, this);
    }

    bool empty() const {
        return elem_count == 0;
    }

    size_t size() const {
        return elem_count;
    }

    void clear() {
        clear_tree(root);
        root = nullptr;
        elem_count = 0;
    }

    pair<iterator, bool> insert(const value_type &value) {
        Node *parent = nullptr;
        Node *current = root;

        while (current) {
            parent = current;
            if (comp(value.first, current->data->first)) {
                current = current->left;
            } else if (comp(current->data->first, value.first)) {
                current = current->right;
            } else {
                return pair<iterator, bool>(iterator(current, this), false);
            }
        }

        Node *z = new Node(value);
        z->parent = parent;

        if (!parent) {
            root = z;
        } else if (comp(z->data->first, parent->data->first)) {
            parent->left = z;
        } else {
            parent->right = z;
        }

        elem_count++;
        insert_fixup(z);

        return pair<iterator, bool>(iterator(z, this), true);
    }

    void erase(iterator pos) {
        if (!pos.node || pos.node == header || pos.container != this) {
            throw invalid_iterator();
        }

        Node *z = pos.node;
        Node *y = z;
        Node *x;
        Node *x_parent;
        Color y_original_color = y->color;

        if (!z->left) {
            x = z->right;
            x_parent = z->parent;
            transplant(z, z->right);
        } else if (!z->right) {
            x = z->left;
            x_parent = z->parent;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            y_original_color = y->color;
            x = y->right;

            if (y->parent == z) {
                x_parent = y;
            } else {
                x_parent = y->parent;
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }

        delete z;
        elem_count--;

        if (y_original_color == BLACK) {
            delete_fixup(x, x_parent);
        }
    }

    size_t count(const Key &key) const {
        return find_node(key) ? 1 : 0;
    }

    iterator find(const Key &key) {
        Node *node = find_node(key);
        if (!node) return end();
        return iterator(node, this);
    }

    const_iterator find(const Key &key) const {
        Node *node = find_node(key);
        if (!node) return cend();
        return const_iterator(node, this);
    }
};

}

#endif
