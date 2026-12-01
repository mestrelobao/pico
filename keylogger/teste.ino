
/*
 * MORSE CODE LEARNING
 * USB Keyboard Host + HID Passthrough Test
 *
 * Based on Adafruit TinyUSB Host HID Remap Example
 * Original Adafruit MIT license and copyright notice
 * should be retained when redistributing the original example.
 */

#include <Arduino.h>
#include "usbh_helper.h"

// ==========================================
// USB HID DEVICE
// ==========================================

uint8_t const desc_hid_report[] = {
  TUD_HID_REPORT_DESC_KEYBOARD()
};

Adafruit_USBD_HID usb_hid(
  desc_hid_report,
  sizeof(desc_hid_report),
  HID_ITF_PROTOCOL_KEYBOARD,
  2,
  false
);

// ==========================================
// SETUP - CORE 0
// ==========================================

void setup() {

  Serial.begin(115200);

  // Initialize USB HID device
  usb_hid.begin();

  Serial.println();
  Serial.println("MORSE CODE LEARNING");
  Serial.println("USB Keyboard Test");
  Serial.println("System ready.");
}

// ==========================================
// LOOP - CORE 0
// ==========================================

void loop() {

  // USB HID forwarding is handled by callbacks.
  // No LittleFS or keyboard logger in this test.

}

// ==========================================
// CORE 1 - USB HOST
// ==========================================

void setup1() {

  rp2040_configure_pio_usb();

  USBHost.begin(1);
}

void loop1() {

  USBHost.task();
}

// ==========================================
// USB HOST CALLBACKS
// ==========================================

extern "C" {

void tuh_hid_mount_cb(
  uint8_t dev_addr,
  uint8_t instance,
  uint8_t const *desc_report,
  uint16_t desc_len
) {

  (void) desc_report;
  (void) desc_len;

  uint16_t vid, pid;

  tuh_vid_pid_get(dev_addr, &vid, &pid);

  Serial.printf(
    "HID mounted: VID=%04x PID=%04x\n",
    vid, pid
  );

  uint8_t protocol =
    tuh_hid_interface_protocol(dev_addr, instance);

  if (protocol == HID_ITF_PROTOCOL_KEYBOARD) {

    Serial.println("USB Keyboard detected!");

    tuh_hid_receive_report(dev_addr, instance);
  }
}

void tuh_hid_umount_cb(
  uint8_t dev_addr,
  uint8_t instance
) {

  (void) dev_addr;
  (void) instance;

  Serial.println("Keyboard disconnected");
}

void tuh_hid_report_received_cb(
  uint8_t dev_addr,
  uint8_t instance,
  uint8_t const *report,
  uint16_t len
) {

  if (len == 8) {

    hid_keyboard_report_t original_report;

    memcpy(
      &original_report,
      report,
      sizeof(original_report)
    );

    // Forward original keyboard report to computer

    while (!usb_hid.ready()) {
      yield();
    }

    usb_hid.sendReport(
      0,
      &original_report,
      sizeof(original_report)
    );
  }

  // Request next keyboard report

  if (!tuh_hid_receive_report(dev_addr, instance)) {

    Serial.println("Error receiving keyboard report");
  }
}

}
