#include "weather.h"
#include "network.h"
#include "i18n.h"

#include <errno.h>
#include <json-c/json.h>
#include <math.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define WEATHER_CACHE_PATH "/mnt/ext1/system/config/inkm-weather.json"
#define WEATHER_TMP_PATH "/tmp/inkm-weather-resp.json"

typedef struct {
  int x;
  int y;
  int width;
  int height;
  ifont *temp_font;
  ifont *meta_font;
  ifont *footer_font;
  int foreground_color;
  int background_color;
  int configured;
} WeatherView;

typedef struct {
  double temp_c;
  double feels_like_c;
  double temp_min_c;
  double temp_max_c;
  double wind_kmh;
  int weather_code;
  int valid;
  time_t updated_at;
} WeatherData;

static WeatherView view = {0};
static WeatherData weather_data = {0};

static double weather_lat = 0.0;
static double weather_lon = 0.0;
static char weather_timezone[64] = "";
static char weather_city[128] = "";
static int weather_refresh_seconds = 30 * 60;
static int weather_configured = 0;

static int foreground = 0;
static int weather_failed = 0;
static pid_t weather_pid = -1;
static int weather_refresh_icon_x = 0;

static void weather_tick(void);

static const char *weather_code_text(int code) {
  switch (code) {
  case 0:   return tr(STR_WEATHER_CLEAR);
  case 1:   return tr(STR_WEATHER_PARTLY_CLOUDY);
  case 2:   return tr(STR_WEATHER_VARIABLE_CLOUDS);
  case 3:   return tr(STR_WEATHER_OVERCAST);
  case 45:
  case 48:  return tr(STR_WEATHER_FOG);
  case 51:
  case 53:
  case 55:  return tr(STR_WEATHER_DRIZZLE);
  case 56:
  case 57:  return tr(STR_WEATHER_ICE_DRIZZLE);
  case 61:
  case 63:
  case 65:  return tr(STR_WEATHER_RAIN);
  case 66:
  case 67:  return tr(STR_WEATHER_ICE_RAIN);
  case 71:
  case 73:
  case 75:
  case 77:  return tr(STR_WEATHER_SNOW);
  case 80:
  case 81:
  case 82:  return tr(STR_WEATHER_SHOWER);
  case 85:
  case 86:  return tr(STR_WEATHER_SNOWFALL);
  case 95:
  case 96:
  case 99:  return tr(STR_WEATHER_THUNDERSTORM);
  default:  return tr(STR_WEATHER_DEFAULT);
  }
}
// Словарь популярных городов: английское название -> переводы
typedef struct {
  const char *en;
  const char *ru;
  const char *be;
  const char *uk;
  const char *pl;
  const char *de;
  const char *fr;
  const char *es;
  const char *it;
  const char *nl;
  const char *tr;
  const char *zh;
} CityTranslation;

