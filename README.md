# Testing de Integrare în C++

Acest repository demonstrează cum să faci **testing de integrare** în C++, comparând două abordări:
1. **Soluție manuală (handcrafted)** - Mock creat manual
2. **Soluție cu Google Test/Mock** - Folosind biblioteca Google

## Scopul Proiectului

Proiectul simulează un client HTTP care interoghează o API pentru a obține date despre utilizatori. Testele verifică dacă logica aplicației funcționează corect, fără a face apeluri reale la server (folosind mocks).

## Structura Fișierelor

```
├── user.h / user.cc               # Clasa User (model de date)
├── user_client.h / user_client.cc # Clientul care interoghează API-ul
├── client_mock.h / client_mock.cc # MOCK MANUAL - Implementare custom
├── gclient_mock.hpp               # MOCK GOOGLE - Folosind Google Mock
├── hello_test.cc                  # Fișierul cu testele
├── httplib.h                      # Bibliotecă HTTP (header-only)
├── json.hpp                       # Bibliotecă JSON (header-only)
└── CMakeLists.txt                 # Configurație CMake
```

## Cele Două Abordări

### 1. Mock Manual (`client_mock.h` / `client_mock.cc`)

**Avantaje:**
- Simplu de înțeles pentru începători
- Fără dependințe externe pentru mock
- Cod explicit și ușor de urmărit

**Dezavantaje:**
- Cod boilerplate repetitiv
- Comportamentul este hardcodat
- Mai dificil de extins pentru scenarii complexe

```cpp
// Exemplu din client_mock.cc
if (path == "/users?id=1") {
    response->body = R"([{"id": 1, "name": "Leanne Graham"}])";
} else {
    response->body = std::string("[]");
}
```

### 2. Google Mock (`gclient_mock.hpp`)

**Avantaje:**
- Sintaxă declarativă elegantă
- Ușor de configurat pentru teste diferite
- Comportament flexibil per-test
- Integrare perfectă cu Google Test

**Dezavantaje:**
- Necesită învățarea sintaxei specifice
- Macro-uri care pot părea "magice"

```cpp
// Exemplu din hello_test.cc
EXPECT_CALL(cli, Get(urlFirstUser, _))
   .WillOnce(Return(simpleReturn("[...]")));
```

## Cum să Rulezi Testele

### Cerințe Preliminare

- **CMake** (versiunea 3.14 sau mai nouă)
- **Compilator C++** cu suport C++17 (g++, clang++, MSVC)
- **Conexiune la internet** (pentru descărcarea Google Test)

### Pași de Compilare și Rulare

#### 1. Creează directorul de build

```bash
mkdir build
cd build
```

#### 2. Generează fișierele de build cu CMake

```bash
cmake ..
```

*CMake va descărca automat Google Test de pe GitHub la prima rulare.*

#### 3. Compilează proiectul

```bash
make
```

Sau pe Windows cu Visual Studio:
```bash
cmake --build .
```

#### 4. Rulează testele

```bash
./hello_test
```

Sau folosind CTest:
```bash
ctest
```

### Exemplu de Output Așteptat

```
[==========] Running 3 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 3 tests from UserClientTest
[ RUN      ] UserClientTest.IdConcatenator
[       OK ] UserClientTest.IdConcatenator (0 ms)
[ RUN      ] UserClientTest.UserClientIntegrationNotFound
[       OK ] UserClientTest.UserClientIntegrationNotFound (0 ms)
[ RUN      ] UserClientTest.UserClientIntegrationFirstUser
[{"id": 1, "name": "Leanne Graham"}]
[{"id": 2, "name": "Andrei"}]
[{"id": 3, "name": "Miruna"}]
[       OK ] UserClientTest.UserClientIntegrationFirstUser (0 ms)
[----------] 3 tests from UserClientTest (0 ms total)

[==========] 3 tests ran. (0 ms total)
[  PASSED  ] 3 tests.
```

## Înțelegerea Testelor

### Testul 1: `IdConcatenator`
- **Ce testează:** Verifică că URL-ul pentru utilizator este generat corect
- **Mock folosit:** Google Mock (`GMockClient`)
- **Așertare:** `EXPECT_STREQ("/users?id=1", userUrl.c_str())`

### Testul 2: `UserClientIntegrationNotFound`
- **Ce testează:** Comportamentul când utilizatorul nu există
- **Mock folosit:** Mock Manual (`MockClient`)
- **Așertare:** `EXPECT_EQ(nullptr, user)`

### Testul 3: `UserClientIntegrationFirstUser`
- **Ce testează:** Obținerea corectă a datelor utilizatorilor
- **Mock folosit:** Google Mock (`GMockClient`)
- **Verifică:** ID-ul și numele utilizatorilor 1, 2 și 3

## Pentru Studenți - Sfaturi Practice

### Când să folosești Mock Manual?
- Proiecte mici sau prototipuri rapide
- Când înveți conceptele de bază ale testingului
- Când vrei să eviți dependințe externe

### Când să folosești Google Mock?
- Proiecte profesionale sau de echipă
- Când ai multe scenarii de testat
- Când vrei teste ușor de întreținut
- Codebases unde Google Test este deja folosit

### Pattern-ul de Bază

```cpp
// 1. Creează mock-ul
GMockClient cli("http://example.com");

// 2. Configurează așteptările
EXPECT_CALL(cli, Get("/users?id=1", _))
   .WillOnce(Return(raspuns_mock));

// 3. Injecție de dependință
auto userClient = new UserClient(&cli);

// 4. Rulează codul de testat
auto user = userClient->getUser(1);

// 5. Verifică rezultatele
EXPECT_EQ(1, user->getId());
```

## Resurse Utile

- [Google Test Documentation](https://google.github.io/googletest/)
- [Google Mock Cheat Sheet](https://google.github.io/googletest/gmock_cheat_sheet.html)
- [cpp-httplib](https://github.com/yhirose/cpp-httplib) - Biblioteca HTTP folosită
- [nlohmann/json](https://github.com/nlohmann/json) - Biblioteca JSON folosită
