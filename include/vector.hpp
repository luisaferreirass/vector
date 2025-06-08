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
    iterator(pointer ponteiro) : my_pointer(ponteiro) {}
    iterator(const iterator& copy_iterator) : my_pointer(copy_iterator.my_pointer) {}

    iterator& operator=(const iterator& it) {
      if (this != &it) {
        my_pointer = it.my_pointer;
      }
      return *this;
    }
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

    friend iterator operator-(iterator it, int n) { return iterator(it.my_pointer - n); }

    difference_type operator-(const iterator it2) const { return my_pointer - it2.my_pointer; };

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
    const_iterator(pointer ponteiro) : my_pointer(ponteiro) {}

  private:
    pointer my_pointer;

    const_iterator(pointer ponteiro) : my_pointer(ponteiro) {}
    const_iterator(const const_iterator& copy_iterator) : my_pointer(copy_iterator.my_pointer) {}
    const_iterator& operator=(const const_iterator& it) {
      if (this != &it) {
        my_pointer = it.my_pointer;
      }
      return *this;
    }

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
  explicit vector(size_type cp = 0) : m_end{ cp }, m_capacity{ cp }, m_storage{ new T[cp] } {}
  virtual ~vector() {
    // Investigar: "Note, that if the elements are pointers, the pointed-to objects are not
    // destroyed."
    delete[] m_storage;
  }

  vector(const vector<T>& other) {
    m_storage = new T[other.m_capacity];
    m_capacity = other.m_capacity;
    m_end = other.m_end;

    std::copy(other.m_storage, other.m_storage + other.m_end, this->m_storage);
  }

  vector(const std::initializer_list<T>& il) {
    m_storage = new T[il.size()];
    m_capacity = il.size();
    m_end = il.size();

    std::copy(il.begin(), il.end(), this->m_storage);
  }

  template <typename InputItr>
  vector(InputItr first, InputItr last) {
    m_end = std::distance(first, last);
    m_capacity = m_end;
    m_storage = new T[m_capacity];

    std::copy(first, last, m_storage);
  }

  vector& operator=(const vector& other) {
    /// Delete old data
    delete[] m_storage;

    m_storage = new T[other.m_capacity];
    m_capacity = other.m_capacity;
    m_end = other.m_end;

    std::copy(other.m_storage, other.m_storage + other.m_end, this->m_storage);

    return *this;
  }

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
  iterator begin() { return iterator(m_storage); }
  iterator end() { return iterator(m_storage + m_end); }
  const_iterator cbegin() const { return const_iterator(m_storage); }
  const_iterator cend() const { return const_iterator(m_storage + m_end); }

  // [III] Capacity
  [[nodiscard]] size_type size() const { return m_end; }
  [[nodiscard]] size_type capacity() const { return m_capacity; }
  [[nodiscard]] bool empty() const { return m_end == 0; }

  // [IV] Modifiers
  void clear() {
    for (size_t i{ 0 }; i < m_end; ++i) {
      m_storage[i].~T();
    }

    m_end = 0;
  };

  void push_back(const_reference n) {

    if (m_end == m_capacity) {
      if (m_capacity == 0) {
        m_capacity = 1;
      }

      m_capacity = 2 * m_capacity;                // dobramos a capacidade
      pointer new_m_storage = new T[m_capacity];  // alocamos memória

      if (m_storage != nullptr) {
        std::copy(m_storage, m_storage + m_end, new_m_storage);  // copiamos na nova memória

        delete[] m_storage;  // deletamos a memoria antiga
      }
      m_storage = new_m_storage;  // reatribuimos
    }

    m_storage[m_end++] = n;
  };

  void pop_back() {
    if (m_end > 0) {
      m_storage[--m_end].~T();
    }

    // o delete quando for liberar a memória do array inteiro
    // o delete chama o destrutor de cada objeto do vector
    // delete[] espera que o ponteiro passado seja exatamente o mesmo que retornou new[], ou seja, o
    // ponteiro para o início do array.
  };
  void pop_front();
  void push_front(const_reference);

  iterator insert(iterator pos, const_reference value) {
    size_type idx = pos - begin();

    size_type new_capacity = m_capacity == 0 ? 1 : m_capacity * 2;

    // Garante que haja espaço suficiente para o insert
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
      m_end++;  // Don't forget to update the array's count.
    } else {
      std::fill(m_storage + m_end, m_storage + idx, T{});
      m_end = idx + 1;
    }

    m_storage[idx] = value;

    return iterator(m_storage + idx);
  }

  iterator insert(const_iterator pos, const_reference value) {
    size_type idx = pos - begin();

    size_type new_capacity = m_capacity == 0 ? 1 : m_capacity * 2;

    // Garante que haja espaço suficiente para o insert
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
      m_end++;  // Don't forget to update the array's count.
    } else {
      std::fill(m_storage + m_end, m_storage + idx, T{});
      m_end = idx + 1;
    }

    m_storage[idx] = value;

    return iterator(m_storage + idx);
  }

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

    // Move os elementos
    std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + range_size);

    // Copia os novos elementos
    std::copy(first, last, m_storage + idx);

    m_end += range_size;

    return iterator(m_storage + idx);
  }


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

    // Move os elementos
    std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + range_size);

    // Copia os novos elementos
    std::copy(first, last, m_storage + idx);

    m_end += range_size;

    return iterator(m_storage + idx);
  }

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

    // Move os elementos
    std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + list_size);

    // Copia os novos elementos
    std::copy(ilist.begin(), ilist.end(), m_storage + idx);

    m_end += list_size;

    return iterator(m_storage + idx);
  }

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

    // Move os elementos
    std::copy_backward(m_storage + idx, m_storage + m_end, m_storage + m_end + list_size);

    // Copia os novos elementos
    std::copy(ilist.begin(), ilist.end(), m_storage + idx);

    m_end += list_size;

    return iterator(m_storage + idx);
  }

  void reserve(size_type n) {
    if (n > m_capacity) {

      m_capacity = n;
      pointer new_m_storage = new T[m_capacity];  // alocamos memória

      if (m_storage != nullptr) {
        std::copy(m_storage, m_storage + m_end, new_m_storage);  // copiamos na nova memória

        delete[] m_storage;  // deletamos a memoria antiga
      }
      m_storage = new_m_storage;
    }
  };

  // Para termos uma nova capacidade, temos que alocar um array novo
  // copiar os elementos e liberar o antigo

  void shrink_to_fit() {
    if (m_capacity > m_end) {
      m_capacity = m_end;                         // dobramos a capacidade
      pointer new_m_storage = new T[m_capacity];  // alocamos memória

      if (m_storage != nullptr) {
        std::copy(m_storage, m_storage + m_end, new_m_storage);  // copiamos na nova memória

        delete[] m_storage;  // deletamos a memoria antiga
      }
      m_storage = new_m_storage;
    }
  };

  void assign(size_type count, const_reference value) {
    // count é o novo tamanho do array
    // valor para preencher o array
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

  template <typename InputItr>
  void assign(InputItr first, InputItr last) {
    m_end = std::distance(first, last);
    if (m_capacity > m_end) {

      std::copy(first, last, m_storage);

    } else {
      m_capacity = 2 * m_end;
      pointer new_m_storage = new T[m_capacity];  // alocamos memória

      std::copy(first, last, new_m_storage);

      if (m_storage != nullptr) {
        delete[] m_storage;
      }
      m_storage = new_m_storage;
    }
  }

  iterator erase(iterator first, iterator last) {
    size_type start = first - begin();
    size_type end = last - begin();

    if (start >= m_end || end > m_end || start > end) {
      throw std::out_of_range("");
    }

    std::copy(m_storage + end, m_storage + m_end, m_storage + start);

    size_type range_size = end - start;
    
    // Destruir os elementos duplicados no final
    for (size_type i = m_end - range_size; i < m_end; ++i) {
      std::destroy_at(m_storage + i);
    }

    m_end -= range_size;

    return iterator(m_storage + start);
  }

  iterator erase(const_iterator first, const_iterator last) {
    size_type start = first - begin();
    size_type end = last - begin();

    if (start >= m_end || end > m_end || start > end) {
      throw std::out_of_range("");
    }

    std::copy(m_storage + end, m_storage + m_end, m_storage + start);

    size_type range_size = end - start;
    
    // Destruir os elementos duplicados no final
    for (size_type i = m_end - range_size; i < m_end; ++i) {
      std::destroy_at(m_storage + i);
    }

    m_end -= range_size;

    return iterator(m_storage + start);
  }

  iterator erase(const_iterator pos) {
    size_type idx = pos - begin();
    
    // Move os elementos seguintes para preencher o espaço
    std::copy(m_storage + idx + 1, m_storage + m_end, m_storage + idx);
    
    // Destroi o último elemento movido (duplicado)
    std::destroy_at(m_storage + m_end - 1);
    --m_end;
    
    return iterator(m_storage + idx);
  }

  iterator erase(iterator pos) {
    size_type idx = pos - begin();

    // Move os elementos seguintes para preencher o espaço
      std::copy(m_storage + idx + 1, m_storage + m_end, m_storage + idx);

    // Destroi o último elemento movido (duplicado)
    std::destroy_at(m_storage + m_end - 1);
    --m_end;

    return iterator(m_storage + idx);
  }

  // [V] Element access
  const_reference back() const {
    auto temp = m_end;
    return m_storage[--temp];
  };
  const_reference front() const { return m_storage[0]; };
  reference back() {
    auto temp = m_end;
    return m_storage[--temp];
  };
  reference front() { return m_storage[0]; };
  const_reference operator[](size_type idx) const { return m_storage[idx]; }
  reference operator[](size_type idx) { return m_storage[idx]; }
  const_reference at(size_type n) const {
    if (n >= m_end) {
      throw std::out_of_range("");
    }
    return m_storage[n];
  };
  reference at(size_type n) {
    if (n >= m_end) {
      throw std::out_of_range("");
    }

    return m_storage[n];
  };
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
  [[nodiscard]] bool full() const { return m_capacity == m_end; }

  size_type m_end;       //!< The list's current size.
  size_type m_capacity;  //!< The list's storage capacity.
  T* m_storage;          //!< The list's data storage area.
};

// [VI] Operators
template <typename T>
bool operator==(const vector<T>& vec1, const vector<T>& vec2) {
  if (vec1.size() != vec2.size()) {
    return false;
  }

  for(size_t i{0u}; i < vec1.size(); ++i) {
    if (vec1[i] != vec2[i]) {
      return false;
    }
  }

  return true;
}

template <typename T>
bool operator!=(const vector<T>& vec1, const vector<T>& vec2) {
  if (vec1.size() != vec2.size()) {
    return true;
  }

  for(size_t i{0u}; i < vec1.size(); ++i) {
    if (vec1[i] != vec2[i]) {
      return true;
    }
  }

  return false;
};

};  // namespace sc.

#endif // VECTOR_HPP_