#include "s21_decimal.h"

int s21_negate(s21_decimal value, s21_decimal *result) {
  s21_set_sign(&value, !s21_get_sign(&value));
  *result = value;
  return 0;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int s = s21_get_sign(&value);
  s21_m_div(value, s21_m_pow(s21_ten(), s21_get_power(&value)), result);
  s21_set_sign(result, s);
  return 0;
}

int s21_floor(s21_decimal value, s21_decimal *result) {
  int pow = s21_get_power(&value);
  int s = s21_get_sign(&value);
  value = s21_m_div(value, s21_m_pow(s21_ten(), pow), result);
  if (s && !s21_is_zero(&value)) s21_m_add(*result, s21_one(), result);
  s21_set_sign(result, s);
  return 0;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  *result = value;
  int pow = s21_get_power(result);
  if (pow) {
    s21_decimal rem = s21_m_div(*result, s21_m_pow(s21_ten(), pow), result);
    s21_m_div(rem, s21_m_pow(s21_ten(), pow - 1), &rem);
    if (rem.bits[0] >= 5) s21_m_add(*result, s21_one(), result);
    s21_set_sign(result, s21_get_sign(&value));
  }
  return 0;
}
