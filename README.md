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

Il progetto è in fase di sviluppo. Le funzioni di inizializzazione e di scrittura del driver sono scritte, ma **il codice non è ancora stato testato**.

- [x] Struttura del progetto e del driver (`display.h`, `display.c`)
- [x] Scrittura di `display_init`: configurazione dei pin, del bus SPI e del display come dispositivo SPI, azzeramento dei buffer
- [x] Scrittura di `display_write`: invio di un comando e poi del dato associato
- [ ] Prova sull'hardware: accendere un pixel e cambiargli colore
- [ ] Lettura dal display
- [ ] Task FreeRTOS
- [ ] Faccina animata (v1)

## Decisioni prese

**Comunicazione con il display**

- **Libreria:** il driver usa direttamente la libreria SPI master di ESP-IDF, senza una libreria SPI dedicata.
- **Interfaccia:** seriale a 4 fili. Il pin A0 è gestito dal driver: 0 = comando, 1 = dato.
- **Modalità SPI:** 0 (CPOL = 0, CPHA = 0).
- **Frequenza di scrittura:** 10 MHz. Il limite ricavato dal datasheet è circa 15,15 MHz (periodo minimo di 66 ns).
- **Frequenza di lettura:** 1 MHz, per ora solo definita come costante. Il limite ricavato dal datasheet è circa 6,67 MHz (150 ns).
- **Cambio di frequenza:** il display viene inizializzato alla frequenza di scrittura, che verrà cambiata al volo quando servirà leggere.
- **DMA:** attivo, con canale scelto in automatico (`SPI_DMA_CH_AUTO`).
- **Host SPI:** `SPI1_HOST` non è ammesso, `display_init` restituisce un errore.

**Struttura del driver**

- `handle` e `transaction` sono dentro la struttura del display come valori, non come puntatori.
- Per la prima versione l'invio è bloccante: prima il comando, poi il dato.

**Ordine di sviluppo**

- Prima si accende un pixel e gli si cambia colore senza creare task, poi si passa alla task del display.

## Versioni successive

Idee fuori dalla v1:

- giroscopio, per capire quando DeskBuddy viene girato
- eventuali aggiornamenti OTA da remoto
- probabile modifica del case

## Struttura

```
main/
├── main.c              punto di ingresso, ancora vuoto
└── App/
    ├── Inc/display.h   tipi e funzioni del driver del display
    └── Src/display.c   implementazione del driver
```
