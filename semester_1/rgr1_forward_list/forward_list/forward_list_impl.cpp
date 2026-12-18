#include "forward_list_impl.h"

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
    return begin();
}

ForwardList::ConstIterator ForwardList::cend() const {
    return end();
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(&before_head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(&before_head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return before_begin();
}

// --- Конструкторы, присваивание и деструктор ---

ForwardList::ForwardList() = default;

ForwardList::ForwardList(const ForwardList& other) {
    Node* tail = &before_head_;
    for (const Node* curr = other.before_head_.next_; curr != nullptr; curr = curr->next_) {
        tail->next_ = new Node(curr->value_);
        tail = tail->next_;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) {
    Node* tail = &before_head_;
    for (size_t i = 0; i < count; ++i) {
        tail->next_ = new Node(value);
        tail = tail->next_;
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> init) {
    Node* tail = &before_head_;
    for (int32_t val : init) {
        tail->next_ = new Node(val);
        tail = tail->next_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this == &other) {
        return *this;
    }
    Clear();
    Node* tail = &before_head_;
    for (const Node* curr = other.before_head_.next_; curr != nullptr; curr = curr->next_) {
        tail->next_ = new Node(curr->value_);
        tail = tail->next_;
    }
    return *this;
}

ForwardList::~ForwardList() {
    Clear();
}

// --- Модификация и доступ к элементам ---

void ForwardList::PushFront(int32_t value) {
    Node* new_node = new Node(value);
    new_node->next_ = before_head_.next_;
    before_head_.next_ = new_node;
}

void ForwardList::PopFront() {
    if (before_head_.next_ == nullptr) {
        return;
    }
    Node* to_delete = before_head_.next_;
    before_head_.next_ = to_delete->next_;
    delete to_delete;
}

void ForwardList::Remove(int32_t value) {
    Node* prev = &before_head_;
    while (prev->next_ != nullptr) {
        if (prev->next_->value_ == value) {
            Node* to_delete = prev->next_;
            prev->next_ = to_delete->next_;
            delete to_delete;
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
    for (const Node* curr = before_head_.next_; curr != nullptr; curr = curr->next_) {
        if (curr->value_ == value) {
            return true;
        }
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    const Node* curr = before_head_.next_;
    if (curr == nullptr) {
        return;
    }
    out << curr->value_;
    for (curr = curr->next_; curr != nullptr; curr = curr->next_) {
        out << ' ' << curr->value_;
    }
}

int32_t ForwardList::Front() const {
    return before_head_.next_->value_;
}

size_t ForwardList::Size() const {
    size_t count = 0;
    for (const Node* curr = before_head_.next_; curr != nullptr; curr = curr->next_) {
        ++count;
    }
    return count;
}



// Overload (1): переносит все элементы из other после pos
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.before_head_.next_ == nullptr) {
        return;
    }
    Node* pos_node = const_cast<Node*>(pos.position_);
    Node* other_first = other.before_head_.next_;
    Node* other_last = other_first;
    while (other_last->next_ != nullptr) {
        other_last = other_last->next_;
    }

    other_last->next_ = pos_node->next_;
    pos_node->next_ = other_first;
    other.before_head_.next_ = nullptr;
}

// Overload (3): переносит один элемент, идущий СРАЗУ ПОСЛЕ it, после pos
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& /*other*/, ConstIterator it) {
    Node* pos_node = const_cast<Node*>(pos.position_);
    Node* it_node = const_cast<Node*>(it.position_);
    Node* target = it_node->next_;

    if (target == nullptr || pos_node == it_node || pos_node == target) {
        return;
    }

    it_node->next_ = target->next_;
    target->next_ = pos_node->next_;
    pos_node->next_ = target;
}

// Overload (5): переносит полуинтервал (first, last) после pos (сам first не переносится!)
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& /*other*/, ConstIterator first,
                              ConstIterator last) {
    Node* pos_node = const_cast<Node*>(pos.position_);
    Node* first_node = const_cast<Node*>(first.position_);
    const Node* last_node = last.position_;

    if (first_node == last_node || first_node->next_ == last_node || pos_node == first_node) {
        return;
    }

    Node* range_first = first_node->next_;
    Node* range_last = range_first;
    while (range_last->next_ != last_node) {
        range_last = range_last->next_;
    }

    if (pos_node == range_last) {
        return;
    }

    first_node->next_ = const_cast<Node*>(last_node);
    range_last->next_ = pos_node->next_;
    pos_node->next_ = range_first;
}

