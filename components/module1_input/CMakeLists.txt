idf_component_register(
    SRCS
        "src/A_1_1_m1_input.c"
        "src/A_1_2_imu_read.c"
        "src/A_1_3_detect_shake.c"
        "src/A_1_4_detect_picked_up.c"
        "src/A_1_5_idle_timer.c"
        "src/A_1_6_sleep_candidate.c"
        "src/A_1_7_env_read.c"
        "src/A_1_8_button.c"
        "src/A_1_9_sensor_error.c"

        "bmi270/bmi2.c"
        "bmi270/bmi270.c"

    INCLUDE_DIRS
        "include"
        "bmi270"

    REQUIRES
        freertos
        log
        driver
        esp_adc
)