// PTZ Deck Touch - official Touch software v1.0.0 (ESP-IDF native)
// ================================================================
// v1.0.0 (Vaughn's directive, 2026-12-24) turns the proven
// bench relay below into the product. ONE firmware, TWO modes:
//   TOUCH MODE (boots here): the product - a clean menu UI on
//     the ST7789 (HOME / MENU / BUTTONS / SETTINGS /
//     TROUBLESHOOTING / ABOUT, drawn from mock_touch.py
//     mockups), per-control action assignments persisted in
//     NVS (ALL controls ship UNASSIGNED - Vaughn's standing
//     no-auto-assign rule), an EVT v=2 action stream for
//     assigned controls, and a server-rendered web UI on
//     port 80 (no accounts - a deliberate v1.0.0 omission for
//     a LAN tool, recorded in DESIGN.md).
//   TROUBLESHOOTING MODE: the stage-6 relay EXACTLY as it
//     behaved - consoles, dense status page, raw EVT v=1
//     stream, stage-4 controller. Enter from the Touch menu
//     or the 'relay' console command; exit by DOUBLE-TAPPING
//     the screen board's KEY0 or the 'touch' command.
// The relay core's own history follows, unchanged - it is the
// foundation every driver here was proven with.
// ----------------------------------------------------------------
// PTZ Deck Touch - Phase 2, bench relay stage 6.0 (ESP-IDF native)
// Stage 6.0 adds the Touch -> Lite control-event link (Vaughn's
// GO, 2026-12-24): a machine-parseable event stream on BOTH
// consoles, toggled by 'link on|off' (default off). Event lines
// start with "EVT " and carry key=value fields - TK21 stick
// position (continuous, OPERATOR-frame and normalized from the
// measured calibration: the module installs in the Touch
// rotated 90 deg CCW, so 'orient touch' - the persisted
// default - maps module right to operator up and module down
// to operator right; 'orient bench' keeps the as-tested frame
// for bench work), D-pad / center-button / KEY edges, the
// screen board's dial turns and PSH / KEY0 edges, and the N3
// deck's inputs forwarded. Diagnostics (screen JOY/JBTN, the
// 'joy' command) stay in the measured frame - only the EVT
// stream is operator-frame. The full EVT format is specified
// in BENCH-DEVKIT.md. Everything from stage 5.5 is preserved.
// Stage 5.5 is a DISPLAY-PATH FIX ONLY: the bench screen's
// lowercase glyphs rendered as the NEXT letter ("none" showed
// as "opof") because make_scr_font.py labeled the 0x5C glyph
// with a trailing backslash - C splices backslash-newline
// before stripping comments, so the 0x5D (']') entry line was
// swallowed into that comment and every glyph from ']' on sat
// one slot early in the compiled table. The generator now
// spells the label "backslash"; scr_font.h regenerated (glyph
// bytes unchanged). Full write-up in BENCH-DEVKIT.md.
// Everything from stage 5.4 is preserved.
// Stage 5.4 bakes in the MEASURED TK21 calibration from the
// live pass on 2026-12-24 (Vaughn on the stick, Quill on the
// console; the full table lives in TK21-WIRING.md): the BTNS
// ladder decode uses the measured centers with midpoint
// thresholds instead of the nominal equal zones, and every
// output names the buttons physically (D-pad up / right /
// down / left, center right, center left) - no B-numbers
// anywhere. The measured axis endpoints and rest centers are
// recorded as named constants for the future camera-control
// stage; no axis behavior changes here. Everything from
// stage 5.3 is preserved.
// Stage 5.3 adds the Lonely Binary TK21 joystick (wired by
// Vaughn 2026-12-23 per the full-map diagram: X = GPIO23 /
// ADC1 ch7, Y = GPIO22 / ch6, BTNS = GPIO20 / ch4 - the six
// buttons share that one resistor-ladder pin - KEY = GPIO24
// digital in with pull-up, pressed = low) and a READ-ONLY pin
// monitor. 'joy' prints one joystick snapshot, 'joy watch
// on|off' streams joystick changes for calibration, 'pins'
// prints every GPIO's level plus ADC raws on the ADC1 pins
// this build owns, and 'pinwatch on|off' streams pin changes.
// The monitor never configures direction, pulls or function
// on any pin it only watches, and never ADC-configures the
// ADC2 pins (GPIO49-54, the Ethernet/C6 zone) - digital peeks
// only there. The bench screen's status page gains JOY and
// JBTN lines, compressed from a 21 px to a 19 px line pitch
// so nothing Vaughn had is dropped. Everything from stage
// 5.2 is preserved.
// Stage 5 adds the bench screen: the AITRIP 2.0" ST7789 panel
// wired to this board on 2026-12-20 becomes a power-on self-test
// display (each subsystem's line lands when that subsystem
// really reports in) and then a live status page - deck /
// network / serial / TCP-console / USB state, the controller
// state, the screen board's own dial + buttons, and Vaughn's
// edge activity dots (blue = writing, red = reading) driven by
// the real transfer paths. 'scr on|off' wakes / blanks it.
// Everything from stage 4 is preserved.
// Stage 4 adds the autonomous on-chip controller: the toggle /
// split-label / knob-font-cycle behavior the Python drivers
// (key-labels/toggle4.py) ran over the network on 2026-12-23,
// ported into the firmware so the deck answers at USB speed.
// State, image selection (key_images.h) and repaints all live
// on the chip now; the network console only watches. 'ctl off'
// disables the controller and the firmware is stage 3.1 again.
// Stage 3 adds two commands to stage 2 for the Companion-diff A/B
// test: 'lbl' (the byte-exact "LBLIG" packet from capture 4) and
// 'bat <key>' (BAT header + the captured blank key JPEG + STP,
// exactly as Companion uploads a key image). Nothing else changed.
// Stage 2 adds the network half of the relay to stage 1.1: the
// board's Ethernet (internal EMAC + IP101GRI PHY, DHCP client) and
// a TCP console on port 2323 that mirrors the serial console both
// ways - Quill drives over the network while Vaughn watches the
// same lines on USB serial. All app output goes through out()
// (serial + TCP at once); commands from either side run through
// the one handle_command() and are echoed with a [serial] / [net]
// tag. The ESP-IDF boot log still goes to serial only.
// 1.1 note (kept): the command-line assemblers (serial AND TCP)
// accept printable bytes only - a 0xFF glitch byte on port open
// poisoned the first typed command in the 1.0 bench test.
// Serial command shell for the Stream Dock N3 (VID 0x5548,
// PID 0x1001) on the Waveshare ESP32-P4-Module-DEV-KIT.
//
// Vaughn's design (2026-12-22): the deck stays plugged into the
// ESP, Quill drives the ESP, commands go out and results come back
// live - no reflash per experiment.
//
// Composition: listener 1.2 (deck-listener-any-idf) is the base -
// its USB host install (custom FIFO split), ECO2 handling,
// any-device claim-and-listen pipes and report dumps are unchanged.
// Grafted from deck-waker2-idf: the transmit paths (interrupt-OUT
// send_command, EP0 control send_control with the SET_REPORT /
// GET_REPORT forms) and the CRT command byte tables. Waker2's timed
// stage chain is gone; every send is a typed command now.
//
// HARD RULES, enforced in the parser:
// - There is NO "log" command and never will be in this shell. On
//   this deck family LOG may write the boot-logo ROM; whether it
//   does on the N3 is UNRESOLVED (FIRMWARE-RESEARCH.md) and a bad
//   write may brick the deck. The parser refuses it by name.
// - Stage 1/2 had no BAT / image upload. Stage 3 adds 'bat' for
//   ONE purpose: byte-exact replay of the blank key image Companion
//   itself uploaded in capture 4 (the A/B init test). Stage 4 adds
//   the controller's pre-rendered split-label set (key_images.h,
//   generated on the bench PC and verified on this deck on
//   2026-12-23). Still no arbitrary image data: every image this
//   build can send is embedded at build time.
// - CLE exists only in its key-clear forms, never the "DC"
//   disconnect form.
//
// Self-check: when the deck (VID/PID above) connects and both pipes
// are listening, the relay fires ONE EP0 GET_REPORT version probe -
// the exact form that answered "V3.VSDN3_PXL.02.010" on 2026-12-22 -
// labelled as the built-in self-check. Nothing else is ever sent
// unprompted (the CONNECT keep-alive starts OFF).
//
// Test setup: jumper on HOST, device in port 1 (the direct port).
// Ports 2-4 sit behind the board's hub chip and cannot reach
// full-speed devices yet.

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_idf_version.h"
#include "esp_system.h"
#include "driver/uart.h"
#include "usb/usb_host.h"
// Stage 2 additions: the dual-console writer (stdarg + semaphore),
// the event loop / netif stack, the Ethernet driver (internal EMAC
// + the IP101 PHY component), and lwip sockets for the TCP server.
#include <stdarg.h>
#include <errno.h>
#include "freertos/semphr.h"
#include "esp_event.h"
#include "esp_netif.h"
// Stage 6: NVS for the persisted 'orient' setting.
#include "nvs.h"
#include "nvs_flash.h"
// Touch v1.0.0: the web UI (esp_http_server) and the PWM
// backlight (LEDC). Identifiers verified against the ESP-IDF
// 6.1.1 headers on the build PC (2026-12-24): esp_http_server.h
// (httpd_start, HTTPD_DEFAULT_CONFIG, httpd_uri_t,
// httpd_register_uri_handler, httpd_req_recv, httpd_resp_send,
// httpd_resp_send_chunk, httpd_req_get_url_query_str,
// httpd_query_key_value) and driver/ledc.h + hal/ledc_types.h
// (ledc_timer_config_t with timer_num/clk_cfg fields,
// ledc_channel_config_t, LEDC_LOW_SPEED_MODE, LEDC_TIMER_0,
// LEDC_CHANNEL_0, LEDC_TIMER_10_BIT, LEDC_AUTO_CLK,
// ledc_set_duty, ledc_update_duty).
#include "esp_http_server.h"
#include "driver/ledc.h"
#include "esp_netif_defaults.h"
#include "esp_eth.h"
#include "esp_eth_mac_esp.h"
#include "esp_eth_phy_ip101.h"
#include "lwip/sockets.h"
// Stage 4: the pre-rendered split-label key images and their
// lookup tables (generated; see the header's own banner).
#include "key_images.h"
// Stage 5: the bench screen - esp_lcd ST7789 panel + its SPI
// bus and GPIOs (backlight, dial, buttons), esp_timer for the
// activity stamps, and the generated 10x16 font. Every esp_lcd
// identifier below was verified against the ESP-IDF 6.1.1
// headers on the build PC (2026-12-23): esp_lcd_panel_st7789.h
// (esp_lcd_new_panel_st7789), esp_lcd_io_spi.h
// (esp_lcd_panel_io_spi_config_t, esp_lcd_new_panel_io_spi),
// esp_lcd_panel_dev.h (esp_lcd_panel_dev_config_t),
// esp_lcd_panel_ops.h (reset/init/draw_bitmap/mirror/swap_xy/
// invert_color/disp_on_off), esp_lcd_types.h
// (LCD_RGB_ELEMENT_ORDER_RGB).
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_st7789.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "scr_font.h"
// Stage 5.3: the ADC oneshot driver for the TK21 joystick and
// the pin monitor. Every identifier verified against the
// ESP-IDF 6.1.1 headers on the build PC (2026-12-23):
// esp_adc/adc_oneshot.h (adc_oneshot_new_unit,
// adc_oneshot_unit_init_cfg_t, adc_oneshot_chan_cfg_t,
// adc_oneshot_config_channel, adc_oneshot_read,
// adc_oneshot_io_to_channel), esp_hal_ana_conv hal/adc_types.h
// (ADC_UNIT_1, ADC_CHANNEL_*, ADC_ATTEN_DB_12,
// ADC_BITWIDTH_DEFAULT, ADC_ULP_MODE_DISABLE), soc/
// adc_channel.h (ADC1: GPIO16-23 = ch 0-7; ADC2: GPIO49-54),
// and soc/clk_tree_defs.h (ADC_DIGI_CLK_SRC_DEFAULT - there
// is no ADC_ONESHOT_CLK_SRC_DEFAULT macro in 6.1.1).
#include "esp_adc/adc_oneshot.h"
#include "soc/clk_tree_defs.h"

#define DECK_VID 0x5548
#define DECK_PID 0x1001

static usb_host_client_handle_t s_client = NULL;
static usb_device_handle_t s_deck = NULL;
static bool s_listening = false;
static bool s_is_deck = false;
static bool s_gone_confirmed = false;
static int s_live_transfers = 0;
static uint32_t s_total_reports = 0;

// ------------------------------------------------------------------
// Stage 5: bench-screen shared state. The display implementation
// (panel bring-up, rendering, the display task) sits near the
// bottom of this file, just before app_main; what lives here at
// the top is the state block every subsystem writes into, plus
// the activity stamps the screen's edge dots read. Writers only
// ever store into this block - ALL drawing happens in the
// display task - so a slow screen can never stall a USB
// callback, the controller, or a console.
//
// The semantics are deliberately honest:
// - SER ACTIVE means a byte ARRIVED on UART0 recently. The
//   CH343 gives this chip no "a computer is attached" signal,
//   so none is faked; a silent-but-open monitor reads IDLE.
// - The edge dots light on real transfers only: deck sends and
//   receives on the USB pipes, bytes to/from the TCP console
//   client, bytes out of / into the UART.
// ------------------------------------------------------------------

typedef struct {
  bool present;            // panel initialized and drawing
  bool on;                 // scr on/off: backlight + updates
  bool force_redraw;       // display task: repaint once, fully
  uint32_t boot_start_ms;  // esp_timer ms when scr_init ran
  // Facts reported in by the owning subsystems.
  bool eth_link;
  bool eth_ip;             // GOT_IP seen
  uint8_t usb_state;       // 0 pending, 1 host up, 2 install failed
  uint8_t tcp_state;       // 0 pending, 1 listening, 2 failed
  bool tcp_client;
  bool deck_present;       // a device is claimed and listened to
  bool deck_is_deck;       // ... and it is the Stream Dock N3
  bool ctl_resolved;       // controller bring-up finished
  char deck_fw[28];        // self-check firmware string
  char last_input[20];     // human name of the last deck input
  // Activity stamps, esp_timer milliseconds (0 = never).
  uint32_t deck_tx_ms, deck_rx_ms;
  uint32_t net_tx_ms, net_rx_ms;
  uint32_t ser_tx_ms, ser_rx_ms;
  // Touch v1.0.0: the third strip group is USB now (Vaughn
  // retired SER from the strip): USB = the PC/Lite link
  // session - EVT traffic out, console activity in.
  uint32_t usb_tx_ms, usb_rx_ms;
  // The screen board's own controls (display task is the writer).
  int32_t dial_count;
  bool psh_down;
  bool k0_down;
  // Stage 5.3: the TK21 joystick's latest sample (the joystick
  // task is the writer; values are raw ADC counts 0..4095).
  bool joy_ready;
  int joy_x, joy_y, joy_btns;
  int joy_btn;             // decoded ladder button (JOY_BTN_*), -1 none
  bool joy_key_down;
} scr_state_t;

static scr_state_t s_scr;
static SemaphoreHandle_t s_scr_lock = NULL;

static uint32_t scr_now_ms(void) {
  return (uint32_t)(esp_timer_get_time() / 1000);
}

// Activity stamps: plain stores, callable from any task or
// callback; the display task reads them the same way.
static void scr_stamp_deck_tx(void) { s_scr.deck_tx_ms = scr_now_ms(); }
static void scr_stamp_deck_rx(void) { s_scr.deck_rx_ms = scr_now_ms(); }
static void scr_stamp_net_tx(void)  { s_scr.net_tx_ms  = scr_now_ms(); }
static void scr_stamp_net_rx(void)  { s_scr.net_rx_ms  = scr_now_ms(); }
static void scr_stamp_ser_tx(void)  { s_scr.ser_tx_ms  = scr_now_ms(); }
static void scr_stamp_ser_rx(void)  { s_scr.ser_rx_ms  = scr_now_ms(); }
static void scr_stamp_usb_tx(void)  { s_scr.usb_tx_ms  = scr_now_ms(); }
static void scr_stamp_usb_rx(void)  { s_scr.usb_rx_ms  = scr_now_ms(); }

// The deck's firmware string, captured from the self-check
// GET_REPORT reply in ctrl_cb.
static void scr_set_deck_fw(const char *fw) {
  if (s_scr_lock) xSemaphoreTake(s_scr_lock, portMAX_DELAY);
  snprintf(s_scr.deck_fw, sizeof(s_scr.deck_fw), "%s", fw);
  if (s_scr_lock) xSemaphoreGive(s_scr_lock);
}

// Record the last deck input in Vaughn's names (1A..3C, K1..K3)
// for the status page. Called from the interface-0 transfer
// callback for ACK..OK-shaped reports only; unknown codes are
// recorded raw rather than dropped.
static void scr_note_input(const uint8_t *data, int len) {
  if (len < 11) return;
  if (data[0] != 'A' || data[1] != 'C' || data[2] != 'K') return;
  if (data[5] != 'O' || data[6] != 'K') return;
  uint8_t code = data[9];
  uint8_t state = data[10];
  char buf[20];
  const char *key = NULL;
  switch (code) {
    case 0x01: key = "1A"; break;
    case 0x02: key = "2A"; break;
    case 0x03: key = "3A"; break;
    case 0x04: key = "1B"; break;
    case 0x05: key = "2B"; break;
    case 0x06: key = "3B"; break;
    case 0x25: key = "1C"; break;
    case 0x30: key = "2C"; break;
    case 0x31: key = "3C"; break;
    default: break;
  }
  if (key) {
    snprintf(buf, sizeof(buf), "%s %s", key,
             state == 0x01 ? "PRESS" : "RELEASE");
  } else if (code == 0x35 || code == 0x33 || code == 0x34) {
    snprintf(buf, sizeof(buf), "K%d PUSH %s",
             code == 0x35 ? 1 : (code == 0x33 ? 2 : 3),
             state == 0x01 ? "DOWN" : "UP");
  } else if (code == 0x51 || code == 0x50) {
    snprintf(buf, sizeof(buf), "K1 TURN %s", code == 0x51 ? "R" : "L");
  } else if (code == 0x91 || code == 0x90) {
    snprintf(buf, sizeof(buf), "K2 TURN %s", code == 0x91 ? "R" : "L");
  } else if (code == 0x61 || code == 0x60) {
    snprintf(buf, sizeof(buf), "K3 TURN %s", code == 0x61 ? "R" : "L");
  } else {
    snprintf(buf, sizeof(buf), "0x%02X S%u", code, state);
  }
  if (s_scr_lock) xSemaphoreTake(s_scr_lock, portMAX_DELAY);
  snprintf(s_scr.last_input, sizeof(s_scr.last_input), "%s", buf);
  if (s_scr_lock) xSemaphoreGive(s_scr_lock);
}

// Implemented with the display code near app_main.
static void scr_set_enabled(bool on);

// Touch v1.0.0: the product mode flag. Boots TRUE (Touch
// mode); troubleshooting mode is the stage-6 relay. Defined
// up here because the stage-4 controller (early in this file)
// consults it; the rest of the product layer lives in the
// Touch sections below.
static bool s_mode_touch = true;
// Touch v1.0.0 forward declarations: the screen-input UI
// handlers (defined with the display code), the settings
// loader, the web server starter, the live brightness apply,
// and the link layer's hello/goodbye emitters.
static void touch_ui_dial_step(int step);
static void touch_ui_psh_edge(bool down);
static void touch_ui_k0_edge(bool down);
static void touch_set_mode(bool touch, const char *why);
static void touch_load_settings(void);
static void touch_web_start(void);
static void touch_bright_apply(void);
static void touch_ui_reset_home(void);
static void link_emit_hello(void);
static void link_emit_goodbye(void);
// USB strip stamps (defined with the screen state below).
static void scr_stamp_usb_tx(void);
static void scr_stamp_usb_rx(void);

// Stage 6: the Touch -> Lite event link. Implemented after the
// joystick section; declared here because the deck transfer
// callback (above that section) forwards deck inputs to it.
static void link_note_deck(const uint8_t *data, int len);
static void link_joy_update(void);

// ------------------------------------------------------------------
// Stage 2: dual console + Ethernet + TCP command channel.
//
// out() is the ONLY console writer for app code: it formats once
// and writes to BOTH the serial stdout and (while one is
// connected) the TCP client, under a mutex, so the serial monitor
// and the network client watch one identical console. The
// ESP-IDF boot log is not routed through out() and stays
// serial-only, which is fine: app lines are the shared record.
//
// The TCP server (port 2323) accepts ONE client at a a time.
// Lines it receives run through the same handle_command() as
// serial lines, echoed with a [net] tag (serial lines: [serial]).
// ------------------------------------------------------------------

#define RELAY_TCP_PORT 2323

static SemaphoreHandle_t s_out_lock = NULL;
static char s_out_buf[1600];
static volatile int s_tcp_client = -1;
static esp_netif_t *s_eth_netif = NULL;

static void out(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  if (!s_out_lock) {
    // Before app_main creates the lock: serial only.
    vprintf(fmt, ap);
    va_end(ap);
    return;
  }
  xSemaphoreTake(s_out_lock, portMAX_DELAY);
  int n = vsnprintf(s_out_buf, sizeof(s_out_buf), fmt, ap);
  va_end(ap);
  if (n > 0) {
    if (n >= (int)sizeof(s_out_buf)) n = (int)sizeof(s_out_buf) - 1;
    fwrite(s_out_buf, 1, (size_t)n, stdout);
    fflush(stdout);
    scr_stamp_ser_tx();
    if (s_tcp_client >= 0) {
      // Best effort only: SO_SNDTIMEO (~200 ms, set at accept
      // time) bounds the stall a dead client can cause here, and
      // a failed send just loses the mirror a line - the server
      // task reaps the dead socket from its recv side.
      if (send(s_tcp_client, s_out_buf, (size_t)n, 0) > 0) {
        scr_stamp_net_tx();
      }
    }
  }
  xSemaphoreGive(s_out_lock);
}

// ------------------------------------------------------------------
// Ethernet: the DEV-KIT's internal EMAC + IP101GRI PHY.
//
// Pin map and PHY address are the espp BSP's table for this exact
// board (ESP32-P4-Module-DEV-KIT), cross-checked against a second
// project running on the same board:
//   PHY addr 1, reset GPIO 51, MDC GPIO 31, MDIO GPIO 52
//   RMII: REF_CLK GPIO 50 (external 50 MHz clock IN from the PHY),
//         TX_EN 49, TXD0 34, TXD1 35, CRS_DV 28, RXD0 29, RXD1 30
// API identifiers were verified against the ESP-IDF 6.1.1 headers
// installed on the build PC (esp_eth_mac_esp.h: the
// eth_esp32_emac_config_t fields and esp_eth_mac_new_esp32;
// esp_eth_netif_glue.h: esp_eth_new_netif_glue; esp_netif_types.h:
// IP_EVENT_ETH_GOT_IP) and against the ESP Component Registry
// page for espressif/ip101 (header esp_eth_phy_ip101.h,
// constructor esp_eth_phy_new_ip101). CONFIG_ETH_USE_ESP32_EMAC
// defaults to y on this target (esp_eth/Kconfig), so
// sdkconfig.defaults needed no Ethernet lines.
// ------------------------------------------------------------------

static void relay_eth_event_handler(void *arg, esp_event_base_t base,
                                    int32_t event_id, void *event_data) {
  switch (event_id) {
    case ETHERNET_EVENT_CONNECTED:
      s_scr.eth_link = true;
      out("[net] Ethernet link UP\n");
      break;
    case ETHERNET_EVENT_DISCONNECTED:
      s_scr.eth_link = false;
      s_scr.eth_ip = false;
      out("[net] Ethernet link DOWN\n");
      break;
    case ETHERNET_EVENT_START:
      out("[net] Ethernet driver started\n");
      break;
    case ETHERNET_EVENT_STOP:
      out("[net] Ethernet driver stopped\n");
      break;
    default:
      break;
  }
}

static void relay_ip_event_handler(void *arg, esp_event_base_t base,
                                   int32_t event_id, void *event_data) {
  if (event_id == IP_EVENT_ETH_GOT_IP) {
    s_scr.eth_ip = true;
    ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
    out("[net] Ethernet GOT IP: " IPSTR " (mask " IPSTR ", gw " IPSTR ")\n",
        IP2STR(&event->ip_info.ip), IP2STR(&event->ip_info.netmask),
        IP2STR(&event->ip_info.gw));
    out("[net] TCP console ready at that address, port %d\n", RELAY_TCP_PORT);
  }
}

static void relay_eth_start(void) {
  esp_err_t err = esp_netif_init();
  if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
    out("[net] esp_netif_init failed: %d - networking off\n", (int)err);
    return;
  }
  err = esp_event_loop_create_default();
  if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
    out("[net] esp_event_loop_create_default failed: %d - networking off\n",
        (int)err);
    return;
  }
  err = esp_event_handler_register(ETH_EVENT, ESP_EVENT_ANY_ID,
                                   &relay_eth_event_handler, NULL);
  if (err != ESP_OK) {
    out("[net] ETH_EVENT handler register failed: %d\n", (int)err);
  }
  err = esp_event_handler_register(IP_EVENT, IP_EVENT_ETH_GOT_IP,
                                   &relay_ip_event_handler, NULL);
  if (err != ESP_OK) {
    out("[net] IP_EVENT handler register failed: %d\n", (int)err);
  }

  esp_netif_config_t netif_cfg = ESP_NETIF_DEFAULT_ETH();
  s_eth_netif = esp_netif_new(&netif_cfg);
  if (!s_eth_netif) {
    out("[net] esp_netif_new failed - networking off\n");
    return;
  }

  eth_mac_config_t mac_config = ETH_MAC_DEFAULT_CONFIG();
  eth_esp32_emac_config_t emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG();
  emac_config.smi_gpio.mdc_num = 31;
  emac_config.smi_gpio.mdio_num = 52;
  emac_config.interface = EMAC_DATA_INTERFACE_RMII;
  emac_config.clock_config.rmii.clock_mode = EMAC_CLK_EXT_IN;
  emac_config.clock_config.rmii.clock_gpio = 50;
  emac_config.emac_dataif_gpio.rmii.tx_en_num = 49;
  emac_config.emac_dataif_gpio.rmii.txd0_num = 34;
  emac_config.emac_dataif_gpio.rmii.txd1_num = 35;
  emac_config.emac_dataif_gpio.rmii.crs_dv_num = 28;
  emac_config.emac_dataif_gpio.rmii.rxd0_num = 29;
  emac_config.emac_dataif_gpio.rmii.rxd1_num = 30;
  esp_eth_mac_t *mac = esp_eth_mac_new_esp32(&emac_config, &mac_config);
  if (!mac) {
    out("[net] esp_eth_mac_new_esp32 returned NULL - networking off\n");
    return;
  }
  eth_phy_config_t phy_config = ETH_PHY_DEFAULT_CONFIG();
  phy_config.phy_addr = 1;
  phy_config.reset_gpio_num = 51;
  esp_eth_phy_t *phy = esp_eth_phy_new_ip101(&phy_config);
  if (!phy) {
    out("[net] esp_eth_phy_new_ip101 returned NULL - networking off\n");
    return;
  }
  esp_eth_config_t eth_config = ETH_DEFAULT_CONFIG(mac, phy);
  esp_eth_handle_t eth_handle = NULL;
  err = esp_eth_driver_install(&eth_config, &eth_handle);
  if (err != ESP_OK) {
    out("[net] esp_eth_driver_install failed: %d - networking off\n", (int)err);
    return;
  }
  err = esp_netif_attach(s_eth_netif, esp_eth_new_netif_glue(eth_handle));
  if (err != ESP_OK) {
    out("[net] esp_netif_attach failed: %d - networking off\n", (int)err);
    return;
  }
  err = esp_eth_start(eth_handle);
  if (err != ESP_OK) {
    out("[net] esp_eth_start failed: %d - networking off\n", (int)err);
    return;
  }
  out("[net] Ethernet started: internal EMAC + IP101GRI (addr 1), DHCP client running\n");
}

static void handle_command(char *line, const char *src_tag);

// ------------------------------------------------------------------
// TCP console server. One client at a time on RELAY_TCP_PORT.
// Received lines run through handle_command() tagged [net]; all
// console output (the results included) mirrors back to the
// client through out(). The line assembler mirrors the serial
// one, including the 1.1 printable-bytes-only rule.
// ------------------------------------------------------------------

static void tcp_server_task(void *pv) {
  int listen_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
  if (listen_sock < 0) {
    s_scr.tcp_state = 2;
    out("[net] TCP server: socket failed (errno %d) - no TCP console\n", errno);
    vTaskDelete(NULL);
    return;
  }
  int opt = 1;
  setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
  struct sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(RELAY_TCP_PORT);
  if (bind(listen_sock, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
    s_scr.tcp_state = 2;
    out("[net] TCP server: bind to port %d failed (errno %d) - no TCP console\n",
        RELAY_TCP_PORT, errno);
    close(listen_sock);
    vTaskDelete(NULL);
    return;
  }
  if (listen(listen_sock, 1) != 0) {
    s_scr.tcp_state = 2;
    out("[net] TCP server: listen failed (errno %d) - no TCP console\n", errno);
    close(listen_sock);
    vTaskDelete(NULL);
    return;
  }
  s_scr.tcp_state = 1;
  out("[net] TCP console listening on port %d (one client at a time)\n",
      RELAY_TCP_PORT);

  static char line[2112];   // same sizing as the serial assembler
  while (1) {
    struct sockaddr_in peer = {0};
    socklen_t peer_len = sizeof(peer);
    int sock = accept(listen_sock, (struct sockaddr *)&peer, &peer_len);
    if (sock < 0) {
      vTaskDelay(pdMS_TO_TICKS(200));
      continue;
    }
    // Bound the damage a dead client can do to out(): sends to
    // this socket give up after ~200 ms.
    struct timeval snd_timeout = { .tv_sec = 0, .tv_usec = 200000 };
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &snd_timeout, sizeof(snd_timeout));
    s_tcp_client = sock;
    s_scr.tcp_client = true;
    out("[net] TCP client connected: %s\n", inet_ntoa(peer.sin_addr));
    static const char banner[] =
        "PTZ Deck bench relay stage 6.0 - TCP console (the serial monitor sees the same lines).\r\n"
        "Type 'help' for the command list. 'log' is refused here too, by design.\r\n";
    if (send(sock, banner, sizeof(banner) - 1, 0) > 0) scr_stamp_net_tx();

    int pos = 0;
    char ch = 0;
    while (1) {
      int n = recv(sock, &ch, 1, 0);
      if (n <= 0) break;
      scr_stamp_net_rx();
      if (ch == '\r' || ch == '\n') {
        if (pos > 0) {
          line[pos] = '\0';
          handle_command(line, "net");
          pos = 0;
        }
      } else if (ch >= 0x20 && ch < 0x7F) {
        // Printable bytes only - the 1.1 rule, same as serial:
        // line noise never enters a command line.
        if (pos < (int)sizeof(line) - 1) line[pos++] = ch;
      }
    }
    s_tcp_client = -1;
    s_scr.tcp_client = false;
    close(sock);
    out("[net] TCP client disconnected\n");
  }
}


