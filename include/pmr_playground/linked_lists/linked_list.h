#include <print>

namespace linked_list {

template <typename T>
struct Node {
  T value;
  Node *next = nullptr;
  Node *prev = nullptr;

  Node(T val, Node *prev = nullptr, Node *next = nullptr)
    : value{val},
    next{next},
    prev{prev}
  {}
};

template <typename T>
struct List {
  Node<T> *first = nullptr;
  Node<T> *last = nullptr;

  void push(T val) {
    if (first == nullptr) {
      first = new Node(val);
      last = first;
      return;
    }

    last->next = new Node(val, last);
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
    Node<T> *newNode = new Node<T>(val);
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
      delete first;
      first = nullptr;
      last = nullptr;
      return;
    }

    Node<T> *temp = last;
    last = last->prev;
    last->next = nullptr;
    delete temp;
  }

  void print() {
    Node<T> *node = first;
    while (node != nullptr) {
      std::println("{}", node->value);
      node = node->next;
    }
  }
};

}; // namespace linked_list