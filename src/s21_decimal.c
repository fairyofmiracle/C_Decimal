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

void set_sign(s21_decimal *num, int sign) {
    if (sign) {
        num->bits[SIZE_S21_DECIMAL - 1] |= (1 << COUNT_BIT_ONE_BYTE - 1);
    } else {
        num->bits[SIZE_S21_DECIMAL - 1] &= ~(1 << COUNT_BIT_ONE_BYTE - 1);
    }
}