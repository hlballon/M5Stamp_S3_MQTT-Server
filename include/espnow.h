#ifndef ESPNOW_H
#define ESPNOW_H

extern bool  pushBurn;



extern int16_t actSlaves;

extern int gps_year;
extern int gps_mon;
extern int gps_day;
extern int gps_std;
extern int gps_min;
extern int gps_sek;

extern int readingId;
extern int runtime;

extern float alt;
extern float vario;
extern float a_baro;
extern float gps_speed;
extern float gps_altitude;
extern float gps_track_angle;
extern float ruuvi_Temp;
extern float ruuvi_Hum;
extern float gps_koord_lat_grd;
extern float gps_koord_long_grd;

extern void espnow_setup(void);


#endif
