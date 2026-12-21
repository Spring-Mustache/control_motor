#pragma once
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

namespace board_i2c {

inline SemaphoreHandle_t& handle() {
  static StaticSemaphore_t storage{};
  static SemaphoreHandle_t mtx = nullptr;
  if (!mtx) {
    mtx = xSemaphoreCreateMutexStatic(&storage);
  }
  return mtx;
}

inline void init() {
  (void)handle();
}

class Guard {
  bool locked_ = false;
public:
  explicit Guard(uint32_t timeoutMs = 50) {
    SemaphoreHandle_t mtx = handle();
    if (mtx && xSemaphoreTake(mtx, pdMS_TO_TICKS(timeoutMs)) == pdTRUE) {
      locked_ = true;
    }
  }
  Guard(const Guard&) = delete;
  Guard& operator=(const Guard&) = delete;
  ~Guard() {
    if (locked_) {
      xSemaphoreGive(handle());
    }
  }
  bool locked() const { return locked_; }
};

}  // namespace board_i2c