// One read pipe per interface we listen on.
typedef struct {
  int interface_num;
  const char *tag;
  uint8_t ep_addr;        // interrupt-IN endpoint address, 0 = none found
  uint16_t mps;           // its max packet size
  usb_transfer_t *transfer;
  uint32_t report_count;
  bool claimed;
} in_pipe_t;

static in_pipe_t s_pipes[2] = {
  { .interface_num = 0, .tag = "iface0" },
  { .interface_num = 1, .tag = "iface1" },
};

// Interface 0's interrupt-OUT endpoint - one of the two channels
// this build transmits on (the other is EP0, used by the control
// transfers). OUT_REPORT_LEN is the output report length for this
// family: 1024 bytes (PROTOCOL-BRIEF.md section 1).
// OUT_REPORT_LEN_ID is the 1025-byte form some host stacks use: a
// leading 0x00 report-ID byte + the 1024-byte report.
#define OUT_REPORT_LEN 1024
#define OUT_REPORT_LEN_ID 1025

typedef struct {
  uint8_t ep_addr;        // interrupt-OUT endpoint address, 0 = none found
  uint16_t mps;           // its max packet size
  usb_transfer_t *transfer;
} out_pipe_t;

static out_pipe_t s_out = {0};

// Command words (the bytes after the CRT prefix), PROTOCOL-BRIEF.md
// section 2 command table. Report offsets count from the first byte
// of the report itself; send_command places these bytes at report
// offset 5. LIG and MOD are built dynamically in handle_command
// (their value/mode byte sits at report offset 10, i.e. byte 5 of
// the payload); CLE with a key byte at report offset 11 (payload
// byte 6) is built dynamically too - only the all-keys form is a
// static table here. The BAT header is built dynamically in
// send_bat_image (JPEG length at report offsets 10..11, key at
// offset 12). There is deliberately no byte table for LOG,
// and CLE never carries the "DC" disconnect form.
static const uint8_t k_cmd_dis[]     = {0x44, 0x49, 0x53};                          // "DIS" - wake / display on
static const uint8_t k_cmd_connect[] = {0x43, 0x4F, 0x4E, 0x4E, 0x45, 0x43, 0x54};  // "CONNECT" - host announce / keep-alive
static const uint8_t k_cmd_cle_all[] = {0x43, 0x4C, 0x45, 0x00, 0x00, 0x00, 0xFF};  // "CLE" key-clear, key byte 0xFF at report offset 11 = all keys
static const uint8_t k_cmd_stp[]     = {0x53, 0x54, 0x50};                          // "STP" - commit / refresh
static const uint8_t k_cmd_lbl[]     = {0x4C, 0x42, 0x4C, 0x49, 0x47};              // "LBLIG" - Companion's post-CLE packet (capture 4: report offsets 5..9, rest zero); semantics unknown

// HID class requests for the EP0 control transfers (USB HID 1.11,
// section 7.2). bRequest values: GET_REPORT = 0x01, SET_REPORT =
// 0x09. wValue = (report type << 8) | report ID, with report types
// Input = 1, Output = 2, Feature = 3. bmRequestType is built from
// the espressif/usb component's USB_BM_REQUEST_TYPE_* masks in
// usb_types_ch9.h (DIR_OUT | TYPE_CLASS | RECIP_INTERFACE = 0x21
// for SET_REPORT; DIR_IN in place of DIR_OUT = 0xA1 for GET_REPORT).
#define HID_REQ_GET_REPORT 0x01
#define HID_REQ_SET_REPORT 0x09
#define HID_REPORT_TYPE_INPUT 1
#define HID_REPORT_TYPE_OUTPUT 2
#define HID_REPORT_TYPE_FEATURE 3
#define CTRL_GET_REPORT_LEN 512   // the version probe asks for up to this many bytes

// Relay state. The keep-alive starts OFF (nothing is sent
// unprompted except the one-shot version self-check on deck
// connect); "ka on" starts it, "ka off" stops it, and a disconnect
// resets all of it (see try_cleanup).
static bool s_ka_on = false;             // CONNECT keep-alive running
static bool s_ka_busy = false;           // a keep-alive transfer is in flight
static uint32_t s_ka_count = 0;          // keep-alives sent on this connection
static uint32_t s_ka_interval_ms = 8000; // keep-alive period ("ka on [seconds]")
static uint32_t s_ctrl_replies = 0;      // EP0 control transfers that returned data
static bool s_selfcheck_done = false;    // one-shot version probe fired for this connection

// ------------------------------------------------------------------
// Stage 4: the autonomous on-chip controller - state, event
// queue, and the two small hooks the USB paths call. The
// controller's working half (state application, image upload,
// the connect recipe, the display task) sits further down, after
// the send paths it drives. Behavior is a faithful port of
// key-labels/toggle4.py (2026-12-23):
//   six LCD keys with split images - upper half the key's own
//   label (1A 2A 3A / 1B 2B 3B), lower half its partner control
//   (K1 K2 K3 under the top row, 1C 2C 3C under the second row).
//   Presses toggle backgrounds blue <-> red; knob turns step
//   the knob label's font color through five colors and never
//   touch a background. 'ctl off' disables all of it.
// ------------------------------------------------------------------

typedef struct { uint8_t code; uint8_t state; } ctl_event_t;

// Pseudo-event code (not a deck code): run the connect recipe
// and repaint all six keys with the current state.
#define CTL_CODE_CONNECT 0xFE

static QueueHandle_t s_ctl_queue = NULL;
static bool s_ctl_on = true;                 // autonomous mode, default ON
// Controller state, 1-based by key number (index 0 unused).
// Backgrounds use the key_images.h indexes: 0 = blue, 1 = red.
static uint8_t s_ctl_upper[7] = {0};
static uint8_t s_ctl_lower[7] = {0};
static uint8_t s_ctl_font[4] = {0};          // per knob 1..3: font index 0..4

// Called from the interface-0 input transfer callback (task
// context, the USB client task) for every completed report
// while the deck is the connected device. Decode ONLY: check
// the report shape (the ACK..OK framing of PROTOCOL-BRIEF.md
// section 4, as the captures confirmed) and enqueue (code,
// state). No state changes and no sends happen here, so a
// report burst can never stall the USB client task behind a
// repaint - ctl_task does that work.
static void ctl_note_report(const uint8_t *data, int len) {
  if (!s_ctl_on || !s_ctl_queue) return;
  // Touch v1.0.0: in Touch mode the deck's inputs belong to
  // the product (assignments + link routing); the stage-4
  // press-to-paint behavior is TROUBLESHOOTING-mode behavior.
  // The connect recipe / keep-alive in ctl_task are untouched
  // and run in both modes, so the deck still wakes and paints
  // its labels either way.
  if (s_mode_touch) return;
  if (len < 11) return;
  if (data[0] != 'A' || data[1] != 'C' || data[2] != 'K') return;
  if (data[5] != 'O' || data[6] != 'K') return;
  ctl_event_t ev = { data[9], data[10] };
  if (xQueueSend(s_ctl_queue, &ev, 0) != pdTRUE) {
    // Queue full: drop the newest event. A knob spun faster
    // than the repaints sheds detents instead of building a
    // stale backlog; the state lands wherever the last
    // received detent put it.
    out("[ctl] event queue full - report dropped (code 0x%02X)\n", data[9]);
  }
}

// Ask the controller task to run the connect recipe + repaint.
// Called from on_device (deck connected) and from 'ctl on'.
static void ctl_request_connect(void) {
  if (!s_ctl_queue) return;
  ctl_event_t ev = { CTL_CODE_CONNECT, 0 };
  xQueueSend(s_ctl_queue, &ev, 0);
}

static const char *class_name(uint8_t c) {
  switch (c) {
    case 0x01: return "Audio";
    case 0x02: return "Communications (CDC)";
    case 0x03: return "HID";
    case 0x08: return "Mass storage";
    case 0x09: return "Hub";
    case 0x0E: return "Video";
    case 0xFF: return "Vendor-specific";
    default:   return "Other";
  }
}

// Walk the active configuration descriptor and print every interface.
// Parsed by byte offset: [0]=len [1]=type [2]=number [3]=alt
// [4]=endpoints [5]=class [6]=subclass [7]=protocol
static void dump_config(usb_device_handle_t dev) {
  const usb_config_desc_t *cfg = NULL;
  if (usb_host_get_active_config_descriptor(dev, &cfg) != ESP_OK || !cfg) {
    out("  (could not read configuration descriptor)\n");
    return;
  }
  const uint8_t *p = (const uint8_t *)cfg;
  const uint8_t *end = p + cfg->wTotalLength;
  while (p + 2 <= end && p[0] >= 2) {
    uint8_t len = p[0];
    uint8_t type = p[1];
    if (len < 2 || p + len > end) break;
    if (type == 0x04 && len >= 9) {
      out("  Interface %u alt %u: class 0x%02X (%s), subclass 0x%02X, protocol 0x%02X, %u endpoints\n",
             p[2], p[3], p[5], class_name(p[5]), p[6], p[7], p[4]);
    }
    p += len;
  }
}

// Same walk, but record the first interrupt-IN endpoint of each
// interface we listen on. Endpoint descriptor layout: [0]=len
// [1]=type(0x05) [2]=bEndpointAddress [3]=bmAttributes
// [4..5]=wMaxPacketSize [6]=bInterval
static void find_in_endpoints(usb_device_handle_t dev) {
  const usb_config_desc_t *cfg = NULL;
  if (usb_host_get_active_config_descriptor(dev, &cfg) != ESP_OK || !cfg) {
    return;
  }
  const uint8_t *p = (const uint8_t *)cfg;
  const uint8_t *end = p + cfg->wTotalLength;
  int cur_iface = -1;
  while (p + 2 <= end && p[0] >= 2) {
    uint8_t len = p[0];
    uint8_t type = p[1];
    if (len < 2 || p + len > end) break;
    if (type == 0x04 && len >= 9) {
      cur_iface = p[2];
    } else if (type == 0x05 && len >= 7 && cur_iface >= 0) {
      uint8_t addr = p[2];
      uint8_t attr = p[3];
      uint16_t mps = (uint16_t)(p[4] | (p[5] << 8));
      if ((addr & 0x80) && (attr & 0x03) == 0x03) {
        for (int i = 0; i < 2; i++) {
          if (s_pipes[i].interface_num == cur_iface && s_pipes[i].ep_addr == 0) {
            s_pipes[i].ep_addr = addr;
            s_pipes[i].mps = mps;
          }
        }
      }
    }
    p += len;
  }
}

// Same walk again, this time recording interface 0's first
// interrupt-OUT endpoint (direction bit clear) - every relay
// command report goes out on it. Mirrors find_in_endpoints() above
// except for the direction test.
static void find_out_endpoint(usb_device_handle_t dev) {
  const usb_config_desc_t *cfg = NULL;
  if (usb_host_get_active_config_descriptor(dev, &cfg) != ESP_OK || !cfg) {
    return;
  }
  const uint8_t *p = (const uint8_t *)cfg;
  const uint8_t *end = p + cfg->wTotalLength;
  int cur_iface = -1;
  while (p + 2 <= end && p[0] >= 2) {
    uint8_t len = p[0];
    uint8_t type = p[1];
    if (len < 2 || p + len > end) break;
    if (type == 0x04 && len >= 9) {
      cur_iface = p[2];
    } else if (type == 0x05 && len >= 7 && cur_iface == 0 && s_out.ep_addr == 0) {
      uint8_t addr = p[2];
      uint8_t attr = p[3];
      uint16_t mps = (uint16_t)(p[4] | (p[5] << 8));
      if (!(addr & 0x80) && (attr & 0x03) == 0x03) {
        s_out.ep_addr = addr;
        s_out.mps = mps;
      }
    }
    p += len;
  }
}

// Candidate control-id labels from PROTOCOL-BRIEF.md section 4
// (bitfocus N3 model). UNVERIFIED for this unit - the dump is what
// proves or replaces them. Annotation only; the raw bytes above the
// annotation are the deliverable.
typedef struct { uint8_t id; const char *label; } id_label_t;
static const id_label_t k_candidates[] = {
  {0x01, "LCD key 1"}, {0x02, "LCD key 2"}, {0x03, "LCD key 3"},
  {0x04, "LCD key 4"}, {0x05, "LCD key 5"}, {0x06, "LCD key 6"},
  {0x25, "plain button 1"}, {0x30, "plain button 2"}, {0x31, "plain button 3"},
  {0x35, "dial 1 push"}, {0x50, "dial 1 rotate left"}, {0x51, "dial 1 rotate right"},
  {0x33, "dial 2 push"}, {0x90, "dial 2 rotate left"}, {0x91, "dial 2 rotate right"},
  {0x34, "dial 3 push"}, {0x60, "dial 3 rotate left"}, {0x61, "dial 3 rotate right"},
  {0x00, "filler (brief: ignore)"}, {0xFF, "write acknowledgement (brief: ignore)"},
};

static const char *candidate_label(uint8_t id) {
  for (unsigned i = 0; i < sizeof(k_candidates) / sizeof(k_candidates[0]); i++) {
    if (k_candidates[i].id == id) return k_candidates[i].label;
  }
  return "no candidate in brief table";
}

// Print one report in full: header line, hex dump (16 bytes per
// line, offset first), then a light annotation line. Nothing is
// filtered or decoded away - the annotation is in addition to the
// raw bytes, never instead of them.
static void dump_report(const in_pipe_t *pipe, const uint8_t *data, int len) {
  out("[report #%lu][iface %d %s] len=%d\n",
         (unsigned long)pipe->report_count, pipe->interface_num, pipe->tag, len);
  char line[80];
  for (int off = 0; off < len; off += 16) {
    int n = len - off;
    if (n > 16) n = 16;
    int pos = snprintf(line, sizeof(line), "  %04X:", off);
    for (int i = 0; i < n; i++) {
      pos += snprintf(line + pos, sizeof(line) - (size_t)pos, " %02X", data[off + i]);
    }
    out("%s\n", line);
  }
  if (!s_is_deck) {
    out("  annotation: none - non-deck device, raw bytes only\n");
  } else if (pipe->interface_num == 0) {
    if (len >= 11 && data[0] == 'A' && data[1] == 'C' && data[2] == 'K') {
      out("  annotation: ACK header present; bytes 5-6 = %02X %02X (%s); "
             "control id byte 9 = 0x%02X (%s); state byte 10 = 0x%02X (%s)\n",
             data[5], data[6],
             (data[5] == 'O' && data[6] == 'K') ? "OK, as brief predicts" : "NOT \"OK\"",
             data[9], candidate_label(data[9]),
             data[10], data[10] == 0x01 ? "press" :
                       data[10] == 0x00 ? "release, or a dial turn (brief: turns always read 0x00)" :
                                          "other - see raw bytes");
    } else if (len >= 3) {
      out("  annotation: no ACK header (bytes 0-2 = %02X %02X %02X)\n",
             data[0], data[1], data[2]);
    }
  } else if (len >= 8) {
    // Boot keyboard report: [modifier, reserved, keycodes...]
    out("  annotation: boot-keyboard report; modifier = 0x%02X, first keycode = 0x%02X\n",
           data[0], data[2]);
  }
}

static const char *status_name(usb_transfer_status_t s) {
  switch (s) {
    case USB_TRANSFER_STATUS_COMPLETED: return "COMPLETED";
    case USB_TRANSFER_STATUS_TIMED_OUT: return "TIMED_OUT";
    case USB_TRANSFER_STATUS_CANCELED:  return "CANCELED";
    case USB_TRANSFER_STATUS_STALL:     return "STALL";
    case USB_TRANSFER_STATUS_OVERFLOW:  return "OVERFLOW";
    case USB_TRANSFER_STATUS_NO_DEVICE: return "NO_DEVICE";
    case USB_TRANSFER_STATUS_ERROR:     return "ERROR";
    case USB_TRANSFER_STATUS_SKIPPED:   return "SKIPPED";
    default:                            return "UNKNOWN";
  }
}

// Close the device out once a real disconnect has ended every pipe.
// Listener 1.2's version, plus the relay resets: keep-alive off and
// counted from zero, OUT pipe forgotten, self-check re-armed - so a
// replug starts from a clean slate.
static void try_cleanup(void) {
  if (!s_gone_confirmed || s_live_transfers > 0 || !s_deck) return;
  for (int i = 0; i < 2; i++) {
    if (s_pipes[i].claimed) {
      usb_host_interface_release(s_client, s_deck, s_pipes[i].interface_num);
      s_pipes[i].claimed = false;
    }
    s_pipes[i].ep_addr = 0;
    s_pipes[i].mps = 0;
  }
  // s_out.transfer is already NULL here: the device only closes
  // once s_live_transfers reaches 0, and every OUT transfer's
  // callback frees its transfer before decrementing that count.
  s_out.ep_addr = 0;
  s_out.mps = 0;
  s_out.transfer = NULL;
  s_ka_on = false;
  s_ka_busy = false;
  s_ka_count = 0;
  s_ctrl_replies = 0;
  s_selfcheck_done = false;
  usb_host_device_close(s_client, s_deck);
  s_deck = NULL;
  s_listening = false;
  s_is_deck = false;
  s_scr.deck_present = false;
  s_scr.deck_is_deck = false;
  s_gone_confirmed = false;
  out("[relay] Device closed out. Plug it back in to listen again.\n");
}

static void transfer_cb(usb_transfer_t *transfer) {
  in_pipe_t *pipe = (in_pipe_t *)transfer->context;
  if (transfer->status == USB_TRANSFER_STATUS_COMPLETED) {
    pipe->report_count++;
    s_total_reports++;
    dump_report(pipe, transfer->data_buffer, transfer->actual_num_bytes);
    scr_stamp_deck_rx();
    if (pipe->interface_num == 0 && s_is_deck) {
      // Stage 5: name the input for the screen's status page
      // (the controller below gets the same report).
      scr_note_input(transfer->data_buffer, transfer->actual_num_bytes);
      // Stage 6: forward the input to the Touch -> Lite event
      // link (emits an EVT line when the link is on).
      link_note_deck(transfer->data_buffer, transfer->actual_num_bytes);
      // Stage 4: hand the report to the autonomous controller
      // (decode + enqueue only; ctl_task does the rest).
      ctl_note_report(transfer->data_buffer, transfer->actual_num_bytes);
    }
    esp_err_t err = usb_host_transfer_submit(transfer);
    if (err == ESP_OK) return;
    out("[relay][%s] resubmit failed: %d - this pipe stops here\n",
           pipe->tag, (int)err);
    // Fall through to the free path below.
  } else {
    out("[relay][%s] transfer ended: status %s (%d byte(s) received)\n",
           pipe->tag, status_name(transfer->status), (int)transfer->actual_num_bytes);
    if (transfer->status == USB_TRANSFER_STATUS_NO_DEVICE ||
        transfer->status == USB_TRANSFER_STATUS_CANCELED) {
      s_gone_confirmed = true;
    }
  }
  usb_host_transfer_free(transfer);
  pipe->transfer = NULL;
  s_live_transfers--;
  try_cleanup();
}

// Claim one interface and put its first read in flight.
static bool start_pipe(in_pipe_t *pipe, usb_device_handle_t dev) {
  if (pipe->ep_addr == 0) {
    out("[relay] interface %d: no interrupt-IN endpoint found - skipped\n",
           pipe->interface_num);
    return false;
  }
  esp_err_t err = usb_host_interface_claim(s_client, dev, pipe->interface_num, 0);
  if (err != ESP_OK) {
    out("[relay] interface %d claim failed: %d\n", pipe->interface_num, (int)err);
    return false;
  }
  pipe->claimed = true;
  uint16_t mps = pipe->mps ? pipe->mps : 512;
  usb_transfer_t *transfer = NULL;
  err = usb_host_transfer_alloc(mps, 0, &transfer);
  if (err != ESP_OK || !transfer) {
    out("[relay] interface %d transfer alloc failed: %d\n",
           pipe->interface_num, (int)err);
    usb_host_interface_release(s_client, dev, pipe->interface_num);
    pipe->claimed = false;
    return false;
  }
  transfer->device_handle = dev;
  transfer->bEndpointAddress = pipe->ep_addr;
  transfer->callback = transfer_cb;
  transfer->context = pipe;
  transfer->num_bytes = mps;
  transfer->timeout_ms = 0;
  pipe->transfer = transfer;
  err = usb_host_transfer_submit(transfer);
  if (err != ESP_OK) {
    out("[relay] interface %d transfer submit failed: %d\n",
           pipe->interface_num, (int)err);
    usb_host_transfer_free(transfer);
    pipe->transfer = NULL;
    usb_host_interface_release(s_client, dev, pipe->interface_num);
    pipe->claimed = false;
    return false;
  }
  s_live_transfers++;
  out("[relay] interface %d (%s): claimed, IN endpoint 0x%02X, max packet %u - listening\n",
         pipe->interface_num, pipe->tag, pipe->ep_addr, mps);
  return true;
}

// ------------------------------------------------------------------
// Transmit paths. Two of them:
//
// (a) Interrupt-OUT (send_command / send_raw): one transfer on
//     interface 0's interrupt-OUT endpoint. send_command builds a
//     command report (PROTOCOL-BRIEF.md section 2; offsets count
//     from the first byte of the report itself): bytes 0..4 =
//     43 52 54 00 00 ("CRT\0\0"), bytes 5.. = the command payload,
//     zero padding. Two lengths: the plain 1024-byte form and the
//     1025-byte form with a leading 0x00 report-ID byte (the report
//     then starts at buffer offset 1). send_raw skips the CRT
//     framing entirely: the caller's exact bytes at the exact
//     length, or zero-padded to 1024 (rawpad).
//
// (b) EP0 control (send_control): HID class requests via
//     usb_host_transfer_submit_control. The transfer's data buffer
//     starts with the 8-byte setup packet (usb_setup_packet_t,
//     usb_types_ch9.h), followed by the data stage; num_bytes =
//     USB_SETUP_PACKET_SIZE + wLength, per the ESP-IDF USB Host API
//     reference.
// ------------------------------------------------------------------

typedef struct {
  const char *name;   // printed in the log lines
  bool is_ka;         // true only for the CONNECT keep-alive sends
} send_ctx_t;

static const send_ctx_t k_ctx_dis     = { "DIS", false };
static const send_ctx_t k_ctx_dis2    = { "DIS (1025-byte form)", false };
static const send_ctx_t k_ctx_connect = { "CONNECT", false };
static const send_ctx_t k_ctx_lig     = { "LIG", false };
static const send_ctx_t k_ctx_cle     = { "CLE", false };
static const send_ctx_t k_ctx_stp     = { "STP", false };
static const send_ctx_t k_ctx_mod     = { "MOD", false };
static const send_ctx_t k_ctx_raw     = { "RAW", false };
static const send_ctx_t k_ctx_rawpad  = { "RAWPAD", false };
static const send_ctx_t k_ctx_lbl     = { "LBL", false };
static const send_ctx_t k_ctx_bat_hdr = { "BAT header", false };
static const send_ctx_t k_ctx_bat_img = { "BAT image data", false };
static const send_ctx_t k_ctx_ctl_hdr = { "CTL BAT header", false };
static const send_ctx_t k_ctx_ctl_img = { "CTL image data", false };
static const send_ctx_t k_ctx_ka      = { "CONNECT keep-alive", true };

static void out_cb(usb_transfer_t *transfer) {
  const send_ctx_t *ctx = (const send_ctx_t *)transfer->context;
  out("[relay] %s transfer finished: status %s, %d byte(s) sent\n",
         ctx->name, status_name(transfer->status),
         (int)transfer->actual_num_bytes);
  if (transfer->status == USB_TRANSFER_STATUS_NO_DEVICE ||
      transfer->status == USB_TRANSFER_STATUS_CANCELED) {
    s_gone_confirmed = true;
  }
  if (ctx->is_ka) s_ka_busy = false;
  usb_host_transfer_free(transfer);
  if (s_out.transfer == transfer) s_out.transfer = NULL;
  s_live_transfers--;
  try_cleanup();
}

// Send one command once on the interrupt-OUT endpoint.
// total_len is the full transfer length and shift says where the
// report itself starts inside the buffer: shift 0 = the plain
// 1024-byte form (report at offset 0); shift 1 = the 1025-byte
// form (buffer byte 0 = 0x00 report-ID byte, report at offset
// 1). compact=true trims the marker to a single line (used by
// the keep-alive, which fires every interval).
static bool send_command(const send_ctx_t *ctx, const uint8_t *cmd,
                         size_t cmd_len, int total_len, int shift,
                         bool compact) {
  if (!s_deck || s_out.ep_addr == 0) {
    out("[relay] %s NOT sent - no interrupt-OUT endpoint on interface 0\n",
           ctx->name);
    return false;
  }
  usb_transfer_t *transfer = NULL;
  esp_err_t err = usb_host_transfer_alloc(total_len, 0, &transfer);
  if (err != ESP_OK || !transfer) {
    out("[relay] %s transfer alloc failed: %d - NOT sent\n",
           ctx->name, (int)err);
    return false;
  }
  uint8_t *buf = transfer->data_buffer;
  memset(buf, 0, total_len);
  uint8_t *rep = buf + shift;   // report byte 0 (shift 1 leaves buf[0] = 0x00, the report-ID byte)
  rep[0] = 0x43; rep[1] = 0x52; rep[2] = 0x54; rep[3] = 0x00; rep[4] = 0x00;  // "CRT\0\0"
  memcpy(rep + 5, cmd, cmd_len);
  transfer->device_handle = s_deck;
  transfer->bEndpointAddress = s_out.ep_addr;
  transfer->callback = out_cb;
  transfer->context = (void *)ctx;
  transfer->num_bytes = total_len;
  transfer->timeout_ms = 0;
  transfer->flags = 0;
  if (compact) {
    out("[relay] %s #%lu submitted\n", ctx->name,
           (unsigned long)s_ka_count);
  } else {
    out("[relay] Sending %s once: OUT endpoint 0x%02X, max packet %u, transfer length %d bytes%s\n",
           ctx->name, s_out.ep_addr, s_out.mps, total_len,
           shift ? " (1025-byte form: leading 0x00 report-ID byte)" : "");
    char line[96];
    size_t head = (size_t)shift + 5 + cmd_len;
    int pos = snprintf(line, sizeof(line), "[relay] %s transfer bytes 0..%u:",
                       ctx->name, (unsigned)(head - 1));
    for (size_t i = 0; i < head; i++) {
      pos += snprintf(line + pos, sizeof(line) - (size_t)pos, " %02X", buf[i]);
    }
    out("%s, all remaining bytes zero\n", line);
  }
  err = usb_host_transfer_submit(transfer);
  if (err != ESP_OK) {
    out("[relay] %s transfer submit failed: %d - NOT sent\n",
           ctx->name, (int)err);
    usb_host_transfer_free(transfer);
    return false;
  }
  s_out.transfer = transfer;
  if (ctx->is_ka) s_ka_busy = true;
  s_live_transfers++;
  scr_stamp_deck_tx();
  return true;
}

