# Bank System OOP

A console-based bank management system written in C++ using object-oriented programming principles.

## Features

- Secure user login with Argon2id password hashing through libsodium
- Permission-based access control
- Add, update, find, list, and delete bank clients
- Deposit, withdraw, transfer, and view total balances
- Add, update, find, list, and delete system users
- Login and transfer logs stored in text files
- Reusable string, utility, date, and input-validation libraries

## Project structure

```text
Core/       Shared application functionality and password hashing
Data/       Client, user, login, and transfer data files
Input/      Input helper classes
Libraries/  Reusable C++ libraries included with the project
Models/     Client, person, and user domain classes
Screens/    Console screens grouped by feature
```

## Requirements

- A C++17-compatible compiler
- [libsodium](https://doc.libsodium.org/)

On macOS with Homebrew:

```bash
brew install libsodium
```

On Ubuntu or Debian:

```bash
sudo apt install libsodium-dev
```

## Build and run

From the project directory on macOS with Apple Silicon and Homebrew:

```bash
mkdir -p build
clang++ -std=c++17 01_main_BS.cpp Libraries/01_StringLibrary/clsString.cpp \
  -I. -ICore -IModels -IInput \
  -IScreens/Main -IScreens/Clients -IScreens/Login \
  -IScreens/Transactions -IScreens/Users \
  -ILibraries/01_StringLibrary -ILibraries/02_UtilLibrary \
  -ILibraries/03_DateLibrary -ILibraries/04_InputValidationLibrary \
  -I/opt/homebrew/opt/libsodium/include \
  -L/opt/homebrew/opt/libsodium/lib -lsodium \
  -o build/bank_system
./build/bank_system
```

The included VS Code workspace also provides build and launch configurations.

## Data

The application uses the text files under `Data/` as its local datastore. Run the executable from the project root so these relative paths resolve correctly.
