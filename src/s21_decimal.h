#ifndef INC_S21_DECIMAL__H
#define INC_S21_DECIMAL__H

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define SIZE_S21_DECIMAL 4
#define COUNT_BITS_IN_PART 32
#define COUNT_BITS_IN_DECIMAL 128
#define MASK 0xFF  // 0b11111111
#define START_SCALE_BIT 16
#define MAX_HIGHT_BIT 96
#define MAX_BIT 0xFFFFFFFF
#define MAX_POWER 28

#define s21_NAN (__builtin_nanf(""))
#define s21_INF (__builtin_inff())
#define is_nan(x) __builtin_isnan(x)
#define is_inf(x) __builtin_isinf(x)
#define is_negative(x) ((x) < 0)
#define s21_abs(x) ((x) < 0) ? (-(x)) : ((x))

#define DECIMAL_MAX                           \
  (s21_decimal) {                             \
    { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0 } \
  }
#define DECIMAL_MIN                                                     \
  (s21_decimal) {                                                       \
    { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 1 << COUNT_BITS_IN_PART - 1 } \
  }

typedef struct {
  int bits[SIZE_S21_DECIMAL];
} s21_decimal;

typedef enum {
  ARITHMETHIC_OK,
  ARITHMETHIC_BIG_INFINITY,
  ARITHMETHIC_SMALL_INFINITY,
  ARITHMETHIC_ZERO_DIV
} ARITHMETHIC_RES;

typedef enum ARITHMETIC_OPERATIONS{ PLUS, MIN, MUL, DIV } ARITHMETIC_OPERATIONS;

typedef enum {
  OK,
  ERROR,
} RESULT;

typedef enum { LOW_BIT, MID_BIT, HIGH_BIT, SCALE } BITS;

/* Функции возвращают код ошибки:
 *0 - OK
 *1 - число слишком велико или равно бесконечности
 *2 - число слишком мало или равно отрицательной бесконечности
 *3 - деление на 0
 */

// Сложение
extern int s21_add(s21_decimal value_1, s21_decimal value_2,
                   s21_decimal *result);

// Вычитание
extern int s21_sub(s21_decimal value_1, s21_decimal value_2,
                   s21_decimal *result);

// Умножение
extern int s21_mul(s21_decimal value_1, s21_decimal value_2,
                   s21_decimal *result);

// Деление
extern int s21_div(s21_decimal value_1, s21_decimal value_2,
                   s21_decimal *result);

/*Возвращаемое значение:
 * FALSE - не меньше
 * TRUE - меньше
 */
extern int s21_is_less(s21_decimal num1, s21_decimal num2);

extern int s21_is_less_or_equal(s21_decimal num1, s21_decimal num2);

extern int s21_is_greater(s21_decimal num1, s21_decimal num2);

extern int s21_is_greater_or_equal(s21_decimal num1, s21_decimal num2);

extern int s21_is_equal(s21_decimal num1, s21_decimal num2);

extern int s21_is_not_equal(s21_decimal num1, s21_decimal num2);

// Возвращаемое значение: 0 - OK || 1 - ошибка конвертации
extern int s21_from_int_to_decimal(int src, s21_decimal *dst);

extern int s21_from_float_to_decimal(float src, s21_decimal *dst);

extern int s21_from_decimal_to_int(s21_decimal src, int *dst);

extern int s21_from_decimal_to_float(s21_decimal src, float *dst);

/*Округляет указанное Decimal число до ближайшего целого числа в сторону
отрицательной бесконечности.
* Возвращаемое значение - код ошибки: 0 - OK || 1 - ошибка вычисления
*/
extern int s21_floor(s21_decimal value, s21_decimal *result);

/*Округляет Decimal до ближайшего целого числа.
 * Возвращаемое значение - код ошибки: 0 - OK || 1 - ошибка вычисления
 */
extern int s21_round(s21_decimal value, s21_decimal *result);

/*Возвращает целые цифры указанного Decimal числа; любые дробные цифры
  отбрасываются, включая конечные нули.
 * Возвращаемое значение - код ошибки: 0 - OK || 1 - ошибка вычисления
 */
extern int s21_truncate(s21_decimal value, s21_decimal *result);

/*Возвращает результат умножения указанного Decimal на -1.
 * Возвращаемое значение - код ошибки: 0 - OK || 1 - ошибка вычисления
 */
extern int s21_negate(s21_decimal value, s21_decimal *result);

///////////////////////////////////////////
// Bitwise Operations
///////////////////////////////////////////

int s21_get_bit(int value, int bit_order);
void s21_set_bit(int *value, int bit_order, int is_set);

void s21_dec_set_bit(s21_decimal *value, int bit_order, int bit);

int s21_dec_get_bit(s21_decimal *value, int bit_order);

///////////////////////////////////////////
// Initialization
///////////////////////////////////////////

s21_decimal s21_zero();
void s21_clean_zero(s21_decimal *val);
s21_decimal s21_one();
s21_decimal s21_ten();

///////////////////////////////////////////
// Sign Management
///////////////////////////////////////////

void s21_set_sign(s21_decimal *dst, int bit);

int s21_get_sign(s21_decimal *value);

///////////////////////////////////////////
// Power Management
///////////////////////////////////////////

int s21_get_power(s21_decimal *value);

void s21_set_power(s21_decimal *value, int power);

int s21_normalize(s21_decimal *val_1, s21_decimal *val_2, s21_decimal **lp, s21_decimal **gp);

int s21_bank_round_cond(s21_decimal *high, s21_decimal low, int pow, int cont);

int s21_comparator(s21_decimal *val_1, s21_decimal *val_2, int is_greater, int (*f_comp)(s21_decimal *, s21_decimal *));

void s21_bank_round(s21_decimal *value, int pow, int cont);

///////////////////////////////////////////
// Comparison Operations
///////////////////////////////////////////

int s21_is_zero(s21_decimal *value);

int s21_is_m_equal(s21_decimal *val_1, s21_decimal *val_2);

int s21_is_m_greater_or_equal(s21_decimal *val_1, s21_decimal *val_2);

int s21_is_m_greater(s21_decimal *val_1, s21_decimal *val_2);

int s21_is_m_less_or_equal(s21_decimal *val_1, s21_decimal *val_2);
int s21_is_m_less(s21_decimal *val_1, s21_decimal *val_2);

int s21_is_m_not_equal(s21_decimal *val_1, s21_decimal *val_2);

///////////////////////////////////////////
// Arithmetic Operations
///////////////////////////////////////////

int s21_dec_s_lshift(s21_decimal *value, int ign_loss);

int s21_dec_lshift(s21_decimal *value, int shift);

int s21_add_with_ovf(int value_1, int value_2, int *result);

int s21_m_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

void s21_m_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

s21_decimal s21_m_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_m_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

s21_decimal s21_inverse(s21_decimal *value);

int s21_dec_log2(s21_decimal *value, s21_decimal *square, s21_decimal base);

int s21_log(s21_decimal value);

s21_decimal s21_m_pow(s21_decimal value, int pow);

#endif