static const CityTranslation city_dict[] = {
  // Беларусь
  {"Minsk", "Минск", "Мінск", "Мінськ", "Mińsk", "Minsk", "Minsk", "Minsk", "Minsk", "Minsk", "Minsk", "明斯克"},
  {"Homyel'", "Гомель", "Гомель", "Гомель", "Homel", "Homel", "Homiel", "Gómel", "Gomel'", "Gomel", "Gomel", "戈梅利"},
  {"Gomel", "Гомель", "Гомель", "Гомель", "Homel", "Homel", "Homiel", "Gómel", "Gomel'", "Gomel", "Gomel", "戈梅利"},
  {"Brest", "Брест", "Брэст", "Берестя", "Brześć", "Brest", "Brest", "Brest", "Brest", "Brest", "Brest", "布列斯特"},
  {"Hrodna", "Гродно", "Гродна", "Гродно", "Grodno", "Hrodna", "Hrodna", "Grodno", "Grodno", "Grodno", "Grodno", "格罗德诺"},
  {"Grodno", "Гродно", "Гродна", "Гродно", "Grodno", "Hrodna", "Hrodna", "Grodno", "Grodno", "Grodno", "Grodno", "格罗德诺"},
  {"Vitebsk", "Витебск", "Віцебск", "Вітебськ", "Witebsk", "Wizebsk", "Vitebsk", "Vítebsk", "Vitebsk", "Vitebsk", "Vitebsk", "维捷布斯克"},
  {"Mahilyow", "Могилёв", "Магілёў", "Могильов", "Mohylew", "Mogiljow", "Mahiliow", "Moguiliov", "Mogilev", "Mogilev", "Mogilev", "莫吉廖夫"},
  {"Mogilev", "Могилёв", "Магілёў", "Могильов", "Mohylew", "Mogiljow", "Mahiliow", "Moguiliov", "Mogilev", "Mogilev", "Mogilev", "莫吉廖夫"},
  // Россия
  {"Moscow", "Москва", "Масква", "Москва", "Moskwa", "Moskau", "Moscou", "Moscú", "Mosca", "Moskou", "Moskova", "莫斯科"},
  {"Saint Petersburg", "Санкт-Петербург", "Санкт-Пецярбург", "Санкт-Петербург", "Petersburg", "Sankt Petersburg", "Saint-Pétersbourg", "San Petersburgo", "San Pietroburgo", "Sint-Petersburg", "Saint Petersburg", "圣彼得堡"},
  // Украина
  {"Kyiv", "Киев", "Кіеў", "Київ", "Kijów", "Kiew", "Kiev", "Kiev", "Kiev", "Kiev", "Kiev", "基辅"},
  {"Kiev", "Киев", "Кіеў", "Київ", "Kijów", "Kiew", "Kiev", "Kiev", "Kiev", "Kiev", "Kiev", "基辅"},
  // Польша
  {"Warsaw", "Варшава", "Варшава", "Варшава", "Warszawa", "Warschau", "Varsovie", "Varsovia", "Varsavia", "Warschau", "Varşova", "华沙"},
  // Германия
  {"Berlin", "Берлин", "Берлін", "Берлін", "Berlin", "Berlin", "Berlin", "Berlín", "Berlino", "Berlijn", "Berlin", "柏林"},
  // Франция
  {"Paris", "Париж", "Парыж", "Париж", "Paryż", "Paris", "Paris", "París", "Parigi", "Parijs", "Paris", "巴黎"},
  // Конец маркера
  {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL}
};

static const char *translate_city(const char *city) {
  if (city == NULL || city[0] == '\0') {
    return city;
  }
  
  // Определяем текущий язык
  const char *today = tr(STR_TODAY);
  const char *lang = "en";
  if (strcmp(today, "Сегодня") == 0) lang = "ru";
  else if (strcmp(today, "Сёння") == 0) lang = "be";
  else if (strcmp(today, "Сьогодні") == 0) lang = "uk";
  else if (strcmp(today, "Dzisiaj") == 0) lang = "pl";
  else if (strcmp(today, "Heute") == 0) lang = "de";
  else if (strcmp(today, "Aujourd'hui") == 0) lang = "fr";
  else if (strcmp(today, "Hoy") == 0) lang = "es";
  else if (strcmp(today, "Oggi") == 0) lang = "it";
  else if (strcmp(today, "Vandaag") == 0) lang = "nl";
  else if (strcmp(today, "Bugün") == 0) lang = "tr";
  else if (strcmp(today, "今天") == 0) lang = "zh";
  
  // Ищем город в словаре
  for (const CityTranslation *t = city_dict; t->en != NULL; t++) {
    if (strcmp(city, t->en) == 0) {
      // Возвращаем перевод для текущего языка
      if (strcmp(lang, "ru") == 0) return t->ru;
      if (strcmp(lang, "be") == 0) return t->be;
      if (strcmp(lang, "uk") == 0) return t->uk;
      if (strcmp(lang, "pl") == 0) return t->pl;
      if (strcmp(lang, "de") == 0) return t->de;
      if (strcmp(lang, "fr") == 0) return t->fr;
      if (strcmp(lang, "es") == 0) return t->es;
      if (strcmp(lang, "it") == 0) return t->it;
      if (strcmp(lang, "nl") == 0) return t->nl;
      if (strcmp(lang, "tr") == 0) return t->tr;
      if (strcmp(lang, "zh") == 0) return t->zh;
      return t->en;
    }
  }
  
  // Город не найден в словаре — возвращаем как есть
  return city;
}

static void weather_close_file(void) { unlink(WEATHER_TMP_PATH); }

