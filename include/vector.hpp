#ifndef _VECTOR_HPP_
#define _VECTOR_HPP_

#include <algorithm>         // std::copy, std::equal, std::fill
#include <cassert>           // assert()
#include <cstddef>           // std::size_t
#include <iostream>          // std::cout, std::endl
#include <iterator>          // std::advance, std::begin(), std::end(), std::ostream_iterator
#include <limits>            // std::numeric_limits<T>
#include <memory>            // std::unique_ptr
#include <initializer_list>  // std::initializer_list

/// Sequence container namespace.
namespace sc {
/// This class implements the ADT list with dynamic array.
/*!
 * sc::vector is a sequence container that encapsulates dynamic size arrays.
 *
 * The elements are stored contiguously, which means that elements can
 * be accessed not only through iterators, but also using offsets to
 * regular pointers to elements.
 * This means that a pointer to an element of a vector may be passed to
 * any function that expects a pointer to an element of an array.
 *
 * \tparam T The type of the elements.
 */
template <typename T>
class vector {
  //=== Aliases
public:
  using size_type = unsigned long;   //!< The size type.
  using value_type = T;              //!< The value type.
  using pointer = value_type*;       //!< Pointer to a value in the containe r.
  using reference = value_type&;     //!< Reference to a value in the container.
  using const_reference = const T&;  //!< Const ref to a value in the container.

  //!< The iterator, instantiated from a template class.
  class iterator {
  private:
    pointer my_pointer;

  public:
    iterator(pointer ponteiro) : my_pointer(ponteiro) {}
    // Alias utilizados na maioria dos containers.
    // Necessário para garantir compatibilidade com algoritmos e containers da STL (Standard
    // Template Library) e para permitir que a classe seja usada de forma genérica e consistente com
    // outros containers padrão.
    using value_type = T;
    using reference = T&;
    using size_type = size_t;
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;

    reference operator*() { return *my_pointer; };

    // pre-incremento (++it)
    iterator& operator++() {
      ++my_pointer;
      return *this;
    }  // this retorna um ponteiro para o objeto atual e *this retorna o objeto atual

    // pos-incremento (it++) retorna o valor antes da modificação
    iterator operator++(int) {
      iterator temp_iterator = *this;
      ++(*this);
      return temp_iterator;
    }

    // pre-decremento (--it)
    iterator& operator--() {
      --my_pointer;
      return *this;
    }  // this retorna um ponteiro para o objeto atual e *this retorna o objeto atual

    // pos-decremento (it--) retorna o valor antes da modificação
    iterator operator--(int) {
      iterator temp_iterator = *this;
      --(*this);
      return temp_iterator;
    }

    friend iterator operator+(int n, iterator it) { return iterator(n + it.my_pointer); };

    friend iterator operator+(iterator it, int n) { return iterator(it.my_pointer + n); };

    friend iterator operator-(int n, iterator it) { return iterator(it.my_pointer - n); };

    difference_type operator-(const iterator it2) { return my_pointer - it2.my_pointer; };

    iterator& operator+=(int n) {
      my_pointer += n;
      return *this;
    }

    iterator& operator-=(int n) {
      my_pointer -= n;
      return *this;
    }

    bool operator<(const iterator& it) { return my_pointer < it.my_pointer; };

    bool operator>(const iterator& it) { return my_pointer > it.my_pointer; };

    bool operator<=(const iterator& it) { return my_pointer <= it.my_pointer; };

    bool operator>=(const iterator& it) { return my_pointer >= it.my_pointer; };

    bool operator==(const iterator& it) { return my_pointer == it.my_pointer; };

    bool operator!=(const iterator& it) { return my_pointer != it.my_pointer; };
  };

  //!< The const_iterator, instantiated from a template class.
  class const_iterator {
  private:
    const pointer my_pointer;

  public:
    const_iterator(pointer ponteiro) : my_pointer(ponteiro) {}
    value_type value;
    const reference reference_;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::random_access_iterator_tag;

    const reference operator*() const { return *my_pointer; };
    const reference operator->() const { return *my_pointer; };

    // pre-incremento (++it)
    const_iterator& operator++() {
      ++my_pointer;
      return *this;
    }  // this retorna um ponteiro para o objeto atual e *this retorna o objeto atual

