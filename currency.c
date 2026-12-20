#include "currency.h"
#include "network.h"

#include <errno.h>
#include <json-c/json.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define CURRENCY_API_URL "https://open.er-api.com/v6/latest/BYN"
#define CURRENCY_TMP_FILE "/tmp/inkm_currency.json"

static CurrencyRates cached_rates = {0.0, 0.0, 0.0, 0};
static time_t last_loaded_mtime = 0;
static pid_t currency_pid = -1;
static CurrencyUpdatedCallback updated_cb = NULL;

static void parse_currency_file(void) {
  struct stat st;
  if (stat(CURRENCY_TMP_FILE, &st) != 0) {
    return;
  }
  if (st.st_mtime == last_loaded_mtime && cached_rates.valid) {
    return;
  }

  FILE *fp = fopen(CURRENCY_TMP_FILE, "rb");
  if (!fp)
    return;

  fseek(fp, 0, SEEK_END);
  long fsize = ftell(fp);
  fseek(fp, 0, SEEK_SET);
  if (fsize <= 0 || fsize > 65536) {
    fclose(fp);
    return;
  }

  char *buf = (char *)malloc((size_t)fsize + 1);
  if (!buf) {
    fclose(fp);
    return;
  }
  size_t read_bytes = fread(buf, 1, (size_t)fsize, fp);
  buf[read_bytes] = '\0';
  fclose(fp);

  struct json_object *root = json_tokener_parse(buf);
  free(buf);
  if (!root)
    return;

  struct json_object *rates = NULL;
  if (json_object_object_get_ex(root, "rates", &rates)) {
    struct json_object *j_usd = NULL, *j_eur = NULL, *j_rub = NULL;
    double usd = 0.0, eur = 0.0, rub = 0.0;

    if (json_object_object_get_ex(rates, "USD", &j_usd)) {
      usd = json_object_get_double(j_usd);
    }
    if (json_object_object_get_ex(rates, "EUR", &j_eur)) {
      eur = json_object_get_double(j_eur);
    }
    if (json_object_object_get_ex(rates, "RUB", &j_rub)) {
      rub = json_object_get_double(j_rub);
    }

    if (usd > 0.0 && eur > 0.0 && rub > 0.0) {
      cached_rates.usd_to_byn = 1.0 / usd;
      cached_rates.eur_to_byn = 1.0 / eur;
      cached_rates.rub1000_to_byn = 1000.0 / rub;
      cached_rates.valid = 1;
      last_loaded_mtime = st.st_mtime;
    }
  }

  json_object_put(root);
}

static void currency_poll(void) {
  ClearTimer(currency_poll);
  if (currency_pid <= 0) {
    return;
  }

  int status = 0;
  pid_t res = waitpid(currency_pid, &status, WNOHANG);
  if (res == 0 || (res < 0 && errno == EINTR)) {
    SetHardTimer("currency-poll", currency_poll, 500);
    return;
  }

  currency_pid = -1;
  if (res > 0 && WIFEXITED(status) && WEXITSTATUS(status) == 0) {
    rename(CURRENCY_TMP_FILE ".part", CURRENCY_TMP_FILE);
    parse_currency_file();
    if (cached_rates.valid && updated_cb != NULL) {
      updated_cb();
    }
  } else {
    unlink(CURRENCY_TMP_FILE ".part");
  }
}

void currency_set_callback(CurrencyUpdatedCallback cb) { updated_cb = cb; }

void currency_update(void) {
  if (!is_network_connected() || currency_pid > 0) {
    return;
  }

  pid_t pid = fork();
  if (pid == 0) {
    execl("/usr/bin/curl", "curl", "--fail", "--silent", "--connect-timeout",
          "5", "--max-time", "15", "--output", CURRENCY_TMP_FILE ".part",
          CURRENCY_API_URL, (char *)NULL);
    _exit(127);
  } else if (pid > 0) {
    currency_pid = pid;
    SetHardTimer("currency-poll", currency_poll, 500);
  }
}

void currency_shutdown(void) {
  ClearTimer(currency_poll);
  updated_cb = NULL;
  if (currency_pid > 0) {
    kill(currency_pid, SIGKILL);
    while (waitpid(currency_pid, NULL, 0) < 0 && errno == EINTR) {
    }
    currency_pid = -1;
  }
}

int currency_get_rates(CurrencyRates *out) {
  parse_currency_file();
  if (!cached_rates.valid) {
    return 0;
  }
  if (out) {
    *out = cached_rates;
  }
  return 1;
}

void currency_draw(int x, int y, int w, ifont *font, int foreground_color) {
  CurrencyRates r;
  if (!currency_get_rates(&r) || font == NULL) {
    return;
  }

  char line[128];
  snprintf(line, sizeof(line), "USD: %.2f  |  EUR: %.2f  |  1000 RUB: %.2f BYN",
           r.usd_to_byn, r.eur_to_byn, r.rub1000_to_byn);

  SetFont(font, foreground_color);
  DrawTextRect(x, y, w, 42, line, ALIGN_LEFT | VALIGN_MIDDLE);
}