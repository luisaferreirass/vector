# 🔢 Vector - Implementação Customizada de Vector em C++

## 📝 Sobre o projeto

Implementação customizada de um contêiner de array dinâmico (`sc::vector`) em **C++**, similar ao `std::vector` da STL. O projeto foi desenvolvido para fins educacionais como parte da disciplina **Programação I — DIM0176** (UFRN), focando em estruturas de dados, iteradores, gerenciamento de memória e testes unitários.

Ideal para aprendizado de:
- Estruturas de dados dinâmicas
- Gerenciamento de memória em C++
- Implementação de iteradores
- Template programming
- Move semantics
- Testes unitários
- CMake build system

## 👥 Colaboradores

- [Luisa Ferreira](https://github.com/luisaferreirass)
- [Tiago Rodrigues](https://github.com/tiago-rodrigues1)

**Projeto desenvolvido para a disciplina Programação I — DIM0176 (UFRN)**

## 🚀 Funcionalidades Implementadas

- ✅ **Construtores**: Default, com tamanho, com inicialização, cópia
- ✅ **Iteradores**: Begin, end, rbegin, rend
- ✅ **Capacidade**: Size, capacity, empty, reserve, shrink_to_fit
- ✅ **Acesso**: Operator[], at, front, back, data
- ✅ **Modificadores**: Push_back, pop_back, insert, erase, clear, assign
- ✅ **Move Semantics**: Construtor e operador de atribuição por movimento
- ✅ **Operadores**: Comparação (==, !=, <, >, <=, >=)

## 📁 Organização do Projeto
```
my-vector/
├── include/
│   └── vector.hpp              # Implementação da classe sc::vector
├── tm/
│   └── test_manager.cpp        # Biblioteca do gerenciador de testes (NÃO MODIFICAR)
├── tests/
│   ├── main.cpp                # Arquivo principal dos testes
│   ├── iterator_tests.cpp      # Testes dos iteradores
│   ├── vector_tests.hpp        # Testes da classe vector
│   └── move_semantics_tests.cpp # Testes de move semantics (opcional)
├── docs/
│   └── projeto_TAD_vector.pdf  # Descrição completa do projeto
├── CMakeLists.txt              # Script de build do CMake
├── author.md                   # Informações de autoria
└── README.md
```

## ⚙️ Como Compilar

Este projeto utiliza [CMake](https://cmake.org) para compilação. O CMake gera arquivos de build específicos da plataforma (Makefile, Xcode, Visual Studio, etc.) a partir do script fornecido.

### Compilação Out-of-Source (Recomendado)

O CMake suporta builds out-of-source, mantendo os arquivos fonte e de build separados para melhor organização.
```bash
# Gerar arquivos de build
cmake -S . -B build

# Compilar o projeto
cmake --build build
```

O executável `run_tests` será criado dentro do diretório `build/`.

### Compilação Manual (Sem CMake)

Para compilar manualmente a partir da raiz do projeto:
```bash
# Criar diretório de build
mkdir build

# Compilar com g++
g++ -Wall -std=c++17 -I include -I tm tm/test_manager.cpp tests/main.cpp tests/iterator_tests.cpp -o build/run_tests
```

## 🧪 Executando os Testes

A partir do diretório raiz, execute:
```bash
./build/run_tests
```

## 📊 Sobre os Testes

O projeto possui dois conjuntos de testes:

- **31 testes** para a classe `sc::vector`
- **16 testes** para a classe `sc::vector::iterator`

### Ativando os Testes

Todos os testes começam **desativados** por padrão. Para ativar um teste, altere o indicador de `NO` para `YES` no arquivo de teste relevante (`vector_tests.hpp` ou `iterator_tests.cpp`):
```cpp
// Teste dos valores iniciais de size e capacity do construtor padrão
#define DEFAULT_CTRO YES  // Mude para YES para ativar o teste
```


## 🛠️ Requisitos Técnicos

- **C++17** ou superior
- **CMake 3.10** ou superior (para build com CMake)
- **g++** ou outro compilador compatível com C++17

## 📖 Documentação

A descrição completa do projeto pode ser encontrada em [`docs/projeto_TAD_vector.pdf`](docs/projeto_TAD_vector.pdf).

## 🎯 Objetivos de Aprendizado

Este projeto visa desenvolver compreensão sobre:

1. **Gerenciamento de Memória**
   - Alocação e desalocação dinâmica
   - Realocação e cópia de dados
   - Prevenção de vazamentos de memória

2. **Iteradores**
   - Implementação de iteradores customizados
   - Operadores de iterador
   - Iteradores reversos

3. **Move Semantics**
   - Construtores de movimento
   - Operadores de atribuição por movimento
   - Otimização de performance

4. **Testes Unitários**
   - Desenvolvimento orientado a testes
   - Validação de funcionalidades
   - Casos de borda

## 🤝 Contribuindo

Este é um projeto acadêmico. Para sugestões ou melhorias, entre em contato com os colaboradores.

## 📄 Licença

Este projeto foi desenvolvido para fins educacionais como parte da disciplina Programação I — DIM0176 (UFRN).

## 👨‍💻 Autores

Desenvolvido por [Luisa Ferreira](https://github.com/luisaferreirass) e [Tiago Rodrigues](https://github.com/tiago-rodrigues1)
