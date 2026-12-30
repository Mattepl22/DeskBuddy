# DeskBuddy

Un piccolo compagno da scrivania basato su ESP32.

## Scopo del progetto

L'obiettivo della v1 è una faccina animata sul display, che si muova in modo da sembrare viva.

Il driver del display è scritto da zero, a partire dal datasheet del controller.

## Hardware e ambiente

- **Microcontrollore:** ESP32-S3
- **Display:** AZ-Delivery TFT 1.8" a colori, 128x160, SPI, controller ST7735S
- **Framework:** ESP-IDF 6.1.0

## Stato attuale

Il progetto è in fase di sviluppo: il driver del display è in corso e non è ancora stato provato sull'hardware.

- [x] Struttura del progetto e del driver (`display.h`, `display.c`)
- [x] Scrittura di `display_init`: configurazione dei pin, del bus SPI e del display come dispositivo SPI
- [ ] Funzione di scrittura sul display (`display_draw`, per ora solo predisposta)
- [ ] Prova sull'hardware: accendere un pixel e cambiargli colore
- [ ] Task FreeRTOS
- [ ] Faccina animata (v1)

## Struttura

```
main/
├── main.c              punto di ingresso, ancora vuoto
└── App/
    ├── Inc/display.h   tipi e funzioni del driver del display
    └── Src/display.c   implementazione del driver
```
