// Zajedničke definicije: verzija, pinovi, logovanje.
#pragma once
#include <Arduino.h>

#include "board.h"  // pinovi i osobine izabrane ploče

#define FW_VERSION "3.1.0"
extern const char FW_BUILD[];  // vreme builda (src/build_info.cpp)
extern const char FW_TAG[];    // "MCFW-TAG:<čip>;" — oznaka ploče za proveru pri OTA

// broj MAX7219 modula je u cfg.modules (MODULES_MIN..MODULES_MAX); 4 x 8x8 = 8x32
constexpr uint8_t MODULES_MIN = 3;  // 24 kolone: HH:MM uskim fontom; sekunde se tada izostavljaju
constexpr uint8_t MODULES_MAX = 16;

// Logovanje na serijski port; format ide u flash (PSTR)
#define LOG(fmt, ...) Serial.printf_P(PSTR("[%7lu] " fmt "\n"), (unsigned long)(millis() / 1000UL), ##__VA_ARGS__)

// Dužina n skraćena tako da se ne završava nepotpunim UTF-8 znakom
inline size_t utf8Trim(const char* s, size_t n) {
  size_t i = n;
  while (i > 0 && ((uint8_t)s[i - 1] & 0xC0) == 0x80) i--;  // nastavni bajtovi 10xxxxxx
  if (i == 0) return n;
  uint8_t lead = (uint8_t)s[i - 1];
  if (lead < 0x80) return n;  // poslednji je ASCII
  size_t need = lead >= 0xF0 ? 4 : lead >= 0xE0 ? 3 : 2;
  return (n - (i - 1) >= need) ? n : i - 1;
}

// Bezbedno kopiranje C stringa (uvek terminira, skraćuje, ne seče UTF-8 znak)
inline void strlcpySafe(char* dst, const char* src, size_t size) {
  if (!size) return;
  if (!src) src = "";
  size_t n = strnlen(src, size - 1);
  // skraćen tekst ne sme da se završi polovinom UTF-8 znaka (ćirilica ima 2 bajta po slovu)
  if (src[n]) n = utf8Trim(src, n);
  memcpy(dst, src, n);
  dst[n] = '\0';
}

// Proteklo vreme otporno na prelivanje millis()
inline bool elapsed(uint32_t since, uint32_t ms) { return (uint32_t)(millis() - since) >= ms; }
