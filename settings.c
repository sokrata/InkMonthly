#include "settings.h"
#include "geocoding.h"
#include "i18n.h"
#include "network.h"
#include <stdio.h>
#include <string.h>

enum {
  SETTINGS_MARGIN = 40,
  SETTINGS_GAP = 24,
  SETTINGS_BOTTOM_OFFSET = 200,
  SETTINGS_BUTTON_HEIGHT = 90,
  CITY_Y = 230,
  CITY_HEIGHT = 90,
  SEARCH_Y = 340,
  SEARCH_HEIGHT = 80,
  INTERVAL_TITLE_Y = 435,
  INTERVAL_Y = 505,
  INTERVAL_HEIGHT = 80,
  
  // Выбор языка
  LANGUAGE_TITLE_Y = 600,
  LANGUAGE_ROW1_Y = 655,
  LANGUAGE_ROW2_Y = 725,
  LANGUAGE_BTN_HEIGHT = 60,

  MESSAGE_Y = 800,
  RESULTS_Y = 860,
  RESULT_HEIGHT = 105
};

static const struct {
  const char *code;
  const char *label;
} language_options[] = {
  {"ru", "RU"}, {"be", "BE"}, {"uk", "UK"}, {"pl", "PL"}, {"de", "DE"}, {"fr", "FR"},
  {"es", "ES"}, {"it", "IT"}, {"nl", "NL"}, {"tr", "TR"}, {"zh", "ZH"}, {"auto", "AUTO"}
};
#define LANGUAGE_OPTIONS_COUNT 12
#define LANGUAGE_COLS 6

static const int refresh_options[] = {0, 15, 30, 60, 120};
#define REFRESH_OPTIONS_COUNT 5

static WeatherSettings draft;
static char city_input[sizeof(draft.city)];
static ifont *settings_font;
static ifont *settings_bold_font;
static int settings_foreground;
static int settings_background;
static int screen_open;
static int screen_active;
static int keyboard_open;
static int search_busy;
static int search_by_ip;
static GeoPlace results[GEOCODING_MAX_RESULTS];
static int result_count;
static int selected_result = -1;
static char search_message[160];

static int interval_width(void) {
  return (ScreenWidth() - 2 * SETTINGS_MARGIN -
          (REFRESH_OPTIONS_COUNT - 1) * SETTINGS_GAP) /
         REFRESH_OPTIONS_COUNT;
}

static void redraw_settings(void) {
  if (screen_open && screen_active && !keyboard_open && settings_font != NULL) {
    settings_draw(settings_font, settings_foreground, settings_background);
  }
}

static void search_error(const char *message) {
  fprintf(stderr, "Settings search: %s\n", message);
  search_busy = 0;
  snprintf(search_message, sizeof(search_message), "%s", message);
  redraw_settings();
}

static void search_completed(const GeoPlace *places, int count,
                             const char *error) {
  if (!screen_open) {
    return;
  }
  if (error != NULL) {
    fprintf(stderr, "Settings search: %s\n", error);
    search_error(tr(STR_SEARCH_FAILED));
    return;
  }
  search_busy = 0;
  if (search_by_ip && count == 1) {
    const GeoPlace *place = &places[0];

    memcpy(draft.city, place->city, sizeof(draft.city));
    memcpy(draft.region, place->region, sizeof(draft.region));
    memcpy(draft.country, place->country, sizeof(draft.country));
    memcpy(draft.timezone, place->timezone, sizeof(draft.timezone));
    draft.latitude = place->latitude;
    draft.longitude = place->longitude;
    draft.location_selected = 1;

    result_count = 0;
    selected_result = -1;

    snprintf(search_message, sizeof(search_message), "%s: %.60s, %.60s",
             tr(STR_IP_LOCATION), draft.city, draft.country);
    redraw_settings();
    return;
  }

  result_count = count;
  for (int i = 0; i < count; ++i) {
    results[i] = places[i];
  }
  snprintf(
      search_message, sizeof(search_message), "%s",
      count ? (search_by_ip ? tr(STR_SELECT_IP_LOCATION) : tr(STR_SELECT_CITY))
            : tr(STR_NOTHING_FOUND));
  redraw_settings();
}

