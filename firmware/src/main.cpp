#include <Arduino.h>
#include <Preferences.h>

#include "domain/Spice.hpp"
#include "core/InventoryManager.hpp"
#include "services/StorageService.hpp"
#include "hardware/LimitSwitch.hpp"
#include "hardware/StepperMotor.hpp"
#include "core/CarouselController.hpp"
#include "config/Pins.hpp"

#define TEST_IS_RELEASED 1
#define TEST_STEP_DELAY 1
#define TEST_NEXT_PREVIOUS 1

LimitSwitch homeSwitch(Pins::HOME_SWITCH);
LimitSwitch secondSwitch(Pins::SECOND_SWITCH);

StepperMotor motor(
    Pins::MOTOR_STEP,
    Pins::MOTOR_DIR,
    Pins::MOTOR_EN
);

CarouselController carousel(motor, homeSwitch);
StorageService storage;

int passed = 0;
int failed = 0;


void startTest(const char* title) {
    passed = 0;
    failed = 0;
    Serial.println();
    Serial.println(title);
}

void check(const char* name, bool result) {
    Serial.print(result ? "[OK] " : "[FAIL] ");
    Serial.println(name);
    if (result) passed++;
    else failed++;
}

void summary() {
    Serial.printf("Wynik: %d OK, %d FAIL\n", passed, failed);
}

// 1A, 2A, 3A: testy na lokalnych obiektach, bez zapisu do Flash.
void testInventory() {
    startTest("=== A: Spice / InventoryManager ===");
    Spice spice(3, "Papryka");
    check("Spice: numer miejsca", spice.getSlot() == 3);
    check("Spice: nazwa", spice.getName() == "Papryka");
    spice.setName("Pieprz");
    check("Spice: setName", spice.getName() == "Pieprz");

    InventoryManager inv;
    check("Nowy magazyn jest pusty", inv.getCount() == 0);
    check("Puste miejsce", !inv.isSlotOccupied(1));
    check("Brak nazwy", inv.findSlotByName("Pieprz") == -1);
    check("Odczyt pustego miejsca", inv.getSpiceName(1) == "");
    check("Dodaj Papryka na 1", inv.addSpice(1, "Papryka"));
    check("Dodaj Kurkuma na 5", inv.addSpice(5, "Kurkuma"));
    check("Dodaj Pieprz na 16", inv.addSpice(16, "Pieprz"));
    check("Liczba = 3", inv.getCount() == 3);
    check("Miejsce 5 zajete", inv.isSlotOccupied(5));
    check("Miejsce 4 wolne", !inv.isSlotOccupied(4));
    check("Wyszukiwanie bez wielkosci liter", inv.findSlotByName("kURKUMA") == 5);
    check("Odczyt nazwy miejsca 16", inv.getSpiceName(16) == "Pieprz");

    check("Odmowa zajetego miejsca", !inv.addSpice(1, "Sol"));
    check("Odmowa powtorzonej nazwy", !inv.addSpice(2, "PAPRYKA"));
    check("Odmowa miejsca 0", !inv.addSpice(0, "Sol"));
    check("Odmowa miejsca 17", !inv.addSpice(17, "Sol"));
    check("Odmowa pustej nazwy", !inv.addSpice(2, ""));
    check("Odmowa LF w nazwie", !inv.addSpice(2, "Sol\nTest"));
    check("Odmowa CR w nazwie", !inv.addSpice(2, "Sol\rTest"));
    std::string longName;
    for (int i = 0; i < 101; i++) longName += 'a';
    check("Odmowa nazwy 101 bajtow", !inv.addSpice(2, longName));
    check("Bledne operacje nie dodaly przypraw", inv.getCount() == 3);

    check("Zmiana nazwy", inv.renameSpice(5, "Kurkuma mielona"));
    check("Nowa nazwa na miejscu 5", inv.getSpiceName(5) == "Kurkuma mielona");
    check("Stara nazwa juz nie istnieje", inv.findSlotByName("Kurkuma") == -1);
    check("Odmowa zajetej nazwy", !inv.renameSpice(5, "PAPRYKA"));
    check("Odmowa pustej nazwy przy edycji", !inv.renameSpice(5, ""));
    check("Odmowa LF przy edycji", !inv.renameSpice(5, "a\nb"));
    check("Odmowa edycji pustego miejsca", !inv.renameSpice(4, "Sol"));
    check("Nieudane zmiany zachowaly nazwe", inv.getSpiceName(5) == "Kurkuma mielona");
    check("Zmiana tylko wielkosci liter", inv.renameSpice(5, "KURKUMA MIELONA"));
    check("Nowa pisownia", inv.getSpiceName(5) == "KURKUMA MIELONA");

    check("Usuniecie miejsca 1", inv.removeSpice(1));
    check("Miejsce 1 wolne", !inv.isSlotOccupied(1));
    check("Usunieta nazwa nie istnieje", inv.findSlotByName("Papryka") == -1);
    check("Odmowa ponownego usuniecia", !inv.removeSpice(1));
    check("Odmowa usuniecia miejsca 17", !inv.removeSpice(17));
    check("Liczba po usunieciu = 2", inv.getCount() == 2);
    check("Ponowne uzycie miejsca 1", inv.addSpice(1, "Sol"));
    inv.clearInventory();
    check("Clear: liczba = 0", inv.getCount() == 0);
    check("Clear: miejsce 5 wolne", !inv.isSlotOccupied(5));
    check("Clear: brak nazwy", inv.getSpiceName(16) == "");

    bool filled = true;
    for (int i = 1; i <= InventoryManager::MAX_SLOTS; i++) {
        if (!inv.addSpice(i, std::string("Test") + std::to_string(i))) filled = false;
    }
    check("Zapelnienie wszystkich miejsc", filled && inv.getCount() == 16);
    check("Pelny magazyn odrzuca nowe dane", !inv.addSpice(16, "Extra"));
    inv.clearInventory();
    check("Ponowne czyszczenie", inv.getCount() == 0);
    summary();
}

