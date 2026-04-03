#include <Arduino.h>
#include <Wire.h>
#include "MPU6050.h"
#include <STM32FreeRTOS.h>
#include <math.h>

MPU6050 imu;

float roll = 0.0;
float pitch = 0.0;
const int LED_PIN = PA5;

void TaskSensorAndMath(void *pvParameters); //FreeRTOS Task Parameters
void TaskLEDIndicator(void *pvParameters); //FreeRTOS Task Parameters


void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  if (!imu.begin()) {   //initializing the MPU6050
    Serial.println("MPU6050 not found");
    while (1);
  }
  
  xTaskCreate(TaskSensorAndMath, "SensorMath", 256, NULL, 2, NULL); //256 -stack size and 2 = priority 
  xTaskCreate(TaskLEDIndicator, "LEDTAsk", 128, NULL, 1, NULL);

  vTaskStartScheduler();  //start FreeRTOS Scheduler
  
}

void loop() {
  //no loop FreeRTOS will take care of the tasks
}

// read at 500 Hz
void TaskSensorAndMath(void *pvParameters) {
  (void) pvParameters;

  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = 2; //2ms delay is the 500 Hz rate

  int loopCounter = 0;
  float dt = 0.01; //10ms change in time for 100Hz

  for (;;) {
    imu.readSensors(); //read IMU every 2ms 
    loopCounter++;


    //calculate and print (takes place in every 5th loop = 100 Hz or 10ms)
    if (loopCounter >= 5) {
      float accel_pitch = atan2(-imu.ax, sqrt(imu.ay * imu.ay + imu.az * imu.az)) * 180.0 / PI;
      float accel_roll = atan2(imu.ay, imu.az) * 180.0 / PI;

      pitch = 0.98 * (pitch + imu.gy * dt) + 0.02 * accel_pitch;
      roll = 0.98 * (roll + imu.gx * dt) + 0.02 * accel_roll;


      Serial.print("Roll: ");
      Serial.print(roll);
      Serial.print(" | Pitch: ");
      Serial.println(pitch);

      loopCounter = 0; // Reset counter
    }
    vTaskDelayUntil(&xLastWakeTime, xFrequency);
    
  }
  
}


void TaskLEDIndicator(void *pvParameters) {
  (void) pvParameters;

  for (;;) {
      bool isHorizontal = false;
      bool isVertical = false;

      // Tolerance of +/- 2.0 degrees
      const float tol = 2.0;

      
      // Pitch must be near 0. Roll must be near 0, 180, or -180.
      if (abs(pitch) <= tol) {
          if (abs(roll) <= tol || abs(roll - 180.0) <= tol || abs(roll + 180.0) <= tol) {
              isHorizontal = true;
          }
      }

      
      // Pitch is near 90 or -90, OR Roll is near 90 or -90.
      if (abs(pitch - 90.0) <= tol || abs(pitch + 90.0) <= tol || 
          abs(roll - 90.0) <= tol || abs(roll + 90.0) <= tol) {
          isVertical = true;
      }

      // Turn LED ON if either condition is met
      if (isHorizontal || isVertical) {
          digitalWrite(LED_PIN, HIGH); // External LED: HIGH = ON
      } else {
          digitalWrite(LED_PIN, LOW);  // External LED: LOW = OFF
      }

      // Low priority task; check orientation at 20Hz (50ms)
      vTaskDelay(50 / portTICK_PERIOD_MS); 
  }
}

