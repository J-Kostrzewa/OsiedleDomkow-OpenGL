# Osiedle Mieszkaniowe - Grafika Komputerowa (Zadanie 3)

Projekt zrealizowany w ramach zadania na zajęcia z Grafiki Komputerowej. Aplikacja prezentuje model osiedla mieszkaniowego, renderowany w czasie rzeczywistym z użyciem instancjonowania obiektów za pomocą biblioteki **OpenGL**.

## O projekcie

Celem projektu jest stworzenie interaktywnej sceny 3D przedstawiającej proste osiedle z wykorzystaniem technologii OpenGL w języku C++. Projekt posiada prosty interfejs graficzny stworzony w oparciu o bibliotekę [ImGui](https://github.com/ocornut/imgui).

## Technologie

- **Język:** C++
- **Grafika:** OpenGL
- **Narzędzia poboczne:** CMake, ImGui

## Budowanie i uruchamianie projektu

Dzięki użyciu CMake, instalacja i kompilacja projektu jest bardzo prosta. Należy upewnić się, że na systemie zainstalowany jest program CMake oraz odpowiednie środowisko deweloperskie (np. Visual Studio, CLion).

1. Sklonuj repozytorium lub pobierz pliki projektu.
2. Otwórz terminal w głównym katalogu projektu i wygeneruj pliki budowania komendą:
   ```bash
   cmake -B build
   ```
   *(Ewentualnie w systemie Windows możesz uruchomić skrypt `setup_project.bat`)*

3. Otwórz wygenerowany projekt z folderu `build` (np. plik `OpenGLGP.sln` w Visual Studio) i skompiluj aplikację, a następnie ją uruchom.

> **Uwaga dla systemu Windows**: Upewnij się, że w ustawieniach systemu włączony jest **Tryb programisty (Developer Mode)**.

## Dodawanie własnych plików

- Kod źródłowy (`.cpp`, `.h`) należy umieszczać w folderze `src/`. Po dodaniu nowych plików wymagane jest ponowne przeliczenie projektu (uruchomienie `cmake -B build`).
- Zasoby graficzne i modele (`.jpg`, `.png`, itp.) należy dodawać do folderu `res/`. Nie jest wtedy wymagane ponowne konfigurowanie projektu w CMake.

## Autor

- **J. Kostrzewa**