// 3A: testy rzeczywistego NVS. Zapis tylko na wyrazne polecenie.
// Etap 1: Papryka, Kurkuma, Pieprz. Etap 2: zmiana i usuniecie.
// Etap 0: zapisany pusty magazyn.
bool matchesFixture(const InventoryManager& inv, int stage) {
    if (stage != 0 && stage != 1 && stage != 2) return false;
    int count = stage == 1 ? 3 : stage == 2 ? 2 : 0;
    if (inv.getCount() != count) return false;
    for (int slot = 1; slot <= InventoryManager::MAX_SLOTS; slot++) {
        std::string expected = "";
        if (stage == 1 && slot == 1) expected = "Papryka";
        if (stage == 1 && slot == 5) expected = "Kurkuma";
        if (stage == 2 && slot == 5) expected = "Kurkuma mielona";
        if (stage != 0 && slot == 16) expected = "Pieprz";
        if (inv.getSpiceName(slot) != expected) return false;
        if (inv.isSlotOccupied(slot) != (expected.length() > 0)) return false;
    }
    return true;
}

void printInventory(const InventoryManager& inv) {
    for (int slot = 1; slot <= InventoryManager::MAX_SLOTS; slot++) {
        std::string name = inv.getSpiceName(slot);
        Serial.print(slot);
        Serial.print(": ");
        Serial.println(name.length() ? name.c_str() : "Puste");
    }
    Serial.printf("Liczba przypraw: %d\n", inv.getCount());
}

void verifyFlash(int stage) {
    startTest("=== A: odczyt Flash ===");
    // Upewniamy sie, ze istnieje rzeczywisty zapis, takze dla etapu 0.
    Preferences prefs;
    bool opened = prefs.begin("spicecarousel", true);
    bool exists = opened && prefs.isKey("inventory");
    if (opened) prefs.end();
    check("Klucz inventory istnieje w NVS", exists);
    InventoryManager loaded;
    // Sprawdzamy, czy load zastepuje RAM, zamiast dopisywac dane.
    loaded.addSpice(2, "RAM_ONLY");
    bool ok = storage.loadInventory(loaded);
    check("loadInventory", ok);
    if (ok) {
        check("Wszystkie miejsca zgodne z etapem", matchesFixture(loaded, stage));
        check("Dane RAM sprzed odczytu usuniete", loaded.findSlotByName("RAM_ONLY") == -1);
        printInventory(loaded);
    }
    summary();
}

