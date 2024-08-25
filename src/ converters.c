#include "s21_decimal.h"

extern int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  RESULT res = OK;

  if (dst) {
    // memset(&(decimal_num->bits), 0, sizeof(decimal_num->bits));
    Init_Decimal(dst);
    if (is_negative(src)) {
      Set_Sign(dst, 1);
      dst->bits[LOW_BIT] = -src;
    } else {
      dst->bits[LOW_BIT] = src;
    }

  } else
    res = ERROR;

  return res;
}

// int s21_from_decimal_to_int(s21_decimal *decimal_num, int *int_num) {
//   RESULT res = OK;

//   if (int_num) {
//     uint64_t buffer = 0;
//     *int_num = 0;
//     int scale = Get_Scale(decimal_num);
//     int sign = Get_Bit(decimal_num, COUNT_BITS_IN_DECIMAL - 1);

//     buffer = decimal_num->bits[0] + \
//     ((uint64_t)decimal_num->bits[1] << 32) + ((uint64_t)decimal_num->bits[2] << 64);
//     if (scale != 0) buffer /= (int)pow(10, scale);

//     if (buffer <= INT32_MAX) {
//       buffer = (sign != 0) ? -buffer : buffer;
//       *int_num = (int32_t)buffer;

//     } else {
//       *int_num = 0;
//       res = ERROR;
//     }
//   } else res = ERROR;

//   return res;
// }

extern int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  if (!dst) return ERROR;

  *dst = 0;  // Инициализируем результат
  uint64_t buffer = src.bits[0] | ((uint64_t)src.bits[1] << 32);
  int scale = Get_Scale(&src);
  int sign = Get_Bit(&src, COUNT_BITS_IN_DECIMAL - 1);

  // Масштабирование без использования pow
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

// int s21_from_float_to_decimal(float float_num, s21_decimal *decimal_num) {
//   RESULT status = OK;
//   int flag_minus = FALSE;

//   if (decimal_num && !is_inf(float_num) && !is_nan(float_num)) {
//     init_decimal(decimal_num);

//     if (float_num < 0) {
//       float_num *= -1.0f;
//       flag_minus = TRUE;
//     }

//     float fl_int = 0.0;
//     float fl_fract = modff(float_num, &fl_int);
//     // printf("%f\n", fl_fract);
//     float_num = Float_Format((int)fl_int, fl_fract, decimal_num);
//     int scale_tmp = s21_get_scale(*decimal_num);  // нужен буффер для
//     установленого
//                                           // скейла, после инт->дец пропадает

//     // if (exp != 0) {
//     //     s21_set_scale(dst, exp);
//     // }
//     s21_from_int_to_decimal(float_num, decimal_num);
//     s21_set_scale(decimal_num, scale_tmp);
//     if (flag_minus) {
//       s21_set_bit(decimal_num, 127);
//     }
//   } else {
//     if (decimal_num) init_decimal(decimal_num);
//     status = ERROR;
//   }

//   return status;
// }

extern int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  RESULT status = OK;

  if (!dst || is_inf(src) || is_nan(src)) {
    if (dst) Init_Decimal(dst);
    return ERROR;
  }

  Init_Decimal(dst);

  int is_negative_float_number = is_negative(src);

  if (is_negative_float_number) src = -src;

  int int_part = (int)src;
  float fractional_part = src - int_part;

  int scale = Float_Format(int_part, fractional_part, dst);
  s21_set_scale(dst, scale);

  if (is_negative_float_number) {
    s21_set_bit(dst, COUNT_BITS_IN_DECIMAL - 1);  // Установка бита знака
  }

  return status;
}

int Float_Format(int integer, float fract, s21_decimal *decimal_num) {
  int scale = 0;

  // Работа с целой частью
  Init_Decimal(decimal_num);  // Обнуляем значение перед использованием
  decimal_num->bits[0] = integer;

  while (fract > 0.0f && scale < 7) {  // Ограничиваем масштаб 7 разрядами
    fract *= 10.0f;
    int digit = (int)fract;
    s21_multiply_by_ten(decimal_num);  // Умножаем значение на 10
    decimal_num->bits[0] += digit;  // Добавляем цифру к младшему разряду
    fract -= digit;
    scale++;
  }

  // Округление до 7 знаков после запятой
  fract *= 10.0f;
  if ((int)fract >= 5) {
    s21_round_decimal(decimal_num);  // Округляем значение
  }

  return scale;
}

void s21_multiply_by_ten(s21_decimal *decimal_num) {
  uint64_t carry = 0;
  for (int i = 0; i < SIZE_S21_DECIMAL; i++) {
    uint64_t temp = (uint64_t)decimal_num->bits[i] * 10 + carry;
    decimal_num->bits[i] = (int)(temp & 0xFFFFFFFF);  // Храним младшие 32 бита
    carry = temp >> 32;  // Перенос старших 32 бита
  }
}

void s21_round_decimal(s21_decimal *decimal_num) {
  // Округление производится в зависимости от значения младшего бита
  int i = 0;
  while (i < SIZE_S21_DECIMAL && decimal_num->bits[i] == 0) {
    i++;
  }

  if (i < SIZE_S21_DECIMAL) {
    // Если младший бит не нулевой, увеличиваем значение на 1
    s21_decimal one = {0};
    one.bits[0] = 1;
    // TODO s21_add(decimal_num, &one);
  }
}
