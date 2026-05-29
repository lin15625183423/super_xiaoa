idf_component_register(
    SRCS
        "core/A_3_1_core_types.c"
        "core/A_3_2_core_init.c"
        "core/A_3_3_m1_router.c"
        "core/A_3_4_voice_router.c"
        "core/A_3_5_command_factory.c"
        "core/A_3_6_state_machine.c"
        "core/A_3_7_dispatcher.c"
        "core/A_3_8_ai_flow.c"
        "core/A_3_9_fallback.c"
        "core/A_3_10_console_test.c"
        "ai_voice/A_3_11_voice_wakeup.c"
        "ai_voice/A_3_12_asr_text.c"
        "ai_voice/A_3_13_ai_client.c"
        "ai_voice/A_3_14_tts.c"
        "ai_voice/A_3_15_personality.c"
    INCLUDE_DIRS "include"
    REQUIRES module1_input module2_expression freertos log console nvs_flash esp_http_client json esp_wifi esp_netif esp_event esp_adc usb_serial_jtag vfs
)
