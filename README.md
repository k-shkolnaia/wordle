    Semestrální práce – Tvorba hry Wordle

Předmět: B6B36PCC – Programování v C/C++

Autor: Kseniia Shkolnaia

Akademický rok: 2025/2026

    1. Zadání

Cílem semestrální práce je implementace textové verze hry Wordle v jazyce C++.
Hra je ovládána přes terminál a umožňuje hráči hádat náhodně vybrané slovo v omezeném počtu pokusů.
Součástí řešení je využití více vláken (threads), časového měření hry a logování průběhu hry do souboru.

    2. Popis použitých algoritmů

Základním algoritmem hry je porovnávání zadaného slova hráčem s tajným slovem:
 
1. Hra náhodně vybere slovo ze souboru words.txt.

2. Hráč má omezený počet pokusů.

3. Každý pokus je kontrolován:
- správná délka slova,
- povolené znaky.

4. Pro každé písmeno se určí:
- správná pozice,
- výskyt ve slově,
- nebo nepřítomnost ve slově.

Součástí hry je:
- měření času hry pomocí std::chrono,
- logování pomocí samostatného vlákna,
- komunikace mezi vlákny pomocí std::mutex a std::atomic.

    
    3. Popis řešení a struktura programu

Program je rozdělen do několika tříd:

1. game

Zajišťuje hlavní logiku hry:
- výběr náhodného slova,
- zpracování pokusů hráče,
- kontrolu výhry nebo prohry,
- spuštění a ukončení hry,
- komunikaci s loggerem.

2. interface

Zajišťuje komunikaci s uživatelem:
- zobrazení menu,
- výpis pravidel hry,
- výpis výsledků.

3. input_handler

Slouží ke zpracování a validaci vstupu od uživatele:
- kontrola délky slova,
- kontrola povolených znaků.

4. logger

Zajišťuje logování:
- běží ve vlastním vlákně,
- ukládá čas spuštění hry,
- ukládá jednotlivé pokusy hráče,
- ukládá výsledek hry (výhra / prohra).

Logování probíhá do souboru ve složce logs.


    4. Použití vláken

Program využívá tři vlákna:

1. Hlavní vlákno – běh hry a zpracování vstupu.

2. Vlákno časovače – měření doby trvání hry.

3. Vlákno loggeru – asynchronní zápis do log souboru.

Komunikace mezi vlákny je realizována pomocí:

- std::mutex
- std::atomic<bool>
- std::queue pro ukládání zpráv k logování.


    5. Kompilace programu

Projekt je sestavitelný pomocí CMake.

Postup kompilace:
mkdir build
cd build
cmake ..
cmake --build .

    6. Spuštění programu

Po úspěšné kompilaci lze program spustit příkazem:

./wordle

    7. Přepínače programu

Program podporuje následující přepínač:

--help

Vypíše pravidla hry a základní informace o ovládání aplikace.

    8. Ovládání aplikace

Po spuštění hry je uživatel vyzván k zadání slova.

Slovo musí mít správnou délku.

Po každém pokusu je vypsán stav hádaného slova.

Hra končí výhrou (uhodnutí slova) nebo prohrou (vyčerpání pokusů).

    9. Testování programu

Testování probíhalo ručně přes terminál.

Přehled testů:

- Spuštění programu bez argumentů.
Očekávaný výsledek: zobrazení menu a spuštění hry.

- Spuštění programu s --help.
Očekávaný výsledek: vypsání pravidel hry a ukončení programu.

- Zadání slova s nesprávnou délkou.
Očekávaný výsledek: odmítnutí vstupu a výzva k novému zadání.

- Zadání slova s nepovolenými znaky.
Očekávaný výsledek: chybová hláška.

- Výhra.
Očekávaný výsledek: oznámení výhry a ukončení hry.

- Prohra (vyčerpání pokusů).
Očekávaný výsledek: oznámení prohry a zobrazení hledaného slova.

- Kontrola logování.
Očekávaný výsledek: vytvoření log souboru se záznamem celé hry.


    10. Testování paměti a analýza

Program byl kontrolován na správu paměti, během testování nebyly zaznamenány úniky paměti ani pády programu.

    11. Vstupní data

Vstupní data jsou uložena v souboru:

data/words.txt

Soubor obsahuje seznam povolených slov pro hru.

    12. Použité zdroje

Pravidla hry Wordle, prezentace z předmětu PCC, chat GPT


    13. Verze projektu

Commit hash: **04983322**