#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "peripherals.h"
#include "fsl_i2c.h"
#include "fsl_port.h"
#include "fsl_debug_console.h"

#include "MAX30102.h"
#include "TC2004_LCD.h"
#include "bpm_to_lcd.h"
#include "XBeeS2C.h"
#include "menu.h"

#include <stdio.h>

#define BPM_LIMITE_BASSE 60
#define BPM_LIMITE_HAUTE 100
#define FLASH_MS 100U
#define DELAI_SANS_BATTEMENT_MS 2000U

static volatile uint32_t temps_ms;
static volatile uint32_t flash_vert_restant_ms;

void SysTick_Handler(void)
{
    temps_ms++;
    if (flash_vert_restant_ms > 0U && --flash_vert_restant_ms == 0U)
    {
        LED_GREEN_OFF();
    }
}

static void leds_afficher_bpm(int bpm)
{
    flash_vert_restant_ms = 0U;
    LED_GREEN_OFF();

    if (bpm > BPM_LIMITE_HAUTE)
    {
        LED_BLUE_OFF();
        LED_RED_ON();
    }
    else if (bpm >= BPM_LIMITE_BASSE)
    {
        LED_BLUE_OFF();
        LED_RED_OFF();
        LED_GREEN_ON();
        flash_vert_restant_ms = FLASH_MS;
    }
    else
    {
        LED_RED_OFF();
        LED_BLUE_ON();
    }
}

int main(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
    BOARD_InitDebugConsole();

    LED_RED_INIT(LOGIC_LED_OFF);
    LED_GREEN_INIT(LOGIC_LED_OFF);
    LED_BLUE_INIT(LOGIC_LED_OFF);
    PORT_SetPinMux(BOARD_LED_RED_GPIO_PORT, BOARD_LED_RED_GPIO_PIN, kPORT_MuxAsGpio);
    PORT_SetPinMux(BOARD_LED_GREEN_GPIO_PORT, BOARD_LED_GREEN_GPIO_PIN, kPORT_MuxAsGpio);
    PORT_SetPinMux(BOARD_LED_BLUE_GPIO_PORT, BOARD_LED_BLUE_GPIO_PIN, kPORT_MuxAsGpio);
    leds_afficher_bpm(0);
    SysTick_Config(SystemCoreClock / 1000U);

    // Initialisation des deux bus I2C
    i2c_master_config_t cfg;
    I2C_MasterGetDefaultConfig(&cfg);

    I2C_MasterInit(I2C0, &cfg, CLOCK_GetBusClkFreq()); // LCD
    I2C_MasterInit(I2C1, &cfg, CLOCK_GetBusClkFreq()); // MAX30102

    // Initialisation des périphériques
    lcd_init();
    max_init();

    uint32_t red, ir;
    int bpm;
    int dernier_bpm = 0;
    uint32_t dernier_battement_ms = 0;

    lcd_goto(0, 0);
    lcd_text("Moniteur cardiaque");

    bpm_to_lcd(0);
    menu_init();

    bool leds_etaient_actives = menu_leds_actives();
    bool led_xbee_allumee = false;
    uint32_t debut_flash_xbee_ms = 0U;
    XBee_SetLED(XBEE_LED_OFF);

    while (1)
    {
        menu_update(temps_ms);
        bool leds_actives = menu_leds_actives();
        bool zigbee_actif = menu_zigbee_actif();

        if (leds_actives != leds_etaient_actives)
        {
            if (!leds_actives)
            {
                flash_vert_restant_ms = 0U;
                LED_GREEN_OFF();
                LED_RED_OFF();
                LED_BLUE_OFF();
            }
            else if (dernier_bpm < BPM_LIMITE_BASSE || dernier_bpm > BPM_LIMITE_HAUTE)
            {
                leds_afficher_bpm(dernier_bpm);
            }
            leds_etaient_actives = leds_actives;
        }

        // SysTick mesure le délai, la boucle gère l’envoi UART bloquant.
        if (led_xbee_allumee && (!zigbee_actif || temps_ms - debut_flash_xbee_ms >= FLASH_MS))
        {
            XBee_SetLED(XBEE_LED_OFF);
            led_xbee_allumee = false;
        }

        bool doigt_absent = false;
        if (max_read_sample(&red, &ir))
        {
            bpm = bpm_update(ir);

            doigt_absent = ir < MAX30102_FINGER_MIN;

            // Chaque battement valide met à jour la LED et envoie le BPM sur la console série.
            // Le LCD est réécrit seulement si le BPM affiché change.
            if (bpm > 0)
            {
                dernier_battement_ms = temps_ms;
                if (leds_actives)
                {
                    leds_afficher_bpm(bpm);
                }
                if (zigbee_actif)
                {
                    XBee_SetLED(XBEE_LED_ON);
                    debut_flash_xbee_ms = temps_ms;
                    led_xbee_allumee = true;
                }
                unsigned long total_s = dernier_battement_ms / 1000UL;
                unsigned long heures = total_s / 3600UL;
                unsigned long minutes = (total_s / 60UL) % 60UL;
                unsigned long secondes = total_s % 60UL;
                // Le compteur 32 bits en millisecondes atteint au plus 1193 heures.
                char horodatage[sizeof("T+1193:00:00")];
                (void)snprintf(horodatage, sizeof(horodatage), "T+%02lu:%02lu:%02lu",
                               heures, minutes, secondes);
                PRINTF("[%s] BPM=%d\r\n", horodatage, bpm);

                if (bpm != dernier_bpm)
                {
                    bpm_to_lcd(bpm);
                    dernier_bpm = bpm;
                }
            }
        }

        if (dernier_bpm > 0 &&
            (doigt_absent || temps_ms - dernier_battement_ms >= DELAI_SANS_BATTEMENT_MS))
        {
            if (leds_actives)
            {
                leds_afficher_bpm(0);
            }
            bpm_to_lcd(0);
            dernier_bpm = 0;
        }
    }
}
