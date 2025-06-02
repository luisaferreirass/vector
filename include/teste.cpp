#include <cstddef>
#include <iostream>
#include <iterator>

class iterator {
public:
  iterator(int* ponteiro) : my_pointer(ponteiro), value(0), reference_(value) {}
  int value;
  int& reference_;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::random_access_iterator_tag;

  int& operator*() { return *my_pointer; };

  // pre-incremento (++it)
  iterator& operator++() {
    ++my_pointer;
    return *this;
  };  // this retorna um ponteiro para o objeto atual e *this retorna o objeto atual

  // pos-incremento (it++) retorna o valor antes da modificação
  iterator& operator++(int) {
    iterator temp_iterator = *this;
    ++(*this);
    return temp_iterator;
  };

  // pre-decremento (--it)
  iterator& operator--() {
    --my_pointer;
    return *this;
  };  // this retorna um ponteiro para o objeto atual e *this retorna o objeto atual

  // pos-decremento (it--) retorna o valor antes da modificação
  iterator& operator--(int) {
    iterator temp_iterator = *this;
    --(*this);
    return temp_iterator;
  };

  friend iterator operator+(int n, iterator it) { return iterator(n + it.my_pointer); };

  friend iterator operator+(iterator it, int n) { return iterator(it.my_pointer + n); }

  friend iterator operator-(int n, iterator it) { return iterator(it.my_pointer - n); };

  difference_type operator-(const iterator it2) {
    return my_pointer - it2.my_pointer;
  };

  iterator& operator+=(int n) {
    my_pointer += n;
    return *this;
  };

  iterator& operator-=(int n) {
    my_pointer -= n;
    return *this;
  };

  bool operator<(const iterator& it) { return my_pointer < it.my_pointer; };

  bool operator>(const iterator& it) { return my_pointer > it.my_pointer; };

  bool operator<=(const iterator& it) { return my_pointer <= it.my_pointer; };

  bool operator>=(const iterator& it) { return my_pointer >= it.my_pointer; };

  bool operator==(const iterator& it) { return my_pointer == it.my_pointer; };

  bool operator!=(const iterator& it) { return my_pointer != it.my_pointer; };

private:
  int* my_pointer;
};

int main() {
  int arr[] = { 10, 20, 30, 40 };
  int arr2[] = { 50, 60, 80, 90 };
  iterator begin2(arr2);
  iterator end2(arr2 + 3);
  iterator begin(arr);
  iterator end(arr + 3);

  std::cout << "Testando iteração:\n";
  for (iterator it = begin; it != end; ++it) {
    std::cout << *it << " ";
  }
  std::cout << "\n";

  std::cout << "Testando operator+ e +=:\n";
  iterator it = begin;
  it += 2;
  std::cout << "*it (+=2): " << *it << "\n";  // deve imprimir 30

  iterator it2 = 2 + begin;
  std::cout << "*it2 (2 + begin): " << *it2 << "\n";  // também 30

  it2--;
  std::cout << "*it2--: " << *it2 << "\n";  // 20

  ++it2;
  std::cout << "++*it2: " << *it2 << "\n";  // 30

  it2 -= 2;
  std::cout << "*it2 (2 - begin): " << *it2 << "\n";  // 10

  auto it3 = it2 - it ;
  std::cout << "it3 = it2 - it: " << it3 << "\n";  // 10

  bool beginMaior = begin > begin2;
  std::cout << beginMaior << "\n";

  bool beginmenor = begin < begin2;
  std::cout << beginmenor << "\n";

  bool iguais = begin == begin2;
  std::cout << iguais << "\n";

  bool diff = begin != begin2;
  std::cout << diff << "\n";
}