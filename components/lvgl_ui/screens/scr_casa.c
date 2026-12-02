#include "scr_casa.h"
#include "screens.h"
#include "ui.h"             /* access Squareline widget objects (e.g. ui_lblTitle) */
#include "esp_log.h"
#include "scr_casa.h"
#include "driver/temperature_sensor.h"

static const screen_config_t screen_configs[SCREEN_MAX] = {
    [SCREEN_CASA]     = SCREEN_REGISTER("Casa",     ui_scrCasa,     casa),
    [SCREEN_CARGA]    = SCREEN_REGISTER("Carga",    ui_scrCarga,    carga),
};
static const char *TAG = "scr_casa";

/* ------------------------------------------------------------------ */
/* Persistent event callbacks — registered in prepare(), survive screen
 * transitions because they are attached to the widget, not the screen. */
/* ------------------------------------------------------------------ */

/* Example:
static void on_btn_pressed(lv_event_t *e)
{
    (void)e;
    ui_screens_navigate(SCREEN_SETTINGS);
}
*/
    temperature_sensor_handle_t temp_handle = NULL;
/* ------------------------------------------------------------------ */

void scr_casa_prepare(void)
{
    /* Register callbacks on widgets that must stay active across screens.
     * Example:
     *   lv_obj_add_event_cb(ui_btnSettings, on_btn_pressed, LV_EVENT_CLICKED, NULL);
     */
    ESP_LOGD(TAG, "prepare");
}

void scr_casa_init(void)
{
    ESP_ERROR_CHECK(temperature_sensor_enable(temp_handle));

    temperature_sensor_config_t temp_sensor_config = TEMPERATURE_SENSOR_CONFIG_DEFAULT(20, 50);
ESP_ERROR_CHECK(temperature_sensor_install(&temp_sensor_config, &temp_handle));
    ESP_LOGD(TAG, "init");
}

void scr_casa_uninit(void)
{
    /* Called when leaving the main screen.
     * Stop any screen-local timers or animations here.
     */
    ESP_LOGD(TAG, "uninit");
}

void scr_casa_step(void)
{
    /* Called every ~20 ms while the main screen is active.
     * Poll sensors, update progress bars, handle encoder deltas, etc.
     * Keep this function fast — avoid blocking calls.
     */
    uint16_t adc_value;
    float temperature;
    ESP_ERROR_CHECK(temperature_sensor_get_celsius(temp_handle, &temperature));
    // Disable the temperature sensor if it is not needed and save the power
    ESP_ERROR_CHECK(temperature_sensor_disable(temp_handle));
    lv_label_set_text_fmt(ui_Temp, "%.2f", temperature);
}