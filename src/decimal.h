#ifndef INC_DECIMAL_H
#define INC_DECIMAL_H

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define SIZE_DECIMAL 4
#define HIGHEST_BIT_IN_32_BIT_PART 31
#define COUNT_BITS_IN_PART 32
#define START_SCALE_BIT 16
#define LAST_SCALE_BIT 23
#define MAX_HIGHT_BIT 95
#define MAX_POWER 28
#define BUFF_SIZE 128

#define decimal_abs(x) ((x) < 0) ? (-(x)) : ((x))

#define DECIMAL_MAX                           \
  (decimal_t) {                               \
    { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0 } \
  }
#define DECIMAL_MIN                                                         \
  (decimal_t) {                                                             \
    { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 1 << HIGHEST_BIT_IN_32_BIT_PART } \
  }

typedef struct {
  int bits[SIZE_DECIMAL];
} decimal_t;

typedef enum {
  ARITHMETHIC_OK,
  ARITHMETHIC_BIG_INFINITY,
  ARITHMETHIC_SMALL_INFINITY,
  ARITHMETHIC_ZERO_DIV
} ARITHMETHIC_RES;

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
extern int decimal_add(decimal_t value_1, decimal_t value_2, decimal_t *result);

// Вычитание
extern int decimal_sub(decimal_t value_1, decimal_t value_2, decimal_t *result);

// Умножение
extern int decimal_mul(decimal_t value_1, decimal_t value_2, decimal_t *result);

// Деление
extern int decimal_div(decimal_t value_1, decimal_t value_2, decimal_t *result);

/*Возвращаемое значение:
 * FALSE - не меньше
 * TRUE - меньше
 */
extern int decimal_is_less(decimal_t num1, decimal_t num2);

extern int decimal_is_less_or_equal(decimal_t num1, decimal_t num2);

extern int decimal_is_greater(decimal_t num1, decimal_t num2);

extern int decimal_is_greater_or_equal(decimal_t num1, decimal_t num2);

extern int decimal_is_equal(decimal_t num1, decimal_t num2);

extern int decimal_is_not_equal(decimal_t num1, decimal_t num2);

// Возвращаемое значение: 0 - OK || 1 - ошибка конвертации
extern int decimal_from_int(int src, decimal_t *dst);

extern int decimal_from_float(float src, decimal_t *dst);

extern int decimal_to_int(decimal_t src, int *dst);

extern int decimal_to_float(decimal_t src, float *dst);

/*Округляет указанное Decimal число до ближайшего целого числа в сторону
отрицательной бесконечности.
* Возвращаемое значение - код ошибки: 0 - OK || 1 - ошибка вычисления
*/
extern int decimal_floor(decimal_t value, decimal_t *result);

/*Округляет Decimal до ближайшего целого числа.
 * Возвращаемое значение - код ошибки: 0 - OK || 1 - ошибка вычисления
 */
extern int decimal_round(decimal_t value, decimal_t *result);

/*Возвращает целые цифры указанного Decimal числа; любые дробные цифры
  отбрасываются, включая конечные нули.
 * Возвращаемое значение - код ошибки: 0 - OK || 1 - ошибка вычисления
 */
extern int decimal_truncate(decimal_t value, decimal_t *result);

/*Возвращает результат умножения указанного Decimal на -1.
 * Возвращаемое значение - код ошибки: 0 - OK || 1 - ошибка вычисления
 */
extern int decimal_negate(decimal_t value, decimal_t *result);

// ------------------------------------
// Bit Manipulation Functions
// ------------------------------------

int Get_Sign(decimal_t number);
void Set_Sign(decimal_t *number, int sign);
int Get_Scale(decimal_t number);
void Set_Scale(decimal_t *number, int scale);
int Get_Bit(decimal_t number, int bit);
void Set_Bit(decimal_t *number, int bit, int sign);
int Shift_Left(decimal_t *number);
int Shift_Right(decimal_t *number);

// ------------------------------------
// Initialization Functions
// ------------------------------------

void Init_Decimal_Num(decimal_t *number);

// ------------------------------------
// Simple Arithmetic Operations
// ------------------------------------

int Simple_Add(decimal_t value1, decimal_t value2, decimal_t *result);
void Simple_Sub(decimal_t value1, decimal_t value2, decimal_t *result);
int Simple_Mul(decimal_t value1, decimal_t value2, decimal_t *result);
decimal_t Simple_Div(decimal_t value1, decimal_t value2, decimal_t *result);

// ------------------------------------
// Comparison Operations
// ------------------------------------

int Simple_Is_Less(decimal_t num1, decimal_t num2);
int Simple_Is_Equal(decimal_t num1, decimal_t num2);
int Simple_Is_Less_Or_Equal(decimal_t num1, decimal_t num2);
int Simple_Is_Greater(decimal_t num1, decimal_t num2);
int Simple_Is_Greater_Or_Equal(decimal_t num1, decimal_t num2);
int Simple_Is_Not_Equal(decimal_t num1, decimal_t num2);

// ------------------------------------
// Utility Functions
// ------------------------------------

void Bank_Round(decimal_t *value, int count);
void Normalize(decimal_t *num1, decimal_t *num2);

#endif