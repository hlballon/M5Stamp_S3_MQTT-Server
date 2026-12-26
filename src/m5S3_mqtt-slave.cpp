// HLBc Version 2.0
// M5Stack MQTT Slave
// Last modified 220710 by Hilmar
// Last modified 230611 by Hilmar
// Last modified 240929 by Hilmar
// Last modified 250105 by Hilmar
// Last modified 250615 by Hilmar
// MQTT & ESP-now Slave

#include <M5Unified.h>
#include "espnow.h"
#include "mqtt.h"


void setup(void)
{
  M5.begin();
  Serial.begin(115200);

  espnow_setup();
  init_mqtt();

}

void loop(void)
{
  M5.update();
  mqttLoop();

}