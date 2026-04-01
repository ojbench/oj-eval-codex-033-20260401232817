#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include <cstddef>
#include <utility>
#include <new>

namespace sjtu {

template <typename T>
class list {
protected:
  class node {
  public:
    node *prev{nullptr};
    node *next{nullptr};
    bool has_value{false};
    typename std::aligned_storage<sizeof(T), alignof(T)>::type storage;

    node() = default; // sentinel
    explicit node(const T &v) : prev(nullptr), next(nullptr), has_value(true) {
      new (&storage) T(v);
    }
    T *val_ptr() { return std::launder(reinterpret_cast<T *>(&storage)); }
    const T *val_ptr() const { return std::launder(reinterpret_cast<const T *>(&storage)); }
    ~node() {
      if (has_value) {
        val_ptr()->~T();
      }
    }
  };

protected:
  node *head;      // circular sentinel
  size_t sz = 0;   // number of elements

  node *insert(node *pos, node *cur) {
    // link cur before pos
    cur->next = pos;
    cur->prev = pos->prev;
    pos->prev->next = cur;
    pos->prev = cur;
    ++sz;
    return cur;
  }

  node *erase(node *pos) {
    // unlink pos, do not delete here
    pos->prev->next = pos->next;
    pos->next->prev = pos->prev;
    --sz;
    return pos;
  }

public:
  class const_iterator;
  class iterator {
  private:
    node *p{nullptr};
    friend class list;
    friend class const_iterator;
    explicit iterator(node *q) : p(q) {}

  public:
    iterator() = default;

    iterator operator++(int) {
      iterator tmp = *this;
      if (p) p = p->next;
      return tmp;
    }
    iterator &operator++() {
      if (p) p = p->next;
      return *this;
    }
    iterator operator--(int) {
      iterator tmp = *this;
      if (p) p = p->prev;
      return tmp;
    }
    iterator &operator--() {
      if (p) p = p->prev;
      return *this;
    }

    T &operator*() const { return *(p->val_ptr()); }
    T *operator->() const noexcept { return p->val_ptr(); }

    bool operator==(const iterator &rhs) const { return p == rhs.p; }
    bool operator==(const const_iterator &rhs) const { return p == rhs.p; }
    bool operator!=(const iterator &rhs) const { return p != rhs.p; }
    bool operator!=(const const_iterator &rhs) const { return p != rhs.p; }
  };

  class const_iterator {
  private:
    node *p{nullptr};
    friend class list;
    explicit const_iterator(node *q) : p(q) {}

  public:
    const_iterator() = default;
    const_iterator(const iterator &it) : p(it.p) {}

    const_iterator operator++(int) {
      const_iterator tmp = *this;
      if (p) p = p->next;
      return tmp;
    }
    const_iterator &operator++() {
      if (p) p = p->next;
      return *this;
    }
    const_iterator operator--(int) {
      const_iterator tmp = *this;
      if (p) p = p->prev;
      return tmp;
    }
    const_iterator &operator--() {
      if (p) p = p->prev;
      return *this;
    }

    const T &operator*() const { return *(p->val_ptr()); }
    const T *operator->() const noexcept { return p->val_ptr(); }

    bool operator==(const iterator &rhs) const { return p == rhs.p; }
    bool operator==(const const_iterator &rhs) const { return p == rhs.p; }
    bool operator!=(const iterator &rhs) const { return p != rhs.p; }
    bool operator!=(const const_iterator &rhs) const { return p != rhs.p; }
  };

  list() : head(new node()) {
    head->next = head->prev = head;
    sz = 0;
  }

  list(const list &other) : list() {
    for (auto it = other.cbegin(); it != other.cend(); ++it) {
      push_back(*it);
    }
  }

  virtual ~list() {
    clear();
    delete head;
  }

  list &operator=(const list &other) {
    if (this == &other) return *this;
    clear();
    for (auto it = other.cbegin(); it != other.cend(); ++it) {
      push_back(*it);
    }
    return *this;
  }

  const T &front() const { return *(head->next->val_ptr()); }
  const T &back() const { return *(head->prev->val_ptr()); }

  iterator begin() { return iterator(head->next); }
  const_iterator cbegin() const { return const_iterator(head->next); }

  iterator end() { return iterator(head); }
  const_iterator cend() const { return const_iterator(head); }

  virtual bool empty() const { return sz == 0; }
  virtual size_t size() const { return sz; }

  virtual void clear() {
    node *cur = head->next;
    while (cur != head) {
      node *nxt = cur->next;
      erase(cur);
      delete cur;
      cur = nxt;
    }
  }

  virtual iterator insert(iterator pos, const T &value) {
    node *n = new node(value);
    insert(pos.p, n);
    return iterator(n);
  }

  virtual iterator erase(iterator pos) {
    node *p = pos.p;
    node *nxt = p->next;
    erase(p);
    delete p;
    return iterator(nxt);
  }

  void push_back(const T &value) { (void)insert(iterator(head), value); }
  void pop_back() { (void)erase(iterator(head->prev)); }
  void push_front(const T &value) { (void)insert(iterator(head->next), value); }
  void pop_front() { (void)erase(iterator(head->next)); }
};

} // namespace sjtu

#endif // SJTU_LIST_HPP
