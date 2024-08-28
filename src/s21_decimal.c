#include "s21_decimal.h"

int s21_get_bit(const s21_decimal *num, int pos) {
  return (num->bits[pos / COUNT_BITS_IN_PART] >> (pos % COUNT_BITS_IN_PART)) &
         1;
}

void s21_set_bit(s21_decimal *num, int pos, int bit) {
  if (bit) {
    num->bits[pos / COUNT_BITS_IN_PART] |= 1 << pos % COUNT_BITS_IN_PART;
  } else {
    num->bits[pos / COUNT_BITS_IN_PART] &= ~(1 << pos % COUNT_BITS_IN_PART);
  }
}

int s21_get_sign(const s21_decimal *num) {
  return (num->bits[SIZE_S21_DECIMAL - 1] >> COUNT_BITS_IN_PART - 1) & 1;
}

void s21_set_sign(s21_decimal *num, int sign) {
  if (sign) {
    num->bits[SIZE_S21_DECIMAL - 1] |= (1 << COUNT_BITS_IN_PART - 1);
  } else {
    num->bits[SIZE_S21_DECIMAL - 1] &= ~(1 << COUNT_BITS_IN_PART - 1);
  }
}

int s21_get_scale(const s21_decimal *num) {
  return (num->bits[SCALE] >> 16) & MASK;
}

void s21_set_scale(s21_decimal *num, int scale) {
  // Очищаем старые биты масштаба
  num->bits[SCALE] &= ~(MASK << START_SCALE_BIT);
  // Устанавливаем новые
  num->bits[SCALE] |= (scale << START_SCALE_BIT);
}

void s21_clear_bits(s21_decimal *num) {
  for (size_t i = 0; i < SIZE_S21_DECIMAL; i++) num->bits[i] = 0;
}

void s21_init_decimal(s21_decimal *num) {
  memset(&(num->bits), 0, sizeof(num->bits));
}

void s21_copy_decimal(s21_decimal *num1, s21_decimal *num2) {
  for (int index = LOW_BIT; index <= SCALE; index++) {
    num2->bits[index] = num1->bits[index];
  }
}

void s21_add_char_to_beginning(char *str, char ch) {
  char temp[HIGH_BIT] = {ch, '\0'};
  strcat(temp, str);
  strcpy(str, temp);
}

int s21_is_null_decimal(s21_decimal *num) {
  int is_null = FALSE;
  if (num->bits[LOW_BIT] == 0 && num->bits[MID_BIT] == 0 &&
      num->bits[HIGH_BIT] == 0)
    is_null = TRUE;

  return is_null;
}


// void eq_scale(s21_decimal *num1, s21_decimal *num2) {
//   unsigned int scale1 = s21_get_scale(num1);
//   unsigned int scale2 = s21_get_scale(num2);
//   s21_decimal ten = {{0, 0, 0, 0}};
//   s21_decimal tmp = {{0, 0, 0, 0}};
//   if (scale1 > scale2) {
//     s21_set_scale(num2, 0);
//     for (int i = scale1 - scale2; i > 0; i--) {
//       s21_from_int_to_decimal(10, &ten);
//       s21_mul(*num2, ten, &tmp);
//       *num2 = tmp;
//     }
//     s21_set_scale(num2, scale1);
//   }
//   if (scale1 < scale2) {
//     s21_set_scale(num1, 0);
//     for (int i = scale2 - scale1; i > 0; i--) {
//       s21_from_int_to_decimal(10, &ten);
//       s21_mul(*num1, ten, &tmp);
//       *num1 = tmp;
//     }
//     s21_set_scale(num1, scale2);
//   }
// }

void eq_scale(s21_decimal *num1, s21_decimal *num2) {
    unsigned int scale1 = s21_get_scale(num1);
    unsigned int scale2 = s21_get_scale(num2);
    
    if (scale1 == scale2) return;

    s21_decimal ten;
    s21_from_int_to_decimal(10, &ten);

    if (scale1 > scale2) {
        for (unsigned int i = scale1 - scale2; i > 0; i--) {
            s21_mul(*num2, ten, num2);
        }
        s21_set_scale(num2, scale1);
    } else {
        for (unsigned int i = scale2 - scale1; i > 0; i--) {
            s21_mul(*num1, ten, num1);
        }
        s21_set_scale(num1, scale2);
    }
}

// int buffer_overflow(s21_decimal val_1, s21_decimal val_2, ARITHMETIC_OPERATORS oper) {
//   ARITHMETHIC_RES status = OK;

//   if (oper == PLUS) {
//     long long int res =
//         (long long int)val_1.bits[HIGH_BIT] + (long long int)val_2.bits[HIGH_BIT];
//     if (res > MAX_BIT) {
//       status = ARITHMETHIC_BIG_INFINITY;
//       if (s21_get_bit(&val_1, 127) == 1 && s21_get_bit(&val_2, 127) == 1) {
//         status = ARITHMETHIC_SMALL_INFINITY;
//       }
//     }
//   } else if (oper == MIN) {
//     long long int res = 0;
//     if ((s21_get_sign(&val_1) && !s21_get_sign(&val_2)) ||
//         (!s21_get_sign(&val_1) && s21_get_sign(&val_2))) {
//       res = (long long int)val_1.bits[HIGH_BIT] + (long long int)val_2.bits[HIGH_BIT];
//     } else {
//       res = (long long int)val_1.bits[HIGH_BIT] - (long long int)val_2.bits[HIGH_BIT];
//     }
//     if (res > MAX_BIT) {
//       status = ARITHMETHIC_BIG_INFINITY;
//       if (s21_get_bit(&val_1, 127) == 1 && s21_get_bit(&val_2, 127) == 1) {
//         status = ARITHMETHIC_SMALL_INFINITY;
//       }
//     }
//     // нужно дописать как в муле
//   } else if (oper == MUL) {
//     int i = 95;
//     int j = 95;
//     while (s21_get_bit(&val_1, i) != 1 && i != 0) {
//       i--;
//     }
//     while (s21_get_bit(&val_2, j) == 0 && j != 0) {
//       j--;
//     }
//     if (i + j >= 96) {
//       if ((s21_get_sign(&val_1) == 1 && s21_get_sign(&val_2) == 0) ||
//           (s21_get_sign(&val_1) == 0 && s21_get_sign(&val_2) == 1)) {
//         status = ARITHMETHIC_SMALL_INFINITY;
//       } else {
//         status = ARITHMETHIC_BIG_INFINITY;
//       }
//     }
//   } else if (oper == DIV) {
//     if (is_null_decimal(val_1)) {
//       status = ARITHMETHIC_BIG_INFINITY;
//     } else if (is_null_decimal(val_2)) {
//       status = ARITHMETHIC_ZERO_DIV;
//     } else {
//       int i = 95;
//       int j = 95;
//       while (s21_get_bit(&val_1, i) != 1 && i != 0) {
//         i--;
//       }
//       while (s21_get_bit(&val_2, j) == 0 && j != 0) {
//         j--;
//       }
//       if (i + j >= 96 && (s21_get_scale(&val_2) > 0)) {
//         if ((s21_get_sign(&val_1) == 1 && s21_get_sign(&val_2) == 0) ||
//             (s21_get_sign(&val_1) == 0 && s21_get_sign(&val_2) == 1)) {
//           status = ARITHMETHIC_SMALL_INFINITY;
//         } else {
//           status = ARITHMETHIC_BIG_INFINITY;
//         }
//       }
//     }
//   }

//   return status;
// }