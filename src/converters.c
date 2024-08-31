#include "s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  *dst = s21_zero();
  if (src < 0) {
    s21_set_sign(dst, 1);
    dst->bits[0] = -src;
  } else {
    dst->bits[0] = src;
  }
  return 0;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int s = s21_get_sign(&src);
  s21_m_div(src, s21_m_pow(s21_ten(), s21_get_power(&src)), &src);
  unsigned int res = src.bits[0];
  int out;
  *dst = 0;
  if (src.bits[1] || src.bits[2] || (!s && res > 0x7FFFFFFF) ||
      (s && res > 0x80000000)) {
    out = 1;
  } else {
    out = 0;
    *dst = src.bits[0];
    if (s) *dst *= -1;
  }
  return out;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int return_val = 0;
  dst->bits[0] = 0;
  dst->bits[1] = 0;
  dst->bits[2] = 0;
  dst->bits[3] = 0;
  if (fabs(src) < powl(10.0, -1 * MAX_POWER) && fabs(src) != 0.0) {
    return_val = 1;
  } else if (fabs(src) > powl(2, 96)) {
    return_val = 1;
  } else if (fabs(src) <= powl(2, -96) && fabs(src) != 0.0) {
    return_val = 1;
  } else {
    int scale = 0;
    if (src < 0.0) s21_set_sign(dst, 1);
    src = fabsl(src);
    for (; !(int)src && scale < MAX_POWER; src = src * 10) {
      scale++;
    }  // normalize

    int i = 0;
    for (; src < powl(2.0, 96) && scale < MAX_POWER && i < 7; i++) {
      src *= (long double)10.0;
      scale++;
    }
    src = (long double)roundl(src);
    for (i = 0; src >= powl(10.0, -1 * (7 + 1)) && i < 96; i++) {
      src = floorl(src) / 2;
      if (src - floorl(src) > powl(10.0, -1 * (7 + 1))) {
        s21_dec_set_bit(dst, i, 1);
      }
    }
    for (int i = 0; i < 4; i++) {
    }
    s21_set_power(dst, scale);
  }
  return return_val;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int return_val = 0;
  *dst = 0.0;
  int scale = s21_get_power(&src);
  for (int i = 0; i < 96; i++) {
    if (s21_dec_get_bit(&src, i)) {
      *dst += powl(2, i);
    }
  }
  while (scale) {
    *dst /= 10;
    scale--;
  }
  if (s21_get_sign(&src)) {
    *dst = *dst * (-1);
  }
  return return_val;
}