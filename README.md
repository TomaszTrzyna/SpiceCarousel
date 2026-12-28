# SPICECAROUSEL 

**Inteligentna karuzela na przyprawy sterowana głosowo i z aplikacji mobilnej.**

Projekt realizowany przez dwuosobowy zespół w ramach nauki programowania obiektowego w C++. Urządzenie oparte na ESP32 przechowuje informacje o przyprawach, pozycjonuje pojemniki za pomocą silnika krokowego, odczytuje identyfikatory RFID i realizuje zapisane programy podawania przypraw dla wybranych przepisów.

**Status:** faza projektowania. Opisane funkcjonalności są założeniami projektu.

## Główne funkcjonalności

- **Sterowanie głosowe:** rozpoznawanie komend przez telefon i przekazywanie ich do ESP32.
- **Własne komendy głosowe:** przypisywanie dowolnych fraz do przypraw i przepisów.
- **Aplikacja webowa/mobilna:** zarządzanie zawartością karuzeli, przepisami i ustawieniami.
- **Automatyczne pozycjonowanie:** ustawianie wybranej przyprawy w miejscu odbioru.
- **RFID:** identyfikacja pojemników i przypisywanie ich do pozycji.
- **Magazyn przypraw:** dodawanie, edycja, usuwanie i zapisywanie przypraw.
- **Monitorowanie zapasów:** szacowanie zużycia na podstawie historii pobrań.
- **Menedżer przepisów:** import przepisu z adresu URL, analiza składników i wykrywanie braków.
- **Automatyczne programy:** wykonywanie sekwencji podawania przypraw po uruchomieniu przepisu.
- **Diagnostyka:** kontrola stanów urządzenia i obsługa błędów.

## Menedżer przepisów

Użytkownik może wkleić link do przepisu kulinarnego. Moduł importujący analizuje zawartość strony, pobiera listę składników i, jeśli są dostępne, instrukcje przygotowania.

System następnie:

1. Rozpoznaje przyprawy występujące w przepisie.
2. Porównuje je z zawartością karuzeli.
3. Informuje o dostępnych i brakujących przyprawach.
4. Proponuje kolejność podawania, którą użytkownik może edytować.
5. Zapisuje program i umożliwia przypisanie własnej komendy głosowej.

Przykład:

**Przepis:** Spaghetti bolognese

**Dostępne przyprawy:** oregano, bazylia, pieprz.

**Brakujące przyprawy:** tymianek.

**Komenda:** „Robimy spaghetti”.

**Program:** oregano → bazylia → pieprz.

Po rozpoznaniu komendy system rozpoczyna wykonywanie programu. Następna przyprawa jest udostępniana po zatwierdzeniu kolejnego kroku, z uwzględnieniem stanu czujników.

System nie dozuje automatycznie przypraw. Zwykłe składniki spożywcze pozostają poza magazynem karuzeli.

## Architektura systemu

Projekt składa się z trzech głównych modułów oprogramowania:

**1. Firmware ESP32 – C++**

Odpowiada za zarządzanie przyprawami i przepisami, interpretację komend, wykonywanie sekwencji, pozycjonowanie silnika, RFID, czujniki, LED i trwałe przechowywanie danych.

**2. Aplikacja webowa i mobilna – JavaScript**

Zapewnia interfejs użytkownika, obsługę głosu na telefonie, dodawanie przypraw, import przepisów i przesyłanie poleceń do ESP32.

Docelowo rozważane jest opakowanie interfejsu w aplikację Android za pomocą Capacitor.

**3. Importer przepisów – Python**

Pobiera dane ze stron internetowych i analizuje przepisy w formacie `schema.org/Recipe`. Zwraca listę składników oraz dostępne instrukcje.

Jeżeli strona nie udostępnia czytelnych danych, użytkownik może poprawić wynik lub ręcznie wkleić składniki.

Importer wymaga osobnej usługi działającej na komputerze lub serwerze. Raz zapisane przepisy będą mogły być wykonywane bez niej.

## Struktura repozytorium

