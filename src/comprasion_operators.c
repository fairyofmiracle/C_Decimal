#include "s21_decimal.h"

int s21_is_less(s21_decimal num1, s21_decimal num2) {
  int is_less;
  int sign_1 = Get_Sign(num1);
  int sign_2 = Get_Sign(num2);

  if (!sign_1 && !sign_2) {
    Normalize(&num1, &num2);
    is_less = Simple_Is_Less(num1, num2);
  } else if (sign_1 ^ sign_2) {
    is_less = (sign_1) ? TRUE : FALSE;
  } else {
    Normalize(&num1, &num2);
    is_less = !Simple_Is_Less(num1, num2);
  }

  return is_less;
}

int s21_is_equal(s21_decimal num1, s21_decimal num2) {
  int is_equal;
  int sign_1 = Get_Sign(num1);
  int sign_2 = Get_Sign(num2);
  s21_decimal nul;
  s21_from_int_to_decimal(0, &nul);

  if (sign_1 ^ sign_2) {
    is_equal = FALSE;
    if (Simple_Is_Equal(num1, nul) &&
        Simple_Is_Equal(num2, nul)) {
      is_equal = TRUE;
    }
  } else {
    Normalize(&num1, &num2);
    is_equal = Simple_Is_Equal(num1, num2);
  }

  return is_equal;
}

int s21_is_less_or_equal(s21_decimal num1, s21_decimal num2) {
  return s21_is_less(num1, num2) || s21_is_equal(num1, num2);
}

int s21_is_greater(s21_decimal num1, s21_decimal num2) {
  return !s21_is_less_or_equal(num1, num2);
}

int s21_is_greater_or_equal(s21_decimal num1, s21_decimal num2) {
  return s21_is_greater(num1, num2) || s21_is_equal(num1, num2);
}

int s21_is_not_equal(s21_decimal num1, s21_decimal num2) {
  return !s21_is_equal(num1, num2);
}