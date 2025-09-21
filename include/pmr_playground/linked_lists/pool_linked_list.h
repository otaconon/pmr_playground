#pragma once

#include "pool_allocator.h"

namespace pool_linked_list {

template <typename T>
struct Node {
  T value{};
  Node *prev = nullptr;
  Node *next = nullptr;
};

template <typename T, uint32_t SizeLimit = 32>
struct List {
  Node<T> *first = nullptr;
  Node<T> *last = nullptr;
  MemoryPool<Node<T>, SizeLimit * sizeof(Node<T>)> memoryPool;

  void push(T val) {
    if (first == nullptr) {
      first = memoryPool.Allocate();
      *first = Node<T>{val};
      last = first;
      return;
    }

    last->next = memoryPool.Allocate();
    *last->next = Node<T>{val, last};
    last = last->next;
  }

  bool insert(T val, size_t idx) {
    Node<T> *node = first;
    for (int i = 0; i < idx; i++) {
      if (node == nullptr) {
        return false;
      }

      node = node->next;
    }

    if (node == nullptr) {
      return false;
    }
    
    Node<T> *temp = node->next;
    Node<T> *newNode = memoryPool.Allocate();
    *newNode = Node<T>(val);
    node->next = newNode;
    newNode->prev = node;
    if (temp != nullptr) {
      newNode->next = temp;
      temp->prev = newNode;
    }

    return true;
  }

  void pop() {
    if (first == nullptr) {
      return;
    }

    if (first == last) {
      memoryPool.Free(first);
      first = nullptr;
      last = nullptr;
      return;
    }

    Node<T> *temp = last;
    last = last->prev;
    last->next = nullptr;
    memoryPool.Free(temp);
  }

  void print() {
    Node<T> *node = first;
    while (node != nullptr) {
      std::println("{}", node->value);
      node = node->next;
    }
  }
};

}; // namespace pool_linked_list