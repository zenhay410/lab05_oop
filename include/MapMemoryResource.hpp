#pragma once
#include <memory>
#include <memory_resource>
#include <map>
#include <iostream>
#include <utility>
#include <algorithm>
#include <new>

class MapMemoryResource : public std::pmr::memory_resource {
	struct block_info {
		void* ptr;
		std::size_t size;
		std::size_t alignment;

		block_info(void* p, std::size_t s, std::size_t a) : ptr(p), size(s), alignment(a) {}
	};

	std::map<void*, block_info> allocated_blocks;
	std::multimap<std::size_t, block_info> free_blocks;

	std::size_t total_allocated = 0;
	std::size_t total_deallocated = 0;
	std::size_t total_reuse = 0;
public:
	MapMemoryResource() = default;

	~MapMemoryResource() override {
		for (const auto& entry : allocated_blocks) {
			const block_info& block = entry.second;
			::operator delete(block.ptr, std::align_val_t(block.alignment));
		}

		for (const auto& entry : free_blocks) {
			const block_info& block = entry.second;
			::operator delete(block.ptr, std::align_val_t(block.alignment));
		}
	}

private:
	void* do_allocate(std::size_t bytes, std::size_t alignment) override {
		auto it = free_blocks.lower_bound(bytes);
		while (it != free_blocks.end()) {
			const block_info& block = it->second;
			if (block.size >= bytes && block.alignment == alignment) {
				void* ptr = block.ptr;

				free_blocks.erase(it);
				allocated_blocks.emplace(ptr, block_info(ptr, bytes, alignment));
				++total_reuse;
				total_allocated += bytes;
				return ptr;
			}
			++it;
		}

		void* ptr = ::operator new(bytes, std::align_val_t(alignment));
		allocated_blocks.emplace(ptr, block_info(ptr, bytes, alignment));
		total_allocated += bytes;

		return ptr;
	}

	void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) override {
		auto it = allocated_blocks.find(p);

		if (it != allocated_blocks.end()) {
			block_info info = it->second;
			allocated_blocks.erase(it);

			free_blocks.emplace(info.size, block_info(p, bytes, alignment));
			total_deallocated += bytes;

		} else {
			std::cout << "Block not found in allocated: " << p << "\n";
		}
	}

	bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
		return this == &other;
	}
};
