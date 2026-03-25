#include "decimal.h"

int decimal_floor(decimal_t value, decimal_t *result) {
  decimal_t base = {0}, zero = {0}, one = {0};

  decimal_from_int(10, &base);
  decimal_from_int(0, &zero);
  decimal_from_int(1, &one);

  int sign = Get_Sign(value);
  decimal_truncate(value, result);

  if (sign == 1 && !decimal_is_equal(value, *result))
    Simple_Add(*result, one, result);

  Set_Sign(result, sign);
  return OK;
}

int decimal_round(decimal_t value, decimal_t *result) {
  decimal_t base = {0}, mul = {0}, one = {0};

  decimal_t value_copy = value;
  decimal_truncate(value, result);
  decimal_from_int(10, &base);
  decimal_from_int(1, &one);

  int sign = Get_Sign(value);
  int scale = Get_Scale(value);

  if (scale != 0) scale--;
  while (scale != 0) {
    decimal_div(value, base, &value);
    scale--;
  }
  mul = Simple_Div(value, base, &value);

  if (mul.bits[LOW_BIT] >= 5 && !decimal_is_equal(value_copy, *result))
    Simple_Add(*result, one, result);

  Set_Sign(result, sign);

  return OK;
}

int decimal_truncate(decimal_t value, decimal_t *result) {
  decimal_t base = {0};
  *result = value;

  int sign = Get_Sign(value);
  int scale = Get_Scale(value);

  decimal_from_int(10, &base);

  while (scale != 0) {
    Simple_Div(*result, base, result);
    scale--;
  }

  Set_Sign(result, sign);

  return OK;
}

int decimal_negate(decimal_t value, decimal_t *result) {
  *result = value;

  Set_Sign(result, !Get_Sign(value));

  return OK;
}
