#ifndef INC_S21_DECIMAL__H
#define INC_S21_DECIMAL__H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define TRUE 1
#define FALSE 0
#define SIZE_S21_DECIMAL 4
#define COUNT_BIT_ONE_BYTE 32
#define MASK 0xFF //0b11111111
#define START_SCALE_BIT 16

#define s21_NAN (__builtin_nanf(""))
#define s21_INF (__builtin_inff())
#define is_nan(x) __builtin_isnan(x)
#define is_inf(x) __builtin_isinf(x)

#define DECIMAL_MAX (s21_decimal) { { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0 } }
#define DECIMAL_MIN (s21_decimal) { { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 1 << 31 } }

typedef struct {
    int bits[SIZE_S21_DECIMAL];
} s21_decimal;

typedef enum {
  ARITHMETHIC_OK,
  ARITHMETHIC_BIG_INFINITY,
  ARITHMETHIC_SMALL_INFINITY,
  ARITHMETHIC_ZERO_DIV
} ARITHMETHIC_ERROR;

typedef enum {
  OK,
  ERROR,
} RESULT;

/* Функции возвращают код ошибки:
 *0 - OK
 *1 - число слишком велико или равно бесконечности
 *2 - число слишком мало или равно отрицательной бесконечности
 *3 - деление на 0
 */

// Сложение 
extern int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

// Вычитание
extern int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

// Умножение
extern int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

// Деление
extern int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);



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


#endif