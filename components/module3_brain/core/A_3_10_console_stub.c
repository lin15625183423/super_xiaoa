#include "xiaoa_core_internal.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void A_3_10_console_test_line(const char *line)
{
    (void)line;
}

void A_3_10_console_task(void *arg)
{
    (void)arg;
    vTaskDelete(NULL);
}

