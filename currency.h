#ifndef CURRENCY_H
#define CURRENCY_H

#include <inkview.h>

typedef struct {
  double usd_to_byn;
  double eur_to_byn;
  double rub1000_to_byn;
  int valid;
} CurrencyRates;

typedef void (*CurrencyUpdatedCallback)(void);

void currency_set_callback(CurrencyUpdatedCallback cb);
void currency_update(void);
void currency_shutdown(void);
int currency_get_rates(CurrencyRates *out);
void currency_draw(int x, int y, int w, ifont *font, int foreground_color);

#endif // CURRENCY_H