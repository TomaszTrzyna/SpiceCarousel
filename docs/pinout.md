
# Konfiguracja GPIO — SPICECAROUSEL

## Mikrokontroler

ESP32-S3 DevKitC-1.

- Pamięć Flash: 8 MB.
- Napięcie logiczne: 3,3 V.
- Framework: Arduino.
- Środowisko: PlatformIO.

## Przypisanie GPIO

| GPIO | Stała w Pins.hpp | Funkcja | Urządzenie |
|---:|---|---|---|
| 1 | LED_2_R | Czerwony | LED RGB 2 |
| 2 | LED_2_G | Zielony | LED RGB 2 |
| 4 | HOME_SWITCH | Bazowanie | Krańcówka 1 |
| 5 | MOTOR_STEP | STEP | TMC2225 |
| 6 | MOTOR_DIR | DIR | TMC2225 |
| 7 | MOTOR_EN | Enable | TMC2225 |
| 8 | SECOND_SWITCH / PICKUP_SWITCH | Pobranie pojemnika | Krańcówka 2 |
| 9 | RFID_2_CS | Chip Select | RFID 2 |
| 10 | RFID_1_CS | Chip Select | RFID 1 |
| 11 | RFID_MOSI | SPI MOSI | RFID 1 i 2 |
| 12 | RFID_SCK | SPI Clock | RFID 1 i 2 |
| 13 | RFID_MISO | SPI MISO | RFID 1 i 2 |
| 14 | RFID_1_RST | Reset | RFID 1 |
| 15 | RFID_2_RST | Reset | RFID 2 |
| 16 | LED_1_R | Czerwony | LED RGB 1 |
| 17 | LED_1_G | Zielony | LED RGB 1 |
| 18 | LED_1_B | Niebieski | LED RGB 1 |
| 21 | LED_2_B | Niebieski | LED RGB 2 |

## Sterownik silnika TMC2225

| Pin sterownika | Połączenie |
|---|---|
| STEP | GPIO 5 |
| DIR | GPIO 6 |
| EN | GPIO 7 |
| MS1 | GND |
| MS2 | 3,3 V |
| VCC | 3,3 V |
| VM | 12 V |
| GND | Wspólna masa |
| A1, A2, B1, B2 | Uzwojenia silnika krokowego |

Sygnał EN jest aktywny w stanie niskim.

Konfiguracja programowa:
- 200 pełnych kroków na obrót silnika,
- mikrokrok 1/16,
- przełożenie 1:1,
- 3200 impulsów STEP na obrót,
- 16 miejsc magazynowych,
- 200 impulsów STEP na jedno miejsce.

Parametry wymagają potwierdzenia po montażu mechaniki.

## Krańcówki

| Wyprowadzenie | Krańcówka 1 | Krańcówka 2 |
|---|---|---|
| COM | GND | GND |
| NO | GPIO 4 | GPIO 8 |
| NC | Niepodłączone | Niepodłączone |

Wejścia skonfigurowano jako INPUT_PULLUP.
Stan LOW oznacza wciśnięcie krańcówki.

Krańcówka 1 służy do bazowania.
Krańcówka 2 służy do wykrywania obecności pojemnika.

## Czytniki RFID RC522

| Pin RC522 | Czytnik 1 | Czytnik 2 |
|---|---|---|
| SDA / SS | GPIO 10 | GPIO 9 |
| SCK | GPIO 12 | GPIO 12 |
| MOSI | GPIO 11 | GPIO 11 |
| MISO | GPIO 13 | GPIO 13 |
| IRQ | Niepodłączony | Niepodłączony |
| RST | GPIO 14 | GPIO 15 |
| 3.3V | 3,3 V | 3,3 V |
| GND | GND | GND |

Czytniki współdzielą magistralę SPI.
Każdy posiada osobny sygnał CS i RST.

RFID 1 odpowiada za weryfikację pojemnika.
RFID 2 odpowiada za rejestrację pojemnika.

## Diody LED RGB

| Kanał | LED 1 | LED 2 |
|---|---|---|
| R | GPIO 16 | GPIO 1 |
| G | GPIO 17 | GPIO 2 |
| B | GPIO 18 | GPIO 21 |

Aktualna konfiguracja programu zakłada diody
ze wspólną katodą.

Każdy kanał diody wymaga odpowiedniego
ograniczenia prądu.

Typ rzeczywistych diod i dobór rezystorów należy
potwierdzić przed podłączeniem.

## Zasady konfiguracji

- Wszystkie przypisania GPIO znajdują się w
  firmware/include/config/Pins.hpp.
- PICKUP_SWITCH jest aliasem SECOND_SWITCH.
- Moduły wykorzystują wspólną masę.
- Czytniki RFID są zasilane napięciem 3,3 V.
- Zasilania 12 V silnika nie wolno podłączać
  bezpośrednio do pinów ESP32.
- Nowe urządzenia wymagają sprawdzenia konfliktów GPIO.

## Status weryfikacji

Dokumentacja odpowiada konfiguracji programowej
po lekcjach 5A i 5B oraz audycie projektu.

Połączenia fizyczne i działanie kompletnego urządzenia
wymagają oddzielnej weryfikacji sprzętowej.
