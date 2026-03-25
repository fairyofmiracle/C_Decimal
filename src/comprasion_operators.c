#include "decimal.h"

int decimal_is_less(decimal_t num1, decimal_t num2) {
  int res;
  int sign_1 = Get_Sign(num1);
  int sign_2 = Get_Sign(num2);

  if (!sign_1 && !sign_2) {
    Normalize(&num1, &num2);
    res = Simple_Is_Less(num1, num2);
  } else if (sign_1 ^ sign_2) {
    res = (sign_1) ? TRUE : FALSE;
  } else {
    Normalize(&num1, &num2);
    res = !Simple_Is_Less(num1, num2);
  }

  return res;
}

int decimal_is_equal(decimal_t num1, decimal_t num2) {
  int res;
  int sign_1 = Get_Sign(num1);
  int sign_2 = Get_Sign(num2);

  decimal_t null_decimal;
  decimal_from_int(0, &null_decimal);

  if (sign_1 ^ sign_2) {
    res = FALSE;
    if (Simple_Is_Equal(num1, null_decimal) &&
        Simple_Is_Equal(num2, null_decimal)) {
      res = TRUE;
    }
  } else {
    Normalize(&num1, &num2);
    res = Simple_Is_Equal(num1, num2);
  }

  return res;
}

int decimal_is_less_or_equal(decimal_t num1, decimal_t num2) {
  return decimal_is_less(num1, num2) || decimal_is_equal(num1, num2);
}

int decimal_is_greater(decimal_t num1, decimal_t num2) {
  return !decimal_is_less_or_equal(num1, num2);
}

int decimal_is_greater_or_equal(decimal_t num1, decimal_t num2) {
  return decimal_is_greater(num1, num2) || decimal_is_equal(num1, num2);
}

int decimal_is_not_equal(decimal_t num1, decimal_t num2) {
  return !decimal_is_equal(num1, num2);
}