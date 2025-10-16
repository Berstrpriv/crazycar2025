#include "lidar_utils.h"
void setupLidar() {
  #if defined(SLAMTEC_RPLIDAR_A1)
    lidar = new LDS_RPLIDAR_A1();
  #else
    #error "Define a Lidar model"
  #endif

  lidar->setScanPointCallback(lidar_scan_point_callback);
  lidar->setPacketCallback(lidar_packet_callback);
  lidar->setSerialWriteCallback(lidar_serial_write_callback);
  lidar->setSerialReadCallback(lidar_serial_read_callback);
  lidar->setMotorPinCallback(lidar_motor_pin_callback);
  lidar->setInfoCallback(lidar_info_callback);
  lidar->setErrorCallback(lidar_error_callback);

  delay(200);

  LidarSerial.begin(460800, SERIAL_8N1, LIDAR_GPIO_TX, LIDAR_GPIO_RX);
  delay(200);
  lidar->init();
}

int lidar_serial_read_callback() {
  return LidarSerial.read();
}

size_t lidar_serial_write_callback(const uint8_t * buffer, size_t length) {
  return LidarSerial.write(buffer, length);
}

void lidar_scan_point_callback(float angle_deg, float distance_mm, float quality, bool scan_completed) {
  // These should be defined globally:
  // float lidar_values[180];
  int angle_values[180];

  static int left_count = 0;
  static int right_count = 0;

  if (distance_mm > 0.0f) {
    int angle_int = (int)round(angle_deg);

    // --- Left sector: 270°–360° → -90°–0° (stored at indices 0–89)
    if (angle_int >= 270 && angle_int <= 360 && left_count < 90) {
      int remapped_angle = angle_int - 360;   // 270 -> -90 ... 360 -> 0
      int idx = 89 - left_count;              // reverse order so -90° = index 0
      if (left_count == 0 || angle_values[idx + 1] != remapped_angle) {
        lidar_values[idx] = distance_mm;
        angle_values[idx] = remapped_angle;
        left_count++;
      }
    }

    // --- Right sector: 0°–90° (stored at indices 90–179)
    else if (angle_int >= 0 && angle_int <= 90 && right_count < 90) {
      int idx = 90 + right_count;
      if (right_count == 0 || angle_values[idx - 1] != angle_int) {
        lidar_values[idx] = distance_mm;
        angle_values[idx] = angle_int;
        right_count++;
      }
    }
  }

  if (scan_completed) {
    // --- Fill missing angle slots ---
    for (int j = 0; j < 180; ++j) {
      if (angle_values[j] == 0 && j != 89 && j != 90) {
        // assign proper angle mapping (-90° to +90°)
        angle_values[j] = j - 90;
      }
    }

    // --- Linear interpolation of missing distances ---
    for (int j = 1; j < 179; ++j) {
      if (lidar_values[j] == 0) {
        int prev = j - 1;
        int next = j + 1;

        // find nearest previous nonzero
        while (prev >= 0 && lidar_values[prev] == 0) prev--;
        // find nearest next nonzero
        while (next < 180 && lidar_values[next] == 0) next++;

        if (prev >= 0 && next < 180) {
          float frac = float(j - prev) / float(next - prev);
          lidar_values[j] = lidar_values[prev] + frac * (lidar_values[next] - lidar_values[prev]);
        } else if (prev >= 0) {
          lidar_values[j] = lidar_values[prev];
        } else if (next < 180) {
          lidar_values[j] = lidar_values[next];
        }
      }
    }

    // --- Send continuous, interpolated -90° → +90° scan ---
    send_udpupdate();

    // Reset for next scan
    left_count = 0;
    right_count = 0;
  }
}

void lidar_motor_pin_callback(float value, LDS::lds_pin_t lidar_pin) {
  int pin = (lidar_pin == LDS::LDS_MOTOR_EN_PIN) ? LIDAR_GPIO_EN : LIDAR_GPIO_PWM;

  if (value <= (float)LDS::DIR_INPUT) {
    if (value == (float)LDS::DIR_OUTPUT_PWM) {

    } else {
      pinMode(pin, (value == (float)LDS::DIR_INPUT) ? INPUT : OUTPUT);
    }
    return;
  }

  if (value < (float)LDS::VALUE_PWM) {
    digitalWrite(pin, (value == (float)LDS::VALUE_HIGH) ? HIGH : LOW);
  } else {
    int pwm_value = ((1 << 11) - 1) * value;
    ledcWrite(2, pwm_value);
  }
}

void lidar_info_callback(LDS::info_t code, String info) {
  Serial.print("LiDAR info ");
  Serial.print(lidar->infoCodeToString(code));
  Serial.print(": ");
  Serial.println(info);
}

void lidar_error_callback(LDS::result_t code, String aux_info) {
  Serial.print("LiDAR error ");
  Serial.print(lidar->resultCodeToString(code));
  Serial.print(": ");
  Serial.println(aux_info);
}

void lidar_packet_callback(uint8_t * packet, uint16_t length, bool scan_completed) {
  // raw packet processing (optional)
}