static void start_search(int by_ip) {
  if (search_busy) {
    return;
  }
  if (!by_ip && (draft.city[0] == '\0' ||
                 strspn(draft.city, " \t\r\n") == strlen(draft.city))) {
    search_error(tr(STR_ENTER_CITY));
    return;
  }
  if (!is_network_connected()) {
    search_error(tr(STR_NETWORK_ERROR));
    return;
  }

  result_count = 0;
  selected_result = -1;
  search_by_ip = by_ip;
  search_busy = 1;
  snprintf(search_message, sizeof(search_message), "%s", tr(STR_SEARCHING));
  redraw_settings();

  const int started = search_by_ip
                          ? geocoding_detect_ip(search_completed)
                          : geocoding_start(draft.city, search_completed);
  if (!started) {
    search_error(tr(STR_CANNOT_START_LOOKUP));
  }
}

static int button_width(void) {
  return (ScreenWidth() - 2 * SETTINGS_MARGIN - SETTINGS_GAP) / 2;
}

void settings_begin(const WeatherSettings *current) {
  settings_end();
  draft = *current;

  //если язык не установлен, используем "auto"
  if (draft.language[0] == '\0') {
    snprintf(draft.language, sizeof(draft.language), "auto");
  }
  
  if (draft.refresh_minutes != 0 && draft.refresh_minutes != 15 &&
      draft.refresh_minutes != 30 && draft.refresh_minutes != 60 &&
      draft.refresh_minutes != 120) {
    draft.refresh_minutes = 30;
  }
  screen_open = 1;
  screen_active = 1;
  result_count = 0;
  selected_result = -1;
  search_message[0] = '\0';
}

const WeatherSettings *settings_get_draft(void) { return &draft; }

static ifont *heading_font(ifont *font) {
  return settings_bold_font != NULL ? settings_bold_font : font;
}

void settings_set_bold_font(ifont *font) { settings_bold_font = font; }

int settings_handle_swipe(int x, int y, int direction) {
  (void)x;
  (void)y;
  (void)direction;
  return 0;
}

static void city_keyboard_done(char *text) {
  keyboard_open = 0;
  if (!screen_open) {
    return;
  }
  if (text != NULL) {
    const size_t length = strlen(text);

    if (length >= sizeof(draft.city)) {
      fprintf(stderr, "Settings: city name is too long\n");
      snprintf(search_message, sizeof(search_message), "%s",
               tr(STR_CITY_TOO_LONG));
    } else if (strcmp(draft.city, text) != 0) {
      memcpy(draft.city, text, length + 1);

      /* Edited text must be resolved before it becomes a usable location. */
      draft.location_selected = 0;
      draft.region[0] = '\0';
      draft.country[0] = '\0';
      draft.timezone[0] = '\0';
      draft.latitude = 0.0;
      draft.longitude = 0.0;
      result_count = 0;
      selected_result = -1;
      search_message[0] = '\0';
    }
  }

  redraw_settings();
}

static int language_btn_width(void) {
  return (ScreenWidth() - 2 * SETTINGS_MARGIN - (LANGUAGE_COLS - 1) * SETTINGS_GAP) / LANGUAGE_COLS;
}

