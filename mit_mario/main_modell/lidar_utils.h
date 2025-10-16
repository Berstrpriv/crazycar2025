#ifndef LIDAR_UTILS_H
#define LIDAR_UTILS_H
#define SLAMTEC_RPLIDAR_A1

#include "globals.h"

void setupLidar();
int lidar_serial_read_callback();
size_t lidar_serial_write_callback(const uint8_t * buffer, size_t length);
void lidar_scan_point_callback(float angle_deg, float distance_mm, float quality, bool scan_completed);
void lidar_motor_pin_callback(float value, LDS::lds_pin_t lidar_pin);
void lidar_info_callback(LDS::info_t code, String info);
void lidar_error_callback(LDS::result_t code, String aux_info);
void lidar_packet_callback(uint8_t * packet, uint16_t length, bool scan_completed);

#endifc:\Users\bernd\Desktop\crazycar2026\mit_mario\main\hal_utils.cpp c:\Users\bernd\Desktop\crazycar2026\mit_mario\main\hal_utils.h