void writeFlash() {
    startTest("=== A: zapis danych testowych (nadpisanie NVS) ===");
    InventoryManager inv;
    bool ok = inv.addSpice(1, "Papryka");
    ok = inv.addSpice(5, "Kurkuma") && ok;
    ok = inv.addSpice(16, "Pieprz") && ok;
    check("Przygotowanie danych", ok && matchesFixture(inv, 1));
    if (ok && matchesFixture(inv, 1)) {
        check("saveInventory", storage.saveInventory(inv));
    }
    summary();
}

void changeFlash(bool clearAll) {
    startTest(clearAll ? "=== A: trwale czyszczenie ===" : "=== A: trwala edycja ===");
    InventoryManager inv;
    bool ok = storage.loadInventory(inv);
    check("Odczyt przed zmiana", ok);
    if (!ok) { summary(); return; }
    bool expected = matchesFixture(inv, clearAll ? 2 : 1);
    check("Zgodny poprzedni etap testu", expected);
    if (!expected) { summary(); return; }
    if (clearAll) {
        inv.clearInventory();
        check("Wyczyszczenie RAM", matchesFixture(inv, 0));
        if (!matchesFixture(inv, 0)) { summary(); return; }
    } else {
        bool removed = inv.removeSpice(1);
        bool renamed = inv.renameSpice(5, "Kurkuma mielona");
        check("Usuniecie Papryki", removed);
        check("Zmiana nazwy Kurkumy", renamed);
        bool correct = removed && renamed && matchesFixture(inv, 2);
        check("Poprawna zawartosc przed zapisem", correct);
        if (!correct) { summary(); return; }
    }
    check("Zapis zmienionych danych", storage.saveInventory(inv));
    summary();
}

// 1B: stan obu krancowek. 1 = wcisnieta, 0 = zwolniona.
void readSwitches() {
    Serial.printf("A=%d B=%d\n", homeSwitch.isPressed(), secondSwitch.isPressed());
}

void testSwitches(bool expectedA, bool expectedB) {
    startTest("=== B: krancowki ===");
    check("Krancowka A", homeSwitch.isPressed() == expectedA);
    check("Krancowka B", secondSwitch.isPressed() == expectedB);
#if TEST_IS_RELEASED
    check("A: isReleased", homeSwitch.isReleased() == !expectedA);
    check("B: isReleased", secondSwitch.isReleased() == !expectedB);
#endif
    readSwitches();
    summary();
}

// 2B: bezposredni ruch silnika, po nim pozycja karuzeli nieznana.
void jog(int steps, bool forward) {
    carousel.release();
    motor.enable();
    delay(20);
    motor.moveSteps(steps, forward);
    motor.disable();
    Serial.printf("Wyslano %d impulsow STEP, kierunek %s\n", steps, forward ? "+" : "-");
    Serial.println("Sprawdz ruch fizycznie. Pozycja nieznana.");
}

void printPosition() {
    Serial.printf("Bazowanie: %s, slot: %d\n", carousel.isHomed() ? "TAK" : "NIE", carousel.getCurrentSlot());
}

// 3B: kontrola wyniku programowego, nie pomiar rzeczywistego kata.
void testMove(int target) {
    int before = carousel.getCurrentSlot();
    bool homed = carousel.isHomed();
    bool expected = homed && target >= 1 && target <= 16;
    startTest("=== B: ruch do miejsca ===");
    bool ok = carousel.moveToSlot(target);
    check("Wynik moveToSlot", ok == expected);
    check("Pozycja logiczna", carousel.getCurrentSlot() == (expected ? target : before));
    printPosition();
    Serial.println("Sprawdz rzeczywisty ruch i kierunek.");
    summary();
}

