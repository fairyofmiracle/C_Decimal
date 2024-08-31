#include "s21_decimal.h"

int get_sign(s21_decimal number) {
    int sign;
    if ((number.bits[3] & (1 << 31)) == 0) {
        sign = 0;
    } else {
        sign = 1;
    }
    return sign;
}

void set_sign(s21_decimal* number, int sign) {
    if (sign == 0) {
        number->bits[3] = number->bits[3] & ~(1 << 31);
    } else {
        number->bits[3] = number->bits[3] | (1 << 31);
    }
}

int get_scale(s21_decimal number) {
    int shift = 16;
    int scale = 0, i = 0;
    while (shift <= 23) {
        int bit = ((number.bits[3] & (1 << shift)) != 0);
        scale += bit * pow(2, i);
        shift++;
        i++;
    }
    return scale;
}

void set_scale(s21_decimal* number, int scale) {
    int shift = 16;
    while (shift <= 23) {
        if (scale > 0 && scale % 2 == 1) {
        number->bits[3] = number->bits[3] | (1 << shift);
        } else {
        number->bits[3] = number->bits[3] & ~(1 << shift);
        }
        scale /= 2;
        shift++;
    }
}

int get_bit(s21_decimal number, int bit) {
    int sign;
    if ((number.bits[bit / 32] & (1 << bit % 32)) == 0) {
        sign = 0;
    } else {
        sign = 1;
    }
    return sign;
}

void set_bit(s21_decimal* number, int bit, int sign) {
    if (sign == 0) {
        number->bits[bit / 32] = number->bits[bit / 32] & ~(1 << bit % 32);
    } else {
        number->bits[bit / 32] = number->bits[bit / 32] | (1 << bit % 32);
    }
}

void initial_num(s21_decimal* number) {
    memset(number, 0, sizeof(s21_decimal));
}

int shift_left(s21_decimal* number) {
    int is_overflow = get_bit(*number, 95);
    for (int i = 95; i >= 0; i--) {
        if (i != 0) {
            set_bit(number, i, get_bit(*number, i - 1));
        } else {
            set_bit(number, i, 0);
        }
    }
    return is_overflow;
}

int shift_right(s21_decimal* number) {
    int is_overflow = get_bit(*number, 1);
    for (int i = 0; i < 96; i++) {
        if (i != 95) {
            set_bit(number, i, get_bit(*number, i + 1));
        } else {
            set_bit(number, i, 0);
        }
    }
    return is_overflow;
}

int s21_is_less_simple(s21_decimal dec1, s21_decimal dec2) {
    int is_less = FALSE;
    for (int i = 95; i >= 0; i--) {
        if (get_bit(dec1, i) ^ get_bit(dec2, i)) {
            is_less = get_bit(dec2, i);
            break;
        }
    }

    return is_less;
}

int s21_is_equal_simple(s21_decimal dec1, s21_decimal dec2) {
    int is_equal = TRUE;
    for (int i = 95; i >= 0; i--) {
        if (get_bit(dec1, i) != get_bit(dec2, i)) {
            is_equal = FALSE;
            break;
        }
    }

    return is_equal;
}

int s21_is_less_or_equal_simple(s21_decimal dec1, s21_decimal dec2) {
  return s21_is_less_simple(dec1, dec2) ||
         s21_is_equal_simple(dec1, dec2);
}

int s21_is_greater_simple(s21_decimal dec1, s21_decimal dec2) {
  return !s21_is_less_or_equal_simple(dec1, dec2);
}

int s21_is_greater_or_equal_simple(s21_decimal dec1, s21_decimal dec2) {
  return s21_is_greater_simple(dec1, dec2) ||
         s21_is_equal_simple(dec1, dec2);
}

int s21_is_not_equal_simple(s21_decimal dec1, s21_decimal dec2) {
  return !s21_is_equal_simple(dec1, dec2);
}

