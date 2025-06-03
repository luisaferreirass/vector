#include <cstddef>
#include <iostream>
#include <iterator>

class const_iterator {
private:
  const int* my_pointer;

public:
  const_iterator(int* ponteiro) : my_pointer(ponteiro) {}
  using value_type = int;
  using reference = const value_type&;  // ✅ Referência constante!
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::random_access_iterator_tag;

  const int& operator*() const { return *my_pointer; };
  const int* operator->() const { return my_pointer; };

  // pre-incremento (++it)
  const_iterator& operator++() {
    ++my_pointer;
    return *this;
  };  // this retorna um ponteiro para o objeto atual e *this retorna o objeto atual

  // pos-incremento (it++) retorna o valor antes da modificação
  const_iterator operator++(int) {
    const_iterator temp_iterator = *this;
    ++(*this);
    return temp_iterator;
  };

  // pre-decremento (--it)
  const_iterator& operator--() {
    --my_pointer;
    return *this;
  };  // this retorna um ponteiro para o objeto atual e *this retorna o objeto atual

  // pos-decremento (it--) retorna o valor antes da modificação
  const_iterator operator--(int) {
    const_iterator temp_iterator = *this;
    --(*this);
    return temp_iterator;
  };

  const_iterator& operator+=(int n) {
    my_pointer += n;
    return *this;
  };

  const_iterator& operator-=(int n) {
    my_pointer -= n;
    return *this;
  };

  bool operator<(const const_iterator& it) const { return my_pointer < it.my_pointer; };

  bool operator>(const const_iterator& it) const { return my_pointer > it.my_pointer; };

  bool operator<=(const const_iterator& it) const { return my_pointer <= it.my_pointer; };

  bool operator>=(const const_iterator& it) const { return my_pointer >= it.my_pointer; };

  bool operator==(const const_iterator& it) const { return my_pointer == it.my_pointer; };

  bool operator!=(const const_iterator& it) const { return my_pointer != it.my_pointer; };
};

int main() {
  int arr[] = { 10, 20, 30, 40, 50 };
  const_iterator begin(arr);
  const_iterator end(arr + 5);

  std::cout << "Iterando sobre o array:\n";
  for (const_iterator it = begin; it != end; ++it) {
    std::cout << *it << ' ';
  }
  std::cout << "\n";

  std::cout << "\nTestando operadores:\n";
  const_iterator it1(arr);
  const_iterator it2(arr + 2);

  std::cout << "*it1 = " << *it1 << ", *it2 = " << *it2 << '\n';
  std::cout << "it1 == it2? " << (it1 == it2) << '\n';
  std::cout << "it1 < it2? " << (it1 < it2) << '\n';

  ++it1;
  std::cout << "Após ++it1, *it1 = " << *it1 << '\n';

  it1 += 2;
  std::cout << "Após it1 += 2, *it1 = " << *it1 << '\n';

  --it1;
  std::cout << "Após --it1, *it1 = " << *it1 << '\n';

  //  Teste de escrita (descomente para testar)
  // *it1 = 42;  // Deve gerar ERRO de compilação!
  std::cout << "*it1 = " << *it1 << '\n';

  return 0;
}