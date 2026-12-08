# project_cpp_for_finance

C++ for Finance (2026) — Option pricing library implementing **Part I** (Black-Scholes model & European vanilla options) and **Part II** (Cox-Ross-Rubinstein binomial tree & European digital options).

## Participants

- Dan Cohen-Scali
- Thomas Fornelli
- Victor Chauveau
- Pierre-Lormel Riche
- Vishwaraj Shabadi

## Project Structure

- **Options**
  - `Option.h` / `Option.cpp` — Abstract base class for options
  - `EuropeanOption.h` / `EuropeanOption.cpp` — Abstract class for European vanilla options (`CallOption`, `PutOption`)
  - `CallOption.h` / `CallOption.cpp` — European call option
  - `PutOption.h` / `PutOption.cpp` — European put option
  - `EuropeanDigitalOption.h` / `EuropeanDigitalOption.cpp` — Abstract class for European digital options
  - `EuropeanDigitalCallOption.h` — European digital call option
  - `EuropeanDigitalPutOption.h` — European digital put option
- **Pricers & Utilities**
  - `BlackScholesPricer.h` / `BlackScholesPricer.cpp` — Analytical Black-Scholes pricer (price and delta)
  - `CRRPricer.h` / `CRRPricer.cpp` — Cox-Ross-Rubinstein binomial tree pricer (iterative & closed-form)
  - `BinaryTree.h` — Generic binary tree template used by `CRRPricer`
- **Tests & Specification**
  - `tests/test1.cpp` — Test suite for Parts I & II
  - `project.md` / `project.pdf` — Project specification

## Building & Running Tests

Compile and run the Part I & II test suite from the repository root:

```bash
g++ -std=c++17 -Wall -Wextra -Werror -I. tests/test1.cpp *.cpp -o /tmp/test1 && /tmp/test1
```
