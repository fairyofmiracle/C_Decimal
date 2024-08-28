#include "s21_decimal.h"

// int s21_equal_compare(
//     s21_decimal num1,
//     s21_decimal num2) {  // для нахождения равенства и неравенства
//   int res = -1;
//   if (s21_get_scale(&num1) > 0 || s21_get_scale(&num2) > 0) {
//     eq_scale(&num1, &num2);
//   }
//   if (num1.bits[3] == num2.bits[3]) {
//     if (num1.bits[2] == num2.bits[2]) {
//       if (num1.bits[1] == num2.bits[1]) {
//         if (num1.bits[0] == num2.bits[0]) {
//           res = 1;  // True
//         } else {
//           res = 0;  // False
//         }
//       } else {
//         res = 0;
//       }
//     } else {
//       res = 0;
//     }
//   } else {
//     res = 0;
//   }
//   return res;
// }

int s21_equal_compare(s21_decimal num1, s21_decimal num2) {
    eq_scale(&num1, &num2);

    return (num1.bits[0] == num2.bits[0] &&
            num1.bits[1] == num2.bits[1] &&
            num1.bits[2] == num2.bits[2] &&
            num1.bits[3] == num2.bits[3]);
}

// int s21_easy_compare(s21_decimal num1,
//                      s21_decimal num2) {  // для сравнения положительных чисел
//   int res = -1;
//   int bit1 = 0;
//   int bit2 = 0;
//   if (s21_get_scale(&num1) > 0 || s21_get_scale(&num2) > 0) {
//     eq_scale(&num1, &num2);
//   }
//   for (int i = 95; i >= 0 && (res != 0 || res != 1); i--) {
//     bit1 = s21_get_bit(&num1, i);
//     bit2 = s21_get_bit(&num2, i);
//     if (bit1 > bit2) {
//       res = 0;  // сравниваем, что меньше, поэтому в данном случае 0 - false
//       break;
//     } else if (bit1 < bit2) {
//       res = 1;
//       break;
//     } else {
//       res = 0;
//     }
//   }
//   return res;
// }

int s21_easy_compare(s21_decimal num1, s21_decimal num2) {
    eq_scale(&num1, &num2);

    for (int i = 95; i >= 0; i--) {
        int bit1 = s21_get_bit(&num1, i);
        int bit2 = s21_get_bit(&num2, i);

        if (bit1 > bit2) return FALSE;
        if (bit1 < bit2) return TRUE;
    }

    return FALSE;
}

// extern int s21_is_less(s21_decimal num1, s21_decimal num2) {
//     int res = -1;
//   int sign1 = s21_get_bit(&num1, 127);
//   int sign2 = s21_get_bit(&num2, 127);
//   if (s21_is_equal(num1, num2)) {  // если равны друг другу, то false
//     res = 0;
//   } else if (sign1 > sign2) {  // 1 - отрицательное, 0 - положительное
//     res = 1;  // положительное больше отрицательного anyway
//   } else if (sign2 > sign1) {
//     res = 0;
//   } else if (sign1 == 1 &&
//              sign2 == 1) {  
    
//     if (s21_easy_compare(num1, num2) == 0) {
//       res = 1;
//     } else {
//       res = 0;
//     }       
//   } else {  
//     res = s21_easy_compare(num1, num2);
//   }
// }

extern int s21_is_less(s21_decimal num1, s21_decimal num2) {
    int sign1 = s21_get_bit(&num1, 127);
    int sign2 = s21_get_bit(&num2, 127);

    if (s21_is_equal(num1, num2)) {
        return FALSE;
    }

    if (sign1 != sign2) {
        return sign1 > sign2;
    }

    int comparison = s21_easy_compare(num1, num2);
    return sign1 == 1 ? !comparison : comparison;
}


extern int s21_is_less_or_equal(s21_decimal num1, s21_decimal num2) {
    return s21_is_less(num1, num2) || s21_is_equal(num1, num2);
}

extern int s21_is_greater(s21_decimal num1, s21_decimal num2) {
    return !s21_is_less_or_equal(num1, num2);
}

extern int s21_is_greater_or_equal(s21_decimal num1, s21_decimal num2) {
    return s21_is_greater(num1, num2) || s21_is_equal(num1, num2);
}

// extern int s21_is_equal(s21_decimal num1, s21_decimal num2) {
//     int res = -1;
//   int sign1 = s21_get_sign(&num1);
//   int sign2 = s21_get_sign(&num2);
//   if (sign1 == sign2) {
//     res = s21_equal_compare(num1, num2);
//   } else {
//     res = 0;
//   }
//   return res;
// }

extern int s21_is_equal(s21_decimal num1, s21_decimal num2) {
    int sign1 = s21_get_sign(&num1);
    int sign2 = s21_get_sign(&num2);
    if (sign1 == sign2) {
        return s21_equal_compare(num1, num2);
    }

    return FALSE;
}

extern int s21_is_not_equal(s21_decimal num1, s21_decimal num2) {  // не равно
  return !s21_is_equal(num1, num2);
}