static void weather_cache_save(void) {
  if (!weather_data.valid) {
    return;
  }

  struct json_object *root = json_object_new_object();
  if (root == NULL) {
    return;
  }

  json_object_object_add(root, "lat", json_object_new_double(weather_lat));
  json_object_object_add(root, "lon", json_object_new_double(weather_lon));
  json_object_object_add(root, "temp_c",
                         json_object_new_double(weather_data.temp_c));
  json_object_object_add(root, "feels_like_c",
                         json_object_new_double(weather_data.feels_like_c));
  json_object_object_add(root, "temp_min_c",
                         json_object_new_double(weather_data.temp_min_c));
  json_object_object_add(root, "temp_max_c",
                         json_object_new_double(weather_data.temp_max_c));
  json_object_object_add(root, "wind_kmh",
                         json_object_new_double(weather_data.wind_kmh));
  json_object_object_add(root, "weather_code",
                         json_object_new_int(weather_data.weather_code));
  json_object_object_add(
      root, "updated_at",
      json_object_new_int64((int64_t)weather_data.updated_at));

  const char *text = json_object_to_json_string(root);
  if (text != NULL) {
    FILE *fp = fopen(WEATHER_CACHE_PATH, "wb");
    if (fp != NULL) {
      fwrite(text, 1, strlen(text), fp);
      fclose(fp);
    }
  }

  json_object_put(root);
}

static void weather_cache_load(void) {
  FILE *fp = fopen(WEATHER_CACHE_PATH, "rb");
  if (fp == NULL) {
    return;
  }

  char buf[4096];
  const size_t n = fread(buf, 1, sizeof(buf) - 1, fp);
  fclose(fp);
  if (n == 0) {
    return;
  }
  buf[n] = '\0';

  struct json_object *root = json_tokener_parse(buf);
  if (root == NULL) {
    return;
  }

  struct json_object *j_lat = NULL, *j_lon = NULL;
  struct json_object *j_temp = NULL, *j_feels = NULL;
  struct json_object *j_min = NULL, *j_max = NULL;
  struct json_object *j_wind = NULL, *j_code = NULL, *j_upd = NULL;

  if (json_object_object_get_ex(root, "lat", &j_lat) &&
      json_object_object_get_ex(root, "lon", &j_lon) &&
      json_object_object_get_ex(root, "temp_c", &j_temp) &&
      json_object_object_get_ex(root, "feels_like_c", &j_feels) &&
      json_object_object_get_ex(root, "temp_min_c", &j_min) &&
      json_object_object_get_ex(root, "temp_max_c", &j_max) &&
      json_object_object_get_ex(root, "wind_kmh", &j_wind) &&
      json_object_object_get_ex(root, "weather_code", &j_code) &&
      json_object_object_get_ex(root, "updated_at", &j_upd)) {
    const double lat = json_object_get_double(j_lat);
    const double lon = json_object_get_double(j_lon);
    if (fabs(lat - weather_lat) < 0.01 && fabs(lon - weather_lon) < 0.01) {
      weather_data.temp_c = json_object_get_double(j_temp);
      weather_data.feels_like_c = json_object_get_double(j_feels);
      weather_data.temp_min_c = json_object_get_double(j_min);
      weather_data.temp_max_c = json_object_get_double(j_max);
      weather_data.wind_kmh = json_object_get_double(j_wind);
      weather_data.weather_code = json_object_get_int(j_code);
      weather_data.updated_at = (time_t)json_object_get_int64(j_upd);
      weather_data.valid = 1;
    }
  }

  json_object_put(root);
}

static int weather_read_result(void) {
  FILE *fp = fopen(WEATHER_TMP_PATH, "rb");
  if (fp == NULL) {
    return 0;
  }

  fseek(fp, 0, SEEK_END);
  const long fsize = ftell(fp);
  fseek(fp, 0, SEEK_SET);
  if (fsize <= 0 || fsize > 65536) {
    fclose(fp);
    return 0;
  }

  char *buf = (char *)malloc((size_t)fsize + 1);
  if (buf == NULL) {
    fclose(fp);
    return 0;
  }

  const size_t n = fread(buf, 1, (size_t)fsize, fp);
  buf[n] = '\0';
  fclose(fp);

  struct json_object *root = json_tokener_parse(buf);
  free(buf);
  if (root == NULL) {
    return 0;
  }

  int ok = 0;
  struct json_object *current = NULL;
  struct json_object *daily = NULL;

  if (json_object_object_get_ex(root, "current", &current)) {
    struct json_object *j_temp = NULL, *j_feels = NULL;
    struct json_object *j_wind = NULL, *j_code = NULL;

    if (json_object_object_get_ex(current, "temperature_2m", &j_temp) &&
        json_object_object_get_ex(current, "apparent_temperature", &j_feels) &&
        json_object_object_get_ex(current, "wind_speed_10m", &j_wind) &&
        json_object_object_get_ex(current, "weather_code", &j_code)) {
      weather_data.temp_c = json_object_get_double(j_temp);
      weather_data.feels_like_c = json_object_get_double(j_feels);
      weather_data.wind_kmh = json_object_get_double(j_wind);
      weather_data.weather_code = json_object_get_int(j_code);
      weather_data.temp_min_c = weather_data.temp_c;
      weather_data.temp_max_c = weather_data.temp_c;

      if (json_object_object_get_ex(root, "daily", &daily)) {
        struct json_object *j_mins = NULL, *j_maxs = NULL;
        if (json_object_object_get_ex(daily, "temperature_2m_min", &j_mins) &&
            json_object_is_type(j_mins, json_type_array) &&
            json_object_array_length(j_mins) > 0) {
          weather_data.temp_min_c =
              json_object_get_double(json_object_array_get_idx(j_mins, 0));
        }
        if (json_object_object_get_ex(daily, "temperature_2m_max", &j_maxs) &&
            json_object_is_type(j_maxs, json_type_array) &&
            json_object_array_length(j_maxs) > 0) {
          weather_data.temp_max_c =
              json_object_get_double(json_object_array_get_idx(j_maxs, 0));
        }
      }

      weather_data.updated_at = time(NULL);
      weather_data.valid = 1;
      weather_cache_save();
      ok = 1;
    }
  }

  json_object_put(root);
  return ok;
}

