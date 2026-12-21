#include "BoardAudio.h"
#include "I2cLock.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
namespace {
constexpr gpio_num_t Amp=GPIO_NUM_1;
int clampVol(int v){return v<0?0:(v>100?100:v);}
}
bool BoardAudio::open(int outVol){
  // HMI initializes GPIO1 as muted and Wire on GPIO15/16 before starting AI.
  gpio_set_level(Amp,1);
  i2c_master_bus_handle_t bus=nullptr;
  if(i2c_master_get_bus_handle(I2C_NUM_0,&bus)!=ESP_OK || !bus) return false;
  i2s_chan_config_t ch=I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0,I2S_ROLE_MASTER);
  ch.auto_clear=true;
  if(i2s_new_channel(&ch,&tx_,&rx_)!=ESP_OK) return false;
  i2s_std_config_t cfg{};
  cfg.clk_cfg=I2S_STD_CLK_DEFAULT_CONFIG(16000);
  cfg.slot_cfg=I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT,I2S_SLOT_MODE_STEREO);
  cfg.gpio_cfg.mclk=GPIO_NUM_4; cfg.gpio_cfg.bclk=GPIO_NUM_5;
  cfg.gpio_cfg.ws=GPIO_NUM_7; cfg.gpio_cfg.dout=GPIO_NUM_8; cfg.gpio_cfg.din=GPIO_NUM_6;
  if(i2s_channel_init_std_mode(tx_,&cfg)!=ESP_OK || i2s_channel_init_std_mode(rx_,&cfg)!=ESP_OK) return false;
  if(i2s_channel_enable(tx_)!=ESP_OK || i2s_channel_enable(rx_)!=ESP_OK) return false;
  audio_codec_i2s_cfg_t d{}; d.port=I2S_NUM_0; d.tx_handle=tx_; d.rx_handle=rx_;
  data_=audio_codec_new_i2s_data(&d);
  audio_codec_i2c_cfg_t c{}; c.port=I2C_NUM_0; c.addr=ES8311_CODEC_DEFAULT_ADDR; c.bus_handle=bus; c.clock_speed_hz=100000;
  ctrl_=audio_codec_new_i2c_ctrl(&c); gpio_=audio_codec_new_gpio();
  if(!data_||!ctrl_||!gpio_) return false;
  {
    board_i2c::Guard lock(200);
    if(!lock.locked()) return false;
    uint8_t reset=0x1f;
    if(ctrl_->write_reg(ctrl_,0,1,&reset,1)!=0) return false;
  }
  vTaskDelay(pdMS_TO_TICKS(5));
  {
    board_i2c::Guard lock(200);
    if(!lock.locked()) return false;
    es8311_codec_cfg_t es{}; es.ctrl_if=ctrl_; es.gpio_if=gpio_;
    es.codec_mode=ESP_CODEC_DEV_WORK_MODE_BOTH; es.pa_pin=-1; es.use_mclk=true;
    es.hw_gain.pa_voltage=5.0; es.hw_gain.codec_dac_voltage=3.3;
    codec_=es8311_codec_new(&es); if(!codec_) return false;
    esp_codec_dev_cfg_t dc{}; dc.dev_type=ESP_CODEC_DEV_TYPE_IN_OUT; dc.codec_if=codec_; dc.data_if=data_;
    dev_=esp_codec_dev_new(&dc); if(!dev_) return false;
    esp_codec_dev_sample_info_t fs{}; fs.sample_rate=16000; fs.bits_per_sample=16; fs.channel=1;
    if(esp_codec_dev_open(dev_,&fs)!=0) return false;
    opened_=true;
    return esp_codec_dev_set_in_gain(dev_,30.0f)==0 && esp_codec_dev_set_out_vol(dev_,clampVol(outVol))==0;
  }
}
bool BoardAudio::setVolume(int outVol){
  if(!opened_) return false;
  board_i2c::Guard lock(100);
  return lock.locked() && esp_codec_dev_set_out_vol(dev_,clampVol(outVol))==0;
}
void BoardAudio::speaker(bool enable){gpio_set_level(Amp,enable&&opened_?0:1);}
bool BoardAudio::read(void* p,int n){return opened_&&esp_codec_dev_read(dev_,p,n)==0;}
bool BoardAudio::write(void* p,int n){return opened_&&esp_codec_dev_write(dev_,p,n)==0;}
BoardAudio::~BoardAudio(){
  speaker(false);
  if(dev_){
    board_i2c::Guard lock(200);
    if(opened_) esp_codec_dev_close(dev_);
    esp_codec_dev_delete(dev_);
  }
  if(codec_) audio_codec_delete_codec_if(codec_);
  if(ctrl_) audio_codec_delete_ctrl_if(ctrl_);
  if(gpio_) audio_codec_delete_gpio_if(gpio_);
  if(data_) audio_codec_delete_data_if(data_);
  if(tx_){if(!opened_) i2s_channel_disable(tx_); i2s_del_channel(tx_);}
  if(rx_){if(!opened_) i2s_channel_disable(rx_); i2s_del_channel(rx_);}
}
