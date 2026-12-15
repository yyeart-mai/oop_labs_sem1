#include "lab05/student_tree.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <utility>

#include "lab05/selection.hpp"
#include "lab05/selector.hpp"
#include "lab05/student.hpp"

namespace lab05 {

struct StudentTree::Node {
    std::shared_ptr<Student> record;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(std::shared_ptr<Student> rec) : record(std::move(rec)) {}
};

StudentTree::StudentTree() = default;

StudentTree::~StudentTree() = default;

std::size_t StudentTree::size() const {
    return size_;
}

StudentTree::StudentTree(StudentTree&& other) noexcept : root_(std::move(other.root_)), size_(other.size_) {
    other.size_ = 0;
}

StudentTree& StudentTree::operator=(StudentTree&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    root_ = std::move(other.root_);
    size_ = other.size_;

    other.size_ = 0;

    return *this;
}

bool StudentTree::Insert(const Student& student) {
    std::unique_ptr<Node>* curr = &root_;
    while (*curr != nullptr) {
        if (*((*curr)->record) < student) {
            curr = &((*curr)->right);
        } else if (student < *((*curr)->record)) {
            curr = &((*curr)->left);
        } else {
            return false;
        }
    }

    *curr = std::make_unique<Node>(std::make_shared<Student>(student));
    size_++;

    return true;
}

std::weak_ptr<const Student> StudentTree::Find(const Student& key) const {
    const Node* curr = root_.get();
    while (curr != nullptr) {
        if (*(curr->record) < key) {
            curr = curr->right.get();
        } else if (key < *(curr->record)) {
            curr = curr->left.get();
        } else {
            return curr->record;
        }
    }

    return {};
}

std::size_t StudentTree::SubtreeHeight(const Node* n) {
    if (n == nullptr) {
        return 0;
    }

    return 1 + std::max(SubtreeHeight(n->left.get()), SubtreeHeight(n->right.get()));
}

std::size_t StudentTree::height() const {
    return SubtreeHeight(root_.get());
}

Selection StudentTree::Select(const Selector& selector, TraversalOrder order) const {
    Selection result;
    SelectSubtree(root_.get(), selector, order, result);

    return result;
}

void StudentTree::SelectSubtree(const Node* n, const Selector& selector, TraversalOrder order, Selection& result) {
    if (n == nullptr) {
        return;
    }

    const bool asc = order == TraversalOrder::Asc;
    const Node* first = asc ? n->left.get() : n->right.get();
    const Node* second = asc ? n->right.get() : n->left.get();

    SelectSubtree(first, selector, order, result);

    if (selector.Matches(*n->record)) {
        result.Add(n->record);
    }

    SelectSubtree(second, selector, order, result);
}

void StudentTree::RemoveNode(std::unique_ptr<Node>& node) {
    if (node->left == nullptr && node->right == nullptr) {
        node.reset();
        return;
    } else if (node->right == nullptr) {
        auto left_child = std::move(node->left);
        node = std::move(left_child);

        return;
    } else if (node->left == nullptr) {
        auto right_child = std::move(node->right);
        node = std::move(right_child);

        return;
    }

    std::unique_ptr<Node>* curr = &node->right;
    while ((*curr)->left != nullptr) {
        curr = &((*curr)->left);
    }

    node->record = std::move((*curr)->record);

    auto temp = std::move((*curr)->right);
    *curr = std::move(temp);
}

bool StudentTree::Remove(const Student& key) {
    std::unique_ptr<Node>* curr = &root_;
    while (*curr != nullptr) {
        if (*((*curr)->record) < key) {
            curr = &((*curr)->right);
        } else if (key < *((*curr)->record)) {
            curr = &((*curr)->left);
        } else {
            break;
        }
    }
    if (*curr == nullptr) {
        return false;
    }

    RemoveNode(*curr);
    --size_;

    return true;
}

}  // namespace lab05
