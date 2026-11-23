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
