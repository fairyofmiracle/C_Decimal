#include "s21_decimal.h"

extern int s21_negate(s21_decimal value, s21_decimal *result) {
  RESULT res = OK;

  if (result) {
    s21_init_decimal(result);
    s21_set_scale(result, s21_get_scale(&value));
    (s21_get_bit(&value, COUNT_BITS_IN_DECIMAL - 1) == 0) ? s21_set_bit(result, COUNT_BITS_IN_DECIMAL - 1, 1)
                                   : s21_set_bit(result, COUNT_BITS_IN_DECIMAL - 1, 0);
    for (size_t place = 0; place < MAX_HIGHT_BIT; place++) {
      if (s21_get_bit(&value, place) == 0) s21_set_bit(result, place, 0);

      else s21_set_bit(result, place, 1);
    }

  } else res = ERROR;
  
  return res;
}
