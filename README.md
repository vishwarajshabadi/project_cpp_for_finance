# project_cpp_for_finance

C++ for Finance (2026) option pricing project covering all four parts:
- Part I: Black-Scholes model and European vanilla options (`CallOption`, `PutOption`)
- Part II: Cox-Ross-Rubinstein binomial model (`BinaryTree`, `CRRPricer`) and European digital options
- Part III: Arithmetic Asian options, `MT` random generator singleton, and `BlackScholesMCPricer`
- Part IV: American options, early exercise policy, and Black-Scholes limit in `CRRPricer`

## Participants

- Dan Cohen-Scali
- Thomas Fornelli
- Victor Chauveau
- Pierre-Lormel Riche
- Vishwaraj Shabadi

## Project Structure

- Options:
  - `Option.h` / `Option.cpp`: base abstract option class
  - `EuropeanOption.h` / `EuropeanOption.cpp`: `EuropeanVanillaOption` and `optionType`
  - `CallOption.h` / `CallOption.cpp`: European call option
  - `PutOption.h` / `PutOption.cpp`: European put option
  - `EuropeanDigitalOption.h` / `EuropeanDigitalOption.cpp`: European digital options
  - `EuropeanDigitalCallOption.h`, `EuropeanDigitalPutOption.h`: digital call/put headers
  - `AsianOption.h` / `AsianOption.cpp`: arithmetic Asian option base class
  - `AsianCallOption.h` / `AsianCallOption.cpp`: Asian call option
  - `AsianPutOption.h` / `AsianPutOption.cpp`: Asian put option
  - `AmericanOption.h` / `AmericanOption.cpp`: American option base class
  - `AmericanCallOption.h` / `AmericanCallOption.cpp`: American call option
  - `AmericanPutOption.h` / `AmericanPutOption.cpp`: American put option
- Pricers & utilities:
  - `BlackScholesPricer.h` / `BlackScholesPricer.cpp`: closed-form Black-Scholes price and delta
  - `BinaryTree.h`: template binary tree used by `CRRPricer`
  - `CRRPricer.h` / `CRRPricer.cpp`: CRR binomial pricer (European, American, and Black-Scholes limit)
  - `MT.h` / `MT.cpp`: `std::mt19937` singleton (`rand_unif`, `rand_norm`)
  - `BlackScholesMCPricer.h` / `BlackScholesMCPricer.cpp`: Monte Carlo pricer for European and Asian options
- Tests:
  - `tests/test1.cpp`: Parts I & II (Black-Scholes, CRR, `BinaryTree`)
  - `tests/test2.cpp`: Part III (Monte Carlo and Asian options)
  - `tests/test3.cpp`: Part IV (American options and CRR Black-Scholes limit)

## Compiling and Running

Requires a C++17 compiler (`g++` or `clang++`). Run from the repository root (`-O2` is recommended for `test2`):

```bash
# Test 1 (Parts I & II)
g++ -std=c++17 -O2 -Wall -Wextra -Werror -I. tests/test1.cpp *.cpp -o test1
./test1

# Test 2 (Part III)
g++ -std=c++17 -O2 -Wall -Wextra -Werror -I. tests/test2.cpp *.cpp -o test2
./test2

# Test 3 (Part IV)
g++ -std=c++17 -O2 -Wall -Wextra -Werror -I. tests/test3.cpp *.cpp -o test3
./test3
```
