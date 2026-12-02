// pantalla.h - Configuración de la LilyGo T-Display S3 (NO TOCAR)
// Los alumnos solo trabajan en el .ino
#pragma once
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#define BOTON_IZQ 0    // botón BOOT
#define BOTON_DER 14   // botón de GPIO14

class LGFX_LilyGo_Configurada : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789  _panel_instance;
    lgfx::Bus_Parallel8 _bus_instance;

public:
    LGFX_LilyGo_Configurada() {
        {
            auto cfg = _bus_instance.config();
            cfg.freq_write = 10000000;
            cfg.pin_wr = 8;
            cfg.pin_rd = 9;
            cfg.pin_rs = 7;

            cfg.pin_d0 = 39; cfg.pin_d1 = 40; cfg.pin_d2 = 41; cfg.pin_d3 = 42;
            cfg.pin_d4 = 45; cfg.pin_d5 = 46; cfg.pin_d6 = 47; cfg.pin_d7 = 48;

            _bus_instance.config(cfg);
            _panel_instance.setBus(&_bus_instance);
        }
        {
            auto cfg = _panel_instance.config();
            cfg.pin_cs     = 6;
            cfg.pin_rst    = 5;
            cfg.pin_busy   = -1;

            cfg.panel_width  = 170;
            cfg.panel_height = 320;

            cfg.offset_x     = 35;
            cfg.offset_y     = 0;

            cfg.rgb_order    = false;
            cfg.invert       = true;

            _panel_instance.config(cfg);
        }
        setPanel(&_panel_instance);
    }
};

LGFX_LilyGo_Configurada lcd;

// Una sola llamada en setup() y la pantalla queda lista (320x170, horizontal)
inline void iniciarPantalla() {
    pinMode(15, OUTPUT);
    digitalWrite(15, HIGH);   // alimentación de la pantalla
    delay(100);

    lcd.init();
    lcd.setRotation(3);

    pinMode(38, OUTPUT);
    digitalWrite(38, HIGH);   // retroiluminación

    lcd.fillScreen(TFT_BLACK);
}
