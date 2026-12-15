#pragma once

#include <cstddef>
#include <memory>

namespace lab05 {

class Student;

class Selector;

class Selection;

enum class TraversalOrder { Asc, Desc };

class StudentTree {
    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    static std::size_t SubtreeHeight(const Node* n);
    static void SelectSubtree(const Node* n, const Selector& selector, TraversalOrder order, Selection& result);
    static void RemoveNode(std::unique_ptr<Node>& node);

public:
    StudentTree();
    ~StudentTree();
    StudentTree(const StudentTree& other) = delete;
    StudentTree(StudentTree&& other) noexcept;
    StudentTree& operator=(const StudentTree& other) = delete;
    StudentTree& operator=(StudentTree&& other) noexcept;

    std::size_t size() const;

    bool Insert(const Student& student);
    std::weak_ptr<const Student> Find(const Student& key) const;
    bool Remove(const Student& key);

    std::size_t height() const;

    Selection Select(const Selector& selector, TraversalOrder order = TraversalOrder::Asc) const;
};

}  // namespace lab05
