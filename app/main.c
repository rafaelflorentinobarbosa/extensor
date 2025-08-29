#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "include/AHT10.h"
#include "include/BH1750.h"
#include "include/i2c_setup.h"
#include "include/BMP280.h"

// Interfaces I2C definidas em i2c_setup.c
extern const I2C_interface_t i2c_hw_iface0; // i2c0 (AHT10)
extern const I2C_interface_t i2c_hw_iface1; // i2c1 (BH1750)

int main() {
    stdio_init_all();

    // Aguarda conexão USB
    while (!stdio_usb_connected()) {
        sleep_ms(100);
    }

    printf("--- Iniciando Sensores AHT10 e BH1750 ---\n");

    // Inicializa I2C para os dois sensores
    setup_i2c(&i2c_hw_iface0); // AHT10 no i2c0
    setup_i2c(&i2c_hw_iface1); // BH1750 no i2c1

    // Inicializa sensores
    if (!aht10_init(i2c_hw_iface0.i2c)) {
        printf("ERRO: Falha ao inicializar o AHT10.\n");
        while (1);
    }
    bh1750_init(i2c_hw_iface1.i2c);
    

    printf("Sensores inicializados. Coletando dados...\n");

     bmp280_init(i2c_hw_iface0.i2c);

    while (1) {
        // Dados do AHT10
        aht10_data_t sensor_data;
        if (aht10_read_data(i2c_hw_iface0.i2c, &sensor_data)) {
            printf("Temp: %.2f °C | Umidade: %.2f %%  | ", 
                   sensor_data.temperature, sensor_data.humidity);
        } else {
            printf("Falha ao ler AHT10 | ");
        }

        // Dados do BH1750
        float lux = bh1750_read_lux(i2c_hw_iface1.i2c);
        if (lux >= 0) {
            printf("Luminosidade: %.2f lux\n", lux);
        } else {
            printf("Falha ao ler BH1750\n");
        }

        bmp280_data_t bmp_data;
        if (bmp280_read_data(i2c_hw_iface0.i2c, &bmp_data)) {
            printf("Pressão: %.2f hPa\n", 
                bmp_data.pressure / 100.0f);
            // Sensor tambem mede a temperaturam mas e menos preciso
            // printf("Temperatura 2: %.2f °C | Pressão: %.2f hPa\n", 
            //     bmp_data.temperature, bmp_data.pressure / 100.0f);            
        }else {
            printf("Falha ao ler BM280\n");
        }

        sleep_ms(2000);
    }

    return 0;
}