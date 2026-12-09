#include <cstdint>
#include <cstdio>
#include <string>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/adc.h"

#include "Connection.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t BUTTON_PIN {10};
constexpr std::uint32_t TEMP_ADC_INPUT {4};
constexpr float VREF {3.3f};
constexpr float ADC_STEPS {4096.0f};
constexpr float SENSOR_REF_TEMP {27.0f};
constexpr float SENSOR_REF_VOLTS {0.706f};
constexpr float SENSOR_VOLTS_PER_C {0.001721f};
constexpr std::int64_t US_PER_S {1000000};
constexpr std::uint32_t IDLE_MS {20};

float read_temperature()
{
    adc_select_input(TEMP_ADC_INPUT);
    const float voltage = adc_read() * VREF / ADC_STEPS;
    return SENSOR_REF_TEMP - (voltage - SENSOR_REF_VOLTS) / SENSOR_VOLTS_PER_C;
}

int main()
{
    stdio_init_all();

    if (cyw43_arch_init())
    {
        printf("failed to initialise\n");
        return 1;
    }

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, false);

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_down(BUTTON_PIN);

    adc_init();
    adc_set_temp_sensor_enabled(true);

    HTTPServer::AddSSIHandler({"uptime",
        []() -> std::string
        {
            const std::int64_t uptime_s {absolute_time_diff_us(HTTPServer::m_wifi_started_time, get_absolute_time()) / US_PER_S};
            return std::to_string(uptime_s);
        }
    });

    HTTPServer::AddSSIHandler({"led",
        []() -> std::string
        {
            return gpio_get(LED_PIN) ? "ON" : "OFF";
        }
    });

    HTTPServer::AddSSIHandler({"button",
        []() -> std::string
        {
            return gpio_get(BUTTON_PIN) ? "PRESSED" : "RELEASED";
        }
    });

    HTTPServer::AddSSIHandler({"temp",
        []() -> std::string
        {
            return std::to_string(read_temperature());
        }
    });

    tCGI cgi_on;
    cgi_on.pcCGIName = "/led/on";
    cgi_on.pfnCGIHandler = [](int, int, char *[], char *[]) -> const char*
    {
        gpio_put(LED_PIN, true);
        return "/index.shtml";
    };
    HTTPServer::AddCGIHandler(cgi_on);

    tCGI cgi_off;
    cgi_off.pcCGIName = "/led/off";
    cgi_off.pfnCGIHandler = [](int, int, char *[], char *[]) -> const char*
    {
        gpio_put(LED_PIN, false);
        return "/index.shtml";
    };
    HTTPServer::AddCGIHandler(cgi_off);

    HTTPServer::Init();

    while (true)
    {
        sleep_ms(IDLE_MS);
    }
}
