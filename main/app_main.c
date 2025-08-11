#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <inttypes.h>
#include "esp_system.h"
#include "nvs_flash.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "protocol_examples_common.h"
#include "esp_log.h"
#include "mqtt_client.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#define BTN_GPIO GPIO_NUM_4
#define MQTT_TOPIC "ifpe/ads/embarcados/esp32/btn_emr"
#define TAG "MQTT_Interrupt_Example"
#define DEBOUNCE_TIME_MS 50
static esp_mqtt_client_handle_t client_handle = NULL;
static bool mqtt_connected = false;
static QueueHandle_t gpio_evt_queue = NULL;

static void IRAM_ATTR gpio_isr_handler(void *arg)
{
    uint32_t gpio_num = (uint32_t)arg;
    xQueueSendFromISR(gpio_evt_queue, &gpio_num, NULL);
}

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;
    switch ((esp_mqtt_event_id_t)event_id)
    {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");
        mqtt_connected = true;
        break;
    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
        mqtt_connected = false;
        break;
    default:
        ESP_LOGI(TAG, "Outro evento MQTT id: %d", event->event_id);
        break;
    }
}

static void button_publish_task(void *arg)
{
    uint32_t io_num;
    static uint32_t last_isr_time = 0;

    while (true)
    {
        if (xQueueReceive(gpio_evt_queue, &io_num, portMAX_DELAY))
        {
            uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

            if (current_time - last_isr_time > DEBOUNCE_TIME_MS)
            {
                last_isr_time = current_time;

                int estado_atual = gpio_get_level(io_num);
                ESP_LOGI(TAG, "Botão GPIO[%d] pressionado. Estado estável: %d", (int)io_num, estado_atual);
                if (estado_atual == 1)
                {
                    char payload[] = "1";

                    if (mqtt_connected)
                    {
                        esp_mqtt_client_publish(client_handle, MQTT_TOPIC, payload, 0, 1, 0);
                        ESP_LOGI(TAG, "Publicado no tópico '%s', payload: '%s'", MQTT_TOPIC, payload);
                    }
                    else
                    {
                        ESP_LOGW(TAG, "Não conectado ao MQTT. Publicação cancelada.");
                    }
                }
            }
        }
    }
}

static void mqtt_app_start(void)
{
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = CONFIG_BROKER_URL,
    };
    client_handle = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_register_event(client_handle, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(client_handle);
}

static void configure_button_interrupt(void)
{
    gpio_config_t config_pino = {
        .pin_bit_mask = (1ULL << BTN_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = 1,
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_ANYEDGE};
    gpio_config(&config_pino);

    gpio_install_isr_service(0);
    gpio_isr_handler_add(BTN_GPIO, gpio_isr_handler, (void *)BTN_GPIO);
}

void app_main(void)
{
    ESP_LOGI(TAG, "[APP] Inicializando...");
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    ESP_ERROR_CHECK(example_connect());

    mqtt_app_start();

    gpio_evt_queue = xQueueCreate(10, sizeof(uint32_t));

    xTaskCreate(button_publish_task, "button_publish_task", 2048, NULL, 10, NULL);

    configure_button_interrupt();

    ESP_LOGI(TAG, "Inicialização completa. Aguardando por interrupções do botão...");
}
