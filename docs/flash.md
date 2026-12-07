
# Instalacja SPICECAROUSEL

## Platforma docelowa

ESP32-S3 DevKitC-1 N8, 8 MB Flash.

## Instalacja narzędzia do wgrywania

```bash
python -m pip install esptool==4.11.0
```

## Wgrywanie programu

1. Pobierz paczkę ZIP z GitHub Releases.
2. Rozpakuj archiwum.
3. Odłącz zasilanie napędu.
4. Podłącz ESP32 przez USB.
5. Sprawdź numer portu COM.
6. Otwórz terminal w katalogu z rozpakowanymi plikami.
7. Wykonaj poniższe polecenie, zastępując COM5 właściwym numerem portu:

```bash
python -m esptool --chip esp32s3 --port COM5 --baud 115200 write_flash --flash_size 8MB 0x0000 bootloader.bin 0x8000 partitions.bin 0xe000 boot_app0.bin 0x10000 firmware.bin
```

8. Zrestartuj ESP32.
9. Uruchom Serial Monitor z prędkością 115200 baud.

Nie uruchamiaj napędu przed sprawdzeniem połączeń elektrycznych i zabezpieczeniem stanowiska.

Testy fizyczne urządzenia wykonywane są niezależnie od automatycznych testów jednostkowych.