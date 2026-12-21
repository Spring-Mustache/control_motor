set(B "${CMAKE_CURRENT_LIST_DIR}/../../HMI_V15_1_Landscape")
set(D "${CMAKE_CURRENT_LIST_DIR}/../deps")
if(NOT EXISTS "${D}/GFX/Adafruit_GFX.cpp")
  message(FATAL_ERROR "Run python prepare_deps.py in HMI_V17_Xiaozhi first")
endif()
idf_component_register(
  SRCS "entry.cpp" "HmiAppV17.cpp" "VoiceAgent.cpp" "BoardAudio.cpp"
       "${B}/HmiModel.cpp"
       "${D}/GFX/Adafruit_GFX.cpp" "${D}/GFX/Adafruit_SPITFT.cpp"
       "${D}/ILI9341/Adafruit_ILI9341.cpp"
       "${D}/BusIO/Adafruit_BusIO_Register.cpp"
       "${D}/BusIO/Adafruit_I2CDevice.cpp" "${D}/BusIO/Adafruit_SPIDevice.cpp"
  INCLUDE_DIRS "." "${CMAKE_BINARY_DIR}" "${B}" "${D}/GFX" "${D}/ILI9341" "${D}/BusIO"
  REQUIRES esp_driver_i2c esp_driver_i2s esp_driver_gpio esp_timer esp_event
)
