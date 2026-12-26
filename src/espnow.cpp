/* Copyright_License {

  Copyright (C) 2006-2022 www.hlballon.com
  Version 1.0 220621 Hilmar Lorenz
  Version 1.1 220625 Hilmar "WiFi STA Mode"
  Version 1.2 220728 Hilmar "Haik modification, no change in functions"






  The fundamentals of our implementation for a HotAirBallooning Burner Control System (HLBc) are described on

  http://www.hlballon.com/brennersteuerung.php


  The system realizes the barometric acceleration measurement and provides a direct estimation of the
  vertical forces applied by external impulses (burner, meteorological influences) to the balloon.

  This program is free software; you can redistribute it and/or
  modify it under the terms of the GNU General Public License
  as published by the Free Software Foundation; either version 2
  of the License, or (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program; if not, write to the Free Software
  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
}
*/
// #include <M5Core2.h>
#include <esp_now.h>
#include <WiFi.h>
// #include <ESPmDNS.h>
#include "espnow.h"


bool pushBurn;
int runtime;
int readingId;
int16_t actSlaves = 0;
int gps_year = 0;
int gps_mon = 0;
int gps_day = 0;
int gps_std = 0;
int gps_min = 0;
int gps_sek = 0;

float alt = 0.0;
float vario = 0.0;
float a_baro = 0.0;
float gps_speed = 0.0;
float gps_altitude = 0.0;
float gps_track_angle = 0.0;
float gps_koord_lat_grd = 0.0;
float gps_koord_long_grd = 0.0;

float ruuvi_Temp = 0.0; // Ruuvi temperature in Celsius
float ruuvi_Hum = 0.0; // Ruuvi humidity in percentage




// Structure example to receive data
// Must match the sender structure



typedef struct struct_message {
  int16_t id;
  bool bBurn;
  int16_t nSlv; 
  int16_t gps_Year;
  int16_t gps_Month;
  int16_t gps_Day;
  int16_t gps_Hour;
  int16_t gps_Min;
  int16_t gps_Sec;
  float h;
  float v;
  float acc;
  float gps_v;
  float gps_h;
  float gps_ang;
  float gps_Lat;
  float gps_Lon;
  float ruuvi_Temp;
  float ruuvi_Hum;
  int runTime;
  int readingId;
} struct_message;

// Create a struct_message called sDat
struct_message sDat;


// callback function that will be executed when data is received
void OnDataRecv(const uint8_t *mac_addr, const uint8_t *incomingData, int len)
{
  char macStr[18];
  // Serial.print("Packet received from: ");
  snprintf(macStr, sizeof(macStr), "%02x:%02x:%02x:%02x:%02x:%02x",
           mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
  // Serial.println(macStr);
  memcpy(&sDat, incomingData, sizeof(sDat));
  

  //  Serial.printf("Board ID %u: %u bytes\n", sDat.id, len);
  // Update the structures with the new incoming data

  pushBurn = sDat.bBurn;
  alt = sDat.h;
  vario = sDat.v;
  a_baro = sDat.acc;
  gps_year = int(sDat.gps_Year);
  gps_mon = int(sDat.gps_Month);
  gps_day = int(sDat.gps_Day);
  gps_std = int(sDat.gps_Hour);
  gps_min = int(sDat.gps_Min);
  gps_sek = int(sDat.gps_Sec);
  actSlaves = sDat.nSlv;
  gps_speed = sDat.gps_v;
  gps_altitude = sDat.gps_h;
  gps_track_angle = sDat.gps_ang;
  gps_koord_lat_grd = sDat.gps_Lat;
  gps_koord_long_grd = sDat.gps_Lon;
  ruuvi_Temp = sDat.ruuvi_Temp;
  ruuvi_Hum = sDat.ruuvi_Hum;
  runtime = sDat.runTime;
  readingId = sDat.readingId;

//  Serial.printf("readingId: %d \n", sDat.readingId);
//   Serial.printf("vario: %0.3f \n", sDat.v);
//   Serial.printf("a-baro: %0.3f \n", sDat.acc);
//   Serial.println();

}

void espnow_setup()
{
  WiFi.mode(WIFI_MODE_STA);

  Serial.println(WiFi.macAddress());


  // Init ESP-NOW
  if (esp_now_init() != ESP_OK)
  {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(OnDataRecv);

}
