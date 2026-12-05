# CapteurPoulsLCD
Un projet réalisé par Colin Bélanger Lemaire, William Doré et Camilien Provencher utilisant le microcontrolleur kl27z, le capteur de pouls max30102, l'écran LCD1602 ainsi que son extension PCF8574.

## Branchement

Ports USB en haut, la colonne 1 est tout à gauche et la colonne 4 tout à droite. Compte les trous depuis le haut de chaque colonne. Saute l’espace entre les deux blocs et continue de compter.

**LCD**

- GND : colonne 1, trou 6
- VCC : colonne 1, trou 5 (5 V)
- SDA : colonne 1, trou 13 (A4)
- SCL : colonne 1, trou 14 (A5)

**MAX30102**

- GND : colonne 1, trou 7
- RD : libre
- IRD : libre
- INT : libre
- SDA : colonne 4, trou 2 (D14)
- SCL : colonne 4, trou 1 (D15)
- VIN : colonne 1, trou 4 (3,3 V)

**XBee S2C local (émetteur Zigbee)**

| FRDM-KL27Z | XBee S2C à 20 broches |
| --- | --- |
| 3,3 V (colonne 1, trou 4) | VCC (broche 1) |
| GND (colonne 1, trou 6 ou 7) | GND (broche 10) |
| PTD3 (J1, broche 7 selon le brochage NXP, UART2 TX) | DIN (broche 3) |

PTD3 est disponible dans ce montage. Le LCD utilise PTB0/PTB1 et le MAX30102 utilise PTD6/PTD7. Laisser DOUT du XBee (broche 2) débranchée avec le firmware actuel, qui envoie les commandes sur UART2. Si les broches d’alimentation de la carte sont déjà occupées, utiliser les rails 3,3 V et GND communs de la platine d’essai.

Dans XCTU, régler le XBee local à 9 600 bauds et en mode API sans échappement (`AP=1`). Les deux modules doivent être sur le même réseau Zigbee.

**XBee S2C distant (récepteur Zigbee)**

- Relier VCC (broche 1) à une alimentation de 3,3 V et GND (broche 10) à la masse du récepteur.
- Relier DIO0 (broche 20) à l’anode de la LED à travers une résistance en série. Relier la cathode à la masse du récepteur.
- Vérifier que l’adresse 64 bits du récepteur correspond à celle dans [XBeeS2C.c](frdmkl27z_i2c_dma_b2b_transfer_master/source/XBeeS2C.c), soit `0013A20041A18D15` dans le firmware actuel.

[Schéma de la FRDM-KL27Z](https://www.nxp.com/downloads/en/schematics/FRDM-KL27Z-SCH.pdf#page=5) · [Brochage du XBee S2C (Digi)](https://docs.digi.com/resources/documentation/digidocs/90001506/reference/r_pinouts_th_smt_s2c.htm)
