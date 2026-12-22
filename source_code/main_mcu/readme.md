# Main mcu

 ## Uart config

AUX mcu uart: SERCOM5
AUX mcu uart pad:
  - tx:  PAD[0] -> pin 31
  - rx:  PAD[1] -> pin 32
  - RTS: PAD[2] -> pin 33
  - CTS: PAD[3] -> pin 34

PMUX config: `PMUXO_D_Val`

**info**

RTS -> output drive by receiver (1 <=> disable & 0 <=> enable)
CTS -> input read by emiter to check receiver availability