- `firmware/` – program ESP32, klasy C++ i testy.
- `app/` – aplikacja webowa i mobilna.
- `importer/` – moduł pobierania i analizowania przepisów.
- `hardware/cad/` – modele konstrukcyjne, części, złożenia i pliki STEP/STL.
- `hardware/electronics/` – schematy, połączenia i lista komponentów.
- `docs/` – architektura, API, konfiguracja pinów i dokumentacja techniczna.
- `.github/` – automatyzacja testów i szablony zgłoszeń.
- `README.md` – dokumentacja główna projektu.

## Podział obowiązków

### Tomasz Trzyna – CAD i programowanie

Odpowiada za konstrukcję mechaniczną oraz logikę systemu: modele przypraw, zarządzanie magazynem, menedżer przepisów, dopasowywanie składników, wykonywanie sekwencji i rejestr własnych komend. Dodatkowo rozwija importer URL.

### Mateusz Tymiński – Elektronika i programowanie

Odpowiada za elektronikę, sterowanie silnikiem, RFID, czujniki, LED, trwałą pamięć danych, HTTP API oraz podstawową aplikację i obsługę głosu na telefonie.

Obie osoby wspólnie realizują integrację, testy i dokumentację końcową.

## Technologie

- ESP32
- C++17
- PlatformIO i Arduino Framework
- HTML, CSS i JavaScript
- Python i FastAPI
- Wi-Fi / HTTP API
- RFID
- Silnik krokowy i serwo
- Krańcówki oraz LED RGB
- LittleFS / pamięć nieulotna ESP32
- Git i GitHub

## Etapy realizacji

- [x] Przygotowanie struktury projektu i repozytorium.
- [ ] Projekt CAD i podstawowy układ elektroniczny.
- [ ] Podstawowe sterowanie karuzelą z aplikacji.
- [ ] Klasy magazynu przypraw i obsługa RFID.
- [ ] Integracja komend głosowych.
- [ ] Dodawanie własnych komend.
- [ ] Import przepisów z Internetu.
- [ ] Analiza składników i wykrywanie braków.
- [ ] Generowanie i wykonywanie programów przepisów.
- [ ] Obsługa błędów, testy i dokumentacja końcowa.

## Uruchomienie

Projekt znajduje się na etapie przygotowania.

Planowane środowiska to PlatformIO dla ESP32, Node.js dla aplikacji oraz Python dla importera.

Szczegółowe instrukcje kompilacji, konfiguracji sieci i uruchomienia modułów zostaną dodane po przygotowaniu pierwszej działającej wersji.

## Zasady pracy z GitHubem

- Gałąź `main` zawiera zintegrowaną wersję projektu.
- Każda nowa funkcja powstaje na osobnej gałęzi `feature/...`.
- Zadania są dokumentowane w GitHub Issues.
- Łączenie zmian odbywa się przez Pull Requests.
- Moduły podlegają testom przed integracją.
- Hasła Wi-Fi i dane dostępowe nie są zapisywane w publicznym repozytorium.

---

**SPICECAROUSEL** – projekt edukacyjny łączący programowanie obiektowe, robotykę, automatykę i projektowanie systemów mechatronicznych.

## Budowanie i testowanie

Kompilacja firmware dla ESP32-S3:

```bash
pio run -e esp32-s3-devkitc-1
```

Automatyczne testy jednostkowe:

```bash
pio test -e native
```

Do lokalnego uruchomienia testów wymagany jest PlatformIO Core oraz kompilator GCC dostępny w PATH.


Testy wykorzystują framework Unity i obejmują:

| Zestaw testów | Zakres | Liczba testów |
|---|---|---:|
| test_domain | Model przyprawy i zarządzanie magazynem | 16 |
| test_rfid_uid | Formatowanie identyfikatorów RFID | 6 |
| test_commands | Interpretacja i walidacja poleceń | 17 |
| test_indicators | Logika LED i wykrywanie pobrania | 11 |
| **Łącznie** | | **50** |

Testy obejmują poprawne dane, przypadki brzegowe
oraz obsługę nieprawidłowych danych.

Nie wymagają podłączania fizycznego urządzenia.


## CI/CD

Projekt wykorzystuje GitHub Actions.

Pipeline CI automatycznie kompiluje firmware i uruchamia testy jednostkowe przy każdym pushu do main oraz przy Pull Requests do main.

