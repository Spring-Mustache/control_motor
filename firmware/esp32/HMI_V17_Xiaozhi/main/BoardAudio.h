#pragma once
#include <stdint.h>
#include "driver/i2s_std.h"
#include "esp_codec_dev.h"
#include "esp_codec_dev_defaults.h"

// One session owns I2S0 and codec; Arduino Wire remains owner of I2C0.
class BoardAudio {
  i2s_chan_handle_t tx_=nullptr, rx_=nullptr;
  const audio_codec_data_if_t* data_=nullptr;
  const audio_codec_ctrl_if_t* ctrl_=nullptr;
  const audio_codec_gpio_if_t* gpio_=nullptr;
  const audio_codec_if_t* codec_=nullptr;
  esp_codec_dev_handle_t dev_=nullptr;
  bool opened_=false;
public:
  BoardAudio()=default;
  BoardAudio(const BoardAudio&)=delete;
  ~BoardAudio();
  bool open(int outVol=80);
  bool setVolume(int outVol);
  bool read(void* pcm, int bytes);
  bool write(void* pcm, int bytes);
  void speaker(bool enable);
};
