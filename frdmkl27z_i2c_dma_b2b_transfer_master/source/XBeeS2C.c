#include "XBeeS2C.h"

#include "fsl_uart.h"

void XBee_SetLED(uint8_t state)
{
    uint8_t frame[] = {
        0x7E,             // Début de trame
        0x00, 0x10,       // Longueur
        0x17,             // Remote AT Command
        0x01,             // Frame ID

        // Adresse du XBee distant
        0x00, 0x13, 0xA2, 0x00,
        0x41, 0xA1, 0x8D, 0x15,

        0xFF, 0xFE,       // Adressage 64 bits
        0x02,             // Appliquer immédiatement
        'D', '0',         // Commande DIO0
        state,            // 4 = OFF, 5 = ON
        0x00              // Checksum
    };

    uint8_t sum = 0;

    for (size_t i = 3; i < sizeof(frame) - 1; i++)
    {
        sum += frame[i];
    }

    frame[sizeof(frame) - 1] = 0xFF - sum;

    UART_WriteBlocking(UART2, frame, sizeof(frame));
}
