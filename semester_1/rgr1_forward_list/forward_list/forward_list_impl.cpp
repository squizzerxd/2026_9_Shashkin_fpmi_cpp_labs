#include "forward_list_impl.h"
#include <stdexcept>

ForwardList::ForwardList() : head_(nullptr), size_(0u) {
}

size_t ForwardList::Size() const {
	return size_;
}

int32_t ForwardList::Front() const {
	if (size_ == 0u) {
		throw std::out_of_range("ForwardList is empty");
	}
	return head_->value_;
}

void ForwardList::Clear() {
	while (head_ != nullptr) {
		Node* next = head_->next_;
		delete head_;
		head_ = next;
	}
	size_ = 0u;
}

ForwardList::~ForwardList() {
	Clear();
}

void ForwardList::PushFront(int32_t value) {
	Node* node = new Node(value);
	node->next_ = head_;
	head_ = node;
	++size_;
}

void ForwardList::PopFront() {
	if (size_ == 0u) {
		return;
	}
	Node* old_head = head_;
	head_ = head_->next_;
	delete old_head;
	--size_;
}

bool ForwardList::FindByValue(int32_t value) const {
	Node* current = head_;
	while (current != nullptr) {
		if (current->value_ == value) {
			return true;
		}
		current = current->next_;
	}
	return false;
}

void ForwardList::Print(std::ostream& out) const {
	Node* current = head_;
	while (current != nullptr) {
		out << current->value_;
		if (current->next_ != nullptr) {
			out << " ";
		}
		current = current->next_;
	}
}

void ForwardList::Remove(int32_t value) {
	while (head_ != nullptr && head_->value_ == value) {
		PopFront();
	}
	if (head_ == nullptr) {
		return;
	}

	Node* prev = head_;
	Node* current = head_->next_;

	while (current != nullptr) {
		if (current->value_ == value) {
			prev->next_ = current->next_;
			delete current;
			current = prev->next_;
			--size_;
		}
		else {
			prev = current;
			current = current->next_;
		}
	}
}

ForwardList::ForwardList(size_t count, int32_t value) : head_(nullptr), size_(0u) {
	for (size_t i = 0; i < count; ++i) {
		PushFront(value);
	}
}

ForwardList::ForwardList(std::initializer_list<int32_t> init) : head_(nullptr), size_(0u) {
	for (auto it = init.end(); it != init.begin();) {
		--it;
		PushFront(*it);
	}
}

void ForwardList::CopyFrom(const ForwardList& other) {
	Node* current = other.head_;
	Node* tail = nullptr;

	while (current != nullptr) {
		Node* node = new Node(current->value_);
		if (head_ == nullptr) {
			head_ = node;
		}
		else {
			tail->next_ = node;
		}
		tail = node;
		current = current->next_;
		++size_;
	}
}

ForwardList::ForwardList(const ForwardList& other) : head_(nullptr), size_(0u) {
	CopyFrom(other);
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
	if (this == &other) {
		return *this;
	}
	Clear();
	CopyFrom(other);
	return *this;
}

ForwardList::Iterator ForwardList::begin() {
	return Iterator(head_, false);
}

ForwardList::Iterator ForwardList::end() {
	return Iterator(nullptr, false);
}

ForwardList::ConstIterator ForwardList::begin() const {
	return ConstIterator(head_, false);
}

ForwardList::ConstIterator ForwardList::end() const {
	return ConstIterator(nullptr, false);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
	return ConstIterator(head_, false);
}

ForwardList::ConstIterator ForwardList::cend() const {
	return ConstIterator(nullptr, false);
}

ForwardList::Iterator ForwardList::before_begin() {
	return Iterator(head_, true);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
	return ConstIterator(head_, true);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
	return ConstIterator(head_, true);
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
	if (this == &other || other.head_ == nullptr) {
		return;
	}

	Node* other_head = other.head_;
	Node* other_tail = other.head_;
	while (other_tail->next_ != nullptr) {
		other_tail = other_tail->next_;
	}

	if (pos.is_before_begin_) {
		other_tail->next_ = head_;
		head_ = other_head;
	}
	else {
		Node* target = const_cast<Node*>(pos.position_);
		if (target == nullptr) {
			return;
		}
		other_tail->next_ = target->next_;
		target->next_ = other_head;
	}

	size_ += other.size_;
	other.head_ = nullptr;
	other.size_ = 0u;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
	if (!pos.is_before_begin_ && pos.position_ == nullptr) {
		return;
	}

	Node* prev_of_moved = it.is_before_begin_ ? nullptr : const_cast<Node*>(it.position_);
	Node* moved = nullptr;
	if (it.is_before_begin_) {
		moved = other.head_;
	}
	else if (prev_of_moved != nullptr) {
		moved = prev_of_moved->next_;
	}
	if (moved == nullptr) {
		return;
	}

	if (this == &other) {
		if (pos == it || (!pos.is_before_begin_ && pos.position_ == moved)) {
			return;
		}
	}

	Node* after_moved = moved->next_;
	if (prev_of_moved == nullptr) {
		other.head_ = after_moved;
	}
	else {
		prev_of_moved->next_ = after_moved;
	}

	if (pos.is_before_begin_) {
		moved->next_ = head_;
		head_ = moved;
	}
	else {
		Node* target = const_cast<Node*>(pos.position_);
		moved->next_ = target->next_;
		target->next_ = moved;
	}

	if (this != &other) {
		++size_;
		--other.size_;
	}
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
	ConstIterator last) {
	if (!pos.is_before_begin_ && pos.position_ == nullptr) {
		return;
	}
	if (first == last) {
		return;
	}

	Node* before_range = first.is_before_begin_ ? nullptr : const_cast<Node*>(first.position_);
	Node* range_first = nullptr;
	if (first.is_before_begin_) {
		range_first = other.head_;
	}
	else if (before_range != nullptr) {
		range_first = before_range->next_;
	}
	if (range_first == nullptr || range_first == last.position_) {
		return;
	}

	Node* range_last = range_first;
	size_t moved_count = 1u;
	while (range_last->next_ != last.position_ && range_last->next_ != nullptr) {
		range_last = range_last->next_;
		++moved_count;
	}
	Node* after_range = range_last->next_;

	if (this == &other) {
		if (pos == first) {
			return;
		}
		if (!pos.is_before_begin_) {
			for (Node* cur = range_first; cur != after_range; cur = cur->next_) {
				if (pos.position_ == cur) {
					return;
				}
			}
		}
	}

	if (before_range == nullptr) {
		other.head_ = after_range;
	}
	else {
		before_range->next_ = after_range;
	}

	if (pos.is_before_begin_) {
		range_last->next_ = head_;
		head_ = range_first;
	}
	else {
		Node* target = const_cast<Node*>(pos.position_);
		range_last->next_ = target->next_;
		target->next_ = range_first;
	}

	if (this != &other) {
		size_ += moved_count;
		other.size_ -= moved_count;
	}
}