Pipeline Release uruchamia się po wysłaniu tagu wersji w formacie vX.Y.Z. Kompiluje program, uruchamia testy i publikuje gotową paczkę ZIP w GitHub Releases.

Platforma docelowa: ESP32-S3 DevKitC-1 N8, 8 MB Flash.

Instrukcja instalacji gotowego firmware znajduje się w `docs/flash.md`.

Testy wymagające fizycznego sprzętu nie są częścią automatycznego pipeline'u. Mogą być wykonywane oddzielnie podczas integracji urządzenia.

## System poleceń użytkownika

SPICECAROUSEL wykorzystuje wspólny tekstowy format poleceń, niezależny od sposobu komunikacji z urządzeniem.

| Polecenie | Argumenty | Przeznaczenie |
|---|---|---|
| select | nazwa | Wybór przyprawy |
| add | numer miejsca, nazwa | Dodawanie przyprawy |
| remove | numer miejsca | Usuwanie przyprawy |
| rename | numer miejsca, nazwa | Zmiana nazwy przyprawy |
| list | brak | Wyświetlanie magazynu |
| home | brak | Bazowanie karuzeli |
| status | brak | Odczyt stanu urządzenia |
| help | brak | Informacje o poleceniach |
| pick | nazwa | Alias polecenia select |

CommandRegistry przechowuje definicje dostępnych poleceń. CommandRouter interpretuje i sprawdza poprawność danych wejściowych, zwracając strukturę Command.

Interpretacja poleceń jest niezależna od sprzętu i objęta automatycznymi testami jednostkowymi Unity.

Na obecnym etapie zaimplementowano interpretację i walidację poleceń. Integracja z wykonywaniem operacji na magazynie i karuzeli jest kolejnym etapem projektu.

Uruchomienie testów systemu poleceń:

```bash
pio test -e native -f test_commands
```

## Integracja urządzenia

CommandExecutor wykonuje polecenia użytkownika, korzystając bezpośrednio z InventoryManager, CarouselController, RFIDManager oraz StorageService.

Każda przyprawa może posiadać unikalny identyfikator RFID. Dane są zapisywane w formacie SC2, zachowując możliwość odczytu poprzedniego formatu SC1.

Dodatkowe polecenia:

- `bind <slot>` – przypisanie RFID do istniejącej przyprawy.
- `goto <slot>` – ustawienie karuzeli na wybranym miejscu.

Walidacja UID, zarządzanie magazynem, serializacja oraz interpretacja poleceń są objęte automatycznymi testami jednostkowymi.

Fizyczne działanie urządzenia będzie weryfikowane podczas integracji sprzętowej.

## Menedżer przepisów

RecipeManager umożliwia tworzenie, edytowanie i usuwanie przepisów oraz zarządzanie ich składnikami.

Każdy składnik zawiera nazwę przyprawy, ilość i jednostkę.

Przepisy są przechowywane w pamięci Flash ESP32 w formacie RC1, niezależnie od magazynu przypraw.

System obsługuje maksymalnie 10 przepisów, 12 składników w pojedynczym przepisie oraz 3500 bajtów całego zapisu.

Polecenia dotyczące przepisów posiadają prefiks `recipe` i są dostępne przez Serial oraz lokalne API HTTP.

Dostępne operacje:

- `recipe add <name>`
- `recipe remove <name>`
- `recipe rename <old>|<new>`
- `recipe set <recipe>|<spice>|<amount>|<unit>`
- `recipe unset <recipe>|<spice>`
- `recipe show <name>`
- `recipe list`
- `recipe help`

Logika zarządzania przepisami, walidacja, serializacja oraz interpretacja poleceń są objęte automatycznymi testami jednostkowymi Unity.

### Sprawdzanie dostępności składników

Polecenie:

recipe check <nazwa przepisu>

Przykład:

recipe check Spaghetti

System porównuje składniki przepisu z aktualną
zawartością magazynu przypraw.

Dla każdego składnika zwracany jest numer miejsca
magazynowego lub informacja o jego braku.

Operacja nie zmienia zawartości magazynu,
nie modyfikuje przepisu i nie uruchamia silnika.