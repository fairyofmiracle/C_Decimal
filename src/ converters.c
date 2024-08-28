#include "s21_decimal.h"

extern int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  RESULT res = OK;

  if (dst) {
    // memset(&(decimal_num->bits), 0, sizeof(decimal_num->bits));
    s21_init_decimal(dst);
    if (is_negative(src)) {
      s21_set_sign(dst, 1);
      dst->bits[LOW_BIT] = -src;
    } else {
      dst->bits[LOW_BIT] = src;
    }

  } else
    res = ERROR;

  return res;
}

extern int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  if (!dst) return ERROR;

  *dst = 0;  
  uint64_t buffer = src.bits[0] | ((uint64_t)src.bits[1] << COUNT_BITS_IN_PART);
  int scale = s21_get_scale(&src);
  int sign = s21_get_bit(&src, COUNT_BITS_IN_DECIMAL - 1);

  while (scale > 0) {
    if (buffer < 10) return ERROR;  // Переполнение при масштабировании
    buffer /= 10;
    scale--;
  }

  if (buffer <= INT32_MAX) {
    *dst = sign ? -(int)buffer : (int)buffer;
    return OK;
  }

  return ERROR;
}

// extern int s21_from_float_to_decimal(float src, s21_decimal *dst) {
//   RESULT status = OK;
//   int flag_minus = FALSE;

//   if (dst && !is_inf(src) && !is_nan(src)) {
//     s21_init_decimal(dst);

//     if (src < 0) {
//       src *= -1.0f;
//       flag_minus = TRUE;
//     }

//     float fl_int = 0.0;
//     float fl_fract = modff(src, &fl_int);
//     src = s21_float_format((int)fl_int, fl_fract, dst);
//     int scale_tmp = s21_get_scale(dst);  

//     s21_from_int_to_decimal(src, dst);
//     s21_set_scale(dst, scale_tmp);
//     if (flag_minus) {
//       s21_set_bit(dst, 127, 1);
//     }
//   } else {
//     if (dst) s21_init_decimal(dst);
//     status = ERROR;
//   }

//   return status;
// }

// int s21_from_decimal_to_float(s21_decimal src, float *dst) {
//   RESULT status = OK;

//   if (dst) {
//     uint64_t buffer = 0;
//     *dst = 0;
//     int scale = s21_get_scale(&src);
//     int sign = s21_get_bit(&src, 127);

//     buffer = src.bits[0] + src.bits[1] * 4294967295 + src.bits[2] * 4294967295;
//     *dst = (float)buffer / powf(10.0, scale);

//     if (buffer <= __FLT_MAX__) {
//       *dst = (sign != 0) ? -*dst : *dst;
//     } else {
//       status = ERROR;
//     }
//   } else {
//     if (dst) *dst = 0.0;
//     status = ERROR;
//   }

//   return status;
// }

// int s21_float_format(int int_num, float fract, s21_decimal *decimal_num) {
//   char str_fract[255] = {0};
//   char str_int[255] = {0};
//   int cnt = 0;
//   int exp = 0;

//   if (fract != 0.0) {
//     sprintf(str_fract, "%.9f", fract);
//   }
//   sprintf(str_int, "%d", int_num);

//   memmove(str_fract, str_fract + 2, strlen(str_fract));
//   exp = strlen(str_int);
//   strcat(str_int, str_fract);

//   size_t cnt_sign_number = strlen(str_int);
//   cnt = cnt_sign_number;

//   if (cnt_sign_number > 7 && strlen(str_fract) > 0) {
//     while (cnt != 7) {
//       str_int[cnt--] = '\0';
//     }
//     if ((int)str_int[cnt] - '0' > 4) {  // okryglenie
//       cnt--;
//       if (str_int[cnt] == '9') {
//         while (str_int[cnt] == '9') {
//           str_int[cnt--] = '0';
//         }
//         if (cnt != -1) {
//           str_int[cnt]++;
//         } else {
//           s21_add_char_to_beginning(str_int, '1');
//         }
//       } else {
//         str_int[cnt]++;
//       }
//       str_int[7] = '\0';
//       cnt = strlen(str_int) - 1;
//       while (str_int[cnt] == '0') {
//         str_int[cnt--] = '\0';
//       }
//     } else {
//       while (str_int[cnt] == '0') {
//         str_int[cnt--] = '\0';
//       }
//     }
//   }
//   exp = (strlen(str_int) - exp);
//   s21_set_scale(decimal_num, exp);

