#include "s21_decimal.h"

int Get_Bit(const s21_decimal *num, int pos) {
  return (num->bits[pos / COUNT_BITS_IN_PART] >> (pos % COUNT_BITS_IN_PART)) &
         1;
}

void Set_Bit(s21_decimal *num, int pos, int bit) {
  if (bit) {
    num->bits[pos / COUNT_BITS_IN_PART] |= 1 << pos % COUNT_BITS_IN_PART;
  } else {
    num->bits[pos / COUNT_BITS_IN_PART] &= ~(1 << pos % COUNT_BITS_IN_PART);
  }
}

int Get_Sign(const s21_decimal *num) {
  return (num->bits[SIZE_S21_DECIMAL - 1] >> COUNT_BITS_IN_PART - 1) & 1;
}

void Set_Sign(s21_decimal *num, int sign) {
  if (sign) {
    num->bits[SIZE_S21_DECIMAL - 1] |= (1 << COUNT_BITS_IN_PART - 1);
  } else {
    num->bits[SIZE_S21_DECIMAL - 1] &= ~(1 << COUNT_BITS_IN_PART - 1);
  }
}

int Get_Scale(const s21_decimal *num) {
  return (num->bits[SCALE] >> 16) & MASK;
}

void Set_Scale(s21_decimal *num, int scale) {
  // Очищаем старые биты масштаба
  num->bits[SCALE] &= ~(MASK << START_SCALE_BIT);
  // Устанавливаем новые
  num->bits[SCALE] |= (scale << START_SCALE_BIT);
}

void Clear_Bits(s21_decimal *num) {
  for (size_t i = 0; i < SIZE_S21_DECIMAL; i++) num->bits[i] = 0;
}

void Init_Decimal(s21_decimal *num) {
  memset(&(num->bits), 0, sizeof(num->bits));
}

void Copy_Decimal(s21_decimal *src, s21_decimal *dst) {
  for (int index = LOW_BIT; index <= SCALE; index++) {
    dst->bits[index] = src->bits[index];
  }
}

void Add_Char_To_Beginning(char *str, char ch) {
  char temp[HIGH_BIT] = {ch, '\0'};
  strcat(temp, str);
  strcpy(str, temp);
}

int Is_Null_Decimal(s21_decimal *num) {
  int is_null = FALSE;
  if (num->bits[LOW_BIT] == 0 && num->bits[MID_BIT] == 0 &&
      num->bits[HIGH_BIT] == 0)
    is_null = TRUE;

  return is_null;
}