// Send the caller's exact bytes on the interrupt-OUT endpoint -
// no CRT prefix, no reframing. pad=true zero-pads the transfer to
// OUT_REPORT_LEN; pad=false sends exactly len bytes. This is the
// escape hatch for trying report shapes the named commands do not
// cover; the bytes go out exactly as typed, so the log prints the
// head of the transfer for the record.
static bool send_raw(const send_ctx_t *ctx, const uint8_t *bytes, int len,
                     bool pad) {
  if (!s_deck || s_out.ep_addr == 0) {
    out("[relay] %s NOT sent - no interrupt-OUT endpoint on interface 0\n",
           ctx->name);
    return false;
  }
  if (len <= 0) {
    out("[relay] %s NOT sent - no bytes given\n", ctx->name);
    return false;
  }
  int total = pad ? OUT_REPORT_LEN : len;
  if (pad && len > OUT_REPORT_LEN) {
    out("[relay] %s NOT sent - %d bytes exceed the %d-byte padded form\n",
           ctx->name, len, OUT_REPORT_LEN);
    return false;
  }
  usb_transfer_t *transfer = NULL;
  esp_err_t err = usb_host_transfer_alloc(total, 0, &transfer);
  if (err != ESP_OK || !transfer) {
    out("[relay] %s transfer alloc failed: %d - NOT sent\n",
           ctx->name, (int)err);
    return false;
  }
  uint8_t *buf = transfer->data_buffer;
  memset(buf, 0, total);
  memcpy(buf, bytes, len);
  transfer->device_handle = s_deck;
  transfer->bEndpointAddress = s_out.ep_addr;
  transfer->callback = out_cb;
  transfer->context = (void *)ctx;
  transfer->num_bytes = total;
  transfer->timeout_ms = 0;
  transfer->flags = 0;
  out("[relay] Sending %s once: OUT endpoint 0x%02X, max packet %u, transfer length %d bytes (%d given%s)\n",
         ctx->name, s_out.ep_addr, s_out.mps, total, len,
         pad ? ", zero-padded" : "");
  // Stage 3.1 fix: this buffer was 128 bytes in stage 3, but the
  // worst case here is 140 chars + NUL (a 44-char prefix with the
  // longest caller name, "BAT image data", plus 32 hex tokens at
  // 3 chars each). In stage 3, pos ran past the buffer, snprintf's
  // would-be-length return then made sizeof(line) - (size_t)pos
  // underflow to a huge size_t, and the loop wrote hex text over
  // the task stack - the usb_host_transfer_submit() call right
  // below then faulted on the corrupted state (Guru Meditation
  // Load access fault, captured live 2026-12-23; BENCH-DEVKIT.md
  // stage 3.1 entry). The buffer is 160 now AND the loop stops
  // while a full token + NUL still fits, so pos can never leave
  // the buffer whatever a future caller's name length is.
  char line[160];
  int show = total < 32 ? total : 32;
  int pos = snprintf(line, sizeof(line), "[relay] %s transfer bytes 0..%d:",
                     ctx->name, show - 1);
  for (int i = 0; i < show; i++) {
    if (pos >= (int)sizeof(line) - 4) break;   // room for " %02X" + NUL
    pos += snprintf(line + pos, sizeof(line) - (size_t)pos, " %02X", buf[i]);
  }
  out("%s%s\n", line, total > show ? ", ..." : "");
  err = usb_host_transfer_submit(transfer);
  if (err != ESP_OK) {
    out("[relay] %s transfer submit failed: %d - NOT sent\n",
           ctx->name, (int)err);
    usb_host_transfer_free(transfer);
    return false;
  }
  s_out.transfer = transfer;
  s_live_transfers++;
  scr_stamp_deck_tx();
  return true;
}


// ------------------------------------------------------------------
// Stage 3: BAT key-image upload ('bat <key>').
//
// Companion's upload form, decoded from capture 4
// (capture-2026-12-22/deck-out4.txt, all six headers identical in
// shape): a BAT header report - "CRT\0\0" + "BAT", JPEG length
// big-endian at report offsets 10..11, TARGET KEY at report
// offset 12 (values 1..6, in upload order), every other byte
// zero - then the raw JPEG in headerless 1024-byte chunks (the
// last one zero-padded), then an STP report. Key numbering
// matches the input-report codes 0x01..0x06 and Vaughn's labels:
// 1=1A 2=2A 3=3A 4=1B 5=2B 6=3B (the PAGE image went to key 4
// in capture 4 and showed on 1B in Vaughn's photo).
//
// The image embedded here is Companion's own blank key image,
// byte-exact from that capture: 707 bytes, starts FF D8 (JPEG
// SOI), ends FF D9 (EOI); the 1024-byte wire chunk Companion
// sent (image + zero padding) has md5 c11747f1e5..., the bare
// 707-byte JPEG md5 5643f11e.... Byte-exact replay beats a
// generated JPEG for the A/B test: if the deck wakes, it woke
// for Companion's exact bytes.
// ------------------------------------------------------------------

static const uint8_t k_blank_key_jpeg[] = {
  0xFF, 0xD8, 0xFF, 0xE0, 0x00, 0x10, 0x4A, 0x46, 0x49, 0x46, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01,
  0x00, 0x01, 0x00, 0x00, 0xFF, 0xDB, 0x00, 0x43, 0x00, 0x03, 0x02, 0x02, 0x03, 0x02, 0x02, 0x03,
  0x03, 0x03, 0x03, 0x04, 0x03, 0x03, 0x04, 0x05, 0x08, 0x05, 0x05, 0x04, 0x04, 0x05, 0x0A, 0x07,
  0x07, 0x06, 0x08, 0x0C, 0x0A, 0x0C, 0x0C, 0x0B, 0x0A, 0x0B, 0x0B, 0x0D, 0x0E, 0x12, 0x10, 0x0D,
  0x0E, 0x11, 0x0E, 0x0B, 0x0B, 0x10, 0x16, 0x10, 0x11, 0x13, 0x14, 0x15, 0x15, 0x15, 0x0C, 0x0F,
  0x17, 0x18, 0x16, 0x14, 0x18, 0x12, 0x14, 0x15, 0x14, 0xFF, 0xDB, 0x00, 0x43, 0x01, 0x03, 0x04,
  0x04, 0x05, 0x04, 0x05, 0x09, 0x05, 0x05, 0x09, 0x14, 0x0D, 0x0B, 0x0D, 0x14, 0x14, 0x14, 0x14,
  0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14,
  0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14,
  0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0xFF, 0xC0,
  0x00, 0x11, 0x08, 0x00, 0x40, 0x00, 0x40, 0x03, 0x01, 0x21, 0x00, 0x02, 0x11, 0x01, 0x03, 0x11,
  0x01, 0xFF, 0xC4, 0x00, 0x1F, 0x00, 0x00, 0x01, 0x05, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
  0x0A, 0x0B, 0xFF, 0xC4, 0x00, 0xB5, 0x10, 0x00, 0x02, 0x01, 0x03, 0x03, 0x02, 0x04, 0x03, 0x05,
  0x05, 0x04, 0x04, 0x00, 0x00, 0x01, 0x7D, 0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12, 0x21,
  0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07, 0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xA1, 0x08, 0x23,
  0x42, 0xB1, 0xC1, 0x15, 0x52, 0xD1, 0xF0, 0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0A, 0x16, 0x17,
  0x18, 0x19, 0x1A, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A,
  0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A,
  0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A,
  0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99,
  0x9A, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
  0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4, 0xD5,
  0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF1,
  0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFF, 0xC4, 0x00, 0x1F, 0x01, 0x00, 0x03,
  0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
  0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0xFF, 0xC4, 0x00, 0xB5, 0x11, 0x00,
  0x02, 0x01, 0x02, 0x04, 0x04, 0x03, 0x04, 0x07, 0x05, 0x04, 0x04, 0x00, 0x01, 0x02, 0x77, 0x00,
  0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21, 0x31, 0x06, 0x12, 0x41, 0x51, 0x07, 0x61, 0x71, 0x13,
  0x22, 0x32, 0x81, 0x08, 0x14, 0x42, 0x91, 0xA1, 0xB1, 0xC1, 0x09, 0x23, 0x33, 0x52, 0xF0, 0x15,
  0x62, 0x72, 0xD1, 0x0A, 0x16, 0x24, 0x34, 0xE1, 0x25, 0xF1, 0x17, 0x18, 0x19, 0x1A, 0x26, 0x27,
  0x28, 0x29, 0x2A, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
  0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
  0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88,
  0x89, 0x8A, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6,
  0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4,
  0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xE2,
  0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9,
  0xFA, 0xFF, 0xDA, 0x00, 0x0C, 0x03, 0x01, 0x00, 0x02, 0x11, 0x03, 0x11, 0x00, 0x3F, 0x00, 0xFC,
  0xAA, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00,
  0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2,
  0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80,
  0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A,
  0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28, 0x00, 0xA2, 0x80, 0x0A, 0x28,
  0x03, 0xFF, 0xD9,
};

// Wait until the OUT transfers submitted since 'baseline' have
// completed (out_cb decrements s_live_transfers), so the BAT
// sequence goes on the wire strictly header -> data -> STP even
// though every send is async. Returns false on timeout.
static bool wait_out_idle(int baseline, int timeout_ms) {
  int waited = 0;
  while (s_live_transfers > baseline && waited < timeout_ms) {
    vTaskDelay(pdMS_TO_TICKS(10));
    waited += 10;
  }
  return s_live_transfers <= baseline;
}

// Upload the embedded blank key image to 'key' (1..6), in
// Companion's exact form: BAT header, JPEG chunk(s), STP -
// waiting for each transfer to complete before submitting the
// next. The 707-byte image is a single chunk, zero-padded to
// 1024 by send_raw's padded form, which reproduces Companion's
// wire bytes exactly.
static bool send_bat_image(int key) {
  if (!s_deck || s_out.ep_addr == 0) {
    out("[relay] BAT NOT sent - no interrupt-OUT endpoint on interface 0\n");
    return false;
  }
  // Header payload (send_command places payload byte 0 at report
  // offset 5): "BAT" at 5..7, zeros at 8..9, length big-endian
  // at 10..11 (payload bytes 5..6), key at 12 (payload byte 7).
  uint8_t hdr[8] = {0x42, 0x41, 0x54, 0x00, 0x00,
                    (uint8_t)(sizeof(k_blank_key_jpeg) >> 8),
                    (uint8_t)(sizeof(k_blank_key_jpeg) & 0xFF),
                    (uint8_t)key};
  int base = s_live_transfers;
  out("[relay] BAT upload to key %d: header, %u-byte JPEG in 1024-byte chunk(s), STP\n",
         key, (unsigned)sizeof(k_blank_key_jpeg));
  if (!send_command(&k_ctx_bat_hdr, hdr, sizeof(hdr), OUT_REPORT_LEN, 0, false)) {
    return false;
  }
  if (!wait_out_idle(base, 3000)) {
    out("[relay] BAT aborted - header transfer did not complete within 3000 ms\n");
    return false;
  }
  if (!send_raw(&k_ctx_bat_img, k_blank_key_jpeg,
                (int)sizeof(k_blank_key_jpeg), true)) {
    return false;
  }
  if (!wait_out_idle(base, 3000)) {
    out("[relay] BAT aborted - image transfer did not complete within 3000 ms\n");
    return false;
  }
  return send_command(&k_ctx_stp, k_cmd_stp, sizeof(k_cmd_stp),
                      OUT_REPORT_LEN, 0, false);
}

// ------------------------------------------------------------------
// Stage 4 controller implementation: image selection/upload,
// the connect recipe, state application, and the display task.
// Everything here runs in ctl_task's context - never in a USB
// callback - so the blocking wait_out_idle pattern from
// send_bat_image is safe to reuse: the transfer callbacks that
// complete the sends run in the USB client task, not here.
// ------------------------------------------------------------------

static const char *const k_ctl_key_label[7] = {
  "", "1A", "2A", "3A", "1B", "2B", "3B"
};
// The lower half's own label, per key: the knobs on keys 1..3,
// the bottom-row buttons on keys 4..6.
static const char *const k_ctl_lower_label[7] = {
  "", "K1", "K2", "K3", "1C", "2C", "3C"
};
static const char *const k_ctl_font_name[5] = {
  "white", "yellow", "lime", "cyan", "orange"
};

static const char *ctl_bg_name(uint8_t bg) { return bg ? "red" : "blue"; }

// The embedded image for a key's current state.
static const key_image_t *ctl_image_for(int key) {
  if (key <= 3) {
    return &key_images_font[key - 1][s_ctl_upper[key]][s_ctl_lower[key]]
                           [s_ctl_font[key]];
  }
  return &key_images_plain[key - 4][s_ctl_upper[key]][s_ctl_lower[key]];
}

// Upload one embedded image to a key: BAT header (JPEG length
// big-endian at report offsets 10..11, key at offset 12), the
// JPEG in headerless 1024-byte chunks - the last one zero-
// padded, which is send_raw's padded form - then STP. Each
// step is awaited before the next is submitted, exactly like
// send_bat_image; the chunk count follows the image's real
// length, so keys 1..3 (larger JPEGs) send more chunks than
// the 707-byte blank of 'bat'.
static bool ctl_upload_image(int key, const key_image_t *img) {
  if (!s_deck || s_out.ep_addr == 0) {
    out("[ctl] paint key%d NOT sent - no interrupt-OUT endpoint on interface 0\n", key);
    return false;
  }
  uint8_t hdr[8] = {0x42, 0x41, 0x54, 0x00, 0x00,
                    (uint8_t)(img->len >> 8),
                    (uint8_t)(img->len & 0xFF),
                    (uint8_t)key};
  int base = s_live_transfers;
  if (!send_command(&k_ctx_ctl_hdr, hdr, sizeof(hdr), OUT_REPORT_LEN, 0, false)) {
    return false;
  }
  if (!wait_out_idle(base, 3000)) {
    out("[ctl] paint key%d aborted - header transfer did not complete within 3000 ms\n", key);
    return false;
  }
  const unsigned kChunk = (unsigned)OUT_REPORT_LEN;
  for (unsigned off = 0; off < img->len; off += kChunk) {
    unsigned n = img->len - off;
    if (n > kChunk) n = kChunk;
    if (!send_raw(&k_ctx_ctl_img, img->data + off, (int)n, true)) {
      return false;
    }
    if (!wait_out_idle(base, 3000)) {
      out("[ctl] paint key%d aborted - image chunk at %u did not complete within 3000 ms\n",
             key, off);
      return false;
    }
  }
  if (!send_command(&k_ctx_stp, k_cmd_stp, sizeof(k_cmd_stp),
                    OUT_REPORT_LEN, 0, false)) {
    return false;
  }
  if (!wait_out_idle(base, 3000)) {
    out("[ctl] paint key%d aborted - STP transfer did not complete within 3000 ms\n", key);
    return false;
  }
  return true;
}

static void ctl_paint_key(int key) {
  if (ctl_upload_image(key, ctl_image_for(key))) {
    out("[ctl] paint key%d done\n", key);
  } else {
    out("[ctl] paint key%d FAILED\n", key);
  }
}

// One command of the connect recipe, awaited like the BAT steps.
static bool ctl_recipe_send(const send_ctx_t *ctx, const uint8_t *cmd,
                            size_t cmd_len) {
  int base = s_live_transfers;
  if (!send_command(ctx, cmd, cmd_len, OUT_REPORT_LEN, 0, false)) return false;
  return wait_out_idle(base, 3000);
}

// The full Companion connect recipe (capture 4), run on deck
// connect while the controller is on; then every key is
// repainted with the CURRENT state - controller state survives
// a deck replug, and the replug repaint proves it.
static void ctl_run_connect(void) {
  out("[ctl] deck connect: recipe (keep-alive on 8 s, DIS, CLE all, LBL, LIG 100, CLE all), then repaint all keys\n");
  s_ka_interval_ms = 8000;
  s_ka_on = true;
  out("[ctl] CONNECT keep-alive ON, every 8 s\n");
  ctl_recipe_send(&k_ctx_dis, k_cmd_dis, sizeof(k_cmd_dis));
  ctl_recipe_send(&k_ctx_cle, k_cmd_cle_all, sizeof(k_cmd_cle_all));
  ctl_recipe_send(&k_ctx_lbl, k_cmd_lbl, sizeof(k_cmd_lbl));
  uint8_t lig[6] = {0x4C, 0x49, 0x47, 0x00, 0x00, 100};
  ctl_recipe_send(&k_ctx_lig, lig, sizeof(lig));
  ctl_recipe_send(&k_ctx_cle, k_cmd_cle_all, sizeof(k_cmd_cle_all));
  for (int key = 1; key <= 6; key++) ctl_paint_key(key);
}

// Apply one event to the state, log it, and mark the key
// dirty. Press mapping is toggle4.py's PRESS table; the turn
// mapping is its TURNS table (the code alone is the event -
// turn reports carry state 0, and a turn's code never collides
// with a press code, so the checks cannot cross-fire).
static void ctl_apply(const ctl_event_t *ev, bool dirty[7]) {
  uint8_t code = ev->code;
  int knob = 0, step = 0;
  switch (code) {
    case 0x51: knob = 1; step = +1; break;   // K1 right
    case 0x50: knob = 1; step = -1; break;   // K1 left
    case 0x91: knob = 2; step = +1; break;   // K2 right
    case 0x90: knob = 2; step = -1; break;   // K2 left
    case 0x61: knob = 3; step = +1; break;   // K3 right
    case 0x60: knob = 3; step = -1; break;   // K3 left
    default: break;
  }
  if (knob) {
    s_ctl_font[knob] = (uint8_t)((s_ctl_font[knob] + step + 5) % 5);
    out("[ctl] turn K%d %s -> font=%s\n", knob, step > 0 ? "right" : "left",
           k_ctl_font_name[s_ctl_font[knob]]);
    dirty[knob] = true;
    return;
  }
  if (ev->state != 0x01) return;   // presses act on the press edge only
  int key = 0;
  bool lower = false;
  if (code >= 0x01 && code <= 0x06) { key = (int)code; lower = false; }
  else if (code == 0x35) { key = 1; lower = true; }   // K1 push
  else if (code == 0x33) { key = 2; lower = true; }   // K2 push
  else if (code == 0x34) { key = 3; lower = true; }   // K3 push
  else if (code == 0x25) { key = 4; lower = true; }   // 1C
  else if (code == 0x30) { key = 5; lower = true; }   // 2C
  else if (code == 0x31) { key = 6; lower = true; }   // 3C
  else return;
  if (lower) {
    s_ctl_lower[key] ^= 1;
    out("[ctl] press %s -> key%d lower bg=%s\n", k_ctl_lower_label[key], key,
           ctl_bg_name(s_ctl_lower[key]));
  } else {
    s_ctl_upper[key] ^= 1;
    out("[ctl] press %s -> key%d upper bg=%s\n", k_ctl_key_label[key], key,
           ctl_bg_name(s_ctl_upper[key]));
  }
  dirty[key] = true;
}

// The display task: block on the event queue, apply the whole
// pending burst to the state, then repaint each affected key
// ONCE with the latest state - a fast double-press or a knob
// spin can never queue up stale repaints. A connect event runs
// the recipe and repaints everything, subsuming dirty keys.
static void ctl_task(void *pv) {
  ctl_event_t ev;
  while (1) {
    if (xQueueReceive(s_ctl_queue, &ev, portMAX_DELAY) != pdTRUE) continue;
    bool dirty[7] = {false};
    bool connect = false;
    for (;;) {
      if (ev.code == CTL_CODE_CONNECT) {
        connect = true;
      } else if (s_ctl_on) {
        ctl_apply(&ev, dirty);
      }
      if (xQueueReceive(s_ctl_queue, &ev, 0) != pdTRUE) break;
    }
    if (!s_ctl_on) continue;
    if (connect) {
      ctl_run_connect();
    } else {
      for (int key = 1; key <= 6; key++) {
        if (dirty[key]) ctl_paint_key(key);
      }
    }
  }
}

// ------------------------------------------------------------------
// EP0 control path. One transfer at a time from the shell (the
// commands are typed, never overlapped by the parser). A STALL is
// a legitimate answer from the deck ("I do not speak that on
// EP0") - it is printed as a result, never treated as a crash.
// ------------------------------------------------------------------

typedef struct {
  const char *name;    // printed in the log lines
  bool dump_data;      // GET_REPORT: dump the returned data stage in full
  int data_cap;        // how many data-stage bytes were requested
} ctrl_ctx_t;

static const ctrl_ctx_t k_ctx_set_report   = { "SET_REPORT DIS (EP0 control OUT)", false, 0 };
static const ctrl_ctx_t k_ctx_get_report   = { "GET_REPORT version (EP0 control IN)", true, CTRL_GET_REPORT_LEN };
static const ctrl_ctx_t k_ctx_get_report_f = { "GET_REPORT feature ID 0x01 (EP0 control IN)", true, 20 };

// Hex + ASCII dump of a byte block, offset first, 16 bytes per
// line. Used for whatever GET_REPORT hands back: the raw bytes
// are the deliverable; printable ASCII rides in the right-hand
// gutter so a firmware string can be read straight off the log.
static void dump_data_block(const char *label, const uint8_t *data, int len) {
  out("%s (%d byte(s)):\n", label, len);
  char line[96];
  for (int off = 0; off < len; off += 16) {
    int n = len - off;
    if (n > 16) n = 16;
    int pos = snprintf(line, sizeof(line), "  %04X:", off);
    for (int i = 0; i < n; i++) {
      pos += snprintf(line + pos, sizeof(line) - (size_t)pos, " %02X", data[off + i]);
    }
    for (int i = n; i < 16; i++) {
      pos += snprintf(line + pos, sizeof(line) - (size_t)pos, "   ");
    }
    pos += snprintf(line + pos, sizeof(line) - (size_t)pos, "  |");
    for (int i = 0; i < n; i++) {
      uint8_t c = data[off + i];
      pos += snprintf(line + pos, sizeof(line) - (size_t)pos, "%c",
                      (c >= 0x20 && c < 0x7F) ? (int)c : (int)'.');
    }
    pos += snprintf(line + pos, sizeof(line) - (size_t)pos, "|");
    out("%s\n", line);
  }
}

static void ctrl_cb(usb_transfer_t *transfer) {
  const ctrl_ctx_t *ctx = (const ctrl_ctx_t *)transfer->context;
  int actual = transfer->actual_num_bytes;
  int data_len = actual - USB_SETUP_PACKET_SIZE;
  if (data_len < 0) data_len = 0;
  out("[relay] %s finished: status %s, %d byte(s) total on EP0 (setup %d + data %d)\n",
         ctx->name, status_name(transfer->status), actual,
         USB_SETUP_PACKET_SIZE, data_len);
  if (transfer->status == USB_TRANSFER_STATUS_STALL) {
    out("[relay] %s: the device STALLed the request - that is an answer, not an error in this build\n",
           ctx->name);
  }
  if (transfer->status == USB_TRANSFER_STATUS_COMPLETED) {
    scr_stamp_deck_rx();   // the deck answered on EP0 (stage 5 dot)
  }
  if (transfer->status == USB_TRANSFER_STATUS_NO_DEVICE ||
      transfer->status == USB_TRANSFER_STATUS_CANCELED) {
    s_gone_confirmed = true;
  }
  if (ctx->dump_data) {
    if (transfer->status == USB_TRANSFER_STATUS_COMPLETED && data_len > 0) {
      int show = data_len;
      if (show > ctx->data_cap) show = ctx->data_cap;
      dump_data_block("[relay] control-IN returned data",
                      transfer->data_buffer + USB_SETUP_PACKET_SIZE, show);
      s_ctrl_replies++;
      // Stage 5: keep the firmware string for the screen's
      // boot/status pages - the printable run at the start of
      // the data stage, e.g. "V3.VSDN3_PXL.02.010" (the VER
      // self-check reply).
      {
        const uint8_t *d = transfer->data_buffer + USB_SETUP_PACKET_SIZE;
        int cap = data_len < 20 ? data_len : 20;
        char fw[28];
        int j = 0;
        for (int i = 0; i < cap; i++) {
          uint8_t c = d[i];
          if (c < 0x20 || c >= 0x7F) break;
          fw[j++] = (char)c;
        }
        fw[j] = '\0';
        if (j >= 4) scr_set_deck_fw(fw);
      }
    } else {
      out("[relay] %s returned no data-stage bytes (status %s)\n",
             ctx->name, status_name(transfer->status));
    }
  }
  usb_host_transfer_free(transfer);
  s_live_transfers--;
  try_cleanup();
}

// Shared submit for the control transfers. setup is filled in by
// the caller; data_stage (OUT only) is copied in right after the
// setup packet. Prints the full setup packet first so the log
// records exactly what was asked.
static bool send_control(const ctrl_ctx_t *ctx,
                         const usb_setup_packet_t *setup,
                         const uint8_t *data_stage) {
  if (!s_deck || !s_client) {
    out("[relay] %s NOT sent - no device connected\n", ctx->name);
    return false;
  }
  int total = USB_SETUP_PACKET_SIZE + setup->wLength;
  usb_transfer_t *transfer = NULL;
  esp_err_t err = usb_host_transfer_alloc(total, 0, &transfer);
  if (err != ESP_OK || !transfer) {
    out("[relay] %s transfer alloc failed: %d - NOT sent\n",
           ctx->name, (int)err);
    return false;
  }
  uint8_t *buf = transfer->data_buffer;
  memset(buf, 0, total);
  memcpy(buf, setup, USB_SETUP_PACKET_SIZE);
  if (data_stage && setup->wLength > 0) {
    memcpy(buf + USB_SETUP_PACKET_SIZE, data_stage, setup->wLength);
  }
  transfer->device_handle = s_deck;
  transfer->bEndpointAddress = 0;   // EP0, the default pipe
  transfer->callback = ctrl_cb;
  transfer->context = (void *)ctx;
  transfer->num_bytes = total;
  transfer->timeout_ms = 0;
  transfer->flags = 0;
  out("[relay] Sending %s: setup bmRequestType=0x%02X bRequest=0x%02X wValue=0x%04X wIndex=0x%04X wLength=%u, transfer length %d bytes\n",
         ctx->name, setup->bmRequestType, setup->bRequest,
         setup->wValue, setup->wIndex, (unsigned)setup->wLength, total);
  err = usb_host_transfer_submit_control(s_client, transfer);
  if (err != ESP_OK) {
    out("[relay] %s submit_control failed: %d - NOT sent\n",
           ctx->name, (int)err);
    usb_host_transfer_free(transfer);
    return false;
  }
  s_live_transfers++;
  scr_stamp_deck_tx();
  return true;
}

// DIS as a HID SET_REPORT (Output report, report ID 0) on
// interface 0. The data stage is the original 1024-byte report
// form: CRT prefix at data offset 0, DIS at offset 5.
static bool send_set_report_dis(void) {
  static uint8_t report[OUT_REPORT_LEN];   // static: no big buffer on the caller's stack
  memset(report, 0, sizeof(report));
  report[0] = 0x43; report[1] = 0x52; report[2] = 0x54; report[3] = 0x00; report[4] = 0x00;  // "CRT\0\0"
  memcpy(report + 5, k_cmd_dis, sizeof(k_cmd_dis));
  usb_setup_packet_t setup = {0};
  setup.bmRequestType = USB_BM_REQUEST_TYPE_DIR_OUT |
                        USB_BM_REQUEST_TYPE_TYPE_CLASS |
                        USB_BM_REQUEST_TYPE_RECIP_INTERFACE;   // 0x21
  setup.bRequest = HID_REQ_SET_REPORT;                          // 0x09
  setup.wValue = (HID_REPORT_TYPE_OUTPUT << 8) | 0;             // Output report, ID 0 -> 0x0200
  setup.wIndex = 0;                                             // interface 0
  setup.wLength = OUT_REPORT_LEN;                               // 1024
  return send_control(&k_ctx_set_report, &setup, report);
}

// Ask for the version the way this unit answered on 2026-12-22:
// HID GET_REPORT for an Input report, report ID 0, interface 0,
// up to CTRL_GET_REPORT_LEN bytes. Whatever comes back is dumped
// by ctrl_cb. This is also the built-in self-check probe fired
// once when the deck connects.
static bool send_get_report_ver(void) {
  usb_setup_packet_t setup = {0};
  setup.bmRequestType = USB_BM_REQUEST_TYPE_DIR_IN |
                        USB_BM_REQUEST_TYPE_TYPE_CLASS |
                        USB_BM_REQUEST_TYPE_RECIP_INTERFACE;   // 0xA1
  setup.bRequest = HID_REQ_GET_REPORT;                          // 0x01
  setup.wValue = (HID_REPORT_TYPE_INPUT << 8) | 0;              // Input report, ID 0 -> 0x0100
  setup.wIndex = 0;                                             // interface 0
  setup.wLength = CTRL_GET_REPORT_LEN;                          // 512
  return send_control(&k_ctx_get_report, &setup, NULL);
}

// The canonical mirajazz probe form (FIRMWARE-RESEARCH.md): HID
// GET_REPORT for a FEATURE report, report ID 0x01, 20 bytes - the
// form working desktop hosts use to read this family's firmware
// string. wValue = (3 << 8) | 0x01 = 0x0301.
static bool send_get_report_verf(void) {
  usb_setup_packet_t setup = {0};
  setup.bmRequestType = USB_BM_REQUEST_TYPE_DIR_IN |
                        USB_BM_REQUEST_TYPE_TYPE_CLASS |
                        USB_BM_REQUEST_TYPE_RECIP_INTERFACE;   // 0xA1
  setup.bRequest = HID_REQ_GET_REPORT;                          // 0x01
  setup.wValue = (HID_REPORT_TYPE_FEATURE << 8) | 0x01;         // Feature report, ID 0x01 -> 0x0301
  setup.wIndex = 0;                                             // interface 0
  setup.wLength = 20;                                           // the firmware string is 20 bytes
  return send_control(&k_ctx_get_report_f, &setup, NULL);
}

// CONNECT keep-alive. Off until "ka on"; the interval is variable
// (default 8 s, the Bitfocus Companion cadence from the firmware
// research). A tick counter rather than a bare delay, so toggling
// and interval changes take effect on the next beat.
static void keepalive_task(void *pv) {
  TickType_t last = 0;
  while (1) {
    vTaskDelay(pdMS_TO_TICKS(200));
    if (!s_ka_on || !s_listening || !s_deck) {
      last = 0;
      continue;
    }
    TickType_t now = xTaskGetTickCount();
    if (last == 0 || (now - last) >= pdMS_TO_TICKS(s_ka_interval_ms)) {
      if (s_ka_busy) {
        out("[relay] CONNECT keep-alive skipped a beat - previous send still in flight\n");
        last = now;
        continue;
      }
      s_ka_count++;
      if (send_command(&k_ctx_ka, k_cmd_connect, sizeof(k_cmd_connect),
                       OUT_REPORT_LEN, 0, true)) {
        last = now;
      } else {
        s_ka_count--;  // nothing went out; do not count it
        last = now;
      }
    }
  }
}