void help() {
    Serial.println("\n=== SPICECAROUSEL TEST 1A-3B ===");
    Serial.println("help | a | flash_read");
    Serial.println("flash_write_TEST | flash_v1 | flash_edit | flash_v2");
    Serial.println("flash_clear_TEST | flash_v0");
    Serial.println("sw | sw00 | sw10 | sw01 | sw11");
    Serial.println("m+ | m- | slot+ | slot- | rev+");
    Serial.println("home | pos | release | liczba 0..17");
#if TEST_STEP_DELAY
    Serial.println("slow | normal");
#endif
#if TEST_NEXT_PREVIOUS
    Serial.println("next | prev");
#endif
    Serial.println("UWAGA: flash_write_TEST nadpisuje zapis magazynu.");
    Serial.println("Nie ma automatycznego ruchu przy uruchomieniu.");
}

void setup() {
    carousel.begin();
    secondSwitch.begin();
    carousel.release();
    Serial.begin(115200);
    Serial.setTimeout(1000);
    delay(1000);
    help();
}

void loop() {
    if (!Serial.available()) {
        delay(1);
        return;
    }
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.length() == 0) return;

    if (cmd == "help") help();
    else if (cmd == "a") testInventory();
    else if (cmd == "flash_read") {
        InventoryManager inv;
        if (storage.loadInventory(inv)) printInventory(inv);
        else Serial.println("[FAIL] Odczyt Flash");
    }
    else if (cmd == "flash_write_TEST") writeFlash();
    else if (cmd == "flash_v1") verifyFlash(1);
    else if (cmd == "flash_edit") changeFlash(false);
    else if (cmd == "flash_v2") verifyFlash(2);
    else if (cmd == "flash_clear_TEST") changeFlash(true);
    else if (cmd == "flash_v0") verifyFlash(0);
    else if (cmd == "sw") readSwitches();
    else if (cmd == "sw00") testSwitches(false, false);
    else if (cmd == "sw10") testSwitches(true, false);
    else if (cmd == "sw01") testSwitches(false, true);
    else if (cmd == "sw11") testSwitches(true, true);
    else if (cmd == "m+") jog(20, true);
    else if (cmd == "m-") jog(20, false);
    else if (cmd == "slot+") jog(200, true);
    else if (cmd == "slot-") jog(200, false);
    else if (cmd == "rev+") jog(3200, true);
    else if (cmd == "home") {
        Serial.println("Bazowanie w toku...");
        bool ok = carousel.home();
        Serial.println(ok ? "Bazowanie: OK" : "Bazowanie: FAIL");
        printPosition();
    }
    else if (cmd == "pos") printPosition();
    else if (cmd == "release") {
        carousel.release();
        startTest("=== B: release ===");
        check("Pozycja uniewazniona", !carousel.isHomed() && carousel.getCurrentSlot() == 0);
        summary();
    }
#if TEST_STEP_DELAY
    else if (cmd == "slow") { motor.setStepDelay(4000); Serial.println("4000 us"); }
    else if (cmd == "normal") { motor.setStepDelay(2500); Serial.println("2500 us"); }
#endif
#if TEST_NEXT_PREVIOUS
    else if (cmd == "next" || cmd == "prev") {
        int before = carousel.getCurrentSlot();
        bool homed = carousel.isHomed();
        int target = before;
        if (homed) {
            target = cmd == "next" ? (before == 16 ? 1 : before + 1)
                                  : (before == 1 ? 16 : before - 1);
        }
        startTest("=== B: next/prev ===");
        bool ok = cmd == "next" ? carousel.moveToNextSlot() : carousel.moveToPreviousSlot();
        check("Wynik operacji", ok == homed);
        check("Pozycja logiczna", carousel.getCurrentSlot() == target);
        printPosition();
        summary();
    }
#endif
    else {
        bool number = cmd.length() <= 2;
        for (unsigned int i = 0; i < cmd.length(); i++) {
            if (cmd[i] < '0' || cmd[i] > '9') number = false;
        }
        if (number) testMove(cmd.toInt());
        else Serial.println("Nieznana komenda. Wpisz help.");
    }
}