    // pos-incremento (it++) retorna o valor antes da modificação
    const_iterator operator++(int) {
      const_iterator temp_iterator = *this;
      ++(*this);
      return temp_iterator;
    }

    // pre-decremento (--it)
    const_iterator& operator--() {
      --my_pointer;
      return *this;
    }  // this retorna um ponteiro para o objeto atual e *this retorna o objeto atual

    // pos-decremento (it--) retorna o valor antes da modificação
    const_iterator operator--(int) {
      const_iterator temp_iterator = *this;
      --(*this);
      return temp_iterator;
    }

    const_iterator& operator+=(int n) {
      my_pointer += n;
      return *this;
    };

    const_iterator& operator-=(int n) {
      my_pointer -= n;
      return *this;
    }

    bool operator<(const const_iterator& it) const { return my_pointer < it.my_pointer; }

    bool operator>(const const_iterator& it) const { return my_pointer > it.my_pointer; }

    bool operator<=(const const_iterator& it) const { return my_pointer <= it.my_pointer; }

    bool operator>=(const const_iterator& it) const { return my_pointer >= it.my_pointer; }

    bool operator==(const const_iterator& it) const { return my_pointer == it.my_pointer; }

    bool operator!=(const const_iterator& it) const { return my_pointer != it.my_pointer; }
  };

  //=== [I] SPECIAL MEMBERS (6 OF THEM)
  explicit vector(size_type cp = 0) {}
  virtual ~vector() {}
  vector(const vector&);
  vector(const std::initializer_list<T>& il) {}
  template <typename InputItr>
  vector(InputItr, InputItr);

  vector& operator=(const vector&);

  //=== [II] ITERATORS
  iterator begin() { return iterator(m_storage); };
  iterator end() { return iterator(m_storage + m_end); };
  const_iterator cbegin() const { return const_iterator(m_storage); };
  const_iterator cend() const { return const_iterator(m_storage + m_end); };

  // [III] Capacity
  [[nodiscard]] size_type size() const;
  [[nodiscard]] size_type capacity() const;
  [[nodiscard]] bool empty() const;

  // [IV] Modifiers
  void clear();
  void push_front(const_reference);
  void push_back(const_reference);
  void pop_back();
  void pop_front();

  iterator insert(iterator pos, const_reference value);
  iterator insert(const_iterator pos, const_reference value);

  template <typename InputItr>
  iterator insert(iterator pos, InputItr first, InputItr last);
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last);

  iterator insert(iterator pos, const std::initializer_list<value_type>& ilist);
  iterator insert(const_iterator pos, const std::initializer_list<value_type>& ilist);

  void reserve(size_type);
  void shrink_to_fit();

  void assign(size_type count, const_reference value);
  void assign(const std::initializer_list<T>& ilist);
  template <typename InputItr>
  void assign(InputItr first, InputItr last);

  iterator erase(iterator first, iterator last);
  iterator erase(const_iterator first, const_iterator last);

  iterator erase(const_iterator pos);
  iterator erase(iterator pos);

  // [V] Element access
  const_reference back() const;
  const_reference front() const;
  reference back();
  reference front();
  const_reference operator[](size_type idx) const {}
  reference operator[](size_type idx) {}
  const_reference at(size_type) const;
  reference at(size_type);
  pointer data();
  const_reference data() const;

  // [VII] Friend functions.
  friend std::ostream& operator<<(std::ostream& os, const vector<T>& vec) {
    // O que eu quero imprimir???
    os << "{ ";
    for (auto i{ 0U }; i < vec.m_capacity; ++i) {
      if (i == vec.m_end) {
        os << "| ";
      }
      os << vec.m_storage[i] << " ";
    }
    os << "}, m_end=" << vec.m_end << ", m_capacity=" << vec.m_capacity;
    return os;
  }

  friend void swap(vector<T>& first, vector<T>& second) noexcept {
    // enable ADL
    using std::swap;

    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_storage, second.m_storage);
  }

private:
  [[nodiscard]] bool full() const;

  size_type m_end;       //!< The list's current size.
  size_type m_capacity;  //!< The list's storage capacity.
  T* m_storage;          //!< The list's data storage area.
};

// [VI] Operators
template <typename T>
bool operator==(const vector<T>&, const vector<T>&);
template <typename T>
bool operator!=(const vector<T>&, const vector<T>&);

};  // namespace sc.

#endif