// ------------------------------------------------------------------
// Stage 5.3: the TK21 joystick + the read-only pin monitor.
//
// TK21 wiring (Vaughn, 2026-12-23, full-map diagram):
//   X    = GPIO23 (ADC1 ch 7)   blue wire
//   Y    = GPIO22 (ADC1 ch 6)   green wire
//   BTNS = GPIO20 (ADC1 ch 4)   purple wire - all six buttons
//          share this one resistor-ladder analog pin
//   KEY  = GPIO24               yellow wire - stick center
//          push, digital input, internal pull-up, pressed = low
//   Power is the module's 3V3 pin. Nothing here ever drives
//   5 V anywhere near these pins.
//
// The pin monitor's contract (Vaughn's ask, Quill's boundary):
// it only ever LOOKS. gpio_get_level and adc_oneshot_read on
// channels configured below are the only operations; no pin's
// direction, pull or function is ever changed by the monitor.
// ADC channels are configured ONLY for the seven ADC1 pins in
// k_adc1_gpios: the three TK21 pins (ours to own), and the
// four free ADC1 pins on the header (GPIO16-19, connected to
// nothing). GPIO21 is ADC-capable but belongs to the screen
// board as KEY0 (digital) - it is never ADC-configured. The
// ADC2 pins (GPIO49-54) sit in the Ethernet/C6 zone and are
// NEVER ADC-configured - digital level peeks only.
// ------------------------------------------------------------------

#define JOY_PIN_X    23
#define JOY_PIN_Y    22
#define JOY_PIN_BTNS 20
#define JOY_PIN_KEY  24

// Measured axis calibration (live pass 2026-12-24, Vaughn on
// the stick; TK21-WIRING.md): raw ADC counts at the stick's
// extremes and at rest. Rest is NOT mid-scale (X ~41%, Y
// ~45% of 4095) and both axes sat stable within a few counts.
// Recorded for the future camera-control stage - stage 5.4
// defines these constants but no axis behavior uses them yet.
#define JOY_CAL_X_RIGHT   511
#define JOY_CAL_X_CENTER 1700
#define JOY_CAL_X_LEFT  2913
#define JOY_CAL_Y_UP     578
#define JOY_CAL_Y_CENTER 1826
#define JOY_CAL_Y_DOWN  3095

// The ADC1 pins this build may ever read, in table order.
static const int k_adc1_gpios[7] = { 16, 17, 18, 19, 20, 22, 23 };
static adc_channel_t s_adc1_chan[7];   // filled by joy_init
static adc_oneshot_unit_handle_t s_adc1 = NULL;
static SemaphoreHandle_t s_adc_lock = NULL;

typedef struct {
  bool ready;
  int x, y, btns;      // latest raw counts, 0..4095
  bool key_down;
  int btn;             // decoded ladder button 0..5, -1 = none
  bool watch;          // 'joy watch' streaming
} joy_state_t;
static joy_state_t s_joy = { .btn = -1 };
static bool s_pinwatch = false;

// MEASURED ladder decode (stage 5.4; calibration pass
// 2026-12-24, Vaughn pressing each button under 'joy watch',
// full table in TK21-WIRING.md). Measured BTNS centers:
//   none ~3462 | D-pad right 2885 | D-pad up 2769 |
//   D-pad left 2598 | D-pad down 2308 | center right 1728 |
//   center left 0 (that button grounds the line)
// The decode bands are the midpoints between neighbouring
// centers: 3170 / 2827 / 2683 / 2453 / 2018 / 864. The
// tightest pair is D-pad up vs D-pad right (116 counts
// apart), split at 2827.
enum {
  JOY_BTN_CENTER_LEFT = 0,
  JOY_BTN_CENTER_RIGHT,
  JOY_BTN_DPAD_DOWN,
  JOY_BTN_DPAD_LEFT,
  JOY_BTN_DPAD_UP,
  JOY_BTN_DPAD_RIGHT,
};

static int joy_decode_btn(int raw) {
  if (raw > 3170) return -1;                   // none (~3462)
  if (raw > 2827) return JOY_BTN_DPAD_RIGHT;   // ~2885
  if (raw > 2683) return JOY_BTN_DPAD_UP;      // ~2769
  if (raw > 2453) return JOY_BTN_DPAD_LEFT;    // ~2598
  if (raw > 2018) return JOY_BTN_DPAD_DOWN;    // ~2308
  if (raw > 864)  return JOY_BTN_CENTER_RIGHT; // ~1728
  return JOY_BTN_CENTER_LEFT;                  // 0
}

static const char *joy_btn_name(int btn) {
  switch (btn) {
    case JOY_BTN_CENTER_LEFT:  return "center left";
    case JOY_BTN_CENTER_RIGHT: return "center right";
    case JOY_BTN_DPAD_DOWN:    return "D-pad down";
    case JOY_BTN_DPAD_LEFT:    return "D-pad left";
    case JOY_BTN_DPAD_UP:      return "D-pad up";
    case JOY_BTN_DPAD_RIGHT:   return "D-pad right";
    default:                   return "none";
  }
}

// One ADC read on one of the table pins. The oneshot driver
// is documented thread-safe; the lock additionally keeps a
// 'pins' snapshot from interleaving with the sampler tasks.
static esp_err_t joy_read_adc(int gpio, int *raw) {
  if (!s_adc1) return ESP_ERR_INVALID_STATE;
  int idx = -1;
  for (int i = 0; i < 7; i++) if (k_adc1_gpios[i] == gpio) idx = i;
  if (idx < 0 || s_adc1_chan[idx] == (adc_channel_t)-1) {
    return ESP_ERR_INVALID_ARG;
  }
  if (s_adc_lock) xSemaphoreTake(s_adc_lock, portMAX_DELAY);
  esp_err_t err = adc_oneshot_read(s_adc1, s_adc1_chan[idx], raw);
  if (s_adc_lock) xSemaphoreGive(s_adc_lock);
  return err;
}

// Take one full joystick sample into s_joy and mirror it to
// the screen state block.
static void joy_sample(void) {
  int v;
  if (joy_read_adc(JOY_PIN_X, &v) == ESP_OK) s_joy.x = v;
  if (joy_read_adc(JOY_PIN_Y, &v) == ESP_OK) s_joy.y = v;
  if (joy_read_adc(JOY_PIN_BTNS, &v) == ESP_OK) s_joy.btns = v;
  s_joy.key_down = gpio_get_level(JOY_PIN_KEY) == 0;
  s_joy.btn = joy_decode_btn(s_joy.btns);
  s_scr.joy_x = s_joy.x;
  s_scr.joy_y = s_joy.y;
  s_scr.joy_btns = s_joy.btns;
  s_scr.joy_btn = s_joy.btn;
  s_scr.joy_key_down = s_joy.key_down;
}