static void weather_redraw(void) {
  if (!foreground || !view.configured) {
    return;
  }
  FillArea(view.x, view.y, view.width, view.height, view.background_color);
  weather_draw();
  PartialUpdate(view.x, view.y, view.width, view.height);
}

static void weather_start_request(void) {
  if (!weather_configured || weather_pid > 0) {
    return;
  }
  if (!is_network_connected()) {
    return;
  }

  char url[512];
  snprintf(
      url, sizeof(url),
      "https://api.open-meteo.com/v1/forecast"
      "?latitude=%.4f&longitude=%.4f"
      "&current=temperature_2m,apparent_temperature,weather_code,wind_speed_10m"
      "&daily=temperature_2m_max,temperature_2m_min"
      "&forecast_days=1&timezone=%s",
      weather_lat, weather_lon, weather_timezone);

  const pid_t pid = fork();
  if (pid == 0) {
    execl("/usr/bin/curl", "curl", "--fail", "--silent", "--connect-timeout",
          "8", "--max-time", "20", "--output", WEATHER_TMP_PATH, url,
          (char *)NULL);
    _exit(127);
  } else if (pid > 0) {
    weather_pid = pid;
    SetHardTimer("weather-poll", weather_tick, 500);
  }
}

static void weather_tick(void) {
  ClearTimer(weather_tick);

  if (weather_pid <= 0) {
    return;
  }

  int status = 0;
  const pid_t result = waitpid(weather_pid, &status, WNOHANG);

  if (result == 0 || (result < 0 && errno == EINTR)) {
    SetHardTimer("weather-poll", weather_tick, 500);
    return;
  }

  int success = 0;
  if (result < 0) {
    perror("Weather: waitpid");
  } else if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
    success = weather_read_result();
  } else if (WIFEXITED(status)) {
    fprintf(stderr, "Weather: curl exited with code %d\n", WEXITSTATUS(status));
  } else if (WIFSIGNALED(status)) {
    fprintf(stderr, "Weather: curl terminated by signal %d\n",
            WTERMSIG(status));
  }

  weather_pid = -1;
  weather_close_file();
  weather_failed = !success;
  weather_redraw();
}

int weather_configure(double latitude, double longitude, const char *timezone,
                      const char *city, int refresh_minutes) {
  if (!isfinite(latitude) || latitude < -90.0 || latitude > 90.0 ||
      !isfinite(longitude) || longitude < -180.0 || longitude > 180.0 ||
      timezone == NULL || timezone[0] == '\0' || city == NULL ||
      city[0] == '\0' ||
      (refresh_minutes != 0 && refresh_minutes != 15 && refresh_minutes != 30 &&
       refresh_minutes != 60 && refresh_minutes != 120)) {
    fprintf(stderr, "Weather: invalid configuration\n");
    return 0;
  }

  const int location_changed = !weather_configured ||
                               fabs(weather_lat - latitude) >= 0.01 ||
                               fabs(weather_lon - longitude) >= 0.01;

  weather_lat = latitude;
  weather_lon = longitude;
  snprintf(weather_timezone, sizeof(weather_timezone), "%s", timezone);
  snprintf(weather_city, sizeof(weather_city), "%s", city);
  weather_refresh_seconds = refresh_minutes * 60;
  weather_configured = 1;

  if (location_changed) {
    memset(&weather_data, 0, sizeof(weather_data));
    weather_cache_load();
  }

  return 1;
}

