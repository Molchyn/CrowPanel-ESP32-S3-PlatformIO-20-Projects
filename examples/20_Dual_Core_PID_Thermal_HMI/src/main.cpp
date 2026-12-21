#include <Arduino.h>
#include <lvgl.h>
#include "LGFX_CrowPanel_70.hpp"

typedef struct {
    float Kp, Ki, Kd;
    float setpoint, measured, integral, prev_error, output_pct;
} PIDController;

PIDController pid = { 2.5f, 0.4f, 0.8f, 65.0f, 25.0f, 0.0f, 0.0f, 0.0f };

float computePID(PIDController *p, float dt) {
    float err = p->setpoint - p->measured;
    p->integral = constrain(p->integral + err * dt, -50.0f, 50.0f);
    float deriv = (err - p->prev_error) / dt;
    p->prev_error = err;
    p->output_pct = constrain(p->Kp * err + p->Ki * p->integral + p->Kd * deriv, 0.0f, 100.0f);
    return p->output_pct;
}

void pidTaskCore0(void *pv) {
    for (;;) {
        float out = computePID(&pid, 0.1f);
        // Simulate thermal plant response for standalone bench testing
        pid.measured += (out * 0.02f) - (pid.measured - 25.0f) * 0.01f;
        Serial.printf("SP: %.1f | PV: %.1f | Out: %.1f%%\n", pid.setpoint, pid.measured, out);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void setup() {
    Serial.begin(115200);
    xTaskCreatePinnedToCore(pidTaskCore0, "pid_loop", 4096, NULL, 2, NULL, 0);
}

void loop() { delay(50); }