static void draw_language_buttons(void) {
  const int btn_w = language_btn_width();
  
  // Заголовок
  SetFont(heading_font(settings_font), settings_foreground);
  DrawTextRect(SETTINGS_MARGIN, LANGUAGE_TITLE_Y, 
               ScreenWidth() - 2 * SETTINGS_MARGIN, 50,
               "Язык интерфейса", ALIGN_LEFT | VALIGN_MIDDLE);
  
  SetFont(settings_font, settings_foreground);
  
  // Рисуем кнопки в две строки
  for (int i = 0; i < LANGUAGE_OPTIONS_COUNT; i++) {
    const int row = i / LANGUAGE_COLS;
    const int col = i % LANGUAGE_COLS;
    const int btn_x = SETTINGS_MARGIN + col * (btn_w + SETTINGS_GAP);
    const int btn_y = (row == 0) ? LANGUAGE_ROW1_Y : LANGUAGE_ROW2_Y;
    
    const int selected = strcmp(draft.language, language_options[i].code) == 0 ||
                         (strcmp(draft.language, "auto") == 0 && 
                          strcmp(language_options[i].code, "auto") == 0);
    
    if (selected) {
      FillArea(btn_x, btn_y, btn_w, LANGUAGE_BTN_HEIGHT, settings_foreground);
    } else {
      DrawRect(btn_x, btn_y, btn_w, LANGUAGE_BTN_HEIGHT, settings_foreground);
    }
    
    SetFont(settings_font, selected ? settings_background : settings_foreground);
    DrawTextRect(btn_x, btn_y, btn_w, LANGUAGE_BTN_HEIGHT,
                 language_options[i].label, ALIGN_CENTER | VALIGN_MIDDLE);
  }
  
  SetFont(settings_font, settings_foreground);
}

void settings_draw(ifont *font, int foreground_color, int background_color) {
  settings_font = font;
  settings_foreground = foreground_color;
  settings_background = background_color;

  if (keyboard_open) {
    return;
  }

  const int content_width = ScreenWidth() - 2 * SETTINGS_MARGIN;
  const int width = button_width();
  const int y = ScreenHeight() - SETTINGS_BOTTOM_OFFSET;
  const int save_x = SETTINGS_MARGIN + width + SETTINGS_GAP;

  FillArea(0, 0, ScreenWidth(), ScreenHeight(), background_color);
  SetFont(heading_font(font), foreground_color);

  DrawTextRect(SETTINGS_MARGIN, 40, content_width, 80, tr(STR_SETTINGS),
               ALIGN_CENTER | VALIGN_MIDDLE);

  DrawLine(SETTINGS_MARGIN, 130, ScreenWidth() - SETTINGS_MARGIN, 130,
           foreground_color);

  DrawTextRect(SETTINGS_MARGIN, 155, content_width, 60, tr(STR_WEATHER_CITY),
               ALIGN_LEFT | VALIGN_MIDDLE);
  SetFont(font, foreground_color);

  DrawRect(SETTINGS_MARGIN, CITY_Y, content_width, CITY_HEIGHT,
           foreground_color);
  DrawTextRect(SETTINGS_MARGIN + 15, CITY_Y, content_width - 30, CITY_HEIGHT,
               draft.city, ALIGN_LEFT | VALIGN_MIDDLE);

  const int search_width = button_width();
  const int detect_x = SETTINGS_MARGIN + search_width + SETTINGS_GAP;

  DrawRect(SETTINGS_MARGIN, SEARCH_Y, search_width, SEARCH_HEIGHT,
           foreground_color);
  DrawTextRect(SETTINGS_MARGIN, SEARCH_Y, search_width, SEARCH_HEIGHT,
               search_busy && !search_by_ip ? tr(STR_SEARCHING)
                                            : tr(STR_SEARCH),
               ALIGN_CENTER | VALIGN_MIDDLE);

  DrawRect(detect_x, SEARCH_Y, search_width, SEARCH_HEIGHT, foreground_color);
  DrawTextRect(detect_x, SEARCH_Y, search_width, SEARCH_HEIGHT,
               search_busy && search_by_ip ? tr(STR_DETECTING)
                                           : tr(STR_DETECT_BY_IP),
               ALIGN_CENTER | VALIGN_MIDDLE);

  /* Buttons row for update interval: 0, 15, 30, 60, 120. */
  char interval_title[160];
  snprintf(interval_title, sizeof(interval_title), "%s (%s)",
           tr(STR_UPDATE_INTERVAL), tr(STR_MINUTES_SHORT));
  SetFont(heading_font(font), foreground_color);
  DrawTextRect(SETTINGS_MARGIN, INTERVAL_TITLE_Y, content_width, 60,
               interval_title, ALIGN_LEFT | VALIGN_MIDDLE);
  SetFont(font, foreground_color);

  const int option_width = interval_width();
  for (int i = 0; i < REFRESH_OPTIONS_COUNT; ++i) {
    const int option_x = SETTINGS_MARGIN + i * (option_width + SETTINGS_GAP);
    const int selected = draft.refresh_minutes == refresh_options[i];
    char label[16];
    snprintf(label, sizeof(label), "%d", refresh_options[i]);

    if (selected) {
      FillArea(option_x, INTERVAL_Y, option_width, INTERVAL_HEIGHT,
               foreground_color);
    } else {
      DrawRect(option_x, INTERVAL_Y, option_width, INTERVAL_HEIGHT,
               foreground_color);
    }

    SetFont(font, selected ? background_color : foreground_color);
    DrawTextRect(option_x, INTERVAL_Y, option_width, INTERVAL_HEIGHT, label,
                 ALIGN_CENTER | VALIGN_MIDDLE);
  }
  
  //Рисуем кнопки выбора языка
  draw_language_buttons();
  
  SetFont(font, foreground_color);
  DrawTextRect(SETTINGS_MARGIN, MESSAGE_Y, content_width, 55, search_message,
               ALIGN_LEFT | VALIGN_MIDDLE);

  /* Bound the list to the available space above Save/Cancel. */
  for (int i = 0; i < result_count; ++i) {
    const int row_y = RESULTS_Y + i * RESULT_HEIGHT;
    if (row_y + RESULT_HEIGHT > y - 15) {
      break;
    }
    const int selected = i == selected_result;
    char details[260];
    snprintf(details, sizeof(details), "%s%s%s", results[i].region,
             results[i].region[0] && results[i].country[0] ? ", " : "",
             results[i].country);
    if (selected) {
      FillArea(SETTINGS_MARGIN, row_y, content_width, RESULT_HEIGHT,
               foreground_color);
    } else {
      DrawRect(SETTINGS_MARGIN, row_y, content_width, RESULT_HEIGHT,
               foreground_color);
    }
    SetFont(font, selected ? background_color : foreground_color);
    DrawTextRect(SETTINGS_MARGIN + 12, row_y, content_width - 24, 50,
                 results[i].city, ALIGN_LEFT | VALIGN_MIDDLE);
    DrawTextRect(SETTINGS_MARGIN + 12, row_y + 50, content_width - 24, 50,
                 details, ALIGN_LEFT | VALIGN_MIDDLE);
  }
  SetFont(font, foreground_color);

  DrawRect(SETTINGS_MARGIN, y, width, SETTINGS_BUTTON_HEIGHT, foreground_color);
  DrawTextRect(SETTINGS_MARGIN, y, width, SETTINGS_BUTTON_HEIGHT,
               tr(STR_CANCEL), ALIGN_CENTER | VALIGN_MIDDLE);

  DrawRect(save_x, y, width, SETTINGS_BUTTON_HEIGHT, foreground_color);
  DrawTextRect(save_x, y, width, SETTINGS_BUTTON_HEIGHT, tr(STR_SAVE),
               ALIGN_CENTER | VALIGN_MIDDLE);

  FullUpdate();
}

