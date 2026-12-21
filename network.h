#ifndef NETWORK_H
#define NETWORK_H

#include <inkview.h>
#include <stdio.h>
#include <string.h>

/* Быстрая неблокирующая проверка (для draw_header и update_clock) */
static inline int is_network_connected(void) {
  FILE *fp = fopen("/proc/net/route", "r");
  if (fp == NULL) {
    return 0;
  }

  char line[256];
  int connected = 0;

  if (fgets(line, sizeof(line), fp) != NULL) {
    while (fgets(line, sizeof(line), fp) != NULL) {
      char iface[32];
      char dest[16];
      char gateway[16];
      unsigned int flags = 0;

      if (sscanf(line, "%31s %15s %15s %x", iface, dest, gateway, &flags) ==
          4) {
        if (strcmp(dest, "00000000") == 0 && (flags & 0x1)) {
          connected = 1;
          break;
        }
      }
    }
  }

  fclose(fp);
  return connected;
}

/* 
 * Пробуждение спящего Wi-Fi (для принудительного обновления по кнопке).
 * Может вызвать системный диалог подключения!
 * Используйте только когда пользователь явно нажал кнопку обновления.
 */
static inline int ensure_network_connected(void) {
  if (is_network_connected()) {
    return 1;
  }

  /* Пытаемся поднять последнее известное Wi-Fi подключение */
  if (NetConnect2(NULL, 0) == 0) {
    return is_network_connected();
  }

  return 0;
}

#endif // NETWORK_H