/**
 * A_2_6: SPIFFS资源挂载
 * 【已完成，不需改动】
 */
#include "esp_spiffs.h"
#include "esp_log.h"
#include <sys/stat.h>
#include <string.h>

static const char *TAG = "M2_RESOURCE";

/* 需要校验的关键资源文件 */
static const char *s_check_files[] = {
    "/spiffs/img_idle.png",
    "/spiffs/img_hug.png",
    "/spiffs/aud_hug.wav",
    "/spiffs/aud_error.wav",
    NULL
};

bool A_2_6_resource_mount(void)
{
    esp_vfs_spiffs_conf_t conf = {
        .base_path = "/spiffs",
        .partition_label = NULL,
        .max_files = 16,
        .format_if_mount_failed = true,
    };
    esp_err_t ret = esp_vfs_spiffs_register(&conf);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SPIFFS mount failed: %s", esp_err_to_name(ret));
        return false;
    }

    size_t total = 0, used = 0;
    esp_spiffs_info(NULL, &total, &used);
    ESP_LOGI(TAG, "SPIFFS mounted: total=%d used=%d", total, used);
    return true;
}

void A_2_6_shell_resource_check(void)
{
    int missing = 0;
    for (int i = 0; s_check_files[i] != NULL; i++) {
        struct stat st;
        if (stat(s_check_files[i], &st) != 0) {
            ESP_LOGW(TAG, "MISSING: %s", s_check_files[i]);
            missing++;
        }
    }
    if (missing == 0) {
        ESP_LOGI(TAG, "all resources ok");
    } else {
        ESP_LOGW(TAG, "%d files missing", missing);
    }
}
