#ifndef WEATHER_H
#define WEATHER_H

#include <inkview.h>

int weather_configure(double latitude, double longitude, const char *timezone,
                      const char *city, int refresh_minutes);

void weather_set_view(int x, int y, int width, int height, ifont *temp_font,
                      ifont *meta_font, ifont *footer_font,
                      int foreground_color, int background_color);

void weather_set_active(int active);
void weather_refresh(void);
int weather_handle_tap(int x, int y);
void weather_draw(void);
void weather_shutdown(void);
int weather_has_cached_data(void);
time_t weather_get_last_update_time(void);

#endif