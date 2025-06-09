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
public:  //!< The size type.
  using size_type = unsigned long;
  using value_type = T;              //!< The value type.
  using pointer = value_type*;       //!< Pointer to a value in the containe r.
  using reference = value_type&;     //!< Reference to a value in the container.
  using const_reference = const T&;  //!< Const ref to a value in the container.

  //!< The iterator, instantiated from a template class.
  class iterator {
  public:
    using value_type = T;
    using reference = T&;
    using size_type = size_t;
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;

  private:
    pointer my_pointer;

  public:
    /**
     * @brief Constructs an iterator from a raw pointer.
     * @param p Pointer to the element to initialize the iterator with.
     */
    iterator(pointer p) : my_pointer(p) {}

    /**
     * @brief Copy constructor.
     *
     * Creates a new iterator that points to the same element as the given iterator.
     *
     *
     * @param copy_iterator Iterator to copy from.
     */
    iterator(const iterator& copy_iterator) : my_pointer(copy_iterator.my_pointer) {}

    /**
     * @brief Assignment operator.
     *
     * Assigns the value of another iterator to this iterator.
     *
     * @param it Iterator to assign from.
     * @return Reference to this iterator.
     */
    iterator& operator=(const iterator& it) {
      if (this != &it) {
        my_pointer = it.my_pointer;
      }
      return *this;
    }

    /**
     * @brief Dereference operator.
     *
     * Provides access to the element pointed to by the iterator.
     *
     * @return Reference to the element.
     */
    reference operator*() { return *my_pointer; }

    /**
     * @brief Prefix increment operator.
     *
     * Advances the iterator to the next element and returns a reference to it.
     *
     * @return Reference to the incremented iterator.
     */
    iterator& operator++() {
      ++my_pointer;
      return *this;
    }

    /**
     * @brief Postfix increment operator.
     *
     * Returns a copy of the iterator before advancing to the next element.
     *
     * @return Copy of the iterator before increment.
     */
    iterator operator++(int) {
      iterator temp_iterator = *this;
      ++(*this);
      return temp_iterator;
    }

    /**
     * @brief Prefix decrement operator.
     *
     * Moves the iterator to the previous element and returns a reference to it.
     *
     * @return Reference to the decremented iterator.
     */
    iterator& operator--() {
      --my_pointer;
      return *this;
    }

    /**
     * @brief Postfix decrement operator.
     *
     * Returns a copy of the iterator before moving to the previous element.
     *
     * @return Copy of the iterator before decrement.
     */
    iterator operator--(int) {
      iterator temp_iterator = *this;
      --(*this);
      return temp_iterator;
    }

    /**
     * @brief Adds an offset to an iterator (n + it).
     *
     * Returns a new iterator advanced by @p n positions from the given iterator.
     *
     * @param n Number of positions to advance.
     * @param it Iterator to advance.
     *
     * @return A new iterator pointing to the resulting position.
     */
    friend iterator operator+(int n, iterator it) { return iterator(n + it.my_pointer); }

    /**
     * @brief Adds an offset to an iterator (it + n).
     *
     * Returns a new iterator advanced by @p n positions from the given iterator.
     *
     * @param it Iterator to advance.
     * @param n Number of positions to advance.
     *
     * @return A new iterator pointing to the resulting position.
     */
    friend iterator operator+(iterator it, int n) { return iterator(it.my_pointer + n); }

    /**
     * @brief Subtracts an offset from an iterator (it - n).
     *
     * Returns a new iterator moved back by @p n positions from the given iterator.
     *
     * @param it Iterator to move.
     * @param n Number of positions to move back.
     * @return A new iterator pointing to the resulting position.
     */
    friend iterator operator-(iterator it, int n) { return iterator(it.my_pointer - n); }

    /**
     * @brief Computes the distance between two iterators.
     *
     * Returns the number of elements between this iterator and @p it2.
     *
     * @param it2 The iterator to subtract from this iterator.
     * @return The difference in positions (this - it2).
     */
    difference_type operator-(const iterator it2) const { return my_pointer - it2.my_pointer; };

    /**
     * @brief Advances the iterator by @p n positions.
     *
     * Modifies the current iterator to point @p n elements ahead.
     *
     * @param n Number of positions to advance.
     * @return Reference to the updated iterator.
     */
    iterator& operator+=(int n) {
      my_pointer += n;
      return *this;
    }

    /**
     * @brief Moves the iterator back by @p n positions.
     *
     * Modifies the current iterator to point @p n elements before.
     *
     * @param n Number of positions to move back.
     * @return Reference to the updated iterator.
     */
    iterator& operator-=(int n) {
      my_pointer -= n;
      return *this;
    }

    /**
     * @brief Checks if this iterator is less than another.
     *
     * @param it Iterator to compare with.
     * @return true if this iterator is before @p it.
     */
    bool operator<(const iterator& it) { return my_pointer < it.my_pointer; }

    /**
     * @brief Checks if this iterator is greater than another.
     *
     * @param it Iterator to compare with.
     * @return true if this iterator is after @p it.
     */
    bool operator>(const iterator& it) { return my_pointer > it.my_pointer; }

    /**
     * @brief Checks if this iterator is less than or equal to another.
     *
     * @param it Iterator to compare with.
     * @return true if this iterator is before or at the same position as @p it.
     */
    bool operator<=(const iterator& it) { return my_pointer <= it.my_pointer; }

    /**
     * @brief Checks if this iterator is greater than or equal to another.
     *
     * @param it Iterator to compare with.
     * @return true if this iterator is after or at the same position as @p it.
     */
    bool operator>=(const iterator& it) { return my_pointer >= it.my_pointer; }

    /**
     * @brief Checks if two iterators are equal.
     *
     * @param it Iterator to compare with.
     * @return true if both iterators point to the same element.
     */
    bool operator==(const iterator& it) { return my_pointer == it.my_pointer; }

    /**
     * @brief Checks if two iterators are not equal.
     *
     * @param it Iterator to compare with.
     * @return true if the iterators point to different elements.
     */
    bool operator!=(const iterator& it) { return my_pointer != it.my_pointer; }
  };

  //!< The const_iterator, instantiated from a template class.
  class const_iterator {
  public:
    using value_type = T;
    using const_reference = const T&;
    using size_type = size_t;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::random_access_iterator_tag;
    using pointer = T*;

  private:
    pointer my_pointer;

  public:
    /**
     * @brief Constructs a const_iterator from a raw pointer.
     *
     * Initializes the const_iterator to point to the specified element.
     *
     * @param p Pointer to the element to initialize the iterator with.
     */
    const_iterator(pointer p) : my_pointer(p) {}

    /**
     * @brief Copy constructor.
     *
     * Creates a new const_iterator that points to the same element as another const_iterator.
     *
     * @param copy_iterator const_iterator to copy from.
     */
    const_iterator(const const_iterator& copy_iterator) : my_pointer(copy_iterator.my_pointer) {}

    /**
     * @brief Assignment operator.
     *
     * Assigns the value of another const_iterator to this one.

     *
     * @param it const_iterator to assign from.
     * @return Reference to this const_iterator.
     */
    const_iterator& operator=(const const_iterator& it) {
      if (this != &it) {
        my_pointer = it.my_pointer;
      }
      return *this;
    }

    /**
     * @brief Dereference operator.
     *
     * Provides read-only access to the element pointed to by the iterator.
     *
     * @return Constant reference to the element.
     */
    const reference operator*() const { return *my_pointer; }

    /**
     * @brief Arrow operator.
     *
     * Provides read-only access to the member of the element pointed to by the iterator.
     *
     * @return Constant reference to the element.
     */
    const reference operator->() const { return *my_pointer; }

    /**
     * @brief Pre-increment operator.
     *
     * Advances the iterator to the next element.
     * @return Reference to the incremented iterator.
     */
    const_iterator& operator++() {
      ++my_pointer;
      return *this;
    }

    /**
     * @brief Post-increment operator.
     *
     * Advances the iterator to the next element, returning the original state.
     * @return Copy of the iterator before incrementing.
     */
    const_iterator operator++(int) {
      const_iterator temp_iterator = *this;
      ++(*this);
      return temp_iterator;
    }

    /**
     * @brief Pre-decrement operator.
     *
     * Moves the iterator to the previous element.
     * @return Reference to the decremented iterator.
     */
    const_iterator& operator--() {
      --my_pointer;
      return *this;
    }

    /**
     * @brief Post-decrement operator.
     *
     * Moves the iterator to the previous element, returning the original state.
     * @return Copy of the iterator before decrementing.
     */
    const_iterator operator--(int) {
      const_iterator temp_iterator = *this;
      --(*this);
      return temp_iterator;
    }

    /**
     * @brief Advances the iterator by a given number of positions.
     *
     * @param n Number of positions to move forward.
     * @return Reference to the updated iterator.
     */
    const_iterator& operator+=(int n) {
      my_pointer += n;
      return *this;
    }

    /**
     * @brief Moves the iterator backward by a given number of positions.
     *
     * @param n Number of positions to move backward.
     * @return Reference to the updated iterator.
     */
    const_iterator& operator-=(int n) {
      my_pointer -= n;
      return *this;
    }

    /**
     * @brief Checks if this iterator is before another.
     *
     * @param it Iterator to compare with.
     * @return true if this iterator is before the other, false otherwise.
     */
    bool operator<(const const_iterator& it) const { return my_pointer < it.my_pointer; }

    /**
     * @brief Checks if this iterator is after another.
     *
     * @param it Iterator to compare with.
     * @return true if this iterator is after the other, false otherwise.
     */
    bool operator>(const const_iterator& it) const { return my_pointer > it.my_pointer; }

    /**
     * @brief Checks if this iterator is before or equal to another.
     *
     * @param it Iterator to compare with.
     * @return true if this iterator is before or equal to the other, false otherwise.
     */
    bool operator<=(const const_iterator& it) const { return my_pointer <= it.my_pointer; }

    /**
     * @brief Checks if this iterator is after or equal to another.
     *
     * @param it Iterator to compare with.
     * @return true if this iterator is after or equal to the other, false otherwise.
     */
    bool operator>=(const const_iterator& it) const { return my_pointer >= it.my_pointer; }

    /**
     * @brief Checks if two iterators are equal.
     *
     * @param it Iterator to compare with.
     * @return true if both iterators point to the same element, false otherwise.
     */
    bool operator==(const const_iterator& it) const { return my_pointer == it.my_pointer; }

    /**
     * @brief Checks if two iterators are not equal.
     *
     * @param it Iterator to compare with.
     * @return true if the iterators point to different elements, false otherwise.
     */
    bool operator!=(const const_iterator& it) const { return my_pointer != it.my_pointer; }
  };

  //=== [I] SPECIAL MEMBERS (6 OF THEM)
  /**
   * @brief Constructs a vector with a specified capacity.
   *
   * Initializes the internal storage with a capacity equal to the size_type parameter.
   * The vector is considered full upon construction (m_end = cp).
   *
   * @param cp The initial capacity of the vector.
   */
  explicit vector(size_type cp = 0) : m_end{ cp }, m_capacity{ cp }, m_storage{ new T[cp] } {}

  /**
   * @brief Destructor for the vector.
   *
   * Releases the dynamically allocated memory. If elements are pointers, pointed-to objects are not
   * deleted.
   */
  virtual ~vector() {
    // Investigar: "Note, that if the elements are pointers, the pointed-to objects are not
    // destroyed."
    delete[] m_storage;
  }

  /**
   * @brief Copy constructor.
   *
   * Creates a deep copy of another vector, including its capacity and elements.
   *
   * @param other The vector to copy from.
   */
  vector(const vector<T>& other) {
    m_storage = new T[other.m_capacity];
    m_capacity = other.m_capacity;
    m_end = other.m_end;

    std::copy(other.m_storage, other.m_storage + other.m_end, this->m_storage);
  }

  /**
   * @brief Constructs a vector from an initializer list.
   *
   * Allocates storage and copies elements from the initializer list.
   *
   * @param il The initializer list to construct from.
   */
  vector(const std::initializer_list<T>& il) {
    m_storage = new T[il.size()];
    m_capacity = il.size();
    m_end = il.size();

    std::copy(il.begin(), il.end(), this->m_storage);
  }

  /**
   * @brief Constructs a vector from a range defined by input iterators.
   *
   * Allocates enough memory to store all elements in the range [first, last).
   *
   * @tparam InputItr Input iterator type.
   * @param first Iterator pointing to the beginning of the range.
   * @param last Iterator pointing to the end of the range.
   */
  template <typename InputItr>
  vector(InputItr first, InputItr last) {
    m_end = std::distance(first, last);
    m_capacity = m_end;
    m_storage = new T[m_capacity];

    std::copy(first, last, m_storage);
  }

  /**
   * @brief assignment operator.
   *
   * Deletes the existing contents and copies elements and capacity from another vector.
   *
   * @param other const reference to the vector to assign from.
   * @return Reference to this vector.
   */
  vector& operator=(const vector& other) {
    /// Delete old data
    delete[] m_storage;

    m_storage = new T[other.m_capacity];
    m_capacity = other.m_capacity;
    m_end = other.m_end;

    std::copy(other.m_storage, other.m_storage + other.m_end, this->m_storage);

    return *this;
  }

  /**
   * @brief Assignment operator from an initializer list.
   *
   * Deletes current storage and replaces contents with values from the initializer list.
   *
   * @param ilist The initializer list to assign from.
   * @return Reference to this vector.
   */
  vector& operator=(std::initializer_list<T> ilist) {
    /// Delete old data
    delete[] m_storage;

    m_storage = new T[ilist.size()];
    m_capacity = ilist.size();
    m_end = ilist.size();

    std::copy(ilist.begin(), ilist.end(), this->m_storage);

    return *this;
  }

  //=== [II] ITERATORS
  /**
   * @brief Returns an iterator to the beginning of the vector.
   *
   * @return Iterator pointing to the first element.
   */
  iterator begin() { return iterator(m_storage); }

  /**
   * @brief Returns an iterator to the end of the vector.
   *
   * @return Iterator pointing to the last element.
   */
  iterator end() { return iterator(m_storage + m_end); }

  /**
   * @brief Returns an const_iterator to the beginning of the vector.
   *
   * @return Const_iterator pointing to the first element.
   */
  const_iterator cbegin() const { return const_iterator(m_storage); }

  /**
   * @brief Returns an const_iterator to the end of the vector.
   *
   * @return Const_iterator pointing to the last element.
   */
  const_iterator cend() const { return const_iterator(m_storage + m_end); }

  // [III] Capacity
  /**
   * @brief Returns the number of valid elements in the vector.
   *
   * @return Current logical size of the vector.
   */
  [[nodiscard]] size_type size() const { return m_end; }

  /**
   * @brief Returns the total capacity of the vector.
   *
   * @return Capacity of the allocated memory.
   */
  [[nodiscard]] size_type capacity() const { return m_capacity; }
  [[nodiscard]] bool empty() const { return m_end == 0; }

  // [IV] Modifiers
  /**
   * @brief Clears all elements from the vector but retains the allocated capacity.
   */
  void clear() {
    for (size_t i{ 0 }; i < m_end; ++i) {
      m_storage[i].~T();
    }

    m_end = 0;
  };

  /**
   * Adds a new element at the end of the vector and automatically resizes the storage if needed.
   *
   * @param value The value to be inserted.
   */
  void push_back(const_reference n) {

    if (m_end == m_capacity) {
      if (m_capacity == 0) {
        m_capacity = 1;
      }

      m_capacity = 2 * m_capacity;
      pointer new_m_storage = new T[m_capacity];

      if (m_storage != nullptr) {
        std::copy(m_storage, m_storage + m_end, new_m_storage);

        delete[] m_storage;
      }
      m_storage = new_m_storage;
    }

    m_storage[m_end++] = n;
  };

  /**
   * Removes the last element in the vector and doesn't change the allocated capacity.
   *
   * @throws std::underflow_error If the vector is empty.
   */
  void pop_back() {
    if (m_end > 0) {
      m_storage[--m_end].~T();
    }
  };
  void pop_front();
  void push_front(const_reference);

  /**
   * Inserts a single value at the specified iterator position. Shifts elements to the right to make
   * space and resizes the internal storage if necessary.
   *
   * @param pos Iterator pointing to the insertion position.
   * @param value Const_reference to the value to insert.
   * @return Iterator pointing to the inserted element.
   */
  iterator insert(iterator pos, const_reference value) {
    size_type idx = pos - begin();

    size_type new_capacity = m_capacity == 0 ? 1 : m_capacity * 2;

    if (m_end + 1 > m_capacity || idx >= m_capacity) {
      if (idx + 1 > new_capacity) {
        new_capacity = idx + 1;
      }

      if (m_end + 1 > new_capacity) {
        new_capacity = m_end + 1;
      }

      reserve(new_capacity);
    }

    if (idx < m_end) {
      std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + 1);
      m_end++;
    } else {
      std::fill(m_storage + m_end, m_storage + idx, T{});
      m_end = idx + 1;
    }

    m_storage[idx] = value;

    return iterator(m_storage + idx);
  }

  /**
   * Inserts a single value at the specified const iterator position. Shifts elements to the right
   * to make space and resizes the internal storage if necessary.
   *
   * @param pos Const_iterator pointing to the insertion position.
   * @param value Const_reference to the value to insert.
   * @return Iterator pointing to the inserted element.
   */
  iterator insert(const_iterator pos, const_reference value) {
    size_type idx = pos - begin();

    size_type new_capacity = m_capacity == 0 ? 1 : m_capacity * 2;

    if (m_end + 1 > m_capacity || idx >= m_capacity) {
      if (idx + 1 > new_capacity) {
        new_capacity = idx + 1;
      }

      if (m_end + 1 > new_capacity) {
        new_capacity = m_end + 1;
      }

      reserve(new_capacity);
    }

    if (idx < m_end) {
      std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + 1);
      m_end++;
    } else {
      std::fill(m_storage + m_end, m_storage + idx, T{});
      m_end = idx + 1;
    }

    m_storage[idx] = value;

    return iterator(m_storage + idx);
  }

  /**
   * @brief Inserts a range of values into the vector at the given iterator position.
   *
   * Shifts existing elements to the right to accommodate the range and resizes if needed.
   *
   * @tparam InputItr Input iterator type.
   * @param pos Iterator pointing to the insertion position.
   * @param first Iterator to the first element in the range.
   * @param last Iterator to one past the last element in the range.
   * @return Iterator pointing to the first of the newly inserted elements.
   */
  template <typename InputItr>
  iterator insert(iterator pos, InputItr first, InputItr last) {
    size_type idx = pos - begin();
    size_type range_size = std::distance(first, last);

    size_type required_capacity = m_end + range_size;

    if (required_capacity > m_capacity) {
      size_type new_capacity = m_capacity == 0 ? range_size : m_capacity * 2;

      if (required_capacity > new_capacity) {
        new_capacity = required_capacity;
      }

      reserve(new_capacity);
    }

    std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + range_size);

    std::copy(first, last, m_storage + idx);

    m_end += range_size;

    return iterator(m_storage + idx);
  }

  /**
   * @brief Inserts a range of values into the vector at the given const iterator position.
   *
   * Shifts existing elements to the right to accommodate the range and resizes if needed.
   *
   * @tparam InputItr Input iterator type.
   * @param pos Const_iterator pointing to the insertion position.
   * @param first Iterator to the first element in the range.
   * @param last Iterator to one past the last element in the range.
   * @return Iterator pointing to the first of the newly inserted elements.
   */
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last) {
    size_type idx = pos - begin();
    size_type range_size = std::distance(first, last);

    size_type required_capacity = m_end + range_size;

    if (required_capacity > m_capacity) {
      size_type new_capacity = m_capacity == 0 ? range_size : m_capacity * 2;

      if (required_capacity > new_capacity) {
        new_capacity = required_capacity;
      }

      reserve(new_capacity);
    }

    std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + range_size);

    std::copy(first, last, m_storage + idx);

    m_end += range_size;

    return iterator(m_storage + idx);
  }

  /**
   * @brief Inserts elements from an initializer list at the specified iterator position.
   *
   * Shifts existing elements to the right to make space and resizes the storage if necessary.
   *
   * @param pos Iterator pointing to the insertion position.
   * @param ilist Initializer list containing elements to insert.
   * @return Iterator pointing to the first of the inserted elements.
   */
  iterator insert(iterator pos, const std::initializer_list<value_type>& ilist) {
    size_type idx = pos - begin();
    size_type list_size = ilist.size();

    size_type required_capacity = m_end + list_size;

    if (required_capacity > m_capacity) {
      size_type new_capacity = m_capacity == 0 ? list_size : m_capacity * 2;

      if (required_capacity > new_capacity) {
        new_capacity = required_capacity;
      }

      reserve(new_capacity);
    }

    std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + list_size);

    std::copy(ilist.begin(), ilist.end(), m_storage + idx);

    m_end += list_size;

    return iterator(m_storage + idx);
  }

  /**
   * @brief Inserts elements from an initializer list at the specified const iterator position.
   *
   * Shifts existing elements to the right to make space and resizes the storage if necessary.
   *
   * @param pos Const_iterator pointing to the insertion position.
   * @param ilist Initializer list containing elements to insert.
   * @return Iterator pointing to the first of the inserted elements.
   */
  iterator insert(const_iterator pos, const std::initializer_list<value_type>& ilist) {
    size_type idx = pos - begin();
    size_type list_size = ilist.size();

    size_type required_capacity = m_end + list_size;

    if (required_capacity > m_capacity) {
      size_type new_capacity = m_capacity == 0 ? list_size : m_capacity * 2;

      if (required_capacity > new_capacity) {
        new_capacity = required_capacity;
      }

      reserve(new_capacity);
    }

    std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + list_size);

    std::copy(ilist.begin(), ilist.end(), m_storage + idx);

    m_end += list_size;

    return iterator(m_storage + idx);
  }

  /**
   * Increases the capacity of the vector by copying the existing elements to a new storage with
   * larger capacity.
   *
   * @param new_capacity Desired new capacity.
   */
  void reserve(size_type n) {
    if (n > m_capacity) {

      m_capacity = n;
      pointer new_m_storage = new T[m_capacity];

      if (m_storage != nullptr) {
        std::copy(m_storage, m_storage + m_end, new_m_storage);

        delete[] m_storage;
      }
      m_storage = new_m_storage;
    }
  };

  /**
   * @brief Reduces the capacity of the vector to fit its size.
   *
   * Deallocates unused memory by reallocating only the space needed for current elements.
   */
  void shrink_to_fit() {
    if (m_capacity > m_end) {
      m_capacity = m_end;
      pointer new_m_storage = new T[m_capacity];

      if (m_storage != nullptr) {
        std::copy(m_storage, m_storage + m_end, new_m_storage);

        delete[] m_storage;
      }
      m_storage = new_m_storage;
    }
  };

  /**
   * @brief Replaces the contents of the vector with count copies of value and resizes the storage
   * if needed.
   *
   * @param count Number of elements to assign.
   * @param value Value to assign to each element.
   */
  void assign(size_type count, const_reference value) {
    m_end = count;

    if (count > m_capacity) {
      m_capacity = 2 * count;
      pointer new_m_storage = new T[m_capacity];  // alocamos memória

      std::fill(new_m_storage, new_m_storage + m_end, value);

      delete[] m_storage;  // deletamos a memoria antiga
      m_storage = new_m_storage;
    } else {
      std::fill(m_storage, m_storage + m_end, value);
    }
  };

  /**
   * @brief Replaces the contents of the vector with elements from an initializer list and resizes
   * the storage if needed.
   *
   * @param ilist The initializer list of values to assign.
   */
  void assign(const std::initializer_list<T>& ilist) {
    m_end = ilist.size();

    if (m_capacity > m_end) {
      std::copy(ilist.begin(), ilist.end(), m_storage);
    } else {
      m_capacity = 2 * m_end;
      pointer new_m_storage = new T[m_capacity];  // alocamos memória

      std::copy(ilist.begin(), ilist.end(), new_m_storage);

      if (m_storage != nullptr) {
        delete[] m_storage;
      }

      m_storage = new_m_storage;
    }
  }

  /**
   * @brief Replaces the contents of the vector with elements in the specified range and resizes the
   * storage if needed.
   *
   * @tparam InputItr Input iterator type.
   * @param first Iterator to the first element in the range.
   * @param last Iterator to one past the last element in the range.
   */
  template <typename InputItr>
  void assign(InputItr first, InputItr last) {
    m_end = std::distance(first, last);
    if (m_capacity > m_end) {

      std::copy(first, last, m_storage);

    } else {
      m_capacity = 2 * m_end;
      pointer new_m_storage = new T[m_capacity];

      std::copy(first, last, new_m_storage);

      if (m_storage != nullptr) {
        delete[] m_storage;
      }
      m_storage = new_m_storage;
    }
  }

  /**
   * @brief Erases a range of elements from the vector.
   *
   * @param first Iterator pointing to the first element to erase.
   * @param last Iterator pointing to one past the last element to erase.
   * @return Iterator pointing to the position of the first erased element.
   *
   * @throws std::out_of_range if the range is invalid.
   */
  iterator erase(iterator first, iterator last) {
    size_type start = first - begin();
    size_type end = last - begin();

    if (start >= m_end || end > m_end || start > end) {
      throw std::out_of_range("");
    }

    std::copy(m_storage + end, m_storage + m_end, m_storage + start);

    size_type range_size = end - start;

    for (size_type i = m_end - range_size; i < m_end; ++i) {
      std::destroy_at(m_storage + i);
    }

    m_end -= range_size;

    return iterator(m_storage + start);
  }

  /**
   * @brief Erases a range of elements from the vector using const iterators.
   *
   * @param first Const_iterator pointing to the first element to erase.
   * @param last Const_iterator pointing to one past the last element to erase.
   * @return Iterator pointing to the position of the first erased element.
   *
   * @throws std::out_of_range if the range is invalid.
   */
  iterator erase(const_iterator first, const_iterator last) {
    size_type start = first - begin();
    size_type end = last - begin();

    if (start >= m_end || end > m_end || start > end) {
      throw std::out_of_range("");
    }

    std::copy(m_storage + end, m_storage + m_end, m_storage + start);

    size_type range_size = end - start;

    for (size_type i = m_end - range_size; i < m_end; ++i) {
      std::destroy_at(m_storage + i);
    }

    m_end -= range_size;

    return iterator(m_storage + start);
  }

  /**
   * @brief Erases a single element from the vector using a const_iterator.
   *
   * @param pos Const_iterator to the element to erase.
   * @return Iterator pointing to the element following the erased one.
   */
  iterator erase(const_iterator pos) {
    size_type idx = pos - begin();

    std::copy(m_storage + idx + 1, m_storage + m_end, m_storage + idx);

    std::destroy_at(m_storage + m_end - 1);
    --m_end;

    return iterator(m_storage + idx);
  }

  /**
   * @brief Erases a single element from the vector.
   *
   * @param pos Iterator to the element to erase.
   * @return Iterator pointing to the element following the erased one.
   */
  iterator erase(iterator pos) {
    size_type idx = pos - begin();

    std::copy(m_storage + idx + 1, m_storage + m_end, m_storage + idx);

    std::destroy_at(m_storage + m_end - 1);
    --m_end;

    return iterator(m_storage + idx);
  }

  // [V] Element access
  /**
   * @brief Returns a const_reference to the last element in the vector.
   *
   * @return Const_reference to the last element.
   */
  const_reference back() const {
    auto temp = m_end;
    return m_storage[--temp];
  };

  /**
   * @brief Returns a const_reference to the first element in the vector.
   *
   * @return Const_reference to the first element.
   */
  const_reference front() const { return m_storage[0]; };

  /**
   * @brief Returns a reference to the last element in the vector.
   *
   * @return Reference to the last element.
   */
  reference back() {
    auto temp = m_end;
    return m_storage[--temp];
  };

  /**
   * @brief Returns a reference to the first element in the vector.
   *
   * @return Reference to the first element.
   */
  reference front() { return m_storage[0]; };

  /**
   * @brief Provides read-only access to the element at the specified index.
   *
   * @param idx Index of the element.
   * @return Const_reference to the element.
   */
  const_reference operator[](size_type idx) const { return m_storage[idx]; }

  /**
   * @brief Provides access to the element at the specified index.
   *
   * @param idx Index of the element.
   * @return Reference to the element.
   */
  reference operator[](size_type idx) { return m_storage[idx]; }

  /**
   * @brief Provides read-only access to the element at the specified index with bounds checking.
   *
   * @param n Index of the element.
   * @return Const_reference to the element.
   *
   * @throws std::out_of_range if the index is out of bounds.
   */

  const_reference at(size_type n) const {
    if (n >= m_end) {
      throw std::out_of_range("");
    }
    return m_storage[n];
  };

  /**
   * @brief Provides access to the element at the specified index with bounds checking.
   *
   * @param n Index of the element.
   * @return Reference to the element.
   *
   * @throws std::out_of_range if the index is out of bounds.
   */
  reference at(size_type n) {
    if (n >= m_end) {
      throw std::out_of_range("");
    }

    return m_storage[n];
  };

  pointer data();
  const_reference data() const;

  // [VII] Friend functions.

  /**
   * @brief Outputs the contents of the vector to an output stream.
   *
   * Displays all elements in the vector up to its capacity, marking the logical end
   * with a pipe symbol ('|'). Also displays m_end and m_capacity.
   *
   * @param os Output stream.
   * @param vec The vector to be printed.
   * @return std::ostream& The output stream with vector contents.
   */
  friend std::ostream& operator<<(std::ostream& os, const vector<T>& vec) {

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

  /**
   * @brief Swaps the contents of two vectors.
   *
   * Swaps each internal member (end, capacity, and storage pointer) between the two vectors.
   *
   * @param first First vector to swap.
   * @param second Second vector to swap.
   */
  friend void swap(vector<T>& first, vector<T>& second) noexcept {
    // enable ADL
    using std::swap;

    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_storage, second.m_storage);
  }