void weather_set_view(int x, int y, int width, int height, ifont *temp_font,
                      ifont *meta_font, ifont *footer_font,
                      int foreground_color, int background_color) {
  view.x = x;
  view.y = y;
  view.width = width;
  view.height = height;
  view.temp_font = temp_font;
  view.meta_font = meta_font;
  view.footer_font = footer_font;
  view.foreground_color = foreground_color;
  view.background_color = background_color;
  view.configured = 1;
  weather_refresh_icon_x = x + width - 36;
}

void weather_set_active(int active) {
  if (active && !weather_configured) {
    fprintf(stderr, "Weather: location has not been configured\n");
    return;
  }
  foreground = active;
  if (active && weather_pid > 0) {
    weather_tick();
  } else if (!active && weather_pid <= 0) {
    ClearTimer(weather_tick);
  }
}

void weather_refresh(void) { weather_start_request(); }

int weather_handle_tap(int x, int y) {
  const int center_y = view.y + 160;

  if (x < weather_refresh_icon_x - 32 || x >= weather_refresh_icon_x + 32 ||
      y < center_y - 32 || y >= center_y + 32) {
    return 0;
  }

  return 1;
}

void weather_draw(void) {
  if (!view.configured) {
    return;
  }

  if (!weather_data.valid) {
    if (view.meta_font != NULL) {
      SetFont(view.meta_font, view.foreground_color);
      DrawTextRect(view.x, view.y, view.width, view.height,
                   weather_failed ? "Ошибка загрузки погоды"
                                  : "Загрузка погоды...",
                   ALIGN_CENTER | VALIGN_MIDDLE);
    }
    return;
  }

  /* Город */
  if (view.meta_font != NULL) {
    SetFont(view.meta_font, view.foreground_color);
    DrawTextRect(view.x, view.y, view.width, 40,
                 translate_city(weather_city), ALIGN_LEFT | VALIGN_MIDDLE);
  }

  /* Температура */
  char temp_buf[32];
  snprintf(temp_buf, sizeof(temp_buf), "%.0f°", weather_data.temp_c);
  if (view.temp_font != NULL) {
    SetFont(view.temp_font, view.foreground_color);
    DrawTextRect(view.x, view.y + 42, 240, 100, temp_buf,
                 ALIGN_LEFT | VALIGN_MIDDLE);
  }

    /* Описание и «ощущается как» (выровнено по правому краю) */
  if (view.meta_font != NULL) {
    char feels_buf[96];
    snprintf(feels_buf, sizeof(feels_buf), "Ощущается как %.0f°  •  Ветер %.0f км/ч",
             weather_data.feels_like_c, weather_data.wind_kmh);

    SetFont(view.meta_font, view.foreground_color);
    
    // Вычисляем правый край виджета для выравнивания
    const int right_edge = view.x + view.width;

    DrawTextRect(right_edge - view.width, view.y + 48, view.width, 44,
                 weather_code_text(weather_data.weather_code),
                 ALIGN_RIGHT | VALIGN_MIDDLE);
                 
    DrawTextRect(right_edge - view.width, view.y + 96, view.width, 44,
                 feels_buf, ALIGN_RIGHT | VALIGN_MIDDLE);
  }

  /* Диапазон мин/макс за день (выровнено по правому краю) */
  if (view.footer_font != NULL) {
    char range_buf[96];
    snprintf(range_buf, sizeof(range_buf), "Сегодня: от %.0f° до %.0f°",
             weather_data.temp_min_c, weather_data.temp_max_c);
    SetFont(view.footer_font, view.foreground_color);
    
    const int right_edge = view.x + view.width;
    DrawTextRect(right_edge - view.width, view.y + 150, view.width, 40,
                 range_buf, ALIGN_RIGHT | VALIGN_MIDDLE);
  }
}

void weather_shutdown(void) {
  ClearTimer(weather_tick);
  foreground = 0;
  if (weather_pid > 0) {
    kill(weather_pid, SIGKILL);
    while (waitpid(weather_pid, NULL, 0) < 0 && errno == EINTR) {
    }
    weather_pid = -1;
  }
  weather_close_file();
}

int weather_has_cached_data(void) {
  return weather_data.valid;
}

time_t weather_get_last_update_time(void) {
  return weather_data.valid ? weather_data.updated_at : 0;
}