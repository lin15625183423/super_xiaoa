idf_component_register(
    SRCS
        "src/A_2_1_expression.c"
        "src/A_2_2_image.c"
        "src/A_2_3_light.c"
        "src/A_2_4_audio.c"
        "src/A_2_5_fan.c"
        "src/A_2_6_shell_resource.c"
    INCLUDE_DIRS "include"
    REQUIRES module1_input freertos log driver spiffs esp_lcd esp_driver_i2s esp_rom
)

# resources/images 和 resources/audio 先作为资源目录保留
# 后续可改成 SPIFFS / LittleFS / LVGL C数组
# set(RESOURCE_DIRS
#     "${CMAKE_CURRENT_SOURCE_DIR}/resources/images"
#     "${CMAKE_CURRENT_SOURCE_DIR}/resources/audio"
# )