SettingsAction settings_handle_tap(int x, int y) {
  const int content_right = ScreenWidth() - SETTINGS_MARGIN;

    // Проверка нажатия на кнопки языка
  if (y >= LANGUAGE_ROW1_Y && y < LANGUAGE_ROW2_Y + LANGUAGE_BTN_HEIGHT) {
    const int btn_w = language_btn_width();
    for (int i = 0; i < LANGUAGE_OPTIONS_COUNT; i++) {
      const int row = i / LANGUAGE_COLS;
      const int col = i % LANGUAGE_COLS;
      const int btn_x = SETTINGS_MARGIN + col * (btn_w + SETTINGS_GAP);
      const int btn_y = (row == 0) ? LANGUAGE_ROW1_Y : LANGUAGE_ROW2_Y;
      
      if (x >= btn_x && x < btn_x + btn_w &&
          y >= btn_y && y < btn_y + LANGUAGE_BTN_HEIGHT) {
        snprintf(draft.language, sizeof(draft.language), "%s", language_options[i].code);
        settings_draw(settings_font, settings_foreground, settings_background);
        return SETTINGS_NONE;
      }
    }
  }

  if (x >= SETTINGS_MARGIN && x < content_right && y >= CITY_Y &&
      y < CITY_Y + CITY_HEIGHT) {
    if (search_busy) {
      return SETTINGS_NONE;
    }
    memcpy(city_input, draft.city, sizeof(city_input));

    keyboard_open = 1;
    OpenKeyboard(tr(STR_CITY), city_input, sizeof(city_input) - 1, KBD_NORMAL,
                 city_keyboard_done);
    return SETTINGS_NONE;
  }

  if (y >= SEARCH_Y && y < SEARCH_Y + SEARCH_HEIGHT) {
    const int search_width = button_width();
    const int detect_x = SETTINGS_MARGIN + search_width + SETTINGS_GAP;

    if (x >= SETTINGS_MARGIN && x < SETTINGS_MARGIN + search_width) {
      start_search(0);
    } else if (x >= detect_x && x < detect_x + search_width) {
      start_search(1);
    }

    return SETTINGS_NONE;
  }

  if (y >= INTERVAL_Y && y < INTERVAL_Y + INTERVAL_HEIGHT) {
    const int option_width = interval_width();
    for (int i = 0; i < REFRESH_OPTIONS_COUNT; ++i) {
      const int option_x = SETTINGS_MARGIN + i * (option_width + SETTINGS_GAP);
      if (x >= option_x && x < option_x + option_width) {
        draft.refresh_minutes = refresh_options[i];
        settings_draw(settings_font, settings_foreground, settings_background);
        return SETTINGS_NONE;
      }
    }
    return SETTINGS_NONE;
  }

  if (!search_busy && x >= SETTINGS_MARGIN && x < content_right &&
      y >= RESULTS_Y && y < ScreenHeight() - SETTINGS_BOTTOM_OFFSET - 15) {
    const int index = (y - RESULTS_Y) / RESULT_HEIGHT;
    if (index < result_count &&
        RESULTS_Y + (index + 1) * RESULT_HEIGHT <=
            ScreenHeight() - SETTINGS_BOTTOM_OFFSET - 15) {
      const GeoPlace *place = &results[index];
      memcpy(draft.city, place->city, sizeof(draft.city));
      memcpy(draft.region, place->region, sizeof(draft.region));
      memcpy(draft.country, place->country, sizeof(draft.country));
      memcpy(draft.timezone, place->timezone, sizeof(draft.timezone));
      draft.latitude = place->latitude;
      draft.longitude = place->longitude;
      draft.location_selected = 1;
      selected_result = -1;
      result_count = 0;
      snprintf(search_message, sizeof(search_message), "%s: %.60s, %.60s",
               tr(STR_SELECTED), draft.city, draft.country);
      redraw_settings();
    }
    return SETTINGS_NONE;
  }

  const int width = button_width();
  const int button_y = ScreenHeight() - SETTINGS_BOTTOM_OFFSET;
  const int save_x = SETTINGS_MARGIN + width + SETTINGS_GAP;

  if (y < button_y || y >= button_y + SETTINGS_BUTTON_HEIGHT) {
    return SETTINGS_NONE;
  }

  if (x >= SETTINGS_MARGIN && x < SETTINGS_MARGIN + width) {
    return SETTINGS_CANCEL;
  }

  if (x >= save_x && x < save_x + width) {
    if (search_busy || !draft.location_selected) {
      fprintf(stderr, "Settings: select a resolved city before saving\n");
      snprintf(search_message, sizeof(search_message), "%s",
               search_busy ? tr(STR_PLEASE_WAIT)
                           : tr(STR_SEARCH_AND_SELECT_FIRST));
      redraw_settings();
      return SETTINGS_NONE;
    }
    return SETTINGS_SAVE;
  }
  return SETTINGS_NONE;
}

void settings_set_active(int active) { screen_active = active; }

void settings_end(void) {
  screen_open = 0;
  screen_active = 0;
  keyboard_open = 0;
  search_busy = 0;
  geocoding_cancel();
}