//   return atoi(str_int);
// }

extern int s21_from_float_to_decimal(float src, s21_decimal *dst) {
    int status = OK;
    int flag_minus = FALSE;

    if (dst && !is_inf(src) && !is_nan(src)) {
        s21_init_decimal(dst);

        if (src < 0) {
            src = -src;
            flag_minus = TRUE;
        }

        float fl_int;
        float fl_fract = modff(src, &fl_int);

        int int_part = (int)fl_int;
        int scale = s21_float_format(int_part, fl_fract, dst);

        s21_set_scale(dst, scale);
        if (flag_minus) {
            s21_set_bit(dst, 127, 1);
        }
    } else {
        if (dst) s21_init_decimal(dst);
        status = ERROR;
    }

    return status;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
    int status = OK;

    if (dst) {
        uint64_t buffer = 0;
        *dst = 0;

        int scale = s21_get_scale(&src);
        int sign = s21_get_bit(&src, 127);

        buffer = (uint64_t)src.bits[0] + ((uint64_t)src.bits[1] << 32) + ((uint64_t)src.bits[2] << 64);
        *dst = (float)buffer / powf(10.0f, scale);

        if (buffer <= __FLT_MAX__) {
            if (sign) {
                *dst = -*dst;
            }
        } else {
            status = ERROR;
        }
    } else {
        if (dst) *dst = 0.0f;
        status = ERROR;
    }

    return status;
}

int s21_float_format(int int_num, float fract, s21_decimal *decimal_num) {
    int scale = 0;
    s21_init_decimal(decimal_num);

    decimal_num->bits[0] = int_num;

    while (fract > 0.0f && scale < 7) {
        fract *= 10.0f;
        int digit = (int)fract;
        s21_multiply_by_ten(decimal_num);
        decimal_num->bits[0] += digit;
        fract -= digit;
        scale++;
    }

    fract *= 10.0f;
    if ((int)fract >= 5) {
        s21_round_decimal(decimal_num);
    }

    return scale;
}

// void s21_decimal_to_string(char *dst, s21_decimal src) {
//   if (dst) {
//     int flag = FALSE;
//     char tmp[255] = {'\0'};
//     int lenght = 0;
//     for (int cnt = 95; cnt >= 0; cnt--) {  // 95
//       if (s21_get_bit(&src, cnt)) {
//         tmp[cnt] = '1';
//         flag = TRUE;
//         lenght++;
//       } else {
//         if (flag) {
//           tmp[cnt] = '0';
//           lenght++;
//         }
//       }
//     }

//     if (lenght == 0) {
//       dst[0] = '0';
//     }

//     for (size_t i = 0, j = strlen(tmp) - 1; i < strlen(tmp);
//          i++, j--) {  // разворачиваем строку
//       dst[i] = tmp[j];
//     }
//   }
// }

// s21_decimal s21_string_to_decimal(char *str) {
//   s21_decimal result;
//   s21_init_decimal(&result);

//   char tmp[255] = {'\0'};
//   for (size_t i = 0, j = strlen(str) - 1; i < strlen(str);
//        i++, j--) {  // разворачиваем строку
//     tmp[i] = str[j];
//   }

//   for (int cnt = 0; cnt < 96; cnt++) {
//     if (tmp[cnt] == '1') {
//       s21_set_bit(&result, cnt, 1);
//     } else {
//       s21_set_bit(&result, cnt, 0);
//     }
//   }

//   return result;
// }

void s21_decimal_to_string(char *dst, s21_decimal src) {
    if (dst) {
        int index = 0;
        int leading_zero = TRUE;

        for (int i = 95; i >= 0; i--) {
            if (s21_get_bit(&src, i)) {
                leading_zero = FALSE;
                dst[index++] = '1';
            } else if (!leading_zero) {
                dst[index++] = '0';
            }
        }

        // Если все биты равны нулю, то записываем "0"
        if (index == 0) {
            dst[index++] = '0';
        }

        dst[index] = '\0';
    }
}

s21_decimal s21_string_to_decimal(const char *str) {
    s21_decimal result;
    s21_init_decimal(&result);

    size_t len = strlen(str);
    for (size_t i = 0; i < len; i++) {
        if (str[i] == '1') {
            s21_set_bit(&result, len - i - 1, 1);
        }
    }

    return result;
}
