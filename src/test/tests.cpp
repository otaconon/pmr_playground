#include "pmr_playground/linked_lists/pool_linked_list.h"

#include <pmr_playground/linked_lists/pool_allocator.h>
#include <gtest/gtest.h>
#include <print>
#include <memory>

TEST(PoolAllocatorTests, Allocate) {
  MemoryPool<uint8_t, 1024> memoryPool;

  void* block1 = memoryPool.Allocate();
  uint8_t *block = static_cast<uint8_t*>(block1);
  *block = 100;

  EXPECT_EQ(*block, 100);

  memoryPool.Free(block1);
}

TEST(PoolLinkedListsTests, Push) {
  using namespace pool_linked_list;

  List<uint32_t> list;
  for (uint32_t i = 0; i < 10; i++) {
    list.push(i);
  }

  Node<uint32_t> *node = list.first;
  for (uint32_t i = 0; i < 10; i++) {
    EXPECT_EQ(node->value, i);
    node = node->next;
  }

  while (list.first != nullptr) {
    list.pop();
  }
}

TEST(PoolLinkedListsTests, Pop) {
  using namespace pool_linked_list;

  List<uint32_t> list;
  for (uint32_t i = 0; i < 10; i++) {
    list.push(i);
  }

  while (list.first != nullptr) {
    list.pop();
  }
}