private:
  /**
   * @brief Checks if the vector is full.
   *
   * @return true If the number of elements equals the capacity and false otherwise.
   */
  [[nodiscard]] bool full() const { return m_capacity == m_end; }

  size_type m_end;       //!< The list's current size.
  size_type m_capacity;  //!< The list's storage capacity.
  T* m_storage;          //!< The list's data storage area.
};

// [VI] Operators

/**
 * @brief Checks if two vectors are equal.
 *
 * Compares the size and elements of two vectors for equality.
 *
 * @tparam T Type of the elements.
 * @param vec1 First vector to compare.
 * @param vec2 Second vector to compare.
 * @return true If both vectors have the same elements in the same order or false otherwise.
 */
template <typename T>
bool operator==(const vector<T>& vec1, const vector<T>& vec2) {
  if (vec1.size() != vec2.size()) {
    return false;
  }

  for (size_t i{ 0u }; i < vec1.size(); ++i) {
    if (vec1[i] != vec2[i]) {
      return false;
    }
  }

  return true;
}

/**
 * @brief Checks if two vectors are not equal.
 *
 * Compares the size and elements of two vectors for inequality.
 *
 * @tparam T Type of the elements.
 * @param vec1 First vector to compare.
 * @param vec2 Second vector to compare.
 * @return true if the vectors differ in size or elements or false if both vectors are identical.
 */
template <typename T>
bool operator!=(const vector<T>& vec1, const vector<T>& vec2) {
  if (vec1.size() != vec2.size()) {
    return true;
  }

  for (size_t i{ 0u }; i < vec1.size(); ++i) {
    if (vec1[i] != vec2[i]) {
      return true;
    }
  }

  return false;
};

};  // namespace sc.

#endif  // VECTOR_HPP_