void s21_bank_rounding(s21_decimal *value, int count) {
    int system_bit = value->bits[3];
    int exp = get_scale(*value) - count;
    while (count > 0) {
        s21_decimal base = {0}, one = {0}, two = {0}, two_res = {0};
        s21_from_int_to_decimal(10, &base);
        s21_from_int_to_decimal(1, &one);
        s21_from_int_to_decimal(2, &two);
        s21_decimal dec_mod = s21_div_simple(*value, base, value);
        if (dec_mod.bits[0] > 5) {
        s21_add_simple(*value, one, value);
        } else if (dec_mod.bits[0] == 5) {
        two_res = s21_div_simple(*value, two, NULL);
        if (s21_is_equal_simple(one, two_res)) s21_add_simple(*value, one, value);
        }
        count--;
    }
    value->bits[3] = system_bit;
    set_scale(value, exp);
}

int s21_add_simple(s21_decimal dec1, s21_decimal dec2, s21_decimal* result) {
    initial_num(result);
    int rank = 0;
    for (int i = 0; i < 96; i++) {
        int bit_dec1 = get_bit(dec1, i);
        int bit_dec2 = get_bit(dec2, i);

        set_bit(result, i, bit_dec1 ^ bit_dec2 ^ rank);

        rank = (bit_dec1 && bit_dec2) || (bit_dec1 && rank) || (bit_dec2 && rank);
    }

    return rank;
}

void s21_sub_simple(s21_decimal dec1, s21_decimal dec2, s21_decimal* result) {
    initial_num(result);
    for (int i = 0; i < 96; i++) {
        int bit_dec1 = get_bit(dec1, i);
        int bit_dec2 = get_bit(dec2, i);

        set_bit(result, i, bit_dec1 ^ bit_dec2);

        if (!bit_dec1 && bit_dec2) {
            int k = i + 1;
            while ((bit_dec1 = get_bit(dec1, k)) != 1) {
                set_bit(&dec1, k, 1);
                k++;
            }
            set_bit(&dec1, k, 0);
        }
    }
}

int s21_mul_simple(s21_decimal dec1, s21_decimal dec2, s21_decimal* result) {
    s21_decimal tmp;
    initial_num(&tmp);
    int is_owerfull = 0;
    for (int i = 0; i < 96 && !is_owerfull; i++) {
        if (get_bit(dec2, i) == 1) {
            s21_decimal temp = dec1;
            int k = 0;
            while (k < i) {
                if (shift_left(&temp)) {
                    is_owerfull = 1;
                    break;
                }
                k++;
            }
            if (is_owerfull || (is_owerfull = s21_add_simple(temp, tmp, &tmp))) {
                break;
            }
        }
    }

    if (!is_owerfull) *result = tmp;

  return is_owerfull;
}

s21_decimal s21_div_simple(s21_decimal dec1, s21_decimal dec2, s21_decimal* result) {
    if (result) initial_num(result);
    s21_decimal fmod = {0};
    s21_decimal temp = {0};
    if (s21_is_greater_or_equal_simple(dec1, dec2)) set_bit(&temp, 0, 1);
    if (!s21_is_greater_simple(dec2, dec1)) {
        while (1) {
            s21_decimal copy_dec2 = dec2;
            while (s21_is_greater_or_equal_simple(dec1, copy_dec2) &&
                      !(get_bit(dec1, 95) && get_bit(copy_dec2, 95))) {
                shift_left(&copy_dec2);
                shift_left(&temp);
            }

            if (!(get_bit(dec1, 95) && get_bit(copy_dec2, 95)) ||
                    (s21_is_greater_or_equal_simple(copy_dec2, dec1))) {
                shift_right(&copy_dec2);
                shift_right(&temp);
            }

            s21_sub_simple(dec1, copy_dec2, &dec1);
            if (result) s21_add_simple(*result, temp, result);
            initial_num(&temp);
            set_bit(&temp, 0, 1);
            if (s21_is_less_simple(dec1, dec2)) {
                break;
            }
        }
    }
    fmod = dec1;
    return fmod;
}

