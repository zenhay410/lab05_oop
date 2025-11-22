#pragma once
#include "MapMemoryResource.hpp"

#include <memory_resource>
#include <memory>
#include <iterator>
#include <type_traits>
#include <stdexcept>
#include <iostream>
#include <utility>

template<class T, class allocator_type = std::pmr::polymorphic_allocator<T>>
requires std::is_constructible_v<T> && std::is_same_v<allocator_type, std::pmr::polymorphic_allocator<T>>
class ForwardList {
private:
	struct Node {
		T value;
		Node* next;

		template<class... Args>
		explicit Node(Args&&... args) : value(std::forward<Args>(args)...), next(nullptr) {}
	};

	allocator_type polymorphic_allocator;
	std::pmr::polymorphic_allocator<Node> node_allocator;

	Node* head;
	Node* tail;
	std::size_t list_size;

	template<class U>
	class Iterator {
	private:
		using NodePtr = std::conditional_t<std::is_const_v<U>, const Node*, Node*>;

		NodePtr current;
	public:
		using value_type = U;
		using difference_type = std::ptrdiff_t;
		using pointer = U*;
		using reference = U&;
		using iterator_category = std::forward_iterator_tag;

		explicit Iterator(NodePtr node) : current(node) {}

		reference operator*() const {
			return current->value;
		}

		pointer operator->() const {
			return &current->value;
		}

		Iterator& operator++() {
			if (current) {
				current = current->next;
			}
			return *this;
		}

		Iterator operator++(int) {
			Iterator temp = *this;
			++(*this);
			return temp;
		}

		bool operator==(const Iterator& other) const {
			return current == other.current;
		}

		bool operator!=(const Iterator& other) const {
			return !(*this == other);
		}
	};

public:
	using value_type = T;
	using size_type = std::size_t;
	using iterator = Iterator<T>;
	using const_iterator = Iterator<const T>;

	ForwardList(std::pmr::polymorphic_allocator<T> alloc = {})
		: polymorphic_allocator(alloc),
		  node_allocator(alloc.resource()),
		  head(nullptr),
		  tail(nullptr),
		  list_size(0) {}

	ForwardList(const ForwardList&) = delete;
	ForwardList& operator=(const ForwardList&) = delete;

	ForwardList(ForwardList&& other) noexcept
		: polymorphic_allocator(other.polymorphic_allocator),
		  node_allocator(other.polymorphic_allocator.resource()),
		  head(other.head),
		  tail(other.tail),
		  list_size(other.list_size) {
		other.head = nullptr;
		other.tail = nullptr;
		other.list_size = 0;
	}

	ForwardList& operator=(ForwardList&& other) noexcept {
		if (this != &other) {
			clear();
			polymorphic_allocator = other.polymorphic_allocator;
			node_allocator = std::pmr::polymorphic_allocator<Node>(polymorphic_allocator.resource());
			head = other.head;
			tail = other.tail;
			list_size = other.list_size;

			other.head = nullptr;
			other.tail = nullptr;
			other.list_size = 0;
		}
		return *this;
	}

	~ForwardList() {
		clear();
		std::cout << "ForwardList destroyed\n";
	}

	bool empty() const {
		return list_size == 0;
	}

	size_type size() const {
		return list_size;
	}

	void push_front(const T& value) {
		emplace_front(value);
	}

	void push_front(T&& value) {
		emplace_front(std::move(value));
	}

	template<class... Args>
	void emplace_front(Args&&... args) {
		Node* node = node_allocator.allocate(1);
		std::allocator_traits<decltype(node_allocator)>::construct(
			node_allocator, node, std::forward<Args>(args)...);
		node->next = head;
		head = node;
		if (!tail) {
			tail = head;
		}
		++list_size;
	}

	void push_back(const T& value) {
		emplace_back(value);
	}

	void push_back(T&& value) {
		emplace_back(std::move(value));
	}

	template<class... Args>
	void emplace_back(Args&&... args) {
		Node* node = node_allocator.allocate(1);
		std::allocator_traits<decltype(node_allocator)>::construct(
			node_allocator, node, std::forward<Args>(args)...);
		node->next = nullptr;

		if (tail) {
			tail->next = node;
			tail = node;
		} else {
			head = tail = node;
		}
		++list_size;
	}

	void pop_front() {
		if (empty()) {
			throw std::runtime_error("ForwardList is empty");
		}

		Node* old_head = head;
		head = head->next;
		if (!head) {
			tail = nullptr;
		}
		std::allocator_traits<decltype(node_allocator)>::destroy(
			node_allocator, old_head);
		node_allocator.deallocate(old_head, 1);
		--list_size;
	}

	T& front() {
		if (empty()) {
			throw std::runtime_error("ForwardList is empty");
		}
		return head->value;
	}

	const T& front() const {
		if (empty()) {
			throw std::runtime_error("ForwardList is empty");
		}
		return head->value;
	}

	T& back() {
		if (empty()) {
			throw std::runtime_error("ForwardList is empty");
		}
		return tail->value;
	}

	const T& back() const {
		if (empty()) {
			throw std::runtime_error("ForwardList is empty");
		}
		return tail->value;
	}

	void clear() {
		Node* current = head;
		while (current) {
			Node* next = current->next;
			std::allocator_traits<decltype(node_allocator)>::destroy(
				node_allocator, current);
			node_allocator.deallocate(current, 1);
			current = next;
		}
		head = nullptr;
		tail = nullptr;
		list_size = 0;
	}

	iterator begin() {
		return iterator(head);
	}

	iterator end() {
		return iterator(nullptr);
	}

	const_iterator begin() const {
		return const_iterator(head);
	}

	const_iterator end() const {
		return const_iterator(nullptr);
	}

	const_iterator cbegin() const {
		return const_iterator(head);
	}

	const_iterator cend() const {
		return const_iterator(nullptr);
	}

	std::pmr::polymorphic_allocator<T> get_allocator() const {
		return polymorphic_allocator;
	}
};
