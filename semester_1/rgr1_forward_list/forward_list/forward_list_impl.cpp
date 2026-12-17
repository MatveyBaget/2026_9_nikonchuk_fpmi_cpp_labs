#include "forward_list_impl.h"

#include <utility>

ForwardList::Iterator ForwardList::begin() {
    return Iterator(before_head_.next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(before_head_.next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(before_head_.next_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(&before_head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(const_cast<Node*>(&before_head_));
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(const_cast<Node*>(&before_head_));
}

ForwardList::ForwardList() = default;

ForwardList::ForwardList(const ForwardList& other) {
    Node* tail = &before_head_;
    for (Node* curr = other.before_head_.next_; curr != nullptr; curr = curr->next_) {
        tail->next_ = new Node(curr->value_);
        tail = tail->next_;
        ++size_;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) {
    Node* tail = &before_head_;
    for (size_t i = 0; i < count; ++i) {
        tail->next_ = new Node(value);
        tail = tail->next_;
        ++size_;
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> list) {
    Node* tail = &before_head_;
    for (int32_t val : list) {
        tail->next_ = new Node(val);
        tail = tail->next_;
        ++size_;
    }
}

void ForwardList::Swap(ForwardList& other) noexcept {
    std::swap(before_head_.next_, other.before_head_.next_);
    std::swap(size_, other.size_);
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        ForwardList temp(other);
        Swap(temp);
    }
    return *this;
}

ForwardList::~ForwardList() {
    Clear();
}

void ForwardList::PushFront(int32_t value) {
    Node* new_node = new Node(value);
    new_node->next_ = before_head_.next_;
    before_head_.next_ = new_node;
    ++size_;
}

void ForwardList::PopFront() {
    if (before_head_.next_ == nullptr) {
        return;
    }
    Node* to_delete = before_head_.next_;
    before_head_.next_ = to_delete->next_;
    delete to_delete;
    --size_;
}

void ForwardList::Remove(int32_t value) {
    Node* prev = &before_head_;
    while (prev->next_ != nullptr) {
        if (prev->next_->value_ == value) {
            Node* to_delete = prev->next_;
            prev->next_ = to_delete->next_;
            delete to_delete;
            --size_;
        } else {
            prev = prev->next_;
        }
    }
}

void ForwardList::Clear() {
    while (before_head_.next_ != nullptr) {
        PopFront();
    }
}

bool ForwardList::FindByValue(int32_t value) {
    for (Node* curr = before_head_.next_; curr != nullptr; curr = curr->next_) {
        if (curr->value_ == value) {
            return true;
        }
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    bool is_first = true;
    for (Node* curr = before_head_.next_; curr != nullptr; curr = curr->next_) {
        if (!is_first) {
            out << ' ';
        }
        out << curr->value_;
        is_first = false;
    }
}

int32_t ForwardList::Front() const {
    return before_head_.next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.before_head_.next_ == nullptr) {
        return;
    }
    SpliceAfter(pos, other, other.cbefore_begin(), other.cend());
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* prev_node = it.position_;
    if (prev_node == nullptr || prev_node->next_ == nullptr) {
        return;
    }
    Node* target_node = prev_node->next_;
    if (pos.position_ == prev_node || pos.position_ == target_node) {
        return;
    }

    prev_node->next_ = target_node->next_;
    target_node->next_ = pos.position_->next_;
    pos.position_->next_ = target_node;

    --other.size_;
    ++size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
                              ConstIterator last) {
    Node* first_node = first.position_;
    Node* last_node = last.position_;
    if (first_node == nullptr || first_node == last_node || first_node->next_ == last_node) {
        return;
    }

    Node* range_begin = first_node->next_;
    Node* range_end = range_begin;
    size_t moved_count = 1;

    while (range_end->next_ != last_node) {
        range_end = range_end->next_;
        ++moved_count;
    }

    first_node->next_ = last_node;
    range_end->next_ = pos.position_->next_;
    pos.position_->next_ = range_begin;

    other.size_ -= moved_count;
    size_ += moved_count;
}
