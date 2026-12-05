# `appendNewRecipe()`

Napisz funkcję `appendNewRecipe()`, która dopisze nowy przepis na koniec pliku tekstowego.
Przepis ma nazwę, listę składników i listę kroków.
Jeśli pliku nie ma, funkcja go utworzy. Jeśli pliku nie da się otworzyć, zwróci `false`.

Zadanie dostarcz na gałąź [append-new-recipe](https://github.com/coders-school/stl/tree/append-new-recipe/homework/append-new-recipe).

___

## Jednostki i składniki

Zdefiniuj typ wyliczeniowy z jednostkami:

```cpp
enum class Unit {
    Milligram,
    Gram,
    Kilogram,
    Milliliter,
    Liter,
    Teaspoon,
    Spoon,
    Glass,
    Piece
};
```

Składnik to trzy informacje: ilość (`size_t`), jednostka (`Unit`) i nazwa (`std::string`), dokładnie w tej kolejności.
Typ nazwij `Ingredient`. Może to być struktura albo `std::tuple`, wybierz sam:

```cpp
const Ingredient sugar{20, Unit::Gram, "cukru"};
```

Nazwa składnika jest już w dopełniaczu („cukru”, „mąki”), więc odmieniasz tylko jednostkę:

| Jednostka | 1 | 2, 3, 4, 22, 23, 24... | 0, 5–21, 25–31... |
|---|---|---|---|
| `Milligram` | miligram | miligramy | miligramów |
| `Gram` | gram | gramy | gramów |
| `Kilogram` | kilogram | kilogramy | kilogramów |
| `Milliliter` | mililitr | mililitry | mililitrów |
| `Liter` | litr | litry | litrów |
| `Teaspoon` | łyżeczka | łyżeczki | łyżeczek |
| `Spoon` | łyżka | łyżki | łyżek |
| `Glass` | szklanka | szklanki | szklanek |
| `Piece` | sztuka | sztuki | sztuk |

Zasada: dla `1` forma pojedyncza. Jeśli ostatnia cyfra to 2, 3 albo 4, a dwie ostatnie to nie 12, 13 ani 14, druga kolumna. W pozostałych przypadkach trzecia.

___

## Funkcje do napisania

```cpp
std::string formatIngredient(const Ingredient& ingredient);
```

Zwraca jeden składnik jako tekst, np. `20 gramów cukru` albo `1 szklanka mąki`.

```cpp
std::string formatRecipe(const std::string& title,
                         const std::vector<std::string>& steps,
                         const std::vector<Ingredient>& ingredients);
```

Zwraca cały przepis w formacie z przykładu niżej. Złóż go za pomocą `std::ostringstream`.

```cpp
bool appendNewRecipe(const std::filesystem::path& file,
                     const std::string& title,
                     const std::vector<std::string>& steps,
                     const std::vector<Ingredient>& ingredients);
```

Dopisuje przepis na koniec pliku `file`. Wcześniejsze przepisy w pliku muszą zostać.
Ścieżkę przyjmij jako `std::filesystem::path` z nagłówka `<filesystem>`. Możesz ją podać jako zwykły napis, np. `"recipes.txt"`.

___

## Przykład

```cpp
const std::vector<std::string> steps{
    "Wsypać do miski 20 gramów cukru",
    "Dorzucić 1 szklankę mąki",
    "Dokładnie wymieszać",
    "Nalać 40 mililitrów rumu do kieliszka",
    "Wypić zawartość kieliszka",
    "Zawartość miski wyrzucić do kosza"};
const std::vector<Ingredient> ingredients{
    {20, Unit::Gram, "cukru"},
    {1, Unit::Glass, "mąki"},
    {40, Unit::Milliliter, "rumu"}};

appendNewRecipe("recipes.txt", "Napraniec", steps, ingredients);
```

Zawartość `recipes.txt`:

```txt
Napraniec

Składniki:
20 gramów cukru
1 szklanka mąki
40 mililitrów rumu

Kroki:
1) Wsypać do miski 20 gramów cukru.
2) Dorzucić 1 szklankę mąki.
3) Dokładnie wymieszać.
4) Nalać 40 mililitrów rumu do kieliszka.
5) Wypić zawartość kieliszka.
6) Zawartość miski wyrzucić do kosza.
___________________________________
```

- Przepis zaczyna się od nazwy i pustej linii.
- Każdy krok kończy się kropką, którą dodaje Twoja funkcja.
- Kroki są numerowane od 1.
- Przepis kończy się linią z 35 znakami `_`.
- Każda linia, także ostatnia, kończy się znakiem `\n`.

___

## Dodaj właściwe pliki

W `CMakeLists.txt` możesz zobaczyć, które pliki będą kompilowane:

```cmake
add_executable(${PROJECT_NAME}-ut test.cpp appendNewRecipe.cpp)
```

Utwórz `appendNewRecipe.hpp` i `appendNewRecipe.cpp`. Nie zapomnij o header guardzie w pliku `.hpp`.
