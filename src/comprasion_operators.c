#include "s21_decimal.h"

int s21_is_equal(s21_decimal val_1, s21_decimal val_2) {
  int out;
  s21_clean_zero(&val_1);
  s21_clean_zero(&val_2);
  s21_decimal *tmp1, *tmp2;
  if (s21_normalize(&val_1, &val_2, &tmp1, &tmp2)) {
    out = 0;
  } else {
    out = s21_get_sign(&val_1) == s21_get_sign(&val_2) &&
          s21_is_m_equal(&val_1, &val_2);
  }
  return out;
}

int s21_is_greater_or_equal(s21_decimal val_1, s21_decimal val_2) {
  return s21_comparator(&val_1, &val_2, 1, s21_is_m_greater_or_equal);
}

int s21_is_greater(s21_decimal val_1, s21_decimal val_2) {
  return s21_comparator(&val_1, &val_2, 1, s21_is_m_greater);
}

int s21_is_less_or_equal(s21_decimal val_1, s21_decimal val_2) {
  return s21_comparator(&val_1, &val_2, 0, s21_is_m_less_or_equal);
}

int s21_is_less(s21_decimal val_1, s21_decimal val_2) {
  return s21_comparator(&val_1, &val_2, 0, s21_is_m_less);
}

int s21_is_not_equal(s21_decimal val_1, s21_decimal val_2) {
  s21_clean_zero(&val_1);
  s21_clean_zero(&val_2);
  int out;
  s21_decimal *tmp1, *tmp2;
  if (s21_normalize(&val_1, &val_2, &tmp1, &tmp2)) {
    out = 1;
  } else {
    out = s21_get_sign(&val_1) != s21_get_sign(&val_2) ||
          s21_is_m_not_equal(&val_1, &val_2);
  }
  return out;
}
