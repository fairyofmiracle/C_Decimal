#include "s21_decimal.h"

int Get_Bit(const s21_decimal *num, int pos) {
    return (num->bits[pos / COUNT_BIT_ONE_BYTE] >> pos % COUNT_BIT_ONE_BYTE) & 1;
}

void Set_Bit(s21_decimal *num, int pos, int bit) {
    if (bit) {
        num->bits[pos / COUNT_BIT_ONE_BYTE] |= 1 << pos % COUNT_BIT_ONE_BYTE;
    } else {
        num->bits[pos / COUNT_BIT_ONE_BYTE] &= ~(1 << pos % COUNT_BIT_ONE_BYTE);
    }
}

int Get_Sign(const s21_decimal *num) {
    return (num->bits[SIZE_S21_DECIMAL - 1] >> COUNT_BIT_ONE_BYTE - 1) & 1;
}

void Set_Sign(s21_decimal *num, int sign) {
    if (sign) {
        num->bits[SIZE_S21_DECIMAL - 1] |= (1 << COUNT_BIT_ONE_BYTE - 1);
    } else {
        num->bits[SIZE_S21_DECIMAL - 1] &= ~(1 << COUNT_BIT_ONE_BYTE - 1);
    }
}

int Get_Scale(const s21_decimal *num) {
    return (num->bits[3] >> 16) & MASK;
}

void Set_Scale(s21_decimal *dec, int scale) {
    // Очищаем старые биты масштаба
    dec->bits[3] &= ~(MASK << START_SCALE_BIT);
    // Устанавливаем новые
    dec->bits[3] |= (scale << START_SCALE_BIT);
}

void Clear_Bits(s21_decimal* num) {
     for (size_t i = 0; i < SIZE_S21_DECIMAL; i++)
        num->bits[i] = 0;
}

