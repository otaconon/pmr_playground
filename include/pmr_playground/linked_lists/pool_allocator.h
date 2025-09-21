#pragma once

#include <cstdint>
#include <print>

struct Block {
  struct Block *next;
};

template<typename T, size_t Size = 1024>
struct MemoryPool {
  Block *freeList;
  T pool[Size];

  MemoryPool() {
    freeList = reinterpret_cast<Block *>(pool);
    Block *current = freeList;

    for (int i = 0; i < (Size / sizeof(Block)) - 1; i++) {
        current->next = reinterpret_cast<Block *>(reinterpret_cast<T *>(current) + sizeof(Block));
        current = current->next;
    }

    current->next = nullptr;
  }

  T *Allocate() {
    if (freeList == nullptr) {
        std::println("Memory pool exhausted!");
        return nullptr;
    }

    Block *block = freeList;
    freeList = block->next;

    return reinterpret_cast<T *>(block);
  }

  void Free(T *ptr) {
    Block *block = reinterpret_cast<Block *>(ptr);
    block->next = freeList;
    freeList = block;
  }
};