static void joy_init(void) {
  s_adc_lock = xSemaphoreCreateMutex();
  adc_oneshot_unit_init_cfg_t cfg = {
    .unit_id = ADC_UNIT_1,
    .clk_src = ADC_DIGI_CLK_SRC_DEFAULT,
    .ulp_mode = ADC_ULP_MODE_DISABLE,
  };
  esp_err_t err = adc_oneshot_new_unit(&cfg, &s_adc1);
  if (err != ESP_OK) {
    out("[joy] ADC1 unit create FAILED (%d) - joystick and pin ADC reads unavailable; digital reads continue\n",
        (int)err);
    s_adc1 = NULL;
  } else {
    adc_oneshot_chan_cfg_t ccfg = {
      .atten = ADC_ATTEN_DB_12,
      .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    for (int i = 0; i < 7; i++) {
      adc_unit_t unit;
      adc_channel_t chan;
      err = adc_oneshot_io_to_channel(k_adc1_gpios[i], &unit, &chan);
      if (err != ESP_OK || unit != ADC_UNIT_1) {
        out("[joy] GPIO%d is not an ADC1 pin here (%d) - it will not be ADC-read\n",
            k_adc1_gpios[i], (int)err);
        s_adc1_chan[i] = (adc_channel_t)-1;
        continue;
      }
      s_adc1_chan[i] = chan;
      err = adc_oneshot_config_channel(s_adc1, chan, &ccfg);
      if (err != ESP_OK) {
        out("[joy] ADC1 config for GPIO%d (ch %d) FAILED (%d)\n",
            k_adc1_gpios[i], (int)chan, (int)err);
      }
    }
  }
  // KEY is our pin: digital input with the internal pull-up,
  // pressed pulls it low (polarity per TK21-WIRING.md,
  // VERIFIED live 2026-12-24).
  gpio_config_t kcfg = {
    .pin_bit_mask = 1ULL << JOY_PIN_KEY,
    .mode = GPIO_MODE_INPUT,
    .pull_up_en = GPIO_PULLUP_ENABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE,
  };
  gpio_config(&kcfg);
  s_joy.ready = s_adc1 != NULL;
  s_scr.joy_ready = s_joy.ready;
  if (s_joy.ready) {
    joy_sample();
    out("[joy] TK21 live on ADC1: X=GPIO23 Y=GPIO22 BTNS=GPIO20 KEY=GPIO24 (pull-up, pressed = low)\n");
    out("[joy] at rest now: X %d, Y %d, BTNS %d (button %s), KEY %s\n",
        s_joy.x, s_joy.y, s_joy.btns, joy_btn_name(s_joy.btn),
        s_joy.key_down ? "DOWN" : "up");
  }
}

// The joystick sampler: a fresh sample every 100 ms for the
// screen and the 'joy' command; with 'joy watch' on it also
// narrates changes - KEY edges at once, button changes at
// once, stick movement when it has moved >= 80 counts from
// the last narrated position (at most every 200 ms).
static void joy_task(void *pv) {
  int last_x = -1, last_y = -1, last_btn = -2;
  bool last_key = false;
  uint32_t last_xy_ms = 0;
  while (1) {
    if (s_joy.ready) {
      joy_sample();
      // Stage 6: feed the Touch -> Lite event link (stick
      // position + button/KEY edges) when the link is on.
      link_joy_update();
      if (s_joy.watch) {
        uint32_t now = scr_now_ms();
        if (s_joy.key_down != last_key) {
          out("[joy] KEY %s (X %d, Y %d, BTNS %d)\n",
              s_joy.key_down ? "DOWN" : "up",
              s_joy.x, s_joy.y, s_joy.btns);
          last_key = s_joy.key_down;
        }
        if (s_joy.btn != last_btn) {
          if (s_joy.btn >= 0) {
            out("[joy] button %s down (BTNS %d)\n",
                joy_btn_name(s_joy.btn), s_joy.btns);
          } else {
            out("[joy] buttons released (BTNS %d)\n", s_joy.btns);
          }
          last_btn = s_joy.btn;
        }
        int dx = s_joy.x - last_x; if (dx < 0) dx = -dx;
        int dy = s_joy.y - last_y; if (dy < 0) dy = -dy;
        if (last_x >= 0 && (dx >= 80 || dy >= 80) &&
            now - last_xy_ms >= 200) {
          out("[joy] X %d Y %d (BTNS %d, KEY %s)\n",
              s_joy.x, s_joy.y, s_joy.btns,
              s_joy.key_down ? "DOWN" : "up");
          last_x = s_joy.x; last_y = s_joy.y; last_xy_ms = now;
        }
        if (last_x < 0) { last_x = s_joy.x; last_y = s_joy.y; }
      } else {
        last_x = -1; last_btn = -2; last_key = s_joy.key_down;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

static void joy_print_snapshot(void) {
  if (!s_joy.ready) {
    out("[joy] joystick ADC is not running (see the boot log) - KEY reads %s\n",
        gpio_get_level(JOY_PIN_KEY) == 0 ? "DOWN" : "up");
    return;
  }
  joy_sample();
  out("[joy] X %d  Y %d  BTNS %d (button %s)  KEY %s\n",
      s_joy.x, s_joy.y, s_joy.btns, joy_btn_name(s_joy.btn),
      s_joy.key_down ? "DOWN" : "up");
  out("[joy] raw ADC counts 0..4095. Button decode uses the MEASURED\n");
  out("[joy] 2026-12-24 ladder calibration (TK21-WIRING.md);\n");
  out("[joy] 'joy watch on' streams changes.\n");
}

// ------------------------------------------------------------------
// Touch v1.0.0: the product layer - control assignments,
// settings (NVS), the action router, and the mode switch.
//
// ASSIGNMENTS. Every assignable control (TC_* below) carries
// one action (ACT_*) persisted in NVS namespace "touch" as a
// TC_COUNT-byte blob (key "assign"). ALL controls ship
// UNASSIGNED (ACT_NONE) - Vaughn's standing no-auto-assign
// rule; he sets what each control does, on the web UI, the
// console ('assign'), or a future menu editor (the v1.0.0
// on-device Buttons page is view-only by design).
//
// ROUTING. touch_route_control() is the single gate every
// physical input passes through (deck via link_note_deck,
// stick buttons via link_joy_update, screen dial/buttons via
// the scr task). In Touch mode with an assignment set, the
// control fires the ACTION: on the link it emits
//   EVT v=2 src=action name=<action> state=<down|up>
// INSTEAD of its raw v=1 event, and two actions also act
// locally (camera-next/prev cycle the selected camera,
// link-toggle flips the link - its v2 down is emitted on the
// newly-live side of the toggle, and the matching v2 up is
// emitted just before the goodbye when toggling off, so a
// consumer never sees a down without its up). Unassigned
// controls keep their raw v=1 events byte-for-byte as stage
// 6 - PTZ Deck Lite 3.7 parses v=1 and ignores v=2 lines;
// teaching Lite the v=2 action stream is the Lite 3.8
// follow-up, deliberately NOT part of this build. In
// troubleshooting mode nothing is routed (the router returns
// false at the first check) and the stream is pure stage 6.
// The stick itself is never assigned: it stays the
// continuous pan/tilt control and always speaks v=1.
// ------------------------------------------------------------------

// Assignable controls. Order is the NVS blob order - append
// only, never reorder, or saved assignments would move.
enum {
  TC_DECK_1A = 0, TC_DECK_2A, TC_DECK_3A,
  TC_DECK_1B, TC_DECK_2B, TC_DECK_3B,
  TC_DECK_1C, TC_DECK_2C, TC_DECK_3C,
  TC_KNOB1_PUSH, TC_KNOB2_PUSH, TC_KNOB3_PUSH,
  TC_KNOB1_TURN, TC_KNOB2_TURN, TC_KNOB3_TURN,
  TC_DPAD_UP, TC_DPAD_RIGHT, TC_DPAD_DOWN, TC_DPAD_LEFT,
  TC_CENTER_LEFT, TC_CENTER_RIGHT, TC_STICK_KEY,
  TC_SCR_PSH, TC_SCR_KEY0,
  TC_COUNT
};

// Console/web names for the controls.
static const char *const k_tc_token[TC_COUNT] = {
  "deck-1a", "deck-2a", "deck-3a",
  "deck-1b", "deck-2b", "deck-3b",
  "deck-1c", "deck-2c", "deck-3c",
  "knob1-push", "knob2-push", "knob3-push",
  "knob1-turn", "knob2-turn", "knob3-turn",
  "dpad-up", "dpad-right", "dpad-down", "dpad-left",
  "center-left", "center-right", "stick-key",
  "scr-psh", "scr-key0",
};

// Screen labels (10x16 font: a row's left+right text must
// stay inside 240 px - the BUTTONS page pairs these with the
// action short names, worst pair 21 chars = 210 px).
static const char *const k_tc_label[TC_COUNT] = {
  "DECK 1A", "DECK 2A", "DECK 3A",
  "DECK 1B", "DECK 2B", "DECK 3B",
  "DECK 1C", "DECK 2C", "DECK 3C",
  "KNOB1 PUSH", "KNOB2 PUSH", "KNOB3 PUSH",
  "KNOB1 TURN", "KNOB2 TURN", "KNOB3 TURN",
  "DPAD UP", "DPAD RIGHT", "DPAD DOWN", "DPAD LEFT",
  "CTR LEFT", "CTR RIGHT", "STICK KEY",
  "SCR PSH", "SCR KEY0",
};

// The deck key / knob names the raw v=1 lines use.
static const char *const k_deck_key_name[9] = {
  "1A", "2A", "3A", "1B", "2B", "3B", "1C", "2C", "3C",
};
static const char *const k_deck_knob_name[3] = { "K1", "K2", "K3" };

// The action vocabulary. Order is the NVS value space -
// append only, never reorder.
enum {
  ACT_NONE = 0,
  ACT_PAN_LEFT, ACT_PAN_RIGHT, ACT_TILT_UP, ACT_TILT_DOWN,
  ACT_ZOOM_IN, ACT_ZOOM_OUT,
  ACT_PRESET_RECALL_1, ACT_PRESET_RECALL_8 = ACT_PRESET_RECALL_1 + 7,
  ACT_PRESET_SAVE_1, ACT_PRESET_SAVE_8 = ACT_PRESET_SAVE_1 + 7,
  ACT_CAM_NEXT, ACT_CAM_PREV,
  ACT_BOOM_UP, ACT_BOOM_DOWN, ACT_BOOM_STOP,
  ACT_LINK_TOGGLE,
  ACT_COUNT
};

// Action names: the EVT v=2 / console / web token, and the
// short screen form. Both write into the caller's buffer.
static const char *touch_action_name(int a, char *buf, size_t n) {
  if (a >= ACT_PRESET_RECALL_1 && a <= ACT_PRESET_RECALL_8) {
    snprintf(buf, n, "preset-recall-%d", a - ACT_PRESET_RECALL_1 + 1);
    return buf;
  }
  if (a >= ACT_PRESET_SAVE_1 && a <= ACT_PRESET_SAVE_8) {
    snprintf(buf, n, "preset-save-%d", a - ACT_PRESET_SAVE_1 + 1);
    return buf;
  }
  const char *s = "none";
  switch (a) {
    case ACT_PAN_LEFT:    s = "pan-left"; break;
    case ACT_PAN_RIGHT:   s = "pan-right"; break;
    case ACT_TILT_UP:     s = "tilt-up"; break;
    case ACT_TILT_DOWN:   s = "tilt-down"; break;
    case ACT_ZOOM_IN:     s = "zoom-in"; break;
    case ACT_ZOOM_OUT:    s = "zoom-out"; break;
    case ACT_CAM_NEXT:    s = "camera-next"; break;
    case ACT_CAM_PREV:    s = "camera-prev"; break;
    case ACT_BOOM_UP:     s = "boom-up"; break;
    case ACT_BOOM_DOWN:   s = "boom-down"; break;
    case ACT_BOOM_STOP:   s = "boom-stop"; break;
    case ACT_LINK_TOGGLE: s = "link-toggle"; break;
    default:              s = "none"; break;
  }
  snprintf(buf, n, "%s", s);
  return buf;
}

static const char *touch_action_short(int a, char *buf, size_t n) {
  if (a >= ACT_PRESET_RECALL_1 && a <= ACT_PRESET_RECALL_8) {
    snprintf(buf, n, "PRESET R%d", a - ACT_PRESET_RECALL_1 + 1);
    return buf;
  }
  if (a >= ACT_PRESET_SAVE_1 && a <= ACT_PRESET_SAVE_8) {
    snprintf(buf, n, "PRESET S%d", a - ACT_PRESET_SAVE_1 + 1);
    return buf;
  }
  const char *s = "NONE";
  switch (a) {
    case ACT_PAN_LEFT:    s = "PAN LEFT"; break;
    case ACT_PAN_RIGHT:   s = "PAN RIGHT"; break;
    case ACT_TILT_UP:     s = "TILT UP"; break;
    case ACT_TILT_DOWN:   s = "TILT DOWN"; break;
    case ACT_ZOOM_IN:     s = "ZOOM IN"; break;
    case ACT_ZOOM_OUT:    s = "ZOOM OUT"; break;
    case ACT_CAM_NEXT:    s = "CAM NEXT"; break;
    case ACT_CAM_PREV:    s = "CAM PREV"; break;
    case ACT_BOOM_UP:     s = "BOOM UP"; break;
    case ACT_BOOM_DOWN:   s = "BOOM DOWN"; break;
    case ACT_BOOM_STOP:   s = "BOOM STOP"; break;
    case ACT_LINK_TOGGLE: s = "LINK TOGGLE"; break;
    default:              s = "NONE"; break;
  }
  snprintf(buf, n, "%s", s);
  return buf;
}

static int touch_action_from_token(const char *tok) {
  char buf[32];
  for (int a = 0; a < ACT_COUNT; a++) {
    if (!strcmp(tok, touch_action_name(a, buf, sizeof(buf)))) return a;
  }
  return -1;
}

static int touch_control_from_token(const char *tok) {
  for (int c = 0; c < TC_COUNT; c++) {
    if (!strcmp(tok, k_tc_token[c])) return c;
  }
  return -1;
}

// Product state (NVS namespace "touch").
#define TOUCH_NVS_NS "touch"
static uint8_t s_assign[TC_COUNT];   // ACT_* per control
static int s_touch_bright = 100;     // backlight percent, 10..100
static int s_touch_dz = 60;          // link dead zone (stage-6 default)
static int s_cam_index = 1;          // selected camera, 1..4
static char s_last_action[24] = "--";  // HOME screen, short form

// The link on/off flag lives here (the router consults it);
// the link section below owns everything else about it.
static bool s_link_on = false;

static void touch_nvs_save_blob(void) {
  nvs_handle_t h;
  if (nvs_open(TOUCH_NVS_NS, NVS_READWRITE, &h) != ESP_OK) return;
  nvs_set_blob(h, "assign", s_assign, TC_COUNT);
  nvs_commit(h);
  nvs_close(h);
}

static void touch_nvs_save_u8(const char *key, uint8_t v) {
  nvs_handle_t h;
  if (nvs_open(TOUCH_NVS_NS, NVS_READWRITE, &h) != ESP_OK) return;
  nvs_set_u8(h, key, v);
  nvs_commit(h);
  nvs_close(h);
}

static void touch_nvs_save_u16(const char *key, uint16_t v) {
  nvs_handle_t h;
  if (nvs_open(TOUCH_NVS_NS, NVS_READWRITE, &h) != ESP_OK) return;
  nvs_set_u16(h, key, v);
  nvs_commit(h);
  nvs_close(h);
}

// Loads assignments + settings; absent keys keep the factory
// defaults above (all controls unassigned). A blob of the
// wrong size (older/newer firmware) is ignored wholesale
// rather than half-applied.
static void touch_load_settings(void) {
  nvs_handle_t h;
  if (nvs_open(TOUCH_NVS_NS, NVS_READONLY, &h) != ESP_OK) {
    out("[touch] no saved settings - factory defaults "
        "(all controls unassigned)\n");
    return;
  }
  size_t len = TC_COUNT;
  uint8_t blob[TC_COUNT];
  if (nvs_get_blob(h, "assign", blob, &len) == ESP_OK && len == TC_COUNT) {
    memcpy(s_assign, blob, TC_COUNT);
    for (int c = 0; c < TC_COUNT; c++) {
      if (s_assign[c] >= ACT_COUNT) s_assign[c] = ACT_NONE;
    }
  }
  uint8_t u8v;
  if (nvs_get_u8(h, "bright", &u8v) == ESP_OK) s_touch_bright = u8v;
  if (s_touch_bright < 10) s_touch_bright = 10;
  if (s_touch_bright > 100) s_touch_bright = 100;
  if (nvs_get_u8(h, "cam", &u8v) == ESP_OK) s_cam_index = u8v;
  if (s_cam_index < 1) s_cam_index = 1;
  if (s_cam_index > 4) s_cam_index = 4;
  uint16_t u16v;
  if (nvs_get_u16(h, "dz", &u16v) == ESP_OK) s_touch_dz = u16v;
  if (s_touch_dz > 300) s_touch_dz = 300;
  nvs_close(h);
  int n_assigned = 0;
  for (int c = 0; c < TC_COUNT; c++) if (s_assign[c] != ACT_NONE) n_assigned++;
  out("[touch] settings loaded: %d/%d controls assigned, "
      "bright %d%%, dead zone %d, camera %d\n",
      n_assigned, TC_COUNT, s_touch_bright, s_touch_dz, s_cam_index);
}

static void touch_save_assign(void) { touch_nvs_save_blob(); }
static void touch_save_bright(void) { touch_nvs_save_u8("bright", (uint8_t)s_touch_bright); }
static void touch_save_cam(void)    { touch_nvs_save_u8("cam", (uint8_t)s_cam_index); }
static void touch_save_dz(void)     { touch_nvs_save_u16("dz", (uint16_t)s_touch_dz); }

// The v=2 action line. Emitted on the same consoles as v=1
// (out() reaches serial + the TCP client), stamped as USB
// activity for the Touch strip.
static void touch_link_out2(int action, bool down) {
  char name[32];
  out("EVT v=2 src=action name=%s state=%s\n",
      touch_action_name(action, name, sizeof(name)),
      down ? "down" : "up");
  scr_stamp_usb_tx();
}

static void touch_note_action(int action) {
  char buf[24];
  snprintf(s_last_action, sizeof(s_last_action), "%s",
           touch_action_short(action, buf, sizeof(buf)));
  s_scr.force_redraw = true;
}

// The router. Returns true when the control's event was
// consumed by an assignment (the caller then skips its raw
// v=1 emit); false means "not routed - behave as stage 6".
static bool touch_route_control(int control, bool down) {
  if (!s_mode_touch) return false;
  if (control < 0 || control >= TC_COUNT) return false;
  int a = s_assign[control];
  if (a == ACT_NONE) return false;
  if (a == ACT_LINK_TOGGLE) {
    // Acts on the down edge only; the up edge is consumed
    // silently so a consumer never sees an unpaired edge.
    if (down) {
      touch_note_action(a);
      if (!s_link_on) {
        s_link_on = true;
        out("[touch] action link-toggle -> link ON\n");
        link_emit_hello();        // hello first, then our down
        touch_link_out2(a, true);
      } else {
        touch_link_out2(a, true);   // down + up on the live
        touch_link_out2(a, false);  // stream, then goodbye
        link_emit_goodbye();
        s_link_on = false;
        out("[touch] action link-toggle -> link OFF\n");
      }
      s_scr.force_redraw = true;
    }
    return true;
  }
  if (down) {
    if (a == ACT_CAM_NEXT) {
      s_cam_index = s_cam_index % 4 + 1;
      touch_save_cam();
    } else if (a == ACT_CAM_PREV) {
      s_cam_index = (s_cam_index + 2) % 4 + 1;
      touch_save_cam();
    }
    touch_note_action(a);
  }
  if (s_link_on) touch_link_out2(a, down);
  return true;
}

// The mode switch. The display task follows s_mode_touch on
// its next pass; the consoles announce it here.
static void touch_set_mode(bool touch, const char *why) {
  if (s_mode_touch == touch) {
    out("[touch] already in %s mode\n",
        touch ? "TOUCH" : "TROUBLESHOOTING");
    return;
  }
  s_mode_touch = touch;
  if (touch) touch_ui_reset_home();
  out("[touch] mode -> %s (%s)\n",
      touch ? "TOUCH" : "TROUBLESHOOTING (relay core 6.0)", why);
  s_scr.force_redraw = true;
}


// ------------------------------------------------------------------
// Stage 6: the Touch -> Lite control-event link.
//
// When 'link on', control activity is ALSO emitted as machine-
// parseable event lines on both consoles (through out(), so
// serial and TCP see the same stream). Every event line has
// the form:
//
//   EVT v=1 src=<source> <key>=<value> ...
//
// The full format is specified in BENCH-DEVKIT.md (stage 6
// entry). Lite's Touch driver parses these lines and ignores
// everything else on the console stream.
//
// Stick values are OPERATOR-frame and normalized to
// -1000..1000 per axis (x: right positive, y: up positive),
// computed from the MEASURED calibration: each axis is scaled
// by its own measured center and extremes, a dead zone of
// LINK_DZ (in normalized units) around center reads as 0, and
// the install rotation is applied per the persisted 'orient'
// setting:
//   orient touch (default): the module sits in the Touch
//     rotated 90 deg CCW - operator up = module right
//     deflection, operator right = module down deflection
//     (TK21-WIRING.md, TOUCH INSTALL ORIENTATION).
//   orient bench: the as-tested frame, so the loose bench
//     module feels native while testing.
// The D-pad names in EVT lines are operator-frame too; the
// two center buttons keep their tested identities in both
// frames (Vaughn's explicit exception). The screen JOY/JBTN
// lines and the 'joy' command are diagnostics and stay in the
// measured frame - only this stream is operator-frame.
// ------------------------------------------------------------------

#define LINK_DZ        60    // FACTORY dead zone; the live value is the
                             // persisted Touch setting s_touch_dz
#define LINK_STICK_STEP 40   // re-emit when an axis moved this far

// s_link_on is defined in the Touch v1.0.0 product layer above
// (the action router consults it); this section owns its use.
static bool s_orient_touch = true;   // persisted; default touch
static int  s_link_last_sx = 0, s_link_last_sy = 0;
static bool s_link_stick_sent = false;
static int  s_link_last_btn = -2;    // JOY_BTN_* or -1; -2 = unprimed
static bool s_link_last_key = false;

// One event line, prefixed per the format.
static void link_out(const char *fmt, ...) {
  char body[128];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(body, sizeof(body), fmt, ap);
  va_end(ap);
  out("EVT v=1 %s\n", body);
  scr_stamp_usb_tx();
}

// The hello line: emitted when the link turns on and when the
// orientation changes under a live link, so a listener can
// always resync its frame assumptions.
static void link_emit_hello(void) {
  link_out("src=link state=%s orient=%s",
           s_link_on ? "on" : "off", s_orient_touch ? "touch" : "bench");
  s_link_stick_sent = false;   // force a fresh stick line
  s_link_last_btn = -2;
}

// The goodbye line: the last EVT line on the stream when the
// link turns off (same shape stage 6 printed inline).
static void link_emit_goodbye(void) {
  link_out("src=link state=off orient=%s",
           s_orient_touch ? "touch" : "bench");
}

// Shared link on/off, used by the console, the Touch menu,
// the web UI, and the link-toggle action's neighbors. Turning
// on says hello (which also reprimes the stick/button state
// so nothing replays); turning off says goodbye first.
static void link_set_on(bool on, const char *why) {
  if (on == s_link_on) {
    out("[link] EVT event stream already %s\n", on ? "ON" : "OFF");
    return;
  }
  if (on) {
    s_link_on = true;
    out("[link] EVT event stream ON (%s); lines begin 'EVT v=1' "
        "(actions: 'EVT v=2'); orient %s\n",
        why, s_orient_touch ? "touch" : "bench");
    link_emit_hello();
  } else {
    link_emit_goodbye();
    s_link_on = false;
    out("[link] EVT event stream OFF (%s)\n", why);
  }
}

// Persisted orientation: NVS namespace "relay", key "orient"
// (0 = bench, 1 = touch). Absent = touch, the product frame.
static void link_load_orient(void) {
  nvs_handle_t h;
  if (nvs_open("relay", NVS_READONLY, &h) == ESP_OK) {
    uint8_t v = 1;
    if (nvs_get_u8(h, "orient", &v) == ESP_OK) s_orient_touch = (v != 0);
    nvs_close(h);
  }
  out("[link] orient: %s (persisted; 'orient bench|touch' changes it)\n",
      s_orient_touch ? "touch" : "bench");
}

static void link_save_orient(void) {
  nvs_handle_t h;
  if (nvs_open("relay", NVS_READWRITE, &h) == ESP_OK) {
    nvs_set_u8(h, "orient", s_orient_touch ? 1 : 0);
    nvs_commit(h);
    nvs_close(h);
  }
}

// Shared orientation setter (console / menu / web): flips,
// persists, and re-hellos a live link so listeners resync.
static void link_set_orient(bool touch, const char *why) {
  if (touch == s_orient_touch) {
    out("[link] orient already %s\n", touch ? "touch" : "bench");
    return;
  }
  s_orient_touch = touch;
  link_save_orient();
  out("[link] orient -> %s (%s; persisted)\n",
      touch ? "touch" : "bench", why);
  if (s_link_on) link_emit_hello();
}

// Normalize one axis: raw counts -> -1000..1000, positive
// toward 'pos_extreme' (the raw count at full deflection in
// the positive direction), scaled by the measured center and
// extremes on each side, dead zone applied, clamped.
static int link_norm_axis(int raw, int center, int pos_extreme,
                          int neg_extreme) {
  int v;
  if (raw <= center) {
    int span = center - pos_extreme;
    v = (span > 0) ? (center - raw) * 1000 / span : 0;
  } else {
    int span = neg_extreme - center;
    v = (span > 0) ? -((raw - center) * 1000 / span) : 0;
  }
  if (v > 1000) v = 1000;
  if (v < -1000) v = -1000;
  if (v >= -s_touch_dz && v <= s_touch_dz) v = 0;
  return v;
}

// Operator-frame D-pad token for a measured ladder button.
static const char *link_dpad_token(int btn) {
  if (s_orient_touch) {
    // Rotated 90 deg CCW: measured right is the operator's
    // up button, and so on around (TK21-WIRING.md).
    switch (btn) {
      case JOY_BTN_DPAD_RIGHT: return "up";
      case JOY_BTN_DPAD_DOWN:  return "right";
      case JOY_BTN_DPAD_LEFT:  return "down";
      case JOY_BTN_DPAD_UP:    return "left";
      default:                 return NULL;
    }
  }
  switch (btn) {
    case JOY_BTN_DPAD_UP:    return "up";
    case JOY_BTN_DPAD_RIGHT: return "right";
    case JOY_BTN_DPAD_DOWN:  return "down";
    case JOY_BTN_DPAD_LEFT:  return "left";
    default:                  return NULL;
  }
}

// One ladder-button edge, routed: an assigned control fires
// its action (Touch mode); anything else emits exactly the
// raw v=1 line stage 6 emitted.
static void evt_joy_edge(int btn, bool down) {
  const char *tok = link_dpad_token(btn);
  if (tok) {
    int control = !strcmp(tok, "up")    ? TC_DPAD_UP
                : !strcmp(tok, "right") ? TC_DPAD_RIGHT
                : !strcmp(tok, "down")  ? TC_DPAD_DOWN
                                        : TC_DPAD_LEFT;
    if (touch_route_control(control, down)) return;
    if (s_link_on) {
      link_out("src=dpad btn=%s state=%s", tok, down ? "down" : "up");
    }
    return;
  }
  if (btn == JOY_BTN_CENTER_LEFT || btn == JOY_BTN_CENTER_RIGHT) {
    int control = btn == JOY_BTN_CENTER_LEFT ? TC_CENTER_LEFT
                                             : TC_CENTER_RIGHT;
    if (touch_route_control(control, down)) return;
    if (s_link_on) {
      link_out("src=center btn=%s state=%s",
               btn == JOY_BTN_CENTER_LEFT ? "left" : "right",
               down ? "down" : "up");
    }
  }
}

// Emit the release/press EVT lines for a ladder-button
// transition (either side may be -1 = none).
static void link_btn_edge(int from, int to) {
  if (from >= 0) evt_joy_edge(from, false);
  if (to >= 0)   evt_joy_edge(to, true);
}

// Called from joy_task after every sample (100 ms): emits the
// stick line when the operator-frame position has moved at
// least LINK_STICK_STEP since the last emitted line, at once
// when the stick returns into the dead zone, and the button /
// KEY edges as they happen.
static void link_joy_update(void) {
  if (!s_joy.ready) return;
  // Touch v1.0.0: the button/KEY edges must also run with the
  // link OFF in Touch mode (assignments act locally - camera
  // select, last-action line). The stick lines themselves
  // stay link-only, exactly as stage 6.
  if (!s_link_on && !s_mode_touch) return;
  // Module frame first: mx = toward module right, my = toward
  // module up (X counts fall toward right; Y counts fall
  // toward up - the measured calibration).
  int mx = link_norm_axis(s_joy.x, JOY_CAL_X_CENTER,
                          JOY_CAL_X_RIGHT, JOY_CAL_X_LEFT);
  int my = link_norm_axis(s_joy.y, JOY_CAL_Y_CENTER,
                          JOY_CAL_Y_UP, JOY_CAL_Y_DOWN);
  int ox, oy;
  if (s_orient_touch) {
    ox = -my;   // operator right = module down
    oy = mx;    // operator up = module right
  } else {
    ox = mx;
    oy = my;
  }
  bool centered = (ox == 0 && oy == 0);
  int dx = ox - s_link_last_sx; if (dx < 0) dx = -dx;
  int dy = oy - s_link_last_sy; if (dy < 0) dy = -dy;
  if (s_link_on &&
      (!s_link_stick_sent || dx >= LINK_STICK_STEP || dy >= LINK_STICK_STEP ||
       (centered && (s_link_last_sx != 0 || s_link_last_sy != 0)))) {
    link_out("src=stick x=%d y=%d", ox, oy);
    s_link_last_sx = ox;
    s_link_last_sy = oy;
    s_link_stick_sent = true;
  }
  if (s_link_last_btn == -2) {
    s_link_last_btn = s_joy.btn;   // prime silently on link-on
    s_link_last_key = s_joy.key_down;
  } else {
    if (s_joy.btn != s_link_last_btn) {
      link_btn_edge(s_link_last_btn, s_joy.btn);
      s_link_last_btn = s_joy.btn;
    }
    if (s_joy.key_down != s_link_last_key) {
      if (!touch_route_control(TC_STICK_KEY, s_joy.key_down) &&
          s_link_on) {
        link_out("src=key state=%s", s_joy.key_down ? "down" : "up");
      }
      s_link_last_key = s_joy.key_down;
    }
  }
}

// Screen board events (called from scr_task on real edges).
static void link_dial_step(int step) {
  if (!s_link_on) return;
  link_out("src=dial dir=%s", step > 0 ? "right" : "left");
}
static void link_psh_edge(bool down) {
  if (!s_link_on) return;
  link_out("src=psh state=%s", down ? "down" : "up");
}
static void link_k0_edge(bool down) {
  if (!s_link_on) return;
  link_out("src=key0 state=%s", down ? "down" : "up");
}

// N3 deck inputs, forwarded. Same ACK..OK decode as
// scr_note_input: byte 9 = code, byte 10 = state (1 = press,
// 0 = release; turns carry state 0, one report per detent).
// Codes outside the verified map are forwarded raw so a new
// control is never silently dropped.
// Deck events, routed: an assigned control fires its action
// (Touch mode); anything else emits exactly the raw v=1 line
// stage 6 emitted. A knob detent is a momentary pulse: the
// action sees down+up back to back.
static void evt_deck_key(int control, bool down) {
  if (touch_route_control(control, down)) return;
  if (s_link_on) {
    link_out("src=deck key=%s state=%s", k_deck_key_name[control],
             down ? "down" : "up");
  }
}
static void evt_deck_knob_push(int control, bool down) {
  if (touch_route_control(control, down)) return;
  if (s_link_on) {
    link_out("src=deck knob=%s state=%s",
             k_deck_knob_name[control - TC_KNOB1_PUSH],
             down ? "down" : "up");
  }
}
static void evt_deck_knob_turn(int control, bool right) {
  if (touch_route_control(control, true)) {
    touch_route_control(control, false);
    return;
  }
  if (s_link_on) {
    link_out("src=deck knob=%s dir=%s",
             k_deck_knob_name[control - TC_KNOB1_TURN],
             right ? "right" : "left");
  }
}

static void link_note_deck(const uint8_t *data, int len) {
  // Runs when the link is on (stage 6) OR in Touch mode
  // (assignments act locally with the link off).
  if (!s_link_on && !s_mode_touch) return;
  if (len < 11) return;
  if (data[0] != 'A' || data[1] != 'C' || data[2] != 'K') return;
  if (data[5] != 'O' || data[6] != 'K') return;
  uint8_t code = data[9];
  uint8_t state = data[10];
  bool down = state == 0x01;
  switch (code) {
    case 0x01: evt_deck_key(TC_DECK_1A, down); break;
    case 0x02: evt_deck_key(TC_DECK_2A, down); break;
    case 0x03: evt_deck_key(TC_DECK_3A, down); break;
    case 0x04: evt_deck_key(TC_DECK_1B, down); break;
    case 0x05: evt_deck_key(TC_DECK_2B, down); break;
    case 0x06: evt_deck_key(TC_DECK_3B, down); break;
    case 0x25: evt_deck_key(TC_DECK_1C, down); break;
    case 0x30: evt_deck_key(TC_DECK_2C, down); break;
    case 0x31: evt_deck_key(TC_DECK_3C, down); break;
    case 0x35: evt_deck_knob_push(TC_KNOB1_PUSH, down); break;
    case 0x33: evt_deck_knob_push(TC_KNOB2_PUSH, down); break;
    case 0x34: evt_deck_knob_push(TC_KNOB3_PUSH, down); break;
    case 0x51: evt_deck_knob_turn(TC_KNOB1_TURN, true); break;
    case 0x50: evt_deck_knob_turn(TC_KNOB1_TURN, false); break;
    case 0x91: evt_deck_knob_turn(TC_KNOB2_TURN, true); break;
    case 0x90: evt_deck_knob_turn(TC_KNOB2_TURN, false); break;
    case 0x61: evt_deck_knob_turn(TC_KNOB3_TURN, true); break;
    case 0x60: evt_deck_knob_turn(TC_KNOB3_TURN, false); break;
    default:
      if (s_link_on) {
        link_out("src=deck code=0x%02X state=%u", code, state);
      }
      break;
  }
}

// 'inject': a synthetic control edge through the SAME routing
// as the physical input, so scripts can prove the v2 stream
// and the KEY0 double-tap without hands on the bench. Screen
// PSH/KEY0 go to the UI handlers (menu semantics included);
// everything else goes to the event routers.
static void touch_inject_control(int control, bool down) {
  if (control == TC_SCR_PSH)  { touch_ui_psh_edge(down); return; }
  if (control == TC_SCR_KEY0) { touch_ui_k0_edge(down); return; }
  if (control >= TC_KNOB1_TURN && control <= TC_KNOB3_TURN) {
    if (down) evt_deck_knob_turn(control, true);
    return;
  }
  if (control <= TC_DECK_3C) { evt_deck_key(control, down); return; }
  if (control >= TC_KNOB1_PUSH && control <= TC_KNOB3_PUSH) {
    evt_deck_knob_push(control, down);
    return;
  }
  // D-pad / center / stick KEY: operator-frame by
  // construction, so an unrouted inject emits the v1 line
  // with the operator token directly.
  if (touch_route_control(control, down)) return;
  if (!s_link_on) return;
  switch (control) {
    case TC_DPAD_UP:    link_out("src=dpad btn=up state=%s", down ? "down" : "up"); break;
    case TC_DPAD_RIGHT: link_out("src=dpad btn=right state=%s", down ? "down" : "up"); break;
    case TC_DPAD_DOWN:  link_out("src=dpad btn=down state=%s", down ? "down" : "up"); break;
    case TC_DPAD_LEFT:  link_out("src=dpad btn=left state=%s", down ? "down" : "up"); break;
    case TC_CENTER_LEFT:  link_out("src=center btn=left state=%s", down ? "down" : "up"); break;
    case TC_CENTER_RIGHT: link_out("src=center btn=right state=%s", down ? "down" : "up"); break;
    case TC_STICK_KEY:  link_out("src=key state=%s", down ? "down" : "up"); break;
    default: break;
  }
}

// 'pins': every GPIO's digital level, plus ADC raws on the
// seven ADC1 pins this build owns. Read-only, as designed.
static void pins_print_snapshot(void) {
  out("[pins] digital levels, GPIO 0-54 (read-only peek; clock/data pins read as sampled):\n");
  for (int base = 0; base < 55; base += 7) {
    char line[160];
    int pos = snprintf(line, sizeof(line), "[pins]  ");
    for (int i = base; i < base + 7 && i < 55; i++) {
      pos += snprintf(line + pos, sizeof(line) - (size_t)pos,
                      " %02d=%d", i, gpio_get_level(i));
    }
    out("%s\n", line);
  }
  out("[pins] ADC1 raw counts (only the pins this build owns - TK21 + free):\n");
  for (int i = 0; i < 7; i++) {
    int v;
    const char *tag = "";
    if (k_adc1_gpios[i] == JOY_PIN_X) tag = " (TK21 X)";
    else if (k_adc1_gpios[i] == JOY_PIN_Y) tag = " (TK21 Y)";
    else if (k_adc1_gpios[i] == JOY_PIN_BTNS) tag = " (TK21 BTNS)";
    else tag = " (free - unconnected pins float)";
    if (joy_read_adc(k_adc1_gpios[i], &v) == ESP_OK) {
      out("[pins]   GPIO%d adc %d%s\n", k_adc1_gpios[i], v, tag);
    } else {
      out("[pins]   GPIO%d adc unavailable%s\n", k_adc1_gpios[i], tag);
    }
  }
  out("[pins] GPIO21 is the screen KEY0 (digital only here); ADC2 GPIO49-54 are never ADC-configured - digital peek only.\n");
}

// 'pinwatch': samples every pin at 20 ms and narrates what
// changes. Digital edges are debounced (a new level must be
// seen twice running) so baud-rate and clock pins do not
// flood the consoles; a pin that transitions 12+ times in a
// second is announced once as FAST (clock/data-like) and
// then only again when it goes quiet for 2 s. ADC movement
// reports at >= 96 counts from the last reported value.
static void pin_task(void *pv) {
  static uint8_t reported[55], cand[55], stable[55], trans[55];
  static uint32_t last_change_ms[55];
  static bool fast[55];
  static int adc_reported[7];
  static uint32_t adc_last_ms[7];
  bool primed = false;
  uint32_t window_start = 0;
  while (1) {
    if (!s_pinwatch) {
      primed = false;
      vTaskDelay(pdMS_TO_TICKS(100));
      continue;
    }
    uint32_t now = scr_now_ms();
    if (!primed) {
      for (int i = 0; i < 55; i++) {
        reported[i] = cand[i] = (uint8_t)gpio_get_level(i);
        stable[i] = 0; trans[i] = 0; fast[i] = false;
        last_change_ms[i] = now;
      }
      for (int j = 0; j < 7; j++) {
        int v;
        adc_reported[j] = (joy_read_adc(k_adc1_gpios[j], &v) == ESP_OK) ? v : -1;
        adc_last_ms[j] = now;
      }
      window_start = now;
      primed = true;
      out("[pins] pinwatch ON - streaming pin changes to both consoles ('pinwatch off' stops it)\n");
      continue;
    }
    if (now - window_start >= 1000) {
      memset(trans, 0, sizeof(trans));
      window_start = now;
    }
    for (int i = 0; i < 55; i++) {
      int lv = gpio_get_level(i);
      if (lv != cand[i]) {
        cand[i] = (uint8_t)lv;
        stable[i] = 0;
        if (trans[i] < 255) trans[i]++;
        last_change_ms[i] = now;
      } else if (stable[i] < 255) {
        stable[i]++;
      }
      if (fast[i]) {
        if (now - last_change_ms[i] >= 2000) {
          out("[pins] GPIO%02d stopped toggling - now %d\n", i, cand[i]);
          fast[i] = false;
          reported[i] = cand[i];
          trans[i] = 0;
        }
        continue;
      }
      if (trans[i] >= 12) {
        out("[pins] GPIO%02d FAST - toggling (clock/data-like); edges muted until it goes quiet\n", i);
        fast[i] = true;
        reported[i] = cand[i];
        continue;
      }
      if (cand[i] != reported[i] && stable[i] >= 2) {
        out("[pins] GPIO%02d %d -> %d\n", i, reported[i], cand[i]);
        reported[i] = cand[i];
      }
    }
    for (int j = 0; j < 7; j++) {
      int v;
      if (joy_read_adc(k_adc1_gpios[j], &v) != ESP_OK) continue;
      if (adc_reported[j] >= 0) {
        int d = v - adc_reported[j]; if (d < 0) d = -d;
        if (d >= 96 && now - adc_last_ms[j] >= 200) {
          out("[pins] ADC GPIO%d %d -> %d\n", k_adc1_gpios[j],
              adc_reported[j], v);
          adc_reported[j] = v;
          adc_last_ms[j] = now;
        }
      } else {
        adc_reported[j] = v;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// ------------------------------------------------------------------
// Touch v1.0.0: the web interface (ESP-IDF HTTP server, port
// 80). Plain server-rendered pages, no framework, no client
// JS: a status home page, a Buttons page (one dropdown per
// assignable control over the full action vocabulary), and a
// Settings page (orientation, link, brightness, dead zone,
// camera). A save writes NVS and applies live; pages read
// their values back from the live state on every load.
//
// NO ACCOUNTS, NO AUTH - deliberate in v1.0.0: this is a LAN
// tool on the home network, and the omission is Vaughn's to
// rule on (recorded in DESIGN.md). Anyone who can reach the
// board's IP can change its assignments.
// ------------------------------------------------------------------

static httpd_handle_t s_web = NULL;

static void web_url_decode(char *s) {
  char *r = s, *w = s;
  while (*r) {
    if (*r == '%' && r[1] && r[2]) {
      char hx[3] = { r[1], r[2], 0 };
      *w++ = (char)strtol(hx, NULL, 16);
      r += 3;
    } else if (*r == '+') {
      *w++ = ' ';
      r++;
    } else {
      *w++ = *r++;
    }
  }
  *w = 0;
}

// Fetch one field from a form-urlencoded body (decoded in
// place per field). Returns false when the field is absent.
static bool web_form_get(char *body, const char *key,
                         char *outv, size_t n) {
  size_t klen = strlen(key);
  char *p = body;
  while (p && *p) {
    char *amp = strchr(p, '&');
    size_t flen = amp ? (size_t)(amp - p) : strlen(p);
    if (flen > klen && !strncmp(p, key, klen) && p[klen] == '=') {
      size_t vlen = flen - klen - 1;
      if (vlen >= n) vlen = n - 1;
      memcpy(outv, p + klen + 1, vlen);
      outv[vlen] = 0;
      web_url_decode(outv);
      return true;
    }
    p = amp ? amp + 1 : NULL;
  }
  return false;
}

static int web_read_body(httpd_req_t *req, char *buf, size_t cap) {
  int total = req->content_len;
  if (total < 0) total = 0;
  if (total > (int)cap - 1) total = (int)cap - 1;
  int got = 0;
  while (got < total) {
    int r = httpd_req_recv(req, buf + got, total - got);
    if (r <= 0) break;
    got += r;
  }
  buf[got] = 0;
  return got;
}

static const char *k_web_head =
  "<!doctype html><html><head><meta charset='utf-8'>"
  "<title>PTZ Deck Touch</title>"
  "<style>body{font-family:sans-serif;margin:2em;max-width:44em}"
  "table{border-collapse:collapse}td,th{padding:.25em .6em;"
  "border-bottom:1px solid #ccc;text-align:left}"
  "nav a{margin-right:1em}</style></head><body>"
  "<h1>PTZ Deck Touch <small>v1.0.0</small></h1>"
  "<nav><a href='/'>Status</a><a href='/buttons'>Buttons</a>"
  "<a href='/settings'>Settings</a></nav><hr>";

static esp_err_t web_root(httpd_req_t *req) {
  int n_assigned = 0;
  for (int c = 0; c < TC_COUNT; c++) {
    if (s_assign[c] != ACT_NONE) n_assigned++;
  }
  char buf[2048];
  int n = snprintf(buf, sizeof(buf),
    "%s"
    "<h2>Status</h2><table>"
    "<tr><th>Mode</th><td>%s</td></tr>"
    "<tr><th>Camera selected</th><td>Camera %d</td></tr>"
    "<tr><th>Deck</th><td>%s (FW %s)</td></tr>"
    "<tr><th>Link (EVT stream)</th><td>%s</td></tr>"
    "<tr><th>Orientation</th><td>%s</td></tr>"
    "<tr><th>Last action</th><td>%s</td></tr>"
    "<tr><th>Assignments</th><td>%d of %d controls assigned</td></tr>"
    "<tr><th>Screen brightness</th><td>%d%%</td></tr>"
    "<tr><th>Stick dead zone</th><td>%d</td></tr>"
    "</table>"
    "<p>Troubleshooting mode is the relay core (stage 6.0): "
    "enter it from the device menu (Settings, then "
    "Troubleshooting) or the console. Consoles: serial "
    "115200 8N1, TCP port 2323.</p>"
    "<p><i>No accounts on this interface - LAN tool, "
    "see DESIGN.md.</i></p>"
    "</body></html>",
    k_web_head,
    s_mode_touch ? "TOUCH" : "TROUBLESHOOTING (relay)",
    s_cam_index,
    s_scr.deck_is_deck ? "connected" : "not connected",
    s_scr.deck_fw[0] ? s_scr.deck_fw : "?",
    s_link_on ? "ON" : "off",
    s_orient_touch ? "touch" : "bench",
    s_last_action,
    n_assigned, TC_COUNT, s_touch_bright, s_touch_dz);
  (void)n;
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, buf, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t web_buttons_get(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html");
  httpd_resp_sendstr_chunk(req, k_web_head);
  httpd_resp_sendstr_chunk(req,
    "<h2>Buttons</h2><p>One action per control. Every control "
    "ships unassigned; you choose, and the choice is saved on "
    "the device. Momentary actions (pan, tilt, zoom, boom) "
    "run while the control is held; presets and camera "
    "actions fire on the press.</p>"
    "<form method='post' action='/buttons'>");
  // Sent in small chunks: 24 selects x 28 options would
  // overflow any sane single buffer.
  char chunk[256];
  for (int c = 0; c < TC_COUNT; c++) {
    snprintf(chunk, sizeof(chunk),
      "<p><label>%s<br><select name='%s'>",
      k_tc_label[c], k_tc_token[c]);
    httpd_resp_sendstr_chunk(req, chunk);
    for (int a = 0; a < ACT_COUNT; a++) {
      char an[32];
      touch_action_name(a, an, sizeof(an));
      snprintf(chunk, sizeof(chunk),
        "<option value='%s'%s>%s</option>",
        an, a == s_assign[c] ? " selected" : "", an);
      httpd_resp_sendstr_chunk(req, chunk);
    }
    httpd_resp_sendstr_chunk(req, "</select></label></p>");
  }
  httpd_resp_sendstr_chunk(req,
    "<p><input type='submit' value='Save assignments'></p>"
    "</form></body></html>");
  return httpd_resp_sendstr_chunk(req, NULL);
}

static esp_err_t web_buttons_post(httpd_req_t *req) {
  char body[4096];
  web_read_body(req, body, sizeof(body));
  char val[40];
  int changed = 0;
  for (int c = 0; c < TC_COUNT; c++) {
    if (web_form_get(body, k_tc_token[c], val, sizeof(val))) {
      int a = touch_action_from_token(val);
      if (a >= 0 && a != s_assign[c]) {
        s_assign[c] = (uint8_t)a;
        changed++;
      }
    }
  }
  if (changed) touch_save_assign();
  out("[web] buttons saved (%d changed)\n", changed);
  s_scr.force_redraw = true;
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_sendstr(req,
    "<!doctype html><html><body><h1>Saved</h1>"
    "<p>Assignments saved and live.</p>"
    "<p><a href='/buttons'>Back to Buttons</a> - "
    "<a href='/'>Status</a></p></body></html>");
}

static esp_err_t web_settings_get(httpd_req_t *req) {
  char buf[2048];
  snprintf(buf, sizeof(buf),
    "%s"
    "<h2>Settings</h2><form method='post' action='/settings'>"
    "<p><label>Orientation<br><select name='orient'>"
    "<option value='touch'%s>touch (installed in the Touch)</option>"
    "<option value='bench'%s>bench (as tested on the bench)</option>"
    "</select></label></p>"
    "<p><label>Link (EVT stream to Lite)<br><select name='link'>"
    "<option value='off'%s>off</option>"
    "<option value='on'%s>on</option>"
    "</select></label></p>"
    "<p><label>Screen brightness (10-100 %%)<br>"
    "<input name='bright' type='number' min='10' max='100' "
    "value='%d'></label></p>"
    "<p><label>Stick dead zone (0-300)<br>"
    "<input name='dz' type='number' min='0' max='300' "
    "value='%d'></label></p>"
    "<p><label>Camera selected (1-4)<br>"
    "<input name='cam' type='number' min='1' max='4' "
    "value='%d'></label></p>"
    "<p><input type='submit' value='Save settings'></p>"
    "</form></body></html>",
    k_web_head,
    s_orient_touch ? " selected" : "",
    s_orient_touch ? "" : " selected",
    s_link_on ? "" : " selected",
    s_link_on ? " selected" : "",
    s_touch_bright, s_touch_dz, s_cam_index);
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, buf, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t web_settings_post(httpd_req_t *req) {
  char body[1024];
  web_read_body(req, body, sizeof(body));
  char val[40];
  if (web_form_get(body, "orient", val, sizeof(val))) {
    link_set_orient(!strcmp(val, "touch"), "web");
  }
  if (web_form_get(body, "link", val, sizeof(val))) {
    link_set_on(!strcmp(val, "on"), "web");
  }
  if (web_form_get(body, "bright", val, sizeof(val))) {
    int b = atoi(val);
    if (b >= 10 && b <= 100 && b != s_touch_bright) {
      s_touch_bright = b;
      touch_save_bright();
      touch_bright_apply();
      out("[web] brightness -> %d%%\n", b);
    }
  }
  if (web_form_get(body, "dz", val, sizeof(val))) {
    int d = atoi(val);
    if (d >= 0 && d <= 300 && d != s_touch_dz) {
      s_touch_dz = d;
      touch_save_dz();
      out("[web] dead zone -> %d\n", d);
    }
  }
  if (web_form_get(body, "cam", val, sizeof(val))) {
    int cm = atoi(val);
    if (cm >= 1 && cm <= 4 && cm != s_cam_index) {
      s_cam_index = cm;
      touch_save_cam();
      out("[web] camera -> %d\n", cm);
    }
  }
  s_scr.force_redraw = true;
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_sendstr(req,
    "<!doctype html><html><body><h1>Saved</h1>"
    "<p>Settings saved and live.</p>"
    "<p><a href='/settings'>Back to Settings</a> - "
    "<a href='/'>Status</a></p></body></html>");
}

static void touch_web_start(void) {
  httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
  cfg.server_port = 80;
  cfg.stack_size = 8192;   // the pages compose into 2 KB buffers
  if (httpd_start(&s_web, &cfg) != ESP_OK) {
    s_web = NULL;
    out("[web] httpd_start FAILED - web UI unavailable\n");
    return;
  }
  static const httpd_uri_t u_root = {
    .uri = "/", .method = HTTP_GET, .handler = web_root, .user_ctx = NULL };
  static const httpd_uri_t u_bg = {
    .uri = "/buttons", .method = HTTP_GET, .handler = web_buttons_get, .user_ctx = NULL };
  static const httpd_uri_t u_bp = {
    .uri = "/buttons", .method = HTTP_POST, .handler = web_buttons_post, .user_ctx = NULL };
  static const httpd_uri_t u_sg = {
    .uri = "/settings", .method = HTTP_GET, .handler = web_settings_get, .user_ctx = NULL };
  static const httpd_uri_t u_sp = {
    .uri = "/settings", .method = HTTP_POST, .handler = web_settings_post, .user_ctx = NULL };
  httpd_register_uri_handler(s_web, &u_root);
  httpd_register_uri_handler(s_web, &u_bg);
  httpd_register_uri_handler(s_web, &u_bp);
  httpd_register_uri_handler(s_web, &u_sg);
  httpd_register_uri_handler(s_web, &u_sp);
  out("[web] Touch web UI live on port 80 (/, /buttons, "
      "/settings) - no accounts, LAN tool\n");
}


// ------------------------------------------------------------------
// The command shell. Lines arrive from cmd_task (UART0 RX, tagged
// [serial]) or from tcp_server_task (TCP port 2323, tagged [net])
// and are executed here, in the caller's task context; every send
// path is synchronous-submit + async-completion, exactly as
// waker2's chain drove them from its own task.
// ------------------------------------------------------------------

static void print_help(void) {
  out("[relay] Commands (PTZ Deck Touch v1.0.0; relay core stage 6.0; serial 115200 8N1 or TCP port 2323):\n");
  out("  mode               Touch product state: mode, camera, brightness, dead zone, web\n");
  out("  touch              enter TOUCH mode (the product; boots here)\n");
  out("  relay | trouble    enter TROUBLESHOOTING mode (this relay; KEY0 double-tap also exits it)\n");
  out("  assign             list every control's action; 'assign <control> <action>' sets + saves one\n");
  out("  inject <ctl> down|up  synthetic control edge through the real routing (test hook)\n");
  out("  bright <10-100>    screen backlight percent (saved, live)\n");
  out("  dz <0-300>         stick dead zone for the link stream (saved, live)\n");
  out("  help               this list\n");
  out("  status             connection, pipes, counters, keep-alive state\n");
  out("  dis                DIS wake, 1024-byte report on the OUT endpoint\n");
  out("  dis2               DIS wake, 1025-byte form (leading 0x00 report-ID byte)\n");
  out("  dis0               DIS as an EP0 SET_REPORT (Output, ID 0)\n");
  out("  ver                version probe: EP0 GET_REPORT Input ID 0, 512 bytes\n");
  out("                     (the form that answered V3.VSDN3_PXL.02.010)\n");
  out("  verf               version probe, canonical form: GET_REPORT Feature\n");
  out("                     ID 0x01, 20 bytes\n");
  out("  lig <0-100>        set brightness (value byte at report offset 10)\n");
  out("  cle [1-6|all]      clear one LCD key, or all keys (default: all)\n");
  out("  stp                STP commit / refresh\n");
  out("  lbl                LBL packet, byte-exact from Companion capture 4\n");
  out("                     (\"LBLIG\" at report offsets 5..9, all else zero)\n");
  out("  bat <1-6>          upload Companion's captured blank key image to\n");
  out("                     key 1-6 (BAT header + JPEG chunk + STP; length at\n");
  out("                     report offsets 10..11 BE, key at offset 12;\n");
  out("                     keys: 1=1A 2=2A 3=3A 4=1B 5=2B 6=3B)\n");
  out("  ctl on|off         stage 4 autonomous controller: split-label keys,\n");
  out("                     press background toggles + knob font cycle, all\n");
  out("                     on-chip (default on; off = stage 3.1 behavior)\n");
  out("  scr on|off         stage 5 bench screen: wake / blank the display\n");
  out("                     (backlight + updates; default on)\n");
  out("  joy                stage 6.0 TK21 joystick snapshot: X / Y / BTNS\n");
  out("                     raw counts + decoded button + KEY state\n");
  out("  joy watch on|off   stream joystick changes\n");
  out("  pins               read-only pin snapshot: every GPIO's level +\n");
  out("                     ADC raws on the ADC1 pins this build owns\n");
  out("  pinwatch on|off    stream pin changes (edges, FAST pins, ADC moves)\n");
  out("  link on|off        stage 6 Touch -> Lite event stream: 'EVT v=1 ...'\n");
  out("                     lines for stick / buttons / dial / deck inputs\n");
  out("                     (default off; stick + D-pad are operator-frame)\n");
  out("  orient bench|touch EVT frame: bench = as-tested, touch = the Touch's\n");
  out("                     90 deg CCW install frame (persisted; default touch)\n");
  out("  connect            one CONNECT announce\n");
  out("  ka on [seconds]    CONNECT keep-alive on (default 8 s); ka off stops it\n");
  out("  mod <hex>          MOD mode switch, mode byte at report offset 10\n");
  out("  raw <hex...>       send exact bytes, exact length, no CRT prefix\n");
  out("  rawpad <hex...>    same, zero-padded to 1024 bytes\n");
  out("  reboot             restart the board\n");
  out("[relay] Deliberately absent: 'log' (refused by name - it may write the\n");
  out("[relay] boot-logo ROM on this family and a bad write can brick the deck).\n");
}

static void print_status(void) {
  {
    int n_assigned = 0;
    for (int c = 0; c < TC_COUNT; c++) {
      if (s_assign[c] != ACT_NONE) n_assigned++;
    }
    out("[touch] mode %s; camera %d; %d/%d controls assigned; bright %d%%; dz %d; web %s\n",
        s_mode_touch ? "TOUCH" : "TROUBLESHOOTING",
        s_cam_index, n_assigned, TC_COUNT, s_touch_bright, s_touch_dz,
        s_web ? "live :80" : "down");
  }
  out("[relay] STATUS\n");
  out("  device: %s%s\n", s_deck ? "connected" : "none",
         s_deck ? (s_is_deck ? " (Stream Dock N3)" : " (not the deck)") : "");
  out("  listening: %s; total input reports: %lu; EP0 replies with data: %lu\n",
         s_listening ? "yes" : "no", (unsigned long)s_total_reports,
         (unsigned long)s_ctrl_replies);
  for (int i = 0; i < 2; i++) {
    out("  iface %d (%s): IN ep 0x%02X mps %u, claimed %s, %lu report(s)\n",
           s_pipes[i].interface_num, s_pipes[i].tag, s_pipes[i].ep_addr,
           s_pipes[i].mps, s_pipes[i].claimed ? "yes" : "no",
           (unsigned long)s_pipes[i].report_count);
  }
  out("  OUT ep (iface 0): 0x%02X mps %u\n", s_out.ep_addr, s_out.mps);
  out("  keep-alive: %s, every %lu s, %lu sent this connection\n",
         s_ka_on ? "ON" : "off", (unsigned long)(s_ka_interval_ms / 1000),
         (unsigned long)s_ka_count);
  out("  self-check probe: %s\n", s_selfcheck_done ? "fired" : "not fired");
  out("  controller (stage 4): %s\n", s_ctl_on ? "ON" : "off");
  out("    key bg upper/lower: 1 %s/%s, 2 %s/%s, 3 %s/%s, 4 %s/%s, 5 %s/%s, 6 %s/%s\n",
         ctl_bg_name(s_ctl_upper[1]), ctl_bg_name(s_ctl_lower[1]),
         ctl_bg_name(s_ctl_upper[2]), ctl_bg_name(s_ctl_lower[2]),
         ctl_bg_name(s_ctl_upper[3]), ctl_bg_name(s_ctl_lower[3]),
         ctl_bg_name(s_ctl_upper[4]), ctl_bg_name(s_ctl_lower[4]),
         ctl_bg_name(s_ctl_upper[5]), ctl_bg_name(s_ctl_lower[5]),
         ctl_bg_name(s_ctl_upper[6]), ctl_bg_name(s_ctl_lower[6]));
  out("    knob fonts: K1 %s, K2 %s, K3 %s\n",
         k_ctl_font_name[s_ctl_font[1]], k_ctl_font_name[s_ctl_font[2]],
         k_ctl_font_name[s_ctl_font[3]]);
  esp_netif_ip_info_t ip_info;
  if (s_eth_netif && esp_netif_get_ip_info(s_eth_netif, &ip_info) == ESP_OK &&
      ip_info.ip.addr != 0) {
    out("  ethernet: " IPSTR " - TCP console port %d, client %s\n",
           IP2STR(&ip_info.ip), RELAY_TCP_PORT,
           s_tcp_client >= 0 ? "connected" : "none");
  } else {
    out("  ethernet: no IP address yet - TCP console port %d, client %s\n",
           RELAY_TCP_PORT, s_tcp_client >= 0 ? "connected" : "none");
  }
  out("  screen (stage 5): %s, %s; dial %ld, PSH %s, KEY0 %s\n",
         s_scr.present ? "fitted" : "not fitted",
         s_scr.on ? "on" : "OFF", (long)s_scr.dial_count,
         s_scr.psh_down ? "DOWN" : "up", s_scr.k0_down ? "DOWN" : "up");
  if (s_joy.ready) {
    out("  joystick (stage 6.0): X %d, Y %d, BTNS %d (button %s), KEY %s; joy watch %s, pinwatch %s\n",
           s_joy.x, s_joy.y, s_joy.btns, joy_btn_name(s_joy.btn),
           s_joy.key_down ? "DOWN" : "up",
           s_joy.watch ? "ON" : "off", s_pinwatch ? "ON" : "off");
  } else {
    out("  joystick (stage 6.0): ADC not running; KEY %s; pinwatch %s\n",
           gpio_get_level(JOY_PIN_KEY) == 0 ? "DOWN" : "up",
           s_pinwatch ? "ON" : "off");
  }
  out("  link (stage 6): EVT stream %s, orient %s\n",
         s_link_on ? "ON" : "off", s_orient_touch ? "touch" : "bench");
}

// Parse a hex string (whitespace ignored, either case) into bytes.
// Returns the byte count, or -1 on a bad character, an odd digit
// count, or more than cap bytes.
static int parse_hex(const char *s, uint8_t *out_buf, int cap) {
  int nibbles = 0;
  int count = 0;
  uint8_t cur = 0;
  for (const char *p = s; *p; p++) {
    char c = *p;
    if (c == ' ' || c == '\t') continue;
    int v;
    if (c >= '0' && c <= '9') v = c - '0';
    else if (c >= 'a' && c <= 'f') v = c - 'a' + 10;
    else if (c >= 'A' && c <= 'F') v = c - 'A' + 10;
    else return -1;
    cur = (uint8_t)((cur << 4) | v);
    nibbles++;
    if (nibbles % 2 == 0) {
      if (count >= cap) return -1;
      out_buf[count++] = cur;
      cur = 0;
    }
  }
  if (nibbles % 2 != 0) return -1;
  return count;
}

static uint8_t s_raw_buf[OUT_REPORT_LEN];   // longest raw/rawpad payload

static void handle_command(char *line, const char *src_tag) {
  scr_stamp_usb_rx();
  out("[relay] [%s] > %s\n", src_tag, line);
  // Lowercase the whole line: command words and hex are both
  // case-insensitive here, and no argument is a case-sensitive
  // string.
  for (char *p = line; *p; p++) {
    if (*p >= 'A' && *p <= 'Z') *p = (char)(*p - 'A' + 'a');
  }
  // Split off the command word; rest = the remainder of the line.
  char *p = line;
  while (*p == ' ' || *p == '\t') p++;
  if (*p == '\0') return;
  char *cmd_end = p;
  while (*cmd_end && *cmd_end != ' ' && *cmd_end != '\t') cmd_end++;
  char *rest = cmd_end;
  if (*rest) {
    *rest = '\0';
    rest++;
    while (*rest == ' ' || *rest == '\t') rest++;
  }
  const char *cmd = p;

  if (strcmp(cmd, "help") == 0) {
    print_help();
  } else if (strcmp(cmd, "status") == 0) {
    print_status();
  } else if (strcmp(cmd, "dis") == 0) {
    send_command(&k_ctx_dis, k_cmd_dis, sizeof(k_cmd_dis), OUT_REPORT_LEN, 0, false);
  } else if (strcmp(cmd, "dis2") == 0) {
    send_command(&k_ctx_dis2, k_cmd_dis, sizeof(k_cmd_dis), OUT_REPORT_LEN_ID, 1, false);
  } else if (strcmp(cmd, "dis0") == 0) {
    send_set_report_dis();
  } else if (strcmp(cmd, "ver") == 0) {
    send_get_report_ver();
  } else if (strcmp(cmd, "verf") == 0) {
    send_get_report_verf();
  } else if (strcmp(cmd, "lig") == 0) {
    char *end = NULL;
    long v = strtol(rest, &end, 10);
    if (end == rest || *end != '\0' || v < 0 || v > 100) {
      out("[relay] usage: lig <0-100>\n");
    } else {
      // "LIG" + value at report offset 10 (payload byte 5), as in
      // waker2's k_cmd_lig (0x64 = 100 there).
      uint8_t payload[6] = {0x4C, 0x49, 0x47, 0x00, 0x00, (uint8_t)v};
      send_command(&k_ctx_lig, payload, sizeof(payload), OUT_REPORT_LEN, 0, false);
    }
  } else if (strcmp(cmd, "cle") == 0) {
    if (*rest == '\0' || strcmp(rest, "all") == 0) {
      send_command(&k_ctx_cle, k_cmd_cle_all, sizeof(k_cmd_cle_all), OUT_REPORT_LEN, 0, false);
    } else {
      char *end = NULL;
      long k = strtol(rest, &end, 10);
      if (end == rest || *end != '\0' || k < 1 || k > 6) {
        out("[relay] usage: cle [1-6|all]\n");
      } else {
        // "CLE" + key byte at report offset 11 (payload byte 6).
        // Key-clear form only - never the "DC" disconnect form.
        uint8_t payload[7] = {0x43, 0x4C, 0x45, 0x00, 0x00, 0x00, (uint8_t)k};
        send_command(&k_ctx_cle, payload, sizeof(payload), OUT_REPORT_LEN, 0, false);
      }
    }
  } else if (strcmp(cmd, "stp") == 0) {
    send_command(&k_ctx_stp, k_cmd_stp, sizeof(k_cmd_stp), OUT_REPORT_LEN, 0, false);
  } else if (strcmp(cmd, "lbl") == 0) {
    send_command(&k_ctx_lbl, k_cmd_lbl, sizeof(k_cmd_lbl), OUT_REPORT_LEN, 0, false);
  } else if (strcmp(cmd, "bat") == 0) {
    char *end = NULL;
    long k = strtol(rest, &end, 10);
    if (end == rest || *end != '\0' || k < 1 || k > 6) {
      out("[relay] usage: bat <1-6> (keys: 1=1A 2=2A 3=3A 4=1B 5=2B 6=3B)\n");
    } else {
      send_bat_image((int)k);
    }
  } else if (strcmp(cmd, "connect") == 0) {
    send_command(&k_ctx_connect, k_cmd_connect, sizeof(k_cmd_connect), OUT_REPORT_LEN, 0, false);
  } else if (strcmp(cmd, "ka") == 0) {
    char *save = NULL;
    char *mode = strtok_r(rest, " \t", &save);
    if (mode && strcmp(mode, "on") == 0) {
      char *secs = strtok_r(NULL, " \t", &save);
      if (secs) {
        char *end = NULL;
        long v = strtol(secs, &end, 10);
        if (end == secs || *end != '\0' || v < 1 || v > 60) {
          out("[relay] usage: ka on [seconds 1-60]\n");
          return;
        }
        s_ka_interval_ms = (uint32_t)v * 1000;
      }
      s_ka_on = true;
      out("[relay] CONNECT keep-alive ON, every %lu s\n",
             (unsigned long)(s_ka_interval_ms / 1000));
    } else if (mode && strcmp(mode, "off") == 0) {
      s_ka_on = false;
      out("[relay] CONNECT keep-alive OFF (%lu sent this connection)\n",
             (unsigned long)s_ka_count);
    } else {
      out("[relay] usage: ka on [seconds] | ka off (currently %s, every %lu s)\n",
             s_ka_on ? "ON" : "off", (unsigned long)(s_ka_interval_ms / 1000));
    }
  } else if (strcmp(cmd, "mod") == 0) {
    // "MOD" + mode byte at report offset 10 (payload byte 5), the
    // layout waker2 chain 2 stage 5 used with 0x33. The brief
    // leaves the mode VALUE open ("mode byte varies") and MOD is
    // UNVERIFIED for the N3 - the value is the caller's choice,
    // typed explicitly, never defaulted here.
    char *end = NULL;
    long v = strtol(rest, &end, 16);
    if (end == rest || *end != '\0' || v < 0 || v > 0xFF) {
      out("[relay] usage: mod <hex byte> (e.g. mod 33)\n");
    } else {
      uint8_t payload[6] = {0x4D, 0x4F, 0x44, 0x00, 0x00, (uint8_t)v};
      send_command(&k_ctx_mod, payload, sizeof(payload), OUT_REPORT_LEN, 0, false);
    }
  } else if (strcmp(cmd, "raw") == 0 || strcmp(cmd, "rawpad") == 0) {
    bool pad = (strcmp(cmd, "rawpad") == 0);
    int n = parse_hex(rest, s_raw_buf, (int)sizeof(s_raw_buf));
    if (n < 0) {
      out("[relay] %s NOT sent - bad hex (pairs of hex digits, max %d bytes)\n",
             pad ? "RAWPAD" : "RAW", (int)sizeof(s_raw_buf));
    } else {
      send_raw(pad ? &k_ctx_rawpad : &k_ctx_raw, s_raw_buf, n, pad);
    }
  } else if (strcmp(cmd, "ctl") == 0) {
    if (strcmp(rest, "on") == 0) {
      bool was = s_ctl_on;
      s_ctl_on = true;
      out("[ctl] autonomous controller ON (stage 4 split-label toggle + knob font cycle)\n");
      if (!was && s_deck && s_listening) {
        // Rejoining mid-session: run the connect recipe and
        // repaint with the current state, as on a fresh connect.
        ctl_request_connect();
      }
    } else if (strcmp(rest, "off") == 0) {
      s_ctl_on = false;
      out("[ctl] autonomous controller OFF - firmware behaves as stage 3.1\n");
    } else {
      out("[relay] usage: ctl on | ctl off (currently %s)\n",
             s_ctl_on ? "ON" : "off");
    }
  } else if (strcmp(cmd, "scr") == 0) {
    if (strcmp(rest, "on") == 0) {
      scr_set_enabled(true);
    } else if (strcmp(rest, "off") == 0) {
      scr_set_enabled(false);
    } else {
      out("[relay] usage: scr on | scr off (screen %s)\n",
             s_scr.present ? (s_scr.on ? "on" : "off") : "not fitted");
    }
  } else if (strcmp(cmd, "joy") == 0) {
    if (*rest == '\0') {
      joy_print_snapshot();
    } else if (strcmp(rest, "watch on") == 0) {
      s_joy.watch = true;
      out("[joy] watch ON - streaming joystick changes (stick >= 80 counts, buttons, KEY edges)\n");
    } else if (strcmp(rest, "watch off") == 0) {
      s_joy.watch = false;
      out("[joy] watch OFF\n");
    } else {
      out("[relay] usage: joy | joy watch on | joy watch off (watch %s)\n",
          s_joy.watch ? "ON" : "off");
    }
  } else if (strcmp(cmd, "link") == 0) {
    if (strcmp(rest, "on") == 0) {
      link_set_on(true, "console");
    } else if (strcmp(rest, "off") == 0) {
      link_set_on(false, "console");
    } else {
      out("[relay] usage: link on | link off (currently %s, orient %s)\n",
          s_link_on ? "ON" : "off", s_orient_touch ? "touch" : "bench");
    }
  } else if (strcmp(cmd, "orient") == 0) {
    if (strcmp(rest, "bench") == 0 || strcmp(rest, "touch") == 0) {
      link_set_orient(strcmp(rest, "touch") == 0, "console");
    } else {
      out("[relay] usage: orient bench | orient touch (currently %s)\n",
          s_orient_touch ? "touch" : "bench");
    }
  } else if (strcmp(cmd, "mode") == 0) {
    out("[touch] mode: %s; camera %d; bright %d%%; dead zone %d; web UI %s\n",
        s_mode_touch ? "TOUCH" : "TROUBLESHOOTING (relay core 6.0)",
        s_cam_index, s_touch_bright, s_touch_dz,
        s_web ? "live on port 80" : "DOWN");
  } else if (strcmp(cmd, "touch") == 0) {
    touch_set_mode(true, "console command");
  } else if (strcmp(cmd, "relay") == 0 || strcmp(cmd, "trouble") == 0) {
    touch_set_mode(false, "console command");
  } else if (strcmp(cmd, "assign") == 0) {
    // assign            -> list every control + its action
    // assign <ctl> <act>-> set + persist (act may be 'none')
    char ctok[24], atok[32];
    if (sscanf(rest, "%23s %31s", ctok, atok) == 2) {
      int c = touch_control_from_token(ctok);
      int a = touch_action_from_token(atok);
      if (c < 0) {
        out("[touch] unknown control '%s' - 'assign' alone lists them\n", ctok);
      } else if (a < 0) {
        out("[touch] unknown action '%s' - 'assign' alone lists them\n", atok);
      } else {
        s_assign[c] = (uint8_t)a;
        touch_save_assign();
        char an[32];
        out("[touch] %s -> %s (saved)\n", k_tc_token[c],
            touch_action_name(a, an, sizeof(an)));
        s_scr.force_redraw = true;
      }
    } else if (rest[0] == 0) {
      char an[32];
      out("[touch] assignments (all ship unassigned; set with: assign <control> <action>):\n");
      for (int c = 0; c < TC_COUNT; c++) {
        out("[touch]   %-12s %s\n", k_tc_token[c],
            touch_action_name(s_assign[c], an, sizeof(an)));
      }
      out("[touch] actions: none pan-left pan-right tilt-up tilt-down zoom-in zoom-out\n");
      out("[touch]   preset-recall-1..8 preset-save-1..8 camera-next camera-prev\n");
      out("[touch]   boom-up boom-down boom-stop link-toggle\n");
    } else {
      out("[relay] usage: assign | assign <control> <action>\n");
    }
  } else if (strcmp(cmd, "inject") == 0) {
    // Test hook: a synthetic edge through the real routing.
    char ctok[24], stok[8];
    int nscan = sscanf(rest, "%23s %7s", ctok, stok);
    int c = nscan >= 1 ? touch_control_from_token(ctok) : -1;
    if (c < 0) {
      out("[relay] usage: inject <control> down|up (turns: just 'down' pulses)\n");
    } else if (c >= TC_KNOB1_TURN && c <= TC_KNOB3_TURN) {
      touch_inject_control(c, true);
      out("[touch] injected %s (turn pulse)\n", ctok);
    } else if (nscan == 2 &&
               (!strcmp(stok, "down") || !strcmp(stok, "up"))) {
      touch_inject_control(c, !strcmp(stok, "down"));
      out("[touch] injected %s %s\n", ctok, stok);
    } else {
      out("[relay] usage: inject <control> down|up\n");
    }
  } else if (strcmp(cmd, "bright") == 0) {
    int b = atoi(rest);
    if (b >= 10 && b <= 100) {
      s_touch_bright = b;
      touch_save_bright();
      touch_bright_apply();
      out("[touch] brightness -> %d%% (saved)\n", b);
    } else {
      out("[relay] usage: bright <10-100> (currently %d)\n", s_touch_bright);
    }
  } else if (strcmp(cmd, "dz") == 0) {
    int d = atoi(rest);
    if (rest[0] && d >= 0 && d <= 300) {
      s_touch_dz = d;
      touch_save_dz();
      out("[touch] stick dead zone -> %d (saved; link stream)\n", d);
    } else {
      out("[relay] usage: dz <0-300> (currently %d)\n", s_touch_dz);
    }
  } else if (strcmp(cmd, "pins") == 0) {
    pins_print_snapshot();
  } else if (strcmp(cmd, "pinwatch") == 0) {
    if (strcmp(rest, "on") == 0) {
      s_pinwatch = true;
      out("[pins] pinwatch turning ON (the stream starts with a fresh baseline)\n");
    } else if (strcmp(rest, "off") == 0) {
      s_pinwatch = false;
      out("[pins] pinwatch OFF\n");
    } else {
      out("[relay] usage: pinwatch on | pinwatch off (currently %s)\n",
          s_pinwatch ? "ON" : "off");
    }
  } else if (strcmp(cmd, "reboot") == 0) {
    out("[relay] Rebooting the board now.\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));
    esp_restart();
  } else if (strcmp(cmd, "log") == 0) {
    // THE HARD RULE. No LOG bytes exist anywhere in this build;
    // the refusal is the whole implementation of this command.
    out("[relay] REFUSED: 'log' is not implemented in this shell and never will be.\n");
    out("[relay] On this deck family LOG may write the boot-logo ROM; whether it does\n");
    out("[relay] on the N3 is unresolved (FIRMWARE-RESEARCH.md) and a bad write may\n");
    out("[relay] brick the deck. The command stays banned until that is settled.\n");
  } else {
    out("[relay] unknown command '%s' - type 'help'\n", cmd);
  }
}

// Serial command input: read UART0 one byte at a time (the UART
// driver owns RX after uart_driver_install in app_main), assemble
// lines, echo as we go so an interactive terminal behaves, and
// hand each finished line to handle_command. printf TX keeps
// working alongside: output never goes through this task.
static void cmd_task(void *pv) {
  static char line[2112];   // room for "raw " + 1024 bytes as hex
  int pos = 0;
  uint8_t ch = 0;
  out("[relay] Serial command shell ready on UART0 - type 'help'.\n");
  while (1) {
    int n = uart_read_bytes(UART_NUM_0, &ch, 1, portMAX_DELAY);
    if (n <= 0) continue;
    scr_stamp_ser_rx();
    if (ch == '\r' || ch == '\n') {
      if (pos > 0) {
        line[pos] = '\0';
        out("\n");
        handle_command(line, "serial");
        pos = 0;
      }
    } else if (ch == 0x7F || ch == 0x08) {   // DEL / backspace
      if (pos > 0) {
        pos--;
        out("\b \b");
        fflush(stdout);
      }
    } else if (ch >= 0x20 && ch < 0x7F) {
      // Printable bytes only. Anything else - control characters,
      // bytes >= 0x80 - is line noise and is dropped silently: a
      // 0xFF glitch byte rode in on a port open during the first
      // bench test and poisoned the first command typed after it
      // ("unknown command '\xffhelp'"). Noise must never be able
      // to enter a command line.
      if (pos < (int)sizeof(line) - 1) {
        line[pos++] = (char)ch;
        out("%c", ch);
        fflush(stdout);
      }
    }
  }
}

static void on_device(uint8_t addr) {
  usb_device_handle_t dev = NULL;
  if (usb_host_device_open(s_client, addr, &dev) != ESP_OK || !dev) {
    out("[usb] Could not open device at address %u\n", addr);
    return;
  }
  usb_device_info_t info;
  if (usb_host_device_info(dev, &info) == ESP_OK) {
    out("[usb] Device speed: %s\n",
           info.speed == USB_SPEED_HIGH ? "High (480M)" :
           info.speed == USB_SPEED_FULL ? "Full (12M)" : "Low (1.5M)");
  }
  const usb_device_desc_t *desc = NULL;
  bool is_deck = false;
  if (usb_host_get_device_descriptor(dev, &desc) == ESP_OK && desc) {
    out("\n========================================\n");
    out("[usb] DEVICE CONNECTED\n");
    out("[usb] VID = 0x%04X   PID = 0x%04X\n", desc->idVendor, desc->idProduct);
    out("[usb] Device class 0x%02X, %u configuration(s)\n",
           desc->bDeviceClass, desc->bNumConfigurations);
    dump_config(dev);
    out("========================================\n");
    is_deck = (desc->idVendor == DECK_VID && desc->idProduct == DECK_PID);
    s_is_deck = is_deck;
  } else {
    out("[usb] Device connected but descriptor read failed\n");
  }

  if (!s_listening) {
    // Any-device listening, exactly as listener 1.2: whatever is
    // plugged in gets claimed and heard (the keyboard positive
    // control depends on it). Transmit commands aim at interface
    // 0's OUT endpoint, which only the deck presents in practice.
    s_deck = dev;
    find_in_endpoints(dev);
    find_out_endpoint(dev);
    for (int i = 0; i < 2; i++) s_pipes[i].report_count = 0;
    if (start_pipe(&s_pipes[0], dev)) {
      s_listening = true;
      s_scr.deck_present = true;
      s_scr.deck_is_deck = is_deck;
      // Interface 1 spillover watch, PROTOCOL-BRIEF question 7. A
      // failure here is not fatal: the vendor pipe is the deliverable.
      start_pipe(&s_pipes[1], dev);
      out("[relay] LISTENING (%s). Work the controls, or type a command - 'help' lists them.\n",
             is_deck ? "Stream Dock N3" : "non-deck device - positive control");
      if (is_deck && !s_selfcheck_done) {
        // One-shot self-check: the version probe in the exact form
        // that answered on 2026-12-22. Fires once per connection;
        // the 'ver' command repeats it on demand.
        s_selfcheck_done = true;
        out("[relay] Built-in self-check: EP0 GET_REPORT version probe (Input, ID 0, 512 bytes).\n");
        send_get_report_ver();
      }
      if (is_deck && s_ctl_on) {
        // Stage 4: hand the connect to the controller task,
        // which runs the full recipe and paints all six keys
        // with the current state. The blocking waits that
        // sequence needs cannot run in this client-task
        // context - the callbacks that would complete the
        // transfers are delivered by this very task.
        ctl_request_connect();
      }
      return;  // device stays open
    }
    s_deck = NULL;
    out("[relay] Could not start the vendor pipe - closing the device.\n");
  }
  usb_host_device_close(s_client, dev);
}

static void client_callback(const usb_host_client_event_msg_t *msg, void *arg) {
  if (msg->event == USB_HOST_CLIENT_EVENT_NEW_DEV) {
    on_device(msg->new_dev.address);
  } else if (msg->event == USB_HOST_CLIENT_EVENT_DEV_GONE) {
    s_scr.deck_present = false;
    s_scr.deck_is_deck = false;
    out("[usb] Device disconnected\n");
    // The pipes notice the real disconnect themselves (their
    // transfers end NO_DEVICE / CANCELED) and close the deck out
    // from the last pipe's callback - see try_cleanup().
  }
}

static void daemon_task(void *pv) {
  while (1) {
    uint32_t flags = 0;
    usb_host_lib_handle_events(portMAX_DELAY, &flags);
  }
}

static void client_task(void *pv) {
  usb_host_client_config_t ccfg = {0};
  ccfg.is_synchronous = false;
  ccfg.max_num_event_msg = 5;
  ccfg.async.client_event_callback = client_callback;
  ccfg.async.callback_arg = NULL;
  if (usb_host_client_register(&ccfg, &s_client) != ESP_OK) {
    out("[usb] Client register failed\n");
    vTaskDelete(NULL);
    return;
  }
  out("[usb] Client registered and listening.\n");
  while (1) {
    usb_host_client_handle_events(s_client, portMAX_DELAY);
  }
}

static void heartbeat_task(void *pv) {
  while (1) {
    vTaskDelay(pdMS_TO_TICKS(5000));
    usb_host_lib_info_t info;
    if (usb_host_lib_info(&info) == ESP_OK) {
      out("[usb] heartbeat: %d device(s) on the bus; %s; %lu report(s) so far\n",
             info.num_devices,
             s_listening ? "still listening" : "not listening",
             (unsigned long)s_total_reports);
    }
  }
}

// ------------------------------------------------------------------
// Stage 5 display implementation: the AITRIP 2.0" ST7789 bench
// screen (240x320), wired 2026-12-20 and proven by the Arduino /
// LovyanGFX screen test in ../screen-test. Panel parameters are
// that test's set, ported to the ESP-IDF 6.1.1 esp_lcd ST7789
// driver: SCL GPIO8, SDA/MOSI GPIO7, RES GPIO4, DC GPIO5,
// CS GPIO6, BLK GPIO3 (plain GPIO on/off here - the test used
// PWM, but wake/blank is all this stage needs); SPI2_HOST,
// mode 0, 40 MHz, 3-wire (no MISO), invert on, RGB element
// order. None of these pins touch the Ethernet RMII set.
//
// Colors are stored byte-swapped in the line buffers: the panel
// takes RGB565 big-endian on the wire (the driver's default
// data_endian), this CPU is little-endian.
//
// ORIENTATION: PORTRAIT, dial physically UP, KEY0 physically
// DOWN (Vaughn's spec). Shipped rotation: swap_xy = false,
// mirror_x = false, mirror_y = false - the panel's native
// portrait (MADCTL 0x00 with RGB order). UNVERIFIED until
// Vaughn's eyes confirm it on the physical screen; a 180-degree
// flip, if needed, is mirror(true, true) in a stage 5.1.
//
// Rendering: no framebuffer. Pages are composed as full-width
// 20-row bands in one DMA line buffer and pushed with
// draw_bitmap; a band is re-pushed only when its content
// changed. The display task (priority 3, below the controller
// and both consoles) is the ONLY drawer; everyone else just
// writes the shared state block near the top of this file.
// ------------------------------------------------------------------

#define SCR_W 240
#define SCR_H 320
#define SCR_BAND_H 20
#define SCR_PIN_SCLK 8
#define SCR_PIN_MOSI 7
#define SCR_PIN_RST  4
#define SCR_PIN_DC   5
#define SCR_PIN_CS   6
#define SCR_PIN_BL   3
#define SCR_PIN_TRA  2
#define SCR_PIN_TRB  1
#define SCR_PIN_PSH  36
#define SCR_PIN_K0   21

#define SCR_C_BLACK    0x0000
#define SCR_C_WHITE    0xFFFF
#define SCR_C_GRAY     0x8410
#define SCR_C_GREEN    0x07E0
#define SCR_C_RED      0xF800
#define SCR_C_YELLOW   0xFFE0
#define SCR_C_BLUE     0x001F
#define SCR_C_TITLE_BG 0x1906
#define SCR_C_STRIP_BG 0x1082
#define SCR_C_DOT_OFF  0x3186

#define SCR_BOOT_TIMEOUT_MS 9000
#define SCR_DOT_HOLD_MS 400
#define SCR_SER_ACTIVE_MS 10000

// Every display-task delay goes through this macro (stage 5.2
// fix): at this build's 100 Hz FreeRTOS tick rate,
// pdMS_TO_TICKS(5) is ZERO, and vTaskDelay(0) is a bare yield -
// the first 5.1 flash spun on exactly that, starving IDLE0 on
// CPU0 (task watchdog every ~5 s in steady state, even though
// every subsystem worked; serial-stage51-boot.log). Flooring
// at 1 tick makes each delay a real block of up to one tick.
#define SCR_DELAY_MS(ms) \
  vTaskDelay((pdMS_TO_TICKS(ms) > 0) ? pdMS_TO_TICKS(ms) : 1)

static esp_lcd_panel_handle_t s_scr_panel = NULL;
static uint16_t *s_scr_band = NULL;   // SCR_W x SCR_BAND_H, DMA

static uint16_t scr_swap(uint16_t c) {
  return (uint16_t)((c >> 8) | (c << 8));
}

static void scr_band_fill(uint16_t color) {
  uint16_t v = scr_swap(color);
  for (int i = 0; i < SCR_W * SCR_BAND_H; i++) s_scr_band[i] = v;
}

static void scr_band_pixel(int x, int y, uint16_t color) {
  if (x < 0 || x >= SCR_W || y < 0 || y >= SCR_BAND_H) return;
  s_scr_band[y * SCR_W + x] = scr_swap(color);
}

static void scr_band_fill_rect(int x, int y, int w, int h, uint16_t color) {
  for (int yy = y; yy < y + h; yy++) {
    for (int xx = x; xx < x + w; xx++) scr_band_pixel(xx, yy, color);
  }
}

// A filled dot, radius 4 - the smallest practical indicator at
// arm's length on this panel.
static void scr_band_dot(int cx, int cy, uint16_t color) {
  for (int yy = -4; yy <= 4; yy++) {
    for (int xx = -4; xx <= 4; xx++) {
      if (xx * xx + yy * yy <= 16) scr_band_pixel(cx + xx, cy + yy, color);
    }
  }
}

// Text into the band, top of the glyph cell at band row dy.
// Hard-clipped at the panel edge: nothing ever draws past
// x = 240, whatever the string.
static void scr_band_text(int x, int dy, const char *text, uint16_t color) {
  for (const char *p = text; *p; p++) {
    int code = (uint8_t)*p;
    if (code < SCR_FONT_FIRST || code > 0x7E) code = '?';
    const uint16_t *glyph = scr_font[code - SCR_FONT_FIRST];
    for (int gy = 0; gy < SCR_FONT_H; gy++) {
      uint16_t bits = glyph[gy];
      for (int gx = 0; gx < SCR_FONT_W; gx++) {
        if (bits & (uint16_t)(1u << (15 - gx))) {
          scr_band_pixel(x + gx, dy + gy, color);
        }
      }
    }
    x += SCR_FONT_W;
    if (x >= SCR_W) break;
  }
}

static void scr_push_band(int y) {
  if (!s_scr_panel || !s_scr_band) return;
  esp_lcd_panel_draw_bitmap(s_scr_panel, 0, y, SCR_W, y + SCR_BAND_H,
                            s_scr_band);
}

static void scr_clear_below_title(void) {
  for (int y = 20; y < SCR_H; y += SCR_BAND_H) {
    scr_band_fill(SCR_C_BLACK);
    scr_push_band(y);
  }
}

static void scr_draw_title(void) {
  scr_band_fill(SCR_C_TITLE_BG);
  if (s_mode_touch) {
    scr_band_text(6, 2, "PTZ DECK TOUCH", SCR_C_WHITE);
    // Right-aligned: x=200 only fit the relay's 3-char "6.0";
    // "1.0.0" there ran off the panel edge (mock catch).
    scr_band_text(184, 2, "1.0.0", SCR_C_WHITE);
  } else {
    scr_band_text(6, 2, "PTZ DECK RELAY", SCR_C_WHITE);
    scr_band_text(200, 2, "6.0", SCR_C_WHITE);
  }
  scr_push_band(0);
}

// Touch v1.0.0: PWM backlight (LEDC on the BL pin) so the
// persisted brightness setting is real. Falls back to the
// plain GPIO on/off if LEDC refuses the pin.
static bool s_bl_pwm = false;

static void scr_bl_set(int percent) {
  if (percent < 0) percent = 0;
  if (percent > 100) percent = 100;
  if (s_bl_pwm) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0,
                  (uint32_t)percent * 1023 / 100);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
  } else {
    gpio_set_level(SCR_PIN_BL, percent > 0 ? 1 : 0);
  }
}

static void scr_bl_init(void) {
  ledc_timer_config_t tc = {
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .duty_resolution = LEDC_TIMER_10_BIT,
    .timer_num = LEDC_TIMER_0,
    .freq_hz = 5000,
    .clk_cfg = LEDC_AUTO_CLK,
  };
  if (ledc_timer_config(&tc) != ESP_OK) return;
  ledc_channel_config_t cc = {
    .gpio_num = SCR_PIN_BL,
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .channel = LEDC_CHANNEL_0,
    .intr_type = LEDC_INTR_DISABLE,
    .timer_sel = LEDC_TIMER_0,
    .duty = 0,
    .hpoint = 0,
  };
  if (ledc_channel_config(&cc) == ESP_OK) s_bl_pwm = true;
}

// Apply the persisted brightness to a lit screen (web/console
// changes land here; the settings page calls scr_bl_set via
// the same rule).
static void touch_bright_apply(void) {
  if (s_scr.present && s_scr.on) scr_bl_set(s_touch_bright);
}

// Panel bring-up. Runs FIRST in app_main, before Ethernet and
// USB, so the boot page can post each subsystem's line as that
// subsystem actually reports in. Any failure here only costs
// the display: s_scr.present stays false and the rest of the
// firmware carries on exactly as stage 4.0.
static void scr_init(void) {
  s_scr.boot_start_ms = scr_now_ms();

  // Backlight (plain on/off) and the screen board's own inputs.
  gpio_config_t bl_cfg = {
    .pin_bit_mask = 1ULL << SCR_PIN_BL,
    .mode = GPIO_MODE_OUTPUT,
    .pull_up_en = GPIO_PULLUP_DISABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE,
  };
  gpio_config(&bl_cfg);
  gpio_set_level(SCR_PIN_BL, 0);
  gpio_config_t in_cfg = {
    .pin_bit_mask = (1ULL << SCR_PIN_TRA) | (1ULL << SCR_PIN_TRB) |
                    (1ULL << SCR_PIN_PSH) | (1ULL << SCR_PIN_K0),
    .mode = GPIO_MODE_INPUT,
    .pull_up_en = GPIO_PULLUP_ENABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE,
  };
  gpio_config(&in_cfg);
  s_scr.psh_down = gpio_get_level(SCR_PIN_PSH) == 0;
  s_scr.k0_down = gpio_get_level(SCR_PIN_K0) == 0;

  spi_bus_config_t bus_cfg = {0};
  bus_cfg.mosi_io_num = SCR_PIN_MOSI;
  bus_cfg.miso_io_num = -1;   // 3-wire: the panel is never read
  bus_cfg.sclk_io_num = SCR_PIN_SCLK;
  bus_cfg.quadwp_io_num = -1;
  bus_cfg.quadhd_io_num = -1;
  bus_cfg.max_transfer_sz = SCR_W * SCR_H * (int)sizeof(uint16_t);
  esp_err_t err = spi_bus_initialize(SPI2_HOST, &bus_cfg, SPI_DMA_CH_AUTO);
  if (err != ESP_OK) {
    out("[scr] spi_bus_initialize(SPI2) failed: %d - screen unavailable, continuing without it\n",
        (int)err);
    return;
  }

  esp_lcd_panel_io_spi_config_t io_cfg = {0};
  io_cfg.cs_gpio_num = SCR_PIN_CS;
  io_cfg.dc_gpio_num = SCR_PIN_DC;
  io_cfg.spi_mode = 0;
  io_cfg.pclk_hz = 40 * 1000 * 1000;
  // Queue depth 1, deliberately (stage 5.1 fix): draw_bitmap
  // mixes POLLING param transfers with QUEUED color transfers
  // on this one device. At depth 10 the color transfers piled
  // up queued behind each draw and the next draw's polling
  // transfer wedged behind the backlog - transfers crawled at
  // ~1.4 KB/s, relay_scr spun on CPU0, IDLE0 starved, and the
  // task watchdog fired every 5 s with app_main never reaching
  // Ethernet (serial-stage5-boot.log, first 5.0 flash). Depth 1
  // keeps at most one color transfer outstanding, so every draw
  // completes before the next begins - the pattern scr_init's
  // own first draws proved fast.
  io_cfg.trans_queue_depth = 1;
  io_cfg.lcd_cmd_bits = 8;
  io_cfg.lcd_param_bits = 8;
  esp_lcd_panel_io_handle_t io = NULL;
  err = esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)SPI2_HOST,
                                 &io_cfg, &io);
  if (err != ESP_OK) {
    out("[scr] panel IO create failed: %d - screen unavailable, continuing without it\n",
        (int)err);
    return;
  }

  esp_lcd_panel_dev_config_t dev_cfg = {0};
  dev_cfg.reset_gpio_num = SCR_PIN_RST;
  dev_cfg.rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB;
  dev_cfg.bits_per_pixel = 16;
  err = esp_lcd_new_panel_st7789(io, &dev_cfg, &s_scr_panel);
  if (err != ESP_OK || !s_scr_panel) {
    out("[scr] ST7789 panel create failed: %d - screen unavailable, continuing without it\n",
        (int)err);
    s_scr_panel = NULL;
    return;
  }
  esp_lcd_panel_reset(s_scr_panel);
  esp_lcd_panel_init(s_scr_panel);
  esp_lcd_panel_invert_color(s_scr_panel, true);   // the test's invert=true
  // Shipped orientation: native portrait, no swap, no mirror.
  esp_lcd_panel_swap_xy(s_scr_panel, false);
  esp_lcd_panel_mirror(s_scr_panel, false, false);
  esp_lcd_panel_disp_on_off(s_scr_panel, true);

  s_scr_band = heap_caps_malloc(SCR_W * SCR_BAND_H * sizeof(uint16_t),
                                MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
  if (!s_scr_band) {
    out("[scr] line buffer alloc failed - screen unavailable, continuing without it\n");
    s_scr_panel = NULL;
    return;
  }

  s_scr.present = true;
  s_scr.on = true;
  scr_bl_init();
  scr_bl_set(s_touch_bright);
  out("[scr] backlight: %s at %d%% (persisted brightness)\n",
      s_bl_pwm ? "LEDC PWM" : "plain GPIO (LEDC refused)",
      s_touch_bright);

  // Clear to black, then the first boot lines land immediately:
  // the screen's own line is drawn by scr_init itself; the rest
  // follow from the display task as each subsystem reports in.
  // The whole sequence is timed and logged: a healthy band push
  // is ~2 ms at 40 MHz, so this number is the canary for the
  // stage-5.0 SPI crawl (see the queue-depth note above).
  int64_t draw_t0 = esp_timer_get_time();
  for (int y = 0; y < SCR_H; y += SCR_BAND_H) {
    scr_band_fill(SCR_C_BLACK);
    scr_push_band(y);
  }
  scr_draw_title();
  scr_band_fill(SCR_C_BLACK);
  scr_band_text(6, 2, "POWER-ON SELF TEST", SCR_C_GRAY);
  scr_push_band(24);
  scr_band_fill(SCR_C_BLACK);
  scr_band_text(6, 2, "SCREEN", SCR_C_GRAY);
  scr_band_text(110, 2, "OK", SCR_C_GREEN);
  scr_push_band(52);
  out("[scr] bench screen up: ST7789 240x320 portrait (swap_xy=0, mirror=0,0 - orientation UNVERIFIED until seen), backlight on; first 19 band pushes took %lld us\n",
      (long long)(esp_timer_get_time() - draw_t0));
}

// scr on|off: wake / blank the screen (backlight + updates).
static void scr_set_enabled(bool on) {
  if (!s_scr.present) {
    out("[scr] no screen fitted - 'scr' has nothing to drive\n");
    return;
  }
  if (on) {
    s_scr.on = true;
    esp_lcd_panel_disp_on_off(s_scr_panel, true);
    scr_bl_set(s_touch_bright);
    s_scr.force_redraw = true;
    out("[scr] screen ON\n");
  } else {
    s_scr.on = false;
    scr_bl_set(0);
    esp_lcd_panel_disp_on_off(s_scr_panel, false);
    out("[scr] screen OFF (backlight off, updates paused)\n");
  }
}

// A consistent-enough copy of everything the pages show. The
// two strings ride the state lock; the rest are plain fields
// written by their owners and read as-is, exactly like the
// counters the console status prints.
typedef struct {
  bool eth_link, eth_ip, tcp_client, deck_present, deck_is_deck;
  bool ctl_resolved, ctl_on, ka_on;
  uint8_t usb_state, tcp_state;
  uint32_t total_reports;
  int32_t dial;
  bool psh, k0;
  bool joy_ready, joy_key;
  int joy_x, joy_y, joy_btns, joy_btn;
  char ip[16];
  char fw[28];
  char last_input[20];
  uint32_t deck_tx, deck_rx, net_tx, net_rx, ser_tx, ser_rx;
  uint32_t usb_tx, usb_rx;
} scr_view_t;

static void scr_snapshot(scr_view_t *v) {
  if (s_scr_lock) xSemaphoreTake(s_scr_lock, portMAX_DELAY);
  v->eth_link = s_scr.eth_link;
  v->eth_ip = s_scr.eth_ip;
  v->tcp_client = s_scr.tcp_client;
  v->deck_present = s_scr.deck_present;
  v->deck_is_deck = s_scr.deck_is_deck;
  v->ctl_resolved = s_scr.ctl_resolved;
  v->usb_state = s_scr.usb_state;
  v->tcp_state = s_scr.tcp_state;
  v->dial = s_scr.dial_count;
  v->psh = s_scr.psh_down;
  v->k0 = s_scr.k0_down;
  v->joy_ready = s_scr.joy_ready;
  v->joy_x = s_scr.joy_x;
  v->joy_y = s_scr.joy_y;
  v->joy_btns = s_scr.joy_btns;
  v->joy_btn = s_scr.joy_btn;
  v->joy_key = s_scr.joy_key_down;
  snprintf(v->fw, sizeof(v->fw), "%s", s_scr.deck_fw);
  snprintf(v->last_input, sizeof(v->last_input), "%s", s_scr.last_input);
  v->deck_tx = s_scr.deck_tx_ms;
  v->deck_rx = s_scr.deck_rx_ms;
  v->net_tx = s_scr.net_tx_ms;
  v->net_rx = s_scr.net_rx_ms;
  v->ser_tx = s_scr.ser_tx_ms;
  v->ser_rx = s_scr.ser_rx_ms;
  v->usb_tx = s_scr.usb_tx_ms;
  v->usb_rx = s_scr.usb_rx_ms;
  if (s_scr_lock) xSemaphoreGive(s_scr_lock);
  v->ctl_on = s_ctl_on;
  v->ka_on = s_ka_on;
  v->total_reports = s_total_reports;
  esp_netif_ip_info_t info;
  if (s_eth_netif && esp_netif_get_ip_info(s_eth_netif, &info) == ESP_OK &&
      info.ip.addr != 0) {
    snprintf(v->ip, sizeof(v->ip), IPSTR, IP2STR(&info.ip));
  } else {
    snprintf(v->ip, sizeof(v->ip), "--");
  }
}

typedef struct {
  char label[12];
  char value[24];
  uint16_t vcolor;
  bool wide;   // boot page: value starts at x=30 instead of 110
} scr_line_t;

static void scr_line_set(scr_line_t *l, const char *label, const char *value,
                         uint16_t vc, bool wide) {
  snprintf(l->label, sizeof(l->label), "%s", label);
  snprintf(l->value, sizeof(l->value), "%s", value);
  l->vcolor = vc;
  l->wide = wide;
}

static bool scr_line_eq(const scr_line_t *a, const scr_line_t *b) {
  return a->vcolor == b->vcolor && a->wide == b->wide &&
         strcmp(a->label, b->label) == 0 && strcmp(a->value, b->value) == 0;
}

static void scr_draw_line(int y, const scr_line_t *l, int x_value) {
  scr_band_fill(SCR_C_BLACK);
  scr_band_text(6, 2, l->label, SCR_C_GRAY);
  scr_band_text(x_value, 2, l->value, l->vcolor);
  scr_push_band(y);
}

// Boot page lines, in bring-up order. A line reads "..." until
// its subsystem reports; at the boot deadline an unresolved
// line resolves to its honest failure text instead, so the
// page can always complete. Returns true when nothing is left
// pending; 'pending' receives the short names still outstanding
// for the footer.
static bool scr_build_boot_lines(scr_line_t L[8], char *pending,
                                 size_t pending_sz) {
  scr_view_t v;
  scr_snapshot(&v);
  bool deadline = (scr_now_ms() - s_scr.boot_start_ms) >= SCR_BOOT_TIMEOUT_MS;
  static const char *const short_name[8] = {
    "SCREEN", "ETH", "IP", "USB", "DECK", "FW", "TCP", "CTL"
  };
  bool resolved[8];

  scr_line_set(&L[0], "SCREEN", "OK", SCR_C_GREEN, false);
  resolved[0] = true;

  if (v.eth_link) scr_line_set(&L[1], "ETHERNET", "LINK UP", SCR_C_GREEN, false);
  else if (deadline) scr_line_set(&L[1], "ETHERNET", "NO LINK", SCR_C_RED, false);
  else scr_line_set(&L[1], "ETHERNET", "...", SCR_C_GRAY, false);
  resolved[1] = v.eth_link || deadline;

  if (v.eth_ip) scr_line_set(&L[2], "IP", v.ip, SCR_C_WHITE, true);
  else if (deadline) scr_line_set(&L[2], "IP", "NO IP", SCR_C_YELLOW, true);
  else scr_line_set(&L[2], "IP", "...", SCR_C_GRAY, true);
  resolved[2] = v.eth_ip || deadline;

  if (v.usb_state == 1) scr_line_set(&L[3], "USB HOST", "OK", SCR_C_GREEN, false);
  else if (v.usb_state == 2) scr_line_set(&L[3], "USB HOST", "FAILED", SCR_C_RED, false);
  else scr_line_set(&L[3], "USB HOST", "...", SCR_C_GRAY, false);
  resolved[3] = v.usb_state != 0;

  if (v.deck_present && v.deck_is_deck) {
    scr_line_set(&L[4], "DECK", "FOUND", SCR_C_GREEN, false);
  } else if (v.deck_present) {
    scr_line_set(&L[4], "DECK", "USB DEVICE", SCR_C_YELLOW, false);
  } else if (deadline) {
    scr_line_set(&L[4], "DECK", "NOT FOUND", SCR_C_RED, false);
  } else {
    scr_line_set(&L[4], "DECK", "...", SCR_C_GRAY, false);
  }
  resolved[4] = v.deck_present || deadline;

  if (v.fw[0]) scr_line_set(&L[5], "FW", v.fw, SCR_C_WHITE, true);
  else if (deadline) scr_line_set(&L[5], "FW", "--", SCR_C_YELLOW, true);
  else scr_line_set(&L[5], "FW", "...", SCR_C_GRAY, true);
  resolved[5] = v.fw[0] != '\0' || deadline;

  if (v.tcp_state == 1) scr_line_set(&L[6], "TCP 2323", "LISTENING", SCR_C_GREEN, false);
  else if (v.tcp_state == 2) scr_line_set(&L[6], "TCP 2323", "FAILED", SCR_C_RED, false);
  else if (deadline) scr_line_set(&L[6], "TCP 2323", "FAILED", SCR_C_RED, false);
  else scr_line_set(&L[6], "TCP 2323", "...", SCR_C_GRAY, false);
  resolved[6] = v.tcp_state != 0 || deadline;

  if (!v.ctl_resolved) scr_line_set(&L[7], "CONTROLLER", "...", SCR_C_GRAY, false);
  else if (v.ctl_on) scr_line_set(&L[7], "CONTROLLER", "ON", SCR_C_GREEN, false);
  else scr_line_set(&L[7], "CONTROLLER", "OFF", SCR_C_YELLOW, false);
  resolved[7] = v.ctl_resolved;

  pending[0] = '\0';
  bool all = true;
  for (int i = 0; i < 8; i++) {
    if (resolved[i]) continue;
    all = false;
    size_t used = strlen(pending);
    size_t need = strlen(short_name[i]) + (used ? 1 : 0);
    if (used + need < pending_sz && used + need <= 14) {
      if (used) strcat(pending, " ");
      strcat(pending, short_name[i]);
    }
  }
  return all;
}

// Status page lines (Vaughn's list). Values start at x=50, so
// 19 characters is the hard ceiling - the band renderer clips
// at the panel edge regardless, nothing can draw outside.
// Stage 5.3: two joystick lines (JOY, JBTN) join the page.
// Vaughn's condition was compress, never drop - so the line
// pitch tightened from 21 px to 19 px (bands are 20 px; the
// 1 px overlap lands on blank rows either side of the glyphs)
// and all twelve original lines stay. The compressed layout
// was mocked to PNG with the real font and read back before
// this code was written (mock-status53.png in the project
// folder): 14 lines, last band ends at y=291, dots strip
// still at y=296.
static void scr_build_status_lines(scr_line_t L[14]) {
  scr_view_t v;
  scr_snapshot(&v);
  uint32_t now = scr_now_ms();
  char tmp[28];

  if (v.deck_present && v.deck_is_deck) {
    scr_line_set(&L[0], "DECK", "CONNECTED", SCR_C_GREEN, false);
  } else if (v.deck_present) {
    scr_line_set(&L[0], "DECK", "USB DEVICE", SCR_C_YELLOW, false);
  } else {
    scr_line_set(&L[0], "DECK", "NOT CONNECTED", SCR_C_RED, false);
  }
  scr_line_set(&L[1], "FW", v.fw[0] ? v.fw : "--", SCR_C_GRAY, false);
  if (v.last_input[0]) {
    snprintf(tmp, sizeof(tmp), "%lu %s", (unsigned long)v.total_reports,
             v.last_input);
  } else {
    snprintf(tmp, sizeof(tmp), "%lu --", (unsigned long)v.total_reports);
  }
  scr_line_set(&L[2], "IN", tmp, SCR_C_WHITE, false);
  scr_line_set(&L[3], "NET", v.eth_link ? "UP" : "DOWN",
               v.eth_link ? SCR_C_GREEN : SCR_C_RED, false);
  scr_line_set(&L[4], "IP", v.ip, SCR_C_WHITE, false);
  scr_line_set(&L[5], "USB", v.deck_present ? "DECK LINK UP" : "NO DEVICE",
               v.deck_present ? SCR_C_WHITE : SCR_C_GRAY, false);
  bool ser_active = v.ser_rx != 0 && (now - v.ser_rx) < SCR_SER_ACTIVE_MS;
  scr_line_set(&L[6], "SER", ser_active ? "ACTIVE" : "IDLE",
               ser_active ? SCR_C_GREEN : SCR_C_GRAY, false);
  scr_line_set(&L[7], "TCP", v.tcp_client ? "CLIENT CONNECTED" : "NO CLIENT",
               v.tcp_client ? SCR_C_WHITE : SCR_C_GRAY, false);
  if (!v.ctl_on) {
    scr_line_set(&L[8], "CTL", "OFF", SCR_C_YELLOW, false);
  } else {
    snprintf(tmp, sizeof(tmp), "ON  KA %s", v.ka_on ? "ON" : "OFF");
    scr_line_set(&L[8], "CTL", tmp, SCR_C_WHITE, false);
  }
  snprintf(tmp, sizeof(tmp), "%ld", (long)v.dial);
  scr_line_set(&L[9], "DIAL", tmp, SCR_C_WHITE, false);
  snprintf(tmp, sizeof(tmp), "PSH:%s K0:%s", v.psh ? "DOWN" : "UP",
           v.k0 ? "DOWN" : "UP");
  scr_line_set(&L[10], "BTN", tmp, SCR_C_WHITE, false);
  uint32_t secs = (uint32_t)(esp_timer_get_time() / 1000000);
  snprintf(tmp, sizeof(tmp), "%u:%02u:%02u", secs / 3600, (secs / 60) % 60,
           secs % 60);
  scr_line_set(&L[11], "UP", tmp, SCR_C_GRAY, false);
  // Stage 5.3 joystick lines. The displayed counts are
  // quantized to 8-count steps so resting-stick ADC jitter
  // does not repaint the bands every render pass; the
  // consoles always show the exact raws.
  if (!v.joy_ready) {
    scr_line_set(&L[12], "JOY", "--", SCR_C_GRAY, false);
    scr_line_set(&L[13], "JBTN", "--", SCR_C_GRAY, false);
  } else {
    snprintf(tmp, sizeof(tmp), "X %d Y %d",
             (v.joy_x / 8) * 8, (v.joy_y / 8) * 8);
    scr_line_set(&L[12], "JOY", tmp, SCR_C_WHITE, false);
    // Stage 5.4 JBTN format: "<BTNS raw> <physical name> <K>",
    // where K is the KEY state as one letter (D = down, U =
    // up; the line also turns yellow while KEY is down, and
    // the consoles carry the full words). The value field
    // starts at x=50 on a 240 px panel with a 10 px font, so
    // 19 chars is the hard limit: the longest string this
    // format can make is "1728 center right U" - exactly 19.
    snprintf(tmp, sizeof(tmp), "%d %s %s", (v.joy_btns / 8) * 8,
             joy_btn_name(v.joy_btn),
             v.joy_key ? "D" : "U");
    scr_line_set(&L[13], "JBTN", tmp, v.joy_key ? SCR_C_YELLOW : SCR_C_WHITE,
                 false);
  }
}

// The activity-dot bitmask: per subsystem (DECK, NET, SER) a TX
// bit then an RX bit, lit while the last real transfer of that
// kind is younger than the hold time.
static uint8_t scr_dot_mask(const scr_view_t *v, uint32_t now) {
  uint8_t m = 0;
  if (v->deck_tx && now - v->deck_tx < SCR_DOT_HOLD_MS) m |= 0x01;
  if (v->deck_rx && now - v->deck_rx < SCR_DOT_HOLD_MS) m |= 0x02;
  if (v->net_tx && now - v->net_tx < SCR_DOT_HOLD_MS) m |= 0x04;
  if (v->net_rx && now - v->net_rx < SCR_DOT_HOLD_MS) m |= 0x08;
  if (v->ser_tx && now - v->ser_tx < SCR_DOT_HOLD_MS) m |= 0x10;
  if (v->ser_rx && now - v->ser_rx < SCR_DOT_HOLD_MS) m |= 0x20;
  return m;
}

// Touch v1.0.0: the Touch-mode strip mask - same bit layout,
// third group fed by the USB (PC/Lite link) stamps.
static uint8_t scr_dot_mask_usb(const scr_view_t *v, uint32_t now) {
  uint8_t m = 0;
  if (v->deck_tx && now - v->deck_tx < SCR_DOT_HOLD_MS) m |= 0x01;
  if (v->deck_rx && now - v->deck_rx < SCR_DOT_HOLD_MS) m |= 0x02;
  if (v->net_tx && now - v->net_tx < SCR_DOT_HOLD_MS) m |= 0x04;
  if (v->net_rx && now - v->net_rx < SCR_DOT_HOLD_MS) m |= 0x08;
  if (v->usb_tx && now - v->usb_tx < SCR_DOT_HOLD_MS) m |= 0x10;
  if (v->usb_rx && now - v->usb_rx < SCR_DOT_HOLD_MS) m |= 0x20;
  return m;
}

static void scr_draw_strip(const char *const names[3], uint8_t mask) {
  scr_band_fill(SCR_C_STRIP_BG);
  for (int g = 0; g < 3; g++) {
    int gx = 6 + g * 80;
    scr_band_text(gx, 4, names[g], SCR_C_GRAY);
    bool tx = (mask & (uint8_t)(1u << (g * 2))) != 0;
    bool rx = (mask & (uint8_t)(1u << (g * 2 + 1))) != 0;
    scr_band_dot(gx + 48, 10, tx ? SCR_C_BLUE : SCR_C_DOT_OFF);
    scr_band_dot(gx + 64, 10, rx ? SCR_C_RED : SCR_C_DOT_OFF);
  }
  scr_push_band(296);
}

static void scr_draw_dots(uint8_t mask) {
  static const char *const names[3] = { "DECK", "NET", "SER" };
  scr_draw_strip(names, mask);
}

// Touch v1.0.0: SER retired from the strip in Touch mode
// (Vaughn) - the third group is USB, the PC/Lite link.
static void scr_draw_dots_usb(uint8_t mask) {
  static const char *const names[3] = { "DECK", "NET", "USB" };
  scr_draw_strip(names, mask);
}

// The four pure color chips on the boot page: a field check
// that red is red and blue is blue on the real panel.
static void scr_draw_chips(void) {
  static const uint16_t cols[4] = {
    SCR_C_RED, SCR_C_GREEN, SCR_C_BLUE, SCR_C_WHITE
  };
  static const char *const labs[4] = { "R", "G", "B", "W" };
  scr_band_fill(SCR_C_BLACK);
  scr_band_text(6, 2, "COLOR", SCR_C_GRAY);
  for (int i = 0; i < 4; i++) {
    int x = 66 + i * 44;
    scr_band_fill_rect(x, 2, 19, 16, cols[i]);
    scr_band_text(x + 22, 2, labs[i], SCR_C_WHITE);
  }
  scr_push_band(252);
}

// ------------------------------------------------------------------
// Touch v1.0.0: the on-device menu UI. Pages are composed as
// up to TUI_ROWS rows of {left, right, colors, selected} at
// the geometry mock_touch.py proved before any C was written
// (title band y=0; rows pitch 24 from y=28, band 20; strip at
// y=296) and diffed against the previous frame, so only
// changed bands are pushed. Navigation: dial turn moves the
// highlight, PSH selects, KEY0 goes back. While a menu page
// is open the screen controls drive the menu ONLY (no link
// events - Vaughn is steering the menu, not the camera); on
// HOME, PSH / KEY0 fire their assignments when they have one
// and open the menu / do nothing otherwise.
// ------------------------------------------------------------------

enum { TUI_HOME, TUI_MENU, TUI_BUTTONS, TUI_SETTINGS,
       TUI_TROUBLE, TUI_ABOUT };
#define TUI_ROWS 11

typedef struct {
  char left[24];
  char right[28];
  uint16_t color;    // left text (white when selected)
  uint16_t rcolor;   // right text; 0 = same as color
  bool sel;
} tui_row_t;

static int s_tui_page = TUI_HOME;
static int s_tui_sel = 0;
static bool s_psh_fired = false;  // HOME PSH assignment is held
static bool s_k0_fired = false;   // HOME KEY0 assignment is held
static uint32_t s_k0_last_down_ms = 0;  // KEY0 double-tap clock

static void touch_ui_reset_home(void) {
  s_tui_page = TUI_HOME;
  s_tui_sel = 0;
}

// Settings page PSH: cycle the highlighted setting, live,
// persisted at once.
static void touch_settings_cycle(int row) {
  switch (row) {
    case 0:
      link_set_orient(!s_orient_touch, "menu");
      break;
    case 1:
      link_set_on(!s_link_on, "menu");
      break;
    case 2:
      s_touch_bright += 10;
      if (s_touch_bright > 100) s_touch_bright = 10;
      touch_save_bright();
      touch_bright_apply();
      out("[touch] brightness -> %d%% (menu; saved)\n", s_touch_bright);
      break;
    case 3: {
      static const int steps[] = { 0, 30, 60, 100, 150, 200, 250, 300 };
      int i = 0;
      while (i < 8 && steps[i] <= s_touch_dz) i++;
      s_touch_dz = steps[i % 8];
      touch_save_dz();
      out("[touch] dead zone -> %d (menu; saved)\n", s_touch_dz);
      break;
    }
    default:
      break;
  }
}

static void touch_ui_dial_step(int step) {
  if (!s_mode_touch) { link_dial_step(step); return; }
  switch (s_tui_page) {
    case TUI_HOME:
      s_tui_page = TUI_MENU;
      s_tui_sel = 0;
      out("[touch] menu open (dial)\n");
      break;
    case TUI_MENU:
      s_tui_sel = (s_tui_sel + step + 5) % 5;
      break;
    case TUI_BUTTONS:
      s_tui_sel = (s_tui_sel + step + TC_COUNT) % TC_COUNT;
      break;
    case TUI_SETTINGS:
      s_tui_sel = (s_tui_sel + step + 4) % 4;
      break;
    default:
      break;
  }
}

static void touch_ui_psh_edge(bool down) {
  if (!s_mode_touch) { link_psh_edge(down); return; }
  if (!down) {
    if (s_psh_fired) {
      touch_route_control(TC_SCR_PSH, false);
      s_psh_fired = false;
    }
    return;
  }
  switch (s_tui_page) {
    case TUI_HOME:
      if (s_assign[TC_SCR_PSH] != ACT_NONE) {
        if (touch_route_control(TC_SCR_PSH, true)) s_psh_fired = true;
      } else {
        s_tui_page = TUI_MENU;
        s_tui_sel = 0;
        out("[touch] menu open (PSH)\n");
      }
      break;
    case TUI_MENU:
      if (s_tui_sel == 0)      { s_tui_page = TUI_BUTTONS; s_tui_sel = 0; }
      else if (s_tui_sel == 1) { s_tui_page = TUI_SETTINGS; s_tui_sel = 0; }
      else if (s_tui_sel == 2) { s_tui_page = TUI_TROUBLE; }
      else if (s_tui_sel == 3) { s_tui_page = TUI_ABOUT; }
      else { s_tui_page = TUI_HOME; out("[touch] menu closed\n"); }
      break;
    case TUI_BUTTONS:
      s_tui_page = TUI_MENU;
      s_tui_sel = 0;
      break;
    case TUI_SETTINGS:
      touch_settings_cycle(s_tui_sel);
      break;
    case TUI_TROUBLE:
      touch_set_mode(false, "menu: Troubleshooting page");
      break;
    case TUI_ABOUT:
      s_tui_page = TUI_MENU;
      s_tui_sel = 3;
      break;
    default:
      break;
  }
}

static void touch_ui_k0_edge(bool down) {
  if (!s_mode_touch) {
    link_k0_edge(down);
    // Vaughn's exit from troubleshooting mode: DOUBLE-TAP
    // KEY0 (two presses within 450 ms). The single taps still
    // emit their stage-6 v=1 lines above - the exit is purely
    // additive.
    if (down) {
      uint32_t now = scr_now_ms();
      if (s_k0_last_down_ms && now - s_k0_last_down_ms <= 450) {
        s_k0_last_down_ms = 0;
        touch_set_mode(true, "KEY0 double-tap");
      } else {
        s_k0_last_down_ms = now;
      }
    }
    return;
  }
  if (!down) {
    if (s_k0_fired) {
      touch_route_control(TC_SCR_KEY0, false);
      s_k0_fired = false;
    }
    return;
  }
  switch (s_tui_page) {
    case TUI_HOME:
      if (s_assign[TC_SCR_KEY0] != ACT_NONE) {
        if (touch_route_control(TC_SCR_KEY0, true)) s_k0_fired = true;
      }
      break;
    case TUI_MENU:
      s_tui_page = TUI_HOME;
      out("[touch] menu closed (KEY0)\n");
      break;
    case TUI_BUTTONS:  s_tui_page = TUI_MENU; s_tui_sel = 0; break;
    case TUI_SETTINGS: s_tui_page = TUI_MENU; s_tui_sel = 1; break;
    case TUI_TROUBLE:  s_tui_page = TUI_MENU; s_tui_sel = 2; break;
    case TUI_ABOUT:    s_tui_page = TUI_MENU; s_tui_sel = 3; break;
    default: break;
  }
}

static void tui_set(tui_row_t *rows, int i, const char *left,
                    const char *right, uint16_t color,
                    uint16_t rcolor, bool sel) {
  snprintf(rows[i].left, sizeof(rows[i].left), "%s", left);
  snprintf(rows[i].right, sizeof(rows[i].right), "%s", right);
  rows[i].color = color;
  rows[i].rcolor = rcolor;
  rows[i].sel = sel;
}

static void touch_build_rows(tui_row_t *rows) {
  for (int i = 0; i < TUI_ROWS; i++) {
    rows[i].left[0] = 0;
    rows[i].right[0] = 0;
    rows[i].color = SCR_C_WHITE;
    rows[i].rcolor = 0;
    rows[i].sel = false;
  }
  scr_view_t v;
  scr_snapshot(&v);
  char tmp[32], tmp2[32];
  switch (s_tui_page) {
    case TUI_HOME: {
      snprintf(tmp, sizeof(tmp), "Camera %d", s_cam_index);
      tui_set(rows, 0, "CAMERA", tmp, SCR_C_WHITE, 0, false);
      tui_set(rows, 1, "DECK",
              v.deck_is_deck ? "CONNECTED" : "NO DECK",
              SCR_C_WHITE, v.deck_is_deck ? SCR_C_GREEN : SCR_C_RED,
              false);
      tui_set(rows, 2, "LINK", s_link_on ? "ON" : "OFF",
              SCR_C_WHITE, s_link_on ? SCR_C_GREEN : SCR_C_GRAY,
              false);
      tui_set(rows, 3, "ORIENT", s_orient_touch ? "TOUCH" : "BENCH",
              SCR_C_WHITE, 0, false);
      tui_set(rows, 4, "IP", v.ip, SCR_C_WHITE, 0, false);
      tui_set(rows, 5, "LAST ACTION", s_last_action,
              SCR_C_GRAY, 0, false);
      tui_set(rows, 7, "DIAL OR PSH: MENU", "", SCR_C_GRAY, 0, false);
      break;
    }
    case TUI_MENU: {
      static const char *const items[5] = {
        "Buttons", "Settings", "Troubleshooting", "About", "Close"
      };
      tui_set(rows, 0, "MENU", "", SCR_C_GRAY, 0, false);
      for (int i = 0; i < 5; i++) {
        tui_set(rows, 1 + i, items[i], "", SCR_C_WHITE, 0,
                s_tui_sel == i);
      }
      break;
    }
    case TUI_BUTTONS: {
      tui_set(rows, 0, "BUTTONS", "VIEW", SCR_C_GRAY, 0, false);
      int start = s_tui_sel - 4;
      if (start < 0) start = 0;
      if (start > TC_COUNT - 10) start = TC_COUNT - 10;
      for (int i = 0; i < 10; i++) {
        int c = start + i;
        tui_set(rows, 1 + i, k_tc_label[c],
                touch_action_short(s_assign[c], tmp, sizeof(tmp)),
                SCR_C_WHITE, 0, c == s_tui_sel);
      }
      break;
    }
    case TUI_SETTINGS: {
      tui_set(rows, 0, "SETTINGS", "", SCR_C_GRAY, 0, false);
      tui_set(rows, 1, "ORIENT", s_orient_touch ? "TOUCH" : "BENCH",
              SCR_C_WHITE, 0, s_tui_sel == 0);
      tui_set(rows, 2, "LINK", s_link_on ? "ON" : "OFF",
              SCR_C_WHITE, 0, s_tui_sel == 1);
      snprintf(tmp, sizeof(tmp), "%d%%", s_touch_bright);
      tui_set(rows, 3, "BRIGHT", tmp, SCR_C_WHITE, 0, s_tui_sel == 2);
      snprintf(tmp2, sizeof(tmp2), "%d", s_touch_dz);
      tui_set(rows, 4, "DEAD ZONE", tmp2, SCR_C_WHITE, 0,
              s_tui_sel == 3);
      tui_set(rows, 6, "PSH: CHANGE", "", SCR_C_GRAY, 0, false);
      tui_set(rows, 7, "KEY0: BACK", "", SCR_C_GRAY, 0, false);
      break;
    }
    case TUI_TROUBLE: {
      tui_set(rows, 0, "TROUBLESHOOTING", "", SCR_C_GRAY, 0, false);
      tui_set(rows, 2, "PSH: ENTER", "", SCR_C_WHITE, 0, false);
      tui_set(rows, 3, "KEY0: BACK", "", SCR_C_WHITE, 0, false);
      tui_set(rows, 5, "IN RELAY MODE,", "", SCR_C_GRAY, 0, false);
      tui_set(rows, 6, "DOUBLE-TAP KEY0", "", SCR_C_GRAY, 0, false);
      tui_set(rows, 7, "TO COME BACK.", "", SCR_C_GRAY, 0, false);
      break;
    }
    case TUI_ABOUT: {
      tui_set(rows, 0, "PTZ DECK TOUCH", "", SCR_C_WHITE, 0, false);
      tui_set(rows, 1, "VERSION", "1.0.0", SCR_C_WHITE, 0, false);
      tui_set(rows, 2, "RELAY CORE", "6.0", SCR_C_WHITE, 0, false);
      tui_set(rows, 3, "IP", v.ip, SCR_C_WHITE, 0, false);
      tui_set(rows, 4, "DECK FW", "", SCR_C_WHITE, 0, false);
      tui_set(rows, 5, v.fw[0] ? v.fw : "--", "", SCR_C_GRAY, 0,
              false);
      tui_set(rows, 7, "KEY0: BACK", "", SCR_C_GRAY, 0, false);
      break;
    }
    default:
      break;
  }
}

static bool tui_row_eq(const tui_row_t *a, const tui_row_t *b) {
  return a->sel == b->sel && a->color == b->color &&
         a->rcolor == b->rcolor &&
         !strcmp(a->left, b->left) && !strcmp(a->right, b->right);
}

static void touch_draw_rows(tui_row_t *rows, tui_row_t *prev,
                            bool *have_prev) {
  for (int i = 0; i < TUI_ROWS; i++) {
    if (*have_prev && tui_row_eq(&rows[i], &prev[i])) continue;
    scr_band_fill(rows[i].sel ? SCR_C_TITLE_BG : SCR_C_BLACK);
    uint16_t lc = rows[i].sel ? SCR_C_WHITE : rows[i].color;
    uint16_t rc = rows[i].sel ? SCR_C_WHITE
                  : (rows[i].rcolor ? rows[i].rcolor : rows[i].color);
    if (rows[i].left[0]) scr_band_text(6, 2, rows[i].left, lc);
    if (rows[i].right[0]) {
      int rx = 234 - (int)strlen(rows[i].right) * 10;
      if (rx < 6) rx = 6;
      scr_band_text(rx, 2, rows[i].right, rc);
    }
    scr_push_band(28 + i * 24);
    prev[i] = rows[i];
    SCR_DELAY_MS(1);   // breathe between bands, as elsewhere
  }
  *have_prev = true;
}


// The display task. Polls the screen board's own controls every
// pass (~one tick, so a detent is never missed to a slow render),
// re-renders at most every 100 ms, and redraws only the bands
// whose content changed. Pinned to CPU0 at priority 1 (the main
// task's own priority, so the two timeslice) with a 1 ms yield
// between band draws - and it never touches a USB transfer, so
// display work cannot delay the stage-4 input path.
static void scr_task(void *pv) {
  static scr_line_t prev_boot[8], prev_status[14];
  static tui_row_t prev_tui[TUI_ROWS];
  static char prev_footer[24];
  static uint8_t prev_mask = 0xFF;
  bool have_prev_boot = false, have_prev_status = false;
  bool have_prev_tui = false;
  int page = 0;   // 0 boot, 1 relay status, 2 Touch UI
  bool chips_drawn = false;
  uint32_t boot_done_ms = 0;
  uint32_t last_render_ms = 0;
  int last_enc = (gpio_get_level(SCR_PIN_TRA) << 1) |
                 gpio_get_level(SCR_PIN_TRB);
  out("[scr] display task running - boot page first, then the live status page\n");
  while (1) {
    // The screen board's own controls (same quadrature table as
    // the 2026-12-20 screen test).
    int enc = (gpio_get_level(SCR_PIN_TRA) << 1) |
              gpio_get_level(SCR_PIN_TRB);
    if (enc != last_enc) {
      static const int8_t tbl[16] = {
        0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0
      };
      int8_t step = tbl[((last_enc << 2) | enc) & 0x0F];
      if (step != 0) {
        s_scr.dial_count += step;
        // Touch v1.0.0: the UI layer routes the detent (menu
        // in Touch mode, the event link in troubleshooting).
        touch_ui_dial_step(step);
      }
      last_enc = enc;
    }
    bool psh = gpio_get_level(SCR_PIN_PSH) == 0;
    if (psh != s_scr.psh_down) {
      s_scr.psh_down = psh;
      out("[scr] dial push %s\n", psh ? "DOWN" : "up");
      touch_ui_psh_edge(psh);
    }
    bool k0 = gpio_get_level(SCR_PIN_K0) == 0;
    if (k0 != s_scr.k0_down) {
      s_scr.k0_down = k0;
      out("[scr] KEY0 %s\n", k0 ? "DOWN" : "up");
      touch_ui_k0_edge(k0);
    }

    uint32_t now = scr_now_ms();
    if (s_scr.on && (s_scr.force_redraw || now - last_render_ms >= 100)) {
      last_render_ms = now;
      if (s_scr.force_redraw) {
        s_scr.force_redraw = false;
        have_prev_boot = false;
        have_prev_status = false;
        have_prev_tui = false;
        prev_mask = 0xFF;
        prev_footer[0] = '\0';
        chips_drawn = false;
        scr_draw_title();
        scr_clear_below_title();
      }
      // Follow the product mode once the boot page is done.
      if (page != 0) {
        int want = s_mode_touch ? 2 : 1;
        if (want != page) {
          page = want;
          have_prev_status = false;
          have_prev_tui = false;
          prev_mask = 0xFF;
          scr_draw_title();
          scr_clear_below_title();
          out("[scr] display -> %s\n",
              page == 2 ? "Touch UI" : "relay status page");
        }
      }
      if (page == 0) {
        scr_line_t L[8];
        char pending[24];
        bool all = scr_build_boot_lines(L, pending, sizeof(pending));
        for (int i = 0; i < 8; i++) {
          if (!have_prev_boot || !scr_line_eq(&L[i], &prev_boot[i])) {
            if (have_prev_boot &&
                strcmp(prev_boot[i].value, "...") == 0 &&
                strcmp(L[i].value, "...") != 0) {
              out("[scr] boot: %s -> %s\n", L[i].label, L[i].value);
            }
            scr_draw_line(52 + i * 24, &L[i], L[i].wide ? 30 : 110);
            prev_boot[i] = L[i];
            // Breathe between bands: even if a single push ever
            // runs long again, app_main and the idle task get
            // the CPU back between bands (stage 5.1 fix).
            SCR_DELAY_MS(1);
          }
        }
        have_prev_boot = true;
        if (!chips_drawn) {
          scr_draw_chips();
          chips_drawn = true;
        }
        char footer[24];
        uint16_t fcol = SCR_C_GRAY;
        if (all) {
          snprintf(footer, sizeof(footer), "BOOT COMPLETE");
          fcol = SCR_C_GREEN;
        } else if (pending[0]) {
          snprintf(footer, sizeof(footer), "WAITING: %s", pending);
          fcol = SCR_C_YELLOW;
        } else {
          footer[0] = '\0';
        }
        if (strcmp(footer, prev_footer) != 0) {
          scr_band_fill(SCR_C_BLACK);
          if (footer[0]) scr_band_text(6, 2, footer, fcol);
          scr_push_band(296);
          snprintf(prev_footer, sizeof(prev_footer), "%s", footer);
        }
        if (all) {
          if (boot_done_ms == 0) {
            boot_done_ms = now;
          } else if (now - boot_done_ms >= 900) {
            page = s_mode_touch ? 2 : 1;
            have_prev_status = false;
            have_prev_tui = false;
            prev_mask = 0xFF;
            scr_draw_title();
            scr_clear_below_title();
            out("[scr] %s live\n",
                page == 2 ? "Touch UI (HOME)" : "relay status page");
          }
        }
      } else if (page == 1) {
        scr_line_t L[14];
        scr_build_status_lines(L);
        for (int i = 0; i < 14; i++) {
          if (!have_prev_status || !scr_line_eq(&L[i], &prev_status[i])) {
            // Stage 5.3: pitch 19 (was 21) - the compression
            // that makes room for the JOY / JBTN lines.
            scr_draw_line(24 + i * 19, &L[i], 50);
            prev_status[i] = L[i];
            SCR_DELAY_MS(1);   // breathe, as on the boot page
          }
        }
        have_prev_status = true;
        scr_view_t v;
        scr_snapshot(&v);
        uint8_t mask = scr_dot_mask(&v, now);
        if (mask != prev_mask) {
          scr_draw_dots(mask);
          prev_mask = mask;
        }
      } else {
        // Touch UI page (HOME / MENU / BUTTONS / SETTINGS /
        // TROUBLESHOOTING / ABOUT) + the DECK/NET/USB strip.
        tui_row_t rows[TUI_ROWS];
        touch_build_rows(rows);
        touch_draw_rows(rows, prev_tui, &have_prev_tui);
        scr_view_t v;
        scr_snapshot(&v);
        uint8_t mask = scr_dot_mask_usb(&v, now);
        if (mask != prev_mask) {
          scr_draw_dots_usb(mask);
          prev_mask = mask;
        }
      }
    }
    SCR_DELAY_MS(5);
  }
}

void app_main(void) {
  // The dual-console lock comes first: every app print from here
  // on goes through out(), including the Ethernet event handlers.
  s_out_lock = xSemaphoreCreateMutex();
  s_scr_lock = xSemaphoreCreateMutex();

  out("\nPTZ Deck Touch v1.0.0 - official Touch software (relay core stage 6.0 inside)\n");
  out("Boots in TOUCH mode: clean menu UI on the screen, control assignments + settings in NVS, web UI on port 80.\n");
  out("TROUBLESHOOTING mode is the stage-6 relay exactly: enter with 'relay', leave with 'touch' or a KEY0 double-tap.\n");
  out("All controls ship UNASSIGNED - 'assign' lists/sets them; the web Buttons page does the same.\n");
  out("Assigned controls emit 'EVT v=2 src=action ...'; unassigned controls keep raw 'EVT v=1' (Lite 3.7 reads v=1, ignores v=2).\n");
  out("Relay core: stage 4 controller (troubleshooting mode), stage 5 screen + 5.5 font fix, stage 6 EVT link.\n");
  out("Dual console: serial (UART0) and TCP port 2323 show the same lines. Web UI has NO accounts (LAN tool, v1.0.0).\n");
  out("No 'log' command, by design.\n");
  out("Board: ESP32-P4-Module-DEV-KIT (bench)\n");

  // Stage 6: NVS backs the persisted 'orient' setting. A
  // failure here only costs persistence - the default (touch)
  // still applies for the session.
  {
    esp_err_t nerr = nvs_flash_init();
    if (nerr == ESP_ERR_NVS_NO_FREE_PAGES ||
        nerr == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      nvs_flash_erase();
      nerr = nvs_flash_init();
    }
    if (nerr == ESP_OK) {
      link_load_orient();
      touch_load_settings();
    } else {
      out("[link] NVS init FAILED (%d) - orient stays at the session default (touch)\n",
          (int)nerr);
    }
  }

  // Stage 5: the bench screen comes up FIRST, before Ethernet
  // and USB, so its boot page can post each subsystem's line as
  // that subsystem actually reports in. A screen failure only
  // costs the display - everything else carries on.
  scr_init();
  if (s_scr.present) {
    // Pinned to CPU0 (where the panel IO was created) at
    // priority 1 - the same priority as the main task, so the
    // two timeslice and display work can never starve app_main's
    // bring-up the way the first 5.0 flash did at priority 3.
    xTaskCreatePinnedToCore(scr_task, "relay_scr", 8192, NULL, 1, NULL, 0);
  }

  // Serial command input on UART0. Installing the driver gives us
  // uart_read_bytes for RX; printf TX keeps working alongside
  // (this build deliberately does not touch the VFS/uart_vfs
  // layer). A failure here only costs the shell - listening
  // continues - so it is reported, not fatal.
  esp_err_t uerr = uart_driver_install(UART_NUM_0, 2048, 0, 0, NULL, 0);
  if (uerr != ESP_OK) {
    out("[relay] uart_driver_install failed: %d - command input unavailable, listening continues\n",
           (int)uerr);
  }

  // Stage 5.3: the TK21 joystick's ADC unit + KEY input. A
  // failure here only costs the joystick / pin-ADC features;
  // everything else carries on.
  joy_init();

  // Stage 2: Ethernet bring-up. Started before the USB host so a
  // GOT_IP line can print while the deck enumerates. A failure in
  // here only costs the network half; the serial shell and the
  // USB listener carry on regardless.
  relay_eth_start();

  // Touch v1.0.0: the web UI rides the same Ethernet. Started
  // after the netif so the first GOT_IP makes it reachable;
  // handlers read live state, so an early request before DHCP
  // completes simply cannot arrive.
  touch_web_start();

  usb_host_config_t cfg = {0};
  cfg.skip_phy_setup = false;
  cfg.intr_flags = ESP_INTR_FLAG_LEVEL1;
  // Listener 1.1: custom FIFO split for the host controller.
  // Build 1.0 enumerated the deck but claiming interface 0 failed:
  //   "HCD DWC: EP MPS (1024) exceeds supported limit (512)"
  // The deck's interrupt OUT endpoint declares a 1024-byte max packet,
  // and the default FIFO split only leaves 512 bytes for periodic OUT.
  // Claiming an interface allocates ALL of its endpoints, so the claim
  // died on the OUT endpoint even though this listener never sends.
  // Split below is the LARGE_PERIODIC_OUT layout (values in 4-byte
  // lines; P4 high-speed FIFO is 1024 lines total): RX 260 (1040 B,
  // covers the 512-byte IN reports), non-periodic TX 128 (512 B),
  // periodic TX 280 (1120 B, fits the 1024-byte OUT endpoint).
  // Field names verified against the espressif/usb component's
  // usb_host.h (usb_host_config_t::fifo_settings_custom), 2026-12-22.
  cfg.fifo_settings_custom.rx_fifo_lines = 260;
  cfg.fifo_settings_custom.nptx_fifo_lines = 128;
  cfg.fifo_settings_custom.ptx_fifo_lines = 280;
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 3, 3)
  // Build 3.4: fsls_only turned OFF. Turning it on made
  // usb_host_install fail with ESP_ERR_NOT_SUPPORTED:
  //   "HCD DWC: FS/LS-only host requires ESP-IDF with USB DWC HAL
  //    configuration support"
  // The framework build in use does not carry that HAL option, so
  // full-speed devices behind the board's hub chip (ports 2-4) stay
  // unreachable for now. High-speed host mode still talks to a
  // full-speed device plugged into the DIRECT port (jumper on HOST,
  // port 1) - that is the current test path. Revisit fsls_only once
  // the DWC HAL configuration gate is identified.
  cfg.fsls_only = false;
#endif

  esp_err_t err = usb_host_install(&cfg);
  if (err != ESP_OK) {
    s_scr.usb_state = 2;
    out("[usb] usb_host_install failed: %d\n", err);
    return;
  }
  s_scr.usb_state = 1;
  out("[usb] Host library installed. Waiting for a device...\n");
  out("[usb] Set the jumper to HOST and plug the device (deck or keyboard) into port 1 (the direct port).\n");

  xTaskCreate(daemon_task, "usb_daemon", 4096, NULL, 5, NULL);
  // 8192 here (3.4 used 4096): transfer callbacks run in this task's
  // context and now print full hex dumps of every report.
  xTaskCreate(client_task, "usb_client", 8192, NULL, 5, NULL);
  xTaskCreate(heartbeat_task, "usb_heartbeat", 3072, NULL, 3, NULL);
  // Relay additions: the CONNECT keep-alive and the command shell.
  xTaskCreate(keepalive_task, "relay_ka", 4096, NULL, 4, NULL);
  if (uerr == ESP_OK) {
    xTaskCreate(cmd_task, "relay_cmd", 4096, NULL, 4, NULL);
  }
  // Stage 2: the TCP console server (mirrors the serial shell).
  xTaskCreate(tcp_server_task, "relay_tcp", 8192, NULL, 4, NULL);
  // Stage 4: the autonomous controller's event queue + display
  // task. If the queue cannot be created the controller stays
  // off and the firmware is stage 3.1.
  s_ctl_queue = xQueueCreate(64, sizeof(ctl_event_t));
  if (s_ctl_queue) {
    xTaskCreate(ctl_task, "relay_ctl", 8192, NULL, 4, NULL);
  } else {
    s_ctl_on = false;
    out("[ctl] event queue creation FAILED - controller off\n");
  }
  s_scr.ctl_resolved = true;
  // Stage 5.3: the joystick sampler (feeds the screen, the
  // 'joy' command and 'joy watch') and the pinwatch sampler
  // (idles until 'pinwatch on'). Low priorities: neither may
  // ever delay the deck input path.
  xTaskCreate(joy_task, "relay_joy", 4096, NULL, 3, NULL);
  xTaskCreate(pin_task, "relay_pin", 4096, NULL, 2, NULL);
}
