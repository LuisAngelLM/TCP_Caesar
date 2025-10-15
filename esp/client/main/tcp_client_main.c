/*
 * SPDX-FileCopyrightText: 2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
#include <string.h>
#include <sys/param.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "protocol_examples_common.h"
#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/sys.h"
#include <lwip/netdb.h>

// Incluimos nuestra librería de cifrado
#include "caesar.h"

#define PORT CONFIG_EXAMPLE_PORT
#define HOST_IP_ADDR CONFIG_EXAMPLE_IPV4_ADDR

static const char *TAG = "TCP_CLIENT";

void tcp_client(void)
{
    char rx_buffer[128];
    char host_ip[] = HOST_IP_ADDR;
    int addr_family = 0;
    int ip_protocol = 0;

    while (1) {
        struct sockaddr_in dest_addr;
        dest_addr.sin_addr.s_addr = inet_addr(host_ip);
        dest_addr.sin_family = AF_INET;
        dest_addr.sin_port = htons(PORT);
        addr_family = AF_INET;
        ip_protocol = IPPROTO_IP;
        
        int sock =  socket(addr_family, SOCK_STREAM, ip_protocol);
        if (sock < 0) {
            ESP_LOGE(TAG, "Unable to create socket: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG, "Socket created, connecting to %s:%d", host_ip, PORT);

        int err = connect(sock, (struct sockaddr *)&dest_addr, sizeof(struct sockaddr_in6));
        if (err != 0) {
            ESP_LOGE(TAG, "Socket unable to connect: errno %d", errno);
            break;
        }
        ESP_LOGI(TAG, "Successfully connected");

        // --- INICIO: Bloque de código modificado ---

        // 1. Define tu mensaje y la clave de cifrado
        const char* my_message = "Luislopez_0225084"; // <-- Tu mensaje
        uint8_t shift = 7;                            // <-- Elige una clave (0-25)

        // 2. Prepara un buffer para el paquete cifrado
        uint8_t encrypted_packet[128];

        // 3. Cifra el mensaje usando tu función
        size_t packet_len = caesar_encrypt_bytes(my_message, shift, encrypted_packet, sizeof(encrypted_packet));

        // 4. Envía el paquete ya cifrado al servidor
        if (packet_len > 0) {
            err = send(sock, encrypted_packet, packet_len, 0);
            if (err < 0) {
                ESP_LOGE(TAG, "Error occurred during sending: errno %d", errno);
                break; // Sal del bucle si hay un error
            }
        }
        
        // --- FIN: Bloque de código modificado ---

        int len = recv(sock, rx_buffer, sizeof(rx_buffer) - 1, 0);
        // Error occurred during receiving
        if (len < 0) {
            ESP_LOGE(TAG, "recv failed: errno %d", errno);
            break;
        }
        // Data received
        else {
            rx_buffer[len] = 0; // Null-terminate whatever we received and treat like a string
            ESP_LOGI(TAG, "Received %d bytes from %s:", len, host_ip);
            ESP_LOGI(TAG, "%s", rx_buffer);
        }

        shutdown(sock, 0);
        close(sock);
        
        // Espera 5 segundos antes de volver a enviar
        ESP_LOGI(TAG, "Waiting 5 seconds before next transmission...");
        vTaskDelay(5000 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    ESP_ERROR_CHECK(example_connect());

    tcp_client();
}