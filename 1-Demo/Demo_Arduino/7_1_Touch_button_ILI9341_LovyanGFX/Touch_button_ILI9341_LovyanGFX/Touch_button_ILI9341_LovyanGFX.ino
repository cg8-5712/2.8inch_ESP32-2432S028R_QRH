/////////////////////////////////////////////////////////////////
/*
  ESP32 | LVGL8 | Ep 0. GFX Setup (ft. LovyanGFX)
  Video Tutorial: https://youtu.be/IPCvQ4o_WP8
  Created by Eric N. (ThatProject) 
*/
/////////////////////////////////////////////////////////////////
// Download the LovyanGFX library before using //
#include <lvgl.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
lgfx::Panel_ILI9341     _panel_instance;
lgfx::Bus_SPI           _bus_instance;   // SPI bus instance
lgfx::Light_PWM         _light_instance;
lgfx::Touch_XPT2046     _touch_instance;

public:
  LGFX(void)
  {
    { // Configure SPI bus
      auto cfg = _bus_instance.config();    
      cfg.spi_host = HSPI_HOST;     // Select SPI bus to use (VSPI_HOST or HSPI_HOST)
      cfg.spi_mode = 0;             // SPI mode (0 ~ 3)
      cfg.freq_write = 55000000;    // Write clock (up to 80MHz, rounded down)
      cfg.freq_read  = 20000000;    // Read clock
      cfg.spi_3wire  = false;       // true if using MOSI for read
      cfg.use_lock   = true;        // Enable transaction lock
      cfg.dma_channel = 1;          // DMA channel (1 or 2. 0=disable)
      cfg.pin_sclk = 14;            // SPI SCLK pin
      cfg.pin_mosi = 13;            // SPI MOSI pin
      cfg.pin_miso = 12;            // SPI MISO pin (-1 = disable)
      cfg.pin_dc   = 2;             // Data/Command pin (-1 = disable)

      _bus_instance.config(cfg);    
      _panel_instance.setBus(&_bus_instance);
    }

    { // Configure display panel
      auto cfg = _panel_instance.config();    
      cfg.pin_cs           =    15;  
      cfg.pin_rst          =    -1;  
      cfg.pin_busy         =    -1;  
      cfg.memory_width     =   240;  
      cfg.memory_height    =   320;  
      cfg.panel_width      =   240;  
      cfg.panel_height     =   320;  
      cfg.offset_x         =     0;  
      cfg.offset_y         =     0;  
      cfg.offset_rotation  =     7;  // Rotation offset 0 ~ 7 (4 ~ 7 upside down)
      cfg.dummy_read_pixel =     8;  
      cfg.dummy_read_bits  =     1;  
      cfg.readable         =  true;  
      cfg.invert           = false;  
      cfg.rgb_order        = false;  
      cfg.dlen_16bit       = false;  
      cfg.bus_shared       =  true;  

      _panel_instance.config(cfg);
    }
    
    { // Configure backlight
      auto cfg = _light_instance.config();    
      cfg.pin_bl = 21;              
      cfg.invert = false;           
      cfg.freq   = 44100;           
      cfg.pwm_channel = 7;          

      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }

    { // Configure touchscreen
      auto cfg = _touch_instance.config();
      cfg.x_min      = 0;    
      cfg.x_max      = 239;  
      cfg.y_min      = 0;    
      cfg.y_max      = 319;  
      cfg.pin_int    = 36;   
      cfg.bus_shared = true; 
      cfg.offset_rotation = 0;
      cfg.spi_host = VSPI_HOST;
      cfg.freq = 2500000;    
      cfg.pin_sclk = 25;     
      cfg.pin_mosi = 32;     
      cfg.pin_miso = 39;     
      cfg.pin_cs   = 33;     
      
      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance);
    }
    setPanel(&_panel_instance);
  }
};
