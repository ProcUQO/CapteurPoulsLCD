#include "menu.h"

#include "board.h"
#include "fsl_port.h"
#include "TC2004_LCD.h"

#define ANTIREBOND_MS 30U
#define LIGNE_ZIGBEE 2U
#define LIGNE_LEDS 3U
#define COLONNE_ETAT 14U

typedef struct
{
    bool lecture;
    bool stable;
    uint32_t changement_ms;
} bouton_t;

static bouton_t navigation;
static bouton_t validation;
static bool zigbee_selectionne;
static bool zigbee_actif;
static bool leds_actives;

static bool bouton_appuye(bouton_t *bouton, bool lecture, uint32_t temps_ms)
{
    if (lecture != bouton->lecture)
    {
        bouton->lecture = lecture;
        bouton->changement_ms = temps_ms;
    }

    if (lecture == bouton->stable || temps_ms - bouton->changement_ms < ANTIREBOND_MS)
    {
        return false;
    }

    bouton->stable = lecture;
    return lecture;
}

void menu_init(void)
{
    const gpio_pin_config_t entree = {kGPIO_DigitalInput, 0U};
    CLOCK_EnableClock(kCLOCK_PortA);
    CLOCK_EnableClock(kCLOCK_PortC);
    GPIO_PinInit(BOARD_SW1_GPIO, BOARD_SW1_GPIO_PIN, &entree);
    GPIO_PinInit(BOARD_SW3_GPIO, BOARD_SW3_GPIO_PIN, &entree);
    PORT_SetPinMux(BOARD_SW1_PORT, BOARD_SW1_GPIO_PIN, kPORT_MuxAsGpio);
    PORT_SetPinMux(BOARD_SW3_PORT, BOARD_SW3_GPIO_PIN, kPORT_MuxAsGpio);

    navigation.stable = navigation.lecture = GPIO_PinRead(BOARD_SW1_GPIO, BOARD_SW1_GPIO_PIN) == 0U;
    validation.stable = validation.lecture = GPIO_PinRead(BOARD_SW3_GPIO, BOARD_SW3_GPIO_PIN) == 0U;
    zigbee_selectionne = true;
    zigbee_actif = true;
    leds_actives = true;

    lcd_goto(LIGNE_ZIGBEE, 0);
    lcd_text("> Zigbee      ON");
    lcd_goto(LIGNE_LEDS, 0);
    lcd_text("  LED carte   ON");
}

void menu_update(uint32_t temps_ms)
{
    bool descendre = bouton_appuye(&navigation, GPIO_PinRead(BOARD_SW1_GPIO, BOARD_SW1_GPIO_PIN) == 0U, temps_ms);
    bool basculer = bouton_appuye(&validation, GPIO_PinRead(BOARD_SW3_GPIO, BOARD_SW3_GPIO_PIN) == 0U, temps_ms);

    if (descendre)
    {
        zigbee_selectionne = !zigbee_selectionne;
        lcd_goto(LIGNE_ZIGBEE, 0);
        lcd_text(zigbee_selectionne ? ">" : " ");
        lcd_goto(LIGNE_LEDS, 0);
        lcd_text(zigbee_selectionne ? " " : ">");
    }

    if (basculer)
    {
        bool *actif = zigbee_selectionne ? &zigbee_actif : &leds_actives;
        *actif = !*actif;
        lcd_goto(zigbee_selectionne ? LIGNE_ZIGBEE : LIGNE_LEDS, COLONNE_ETAT);
        lcd_text(*actif ? "ON " : "OFF");
    }
}

bool menu_zigbee_actif(void)
{
    return zigbee_actif;
}

bool menu_leds_actives(void)
{
    return leds_actives;
}
