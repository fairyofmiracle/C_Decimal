#include <check.h>
#include <stdlib.h>
#include "../s21_decimal.h"

#define LENGTH(X) sizeof(X) / sizeof(X[0])

s21_decimal s21_ints_to_decimal(int *value, int power, int sign);
s21_decimal s21_long_to_decimal(long long value, int power, int sign);
float Rand_R(float a, float b);

static void common_add_test(int m1[3], int p1, int m2[3], int p2, int mr[3],
                            int pr);
static void common_sub_test(int m1[3], int p1, int m2[3], int p2, int mr[3],
                            int pr, int sr);
static void common_error_test(int m1[3], int p1, int m2[3], int p2);

START_TEST(full_mantissa_0) {
  int mvs[] = {-1, -1, -1};
  int mr[] = {858993459, 858993459, 858993459};
  common_add_test(mvs, 1, mvs, 1, mr, 0);
}
END_TEST

START_TEST(non_scalable) {
  int mv1[] = {-1726311213, 565465366,
               458420333};  // 84563625634643644536467.34547
  int mv2[] = {1911306582, 1425302170,
               1758170728};  // 3243252546342523423423.5435350
  int mr[] = {783882884, 1782309231,
              476002040};  // 87806878180986167959890.88900
  common_add_test(mv1, 5, mv2, 7, mr, 5);
}
END_TEST

START_TEST(full_mantissa_1) {
  int mv1[] = {837546, 0, 0};
  int mv2[] = {-1, -1, -1};
  int mr[] = {-1634232318, -1717986919, 429496729};
  common_add_test(mv1, 4, mv2, 7, mr, 6);
}
END_TEST

START_TEST(full_m_non_s_0) {
  int mv1[] = {837546, 0, 0};
  int mv2[] = {-1, -1, -1};
  int mr[] = {-1717986835, -1717986919,
              429496729};  // 7922816251426433759354395117
  common_add_test(mv1, 4, mv2, 1, mr, 0);
}
END_TEST

START_TEST(full_m_non_s_1) {
  int mv1[] = {830546, 0, 0};
  int mv2[] = {-2, -1, -1};
  int mr[] = {-1717986836, -1717986919,
              429496729};  // 7922816251426433759354395116
  common_add_test(mv1, 4, mv2, 1, mr, 0);
}
END_TEST

START_TEST(zeros_sum) {
  int vs[] = {0, 0, 0};
  common_add_test(vs, 5, vs, 28, vs, 0);
}
END_TEST

START_TEST(same_values) {
  int mvs[] = {-1, -1, -1};
  int mr[] = {0, 0, 0};
  common_sub_test(mvs, 4, mvs, 4, mr, 0, 0);
}

START_TEST(zeros_sub) {
  int vs[] = {0, 0, 0};
  common_sub_test(vs, 28, vs, 0, vs, 5, 1);
}
END_TEST

START_TEST(low_great_0) {
  int mv1[] = {832546, 0, 0};
  int mv2[] = {1879048230, -1291644761,
               -500259693};  // 700000000000000000000000000.38
  int mr[] = {1879039905, -1291644761,
              -500259693};  // -699999999999999999999999917.13
  common_sub_test(mv1, 4, mv2, 2, mr, 2, 1);
}
END_TEST

START_TEST(low_great_1) {
  int mv1[] = {345251, 0, 0};
  int mv2[] = {-885420103, 2031826949, 28};  // 700000000000000000000000000.38
  int mr[] = {-885765354, 2031826949, 28};   // -699999999999999999999999917.13
  common_sub_test(mv1, 0, mv2, 0, mr, 0, 1);
}
END_TEST

START_TEST(ovf_0) {
  int mv1[] = {-1, -1, -1};
  int mv2[] = {1, 0, 0};
  common_error_test(mv1, 0, mv2, 0);
}
END_TEST

START_TEST(ovf_1) {
  int mv1[] = {-2, -1, -1};
  int mv2[] = {15, 0, 0};
  common_error_test(mv1, 0, mv2, 1);
}
END_TEST

Suite *s21_add_suite() {
  Suite *s = suite_create("s21_add");

  TCase *tc_add = tcase_create("ADD");
  tcase_add_test(tc_add, full_mantissa_0);
  tcase_add_test(tc_add, full_mantissa_1);
  tcase_add_test(tc_add, non_scalable);
  tcase_add_test(tc_add, full_m_non_s_0);
  tcase_add_test(tc_add, full_m_non_s_1);
  tcase_add_test(tc_add, zeros_sum);
  suite_add_tcase(s, tc_add);

  TCase *tc_sub = tcase_create("SUB");
  tcase_add_test(tc_sub, same_values);
  tcase_add_test(tc_sub, zeros_sub);
  tcase_add_test(tc_sub, low_great_0);
  tcase_add_test(tc_sub, low_great_1);
  suite_add_tcase(s, tc_sub);

  TCase *tc_fail = tcase_create("FAIL");
  tcase_add_test(tc_fail, ovf_0);
  tcase_add_test(tc_fail, ovf_1);
  suite_add_tcase(s, tc_fail);

  return s;
}

static void common_error_test(int m1[3], int p1, int m2[3], int p2) {
  s21_decimal vals[] = {s21_ints_to_decimal(m1, p1, 0),
                        s21_ints_to_decimal(m2, p2, 0)};
  for (int i = 0; i < 2; i++) {
    s21_set_sign(vals, i);
    s21_set_sign(vals + 1, i);
    for (int j = 0; j < 2; j++) {
      s21_decimal tmp;
      int out = s21_add(vals[j], vals[(j + 1) % 2], &tmp);
      if (i) {
        ck_assert(out == 2);
      } else {
        ck_assert(out == 1);
      }
    }
  }
}

static void common_add_test(int m1[3], int p1, int m2[3], int p2, int mr[3],
                            int pr) {
  s21_decimal vals[] = {s21_ints_to_decimal(m1, p1, 0),
                        s21_ints_to_decimal(m2, p2, 0)};
  s21_decimal tresult = s21_ints_to_decimal(mr, pr, 0);
  for (int j = 0; j < 2; j++) {
    for (int i = 0; i < 2; i++) {
      s21_set_sign(vals + j, i);
      s21_set_sign(vals + (j + 1) % 2, i);
      s21_decimal result;
      ck_assert(!s21_add(vals[j], vals[(j + 1) % 2], &result));
      ck_assert(s21_is_m_equal(&result, &tresult));
      if (!s21_is_zero(&result)) {
        ck_assert(s21_get_power(&result) == pr);
        ck_assert(s21_get_sign(&result) == i);
      }
    }
  }
}

static void common_sub_test(int m1[3], int p1, int m2[3], int p2, int mr[3],
                            int pr, int sr) {
  s21_decimal vals[] = {s21_ints_to_decimal(m1, p1, 0),
                        s21_ints_to_decimal(m2, p2, 0)};
  s21_decimal tresult = s21_ints_to_decimal(mr, pr, sr);
  for (int i = 0; i < 2; i++) {
    s21_decimal result;
    s21_set_sign(vals, i);
    s21_set_sign(vals + 1, (i + 1) % 2);
    ck_assert(!s21_add(vals[0], vals[1], &result));
    ck_assert(s21_is_m_equal(&result, &tresult));
    if (!s21_is_zero(&result)) {
      ck_assert(s21_get_power(&result) == pr);
      ck_assert(s21_get_sign(&result) == (sr ^ i));
    }
  }
}

static int t_zero_1_values[][3] = {
    {0}, {1, 0, 0}, {8, 0, 0}, {5, 0, 0}, {50000, 0, 0}, {1, 0, 0}, {2, 0, 0}};
static int t_zero_1_powers[] = {0, 0, 1, 28, 5, 28, 28};

static int t_zero_2_values[][3] = {
    {6, 0, 0},
    {-1, -1, -1},
    {1073741824, -124515964, -2126562952},  // 4E28
    {10, 0, 0},
    {268435456, 1042612833, 542101086},  // 1E28
    {3, 0, 0},
    {30, 0, 0}};
static int t_zero_2_powers[] = {0, 0, 0, 0, 0, 0, 0};

static int t_default_1_values[][3] = {
    {55356, 0, 0},
    {55356, 0, 0},
    {55346, 0, 0},
    {45346, 0, 0},
    {8, 0, 0},
    {1, 0, 0},
    {2, 0, 0},
    {3, 0, 0},
    {-1, -1, -1},
    {1751957861, -914647108, -580881030},  // 68512798831099901989224235365
    {25, 0, 0},
    {8, 0, 0},
    {2, 0, 0},
    {5, 0, 0},
    {16, 0, 0},
    {14, 0, 0},
    {-1, -1, -1},
    {50, 0, 0},
    {5, 0, 0},
    {-805306366, 1067516025, 108420217}};
static int t_default_1_powers[] = {4, 3, 1,  4, 3, 0, 0, 0, 0, 0,
                                   0, 0, 28, 0, 0, 0, 0, 0, 0, 28};

static int t_default_2_values[][3] = {
    {268435456, 1042612833, 542101086},     // 1E28
    {268435456, 1042612833, 542101086},     // 1E28
    {268435456, 1042612833, 542101086},     // 1E28
    {268435456, 1042612833, 542101086},     // 1E28
    {1073741824, -124515964, -2126562952},  // 4E28
    {3, 0, 0},
    {3, 0, 0},
    {7, 0, 0},
    {-1, -1, -1},
    {94310055, 0, 0},
    {500, 0, 0},
    {1073741824, -124515964, -2126562952},  // 4E28
    {3, 0, 0},
    {1, 0, 0},
    {2, 0, 0},
    {2, 0, 0},
    {268435456, 1042612833, 542101086},  // 1E28
    {11, 0, 0},
    {11, 0, 0},
    {4, 0, 0}};
static int t_default_2_powers[] = {0, 0,  0, 0, 3,  0,  0,  0, 0, 0,
                                   0, 14, 0, 4, 27, 28, 28, 0, 0, 0};

static int t_default_res_values[][3] = {
    {6, 0, 0},
    {55, 0, 0},
    {5535, 0, 0},
    {5, 0, 0},
    {2, 0, 0},
    {89478485, 347537611, 180700362},      // (3)
    {178956971, 695075222, 361400724},     // (6)
    {-1112089746, -166732686, 232329036},  // 3/7
    {1, 0, 0},
    {-1244373741, 1639205659, 39},
    {5, 0, 0},
    {2, 0, 0},
    {1, 0, 0},
    {50000, 0, 0},
    {1073741824, -24903193, 433680868},     // 8E27
    {1879048192, -1291644761, -500259693},  // 7E28
    {-1, -1, -1},
    {48806447, -1898527489, -1830871450},
    {1293370833, -1478342938, 246409584},
    {5, 0, 0}};
static int t_default_res_powers[] = {28, 28, 28, 28, 28, 28, 28, 28, 0,  0,
                                     2,  14, 28, 0,  0,  0,  0,  28, 28, 2};

static int t_err_1_values[][3] = {
    {-1, -1, -1},
    {16, 0, 0},
    {0},
    {-1, -1, -1},
    {1211279220, 806217, 0}  // 3462676859758452
};
static int t_err_1_powers[] = {28, 0, 0, 0, 0};

static int t_err_2_values[][3] = {{0},
                                  {2, 0, 0},
                                  {0},
                                  {268435455, 1042612833, 542101086},  // (9)E27
                                  {2, 0, 0}};
static int t_err_2_powers[] = {5, 28, 28, 28, 14};

START_TEST(s21_div_zero) {
  s21_decimal value1 =
      s21_ints_to_decimal(t_zero_1_values[_i], t_zero_1_powers[_i], 0);
  s21_decimal value2 =
      s21_ints_to_decimal(t_zero_2_values[_i], t_zero_2_powers[_i], 0);
  s21_decimal result;
  ck_assert(!s21_div(value1, value2, &result));
  ck_assert(s21_is_zero(&result));
}
END_TEST

START_TEST(s21_div_default) {
  s21_decimal value1 =
      s21_ints_to_decimal(t_default_1_values[_i], t_default_1_powers[_i], 0);
  s21_decimal value2 =
      s21_ints_to_decimal(t_default_2_values[_i], t_default_2_powers[_i], 0);
  s21_decimal tresult = s21_ints_to_decimal((int *)t_default_res_values[_i],
                                            t_default_res_powers[_i], 0);
  for (int i = 0; i < 2; i++) {
    s21_set_sign(&value1, i);
    int rs = (i + 1) % 2;
    s21_set_sign(&value2, rs);
    rs ^= i;
    s21_decimal result;
    ck_assert(!s21_div(value1, value2, &result));
    ck_assert(s21_is_m_equal(&result, &tresult));
    ck_assert(s21_get_power(&result) == s21_get_power(&tresult));
    ck_assert(s21_get_sign(&result) == rs);
  }
}
END_TEST

START_TEST(s21_div_err) {
  s21_decimal value1 =
      s21_ints_to_decimal(t_err_1_values[_i], t_err_1_powers[_i], 0);
  s21_decimal value2 =
      s21_ints_to_decimal(t_err_2_values[_i], t_err_2_powers[_i], 0);
  for (int i = 0; i < 4; i++) {
    int s1 = s21_get_bit(i, 0);
    int s2 = s21_get_bit(i, 1);
    s21_set_sign(&value1, s1);
    s21_set_sign(&value2, s2);
    int rs = s1 ^ s2;
    s21_decimal result;
    int out;
    ck_assert((out = s21_div(value1, value2, &result)));
    if (s21_is_zero(&value2)) {
      ck_assert(out == 3);
    } else if (rs) {
      ck_assert(out == 2);
    } else {
      ck_assert(out == 1);
    }
  }
}
END_TEST

Suite *s21_div_suite() {
  Suite *s = suite_create("s21_div");

  TCase *tc_zero = tcase_create("ZERO");
  tcase_add_loop_test(tc_zero, s21_div_zero, 0, LENGTH(t_zero_1_powers));
  suite_add_tcase(s, tc_zero);

  TCase *tc_default = tcase_create("DEFAULT");
  tcase_add_loop_test(tc_default, s21_div_default, 0,
                      LENGTH(t_default_1_powers) - 1);
  suite_add_tcase(s, tc_default);

  TCase *tc_error = tcase_create("ERROR");
  tcase_add_loop_test(tc_error, s21_div_err, 0, LENGTH(t_err_1_powers));
  suite_add_tcase(s, tc_error);

  return s;
}

static long long t_zero_args1_values[] = {0, 10, 0, 1, 10000000000000, 1};
static int t_zero_args1_powers[] = {0, 0, 0, 28, 28, 28};
static long long t_zero_args2_values[] = {10, 0, 0, 5, 100000000000000, 1};
static int t_zero_args2_powers[] = {0, 0, 0, 1, 28, 28};

static int t_default_args1_values[][3] = {
    {0, 0, -2147483648},  //                      0
    {15, 0, 0},           //                               1
    {25, 0, 0},           //                               2
    {24, 0, 0},           //                               3
    {26, 0, 0},           //                               4
    {-1, -1, -1},         //                             5   79E27
    {1073741824, -124515964, -2126562952},  //    6   4E28
    {1073741824, -124515964, -2126562952},  //    7   4E28
    {1342177280, 918096869, -1584461865},   //     8   5E28
    {805306368, -1167128797, 1626303258},   //     9   3E28
    {1073741824, -124515964, -2126562952},  //   10   4E28
    {-1, -1, -1},   //                            11   79E27
    {-1, -1, -1}};  //                           12   79E27
//                                     0  1   2   3   4   5  6   7   8   9   10
//                                     11  12
static int t_default_args1_powers[] = {0,  28, 28, 28, 28, 0, 14,
                                       14, 14, 14, 14, 28, 15};

static int t_default_args2_values[][3] = {
    {5, 0, 0},                              //                                0
    {1, 0, 0},                              //                                1
    {1, 0, 0},                              //                                2
    {1, 0, 0},                              //                                3
    {1, 0, 0},                              //                                4
    {268435456, 1042612833, 542101086},     //       5  1E28
    {1073741824, -124515964, -2126562952},  //    6  4E28
    {536870926, 2085225666, 1084202172},    //      7  2E28 + 14
    {536870917, 2085225666, 1084202172},    //      8  2E28 + 5
    {1073741824, -124515964, -2126562952},  //    9  4E28 + 5
    {805306371, -1167128797, 1626303258},   //     10  3E28 + 3
    {-1, -1, -1},   //                             11  79E27
    {-1, -1, -1}};  //                            12  79E27
//                                     0  1  2  3  4  5   6   7   8   9   10  11
//                                     12
static int t_default_args2_powers[] = {1,  1,  1,  1,  1,  28, 15,
                                       15, 15, 15, 15, 28, 14};

static int t_default_res_values[][3] = {
    {0, 0, 1073741824},  //                       0
    {2, 0, 0},           //                                1
    {2, 0, 0},           //                                2
    {2, 0, 0},           //                                3
    {3, 0, 0},           //                                4
    {-1, -1, -1},        //                             5  79E27
    {-2147483648, -49806386, 867361737},  //      6  16E27
    {1073741830, -24903193, 433680868},   //       7  8E27 + 6
    {268435458, 1042612833, 542101086},   //       8  10E27 + 2
    {-536870912, 2110128858, 650521303},  //      9  12E27 + 2
    {-536870911, 2110128858, 650521303},  //      10  12E27 + 1
    {158262358, 899300158, -892143627},   //       11  67.77
    {158262358, 899300158, -892143627}};  //      12  67E27
//                                   0  1   2   3   4   5  6  7  8  9  10 11  0
static int t_default_res_powers[] = {0, 28, 28, 28, 28, 0, 0,
                                     0, 0,  0,  0,  27, 0};

static int t_err_args1_values[][3] = {
    {1105788928, 93132, 0},              //              0   4E14
    {268435456, 1042612833, 542101086},  // 1   1E28
    {-1, -1, -1}};
//                               0
static int t_err_args1_pows[] = {0, 0};
static int t_err_args2_values[][3] = {
    {552894464, 46566, 0},  //               0   2E14
    {100000000, 0, 0},      //                  1   1E8
    {-1, -1, -1}};
//                               0  1
static int t_err_args2_pows[] = {0, 7};

START_TEST(s21_mul_zero) {
  s21_decimal value1 =
      s21_long_to_decimal(t_zero_args1_values[_i], t_zero_args1_powers[_i], 0);
  s21_decimal value2 =
      s21_long_to_decimal(t_zero_args2_values[_i], t_zero_args2_powers[_i], 0);
  s21_decimal result;
  ck_assert(!s21_mul(value1, value2, &result));
  ck_assert(s21_is_zero(&result));
}
END_TEST

START_TEST(s21_mul_default) {
  int *val_args[2] = {(int *)t_default_args1_values,
                      (int *)t_default_args2_values};
  int *pow_args[2] = {(int *)t_default_args1_powers,
                      (int *)t_default_args2_powers};
  for (int i = 0; i < 2; i++) {
    int *val_arg1 = val_args[i];
    int *pow_arg1 = pow_args[i];
    int *val_arg2 = val_args[(i + 1) % 2];
    int *pow_arg2 = pow_args[(i + 1) % 2];
    for (int j = 0; j < 4; j++) {
      int s1 = s21_get_bit(j, 0);
      int s2 = s21_get_bit(j, 1);
      int sr = s1 ^ s2;
      s21_decimal value1 =
          s21_ints_to_decimal(val_arg1 + 3 * _i, pow_arg1[_i], s1);
      s21_decimal value2 =
          s21_ints_to_decimal(val_arg2 + 3 * _i, pow_arg2[_i], s2);
      s21_decimal tresult = s21_ints_to_decimal(t_default_res_values[_i],
                                                t_default_res_powers[_i], sr);
      s21_decimal result;
      ck_assert(!s21_mul(value1, value2, &result));
      ck_assert(s21_is_m_equal(&result, &tresult));
      ck_assert(s21_get_power(&result) == t_default_res_powers[_i]);
      ck_assert(s21_get_sign(&result) == sr);
    }
  }
}
END_TEST

START_TEST(s21_mul_error) {
  int *val_args[2] = {(int *)t_err_args1_values, (int *)t_err_args2_values};
  int *pow_args[2] = {(int *)t_err_args1_pows, (int *)t_err_args2_pows};
  for (int i = 0; i < 2; i++) {
    int *val_arg1 = val_args[i];
    int *pow_arg1 = pow_args[i];
    int *val_arg2 = val_args[(i + 1) % 2];
    int *pow_arg2 = pow_args[(i + 1) % 2];
    for (int j = 0; j < 4; j++) {
      int s1 = s21_get_bit(j, 0);
      int s2 = s21_get_bit(j, 1);
      int sr = s1 ^ s2;
      s21_decimal value1 =
          s21_ints_to_decimal(val_arg1 + 3 * _i, pow_arg1[_i], s1);
      s21_decimal value2 =
          s21_ints_to_decimal(val_arg2 + 3 * _i, pow_arg2[_i], s2);
      s21_decimal tmp;
      int result = s21_mul(value1, value2, &tmp);
      if (sr) {
        ck_assert(result == 2);
      } else {
        ck_assert(result == 1);
      }
    }
  }
}
END_TEST

Suite *s21_mul_suite() {
  Suite *s = suite_create("s21_mul");

  TCase *tc_zero = tcase_create("ZERO");
  tcase_add_loop_test(tc_zero, s21_mul_zero, 0, LENGTH(t_zero_args1_powers));
  suite_add_tcase(s, tc_zero);

  TCase *tc_default = tcase_create("DEFAULT");
  tcase_add_loop_test(tc_default, s21_mul_default, 0,
                      LENGTH(t_default_args1_powers));
  suite_add_tcase(s, tc_default);

  TCase *tc_error = tcase_create("ERROR");
  tcase_add_loop_test(tc_error, s21_mul_error, 0, LENGTH(t_err_args1_pows));
  suite_add_tcase(s, tc_error);

  return s;
}

static void common_add_test(int m1[3], int p1, int m2[3], int p2, int mr[3],
                            int pr);
static void common_sub_test(int m1[3], int p1, int m2[3], int p2, int mr[3],
                            int pr, int sr);
static void common_error_test(int m1[3], int p1, int m2[3], int p2);

START_TEST(full_mantissa_0) {
  int mvs[] = {-1, -1, -1};
  int mr[] = {858993459, 858993459, 858993459};
  common_add_test(mvs, 1, mvs, 1, mr, 0);
}
END_TEST

START_TEST(non_scalable) {
  int mv1[] = {-1726311213, 565465366,
               458420333};  // 84563625634643644536467.34547
  int mv2[] = {1911306582, 1425302170,
               1758170728};  // 3243252546342523423423.5435350
  int mr[] = {783882884, 1782309231,
              476002040};  // 87806878180986167959890.88900
  common_add_test(mv1, 5, mv2, 7, mr, 5);
}
END_TEST

START_TEST(full_mantissa_1) {
  int mv1[] = {837546, 0, 0};
  int mv2[] = {-1, -1, -1};
  int mr[] = {-1634232318, -1717986919, 429496729};
  common_add_test(mv1, 4, mv2, 7, mr, 6);
}
END_TEST

START_TEST(full_m_non_s_0) {
  int mv1[] = {837546, 0, 0};
  int mv2[] = {-1, -1, -1};
  int mr[] = {-1717986835, -1717986919,
              429496729};  // 7922816251426433759354395117
  common_add_test(mv1, 4, mv2, 1, mr, 0);
}
END_TEST

START_TEST(full_m_non_s_1) {
  int mv1[] = {830546, 0, 0};
  int mv2[] = {-2, -1, -1};
  int mr[] = {-1717986836, -1717986919,
              429496729};  // 7922816251426433759354395116
  common_add_test(mv1, 4, mv2, 1, mr, 0);
}
END_TEST

START_TEST(zeros_sum) {
  int vs[] = {0, 0, 0};
  common_add_test(vs, 5, vs, 28, vs, 0);
}
END_TEST

START_TEST(same_values) {
  int mvs[] = {-1, -1, -1};
  int mr[] = {0, 0, 0};
  common_sub_test(mvs, 4, mvs, 4, mr, 0, 0);
}

START_TEST(zeros_sub) {
  int vs[] = {0, 0, 0};
  common_sub_test(vs, 28, vs, 0, vs, 5, 1);
}
END_TEST

START_TEST(low_great) {
  int mv1[] = {832546, 0, 0};
  int mv2[] = {1879048230, -1291644761,
               -500259693};  // 700000000000000000000000000.38
  int mr[] = {1879039905, -1291644761,
              -500259693};  // -699999999999999999999999917.13
  common_sub_test(mv1, 4, mv2, 2, mr, 2, 1);
}
END_TEST

START_TEST(ovf_0) {
  int mv1[] = {-1, -1, -1};
  int mv2[] = {1, 0, 0};
  common_error_test(mv1, 0, mv2, 0);
}
END_TEST

START_TEST(ovf_1) {
  int mv1[] = {-2, -1, -1};
  int mv2[] = {15, 0, 0};
  common_error_test(mv1, 0, mv2, 1);
}
END_TEST

Suite *s21_sub_suite() {
  Suite *s = suite_create("s21_sub");

  TCase *tc_add = tcase_create("ADD");
  tcase_add_test(tc_add, full_mantissa_0);
  tcase_add_test(tc_add, full_mantissa_1);
  tcase_add_test(tc_add, non_scalable);
  tcase_add_test(tc_add, full_m_non_s_0);
  tcase_add_test(tc_add, full_m_non_s_1);
  tcase_add_test(tc_add, zeros_sum);
  suite_add_tcase(s, tc_add);

  TCase *tc_sub = tcase_create("SUB");
  tcase_add_test(tc_sub, same_values);
  tcase_add_test(tc_sub, zeros_sub);
  tcase_add_test(tc_sub, low_great);
  suite_add_tcase(s, tc_sub);

  TCase *tc_fail = tcase_create("FAIL");
  tcase_add_test(tc_fail, ovf_0);
  tcase_add_test(tc_fail, ovf_1);
  suite_add_tcase(s, tc_fail);

  return s;
}

static void common_error_test(int m1[3], int p1, int m2[3], int p2) {
  s21_decimal vals[] = {s21_ints_to_decimal(m1, p1, 0),
                        s21_ints_to_decimal(m2, p2, 1)};
  for (int j = 0; j < 2; j++) {
    s21_decimal tmp;
    int out = s21_sub(vals[j], vals[(j + 1) % 2], &tmp);
    if (j) {
      ck_assert(out == 2);
    } else {
      ck_assert(out == 1);
    }
  }
}

static void common_add_test(int m1[3], int p1, int m2[3], int p2, int mr[3],
                            int pr) {
  s21_decimal vals[] = {s21_ints_to_decimal(m1, p1, 0),
                        s21_ints_to_decimal(m2, p2, 0)};
  s21_decimal tresult = s21_ints_to_decimal(mr, pr, 0);
  for (int i = 0; i < 2; i++) {
    s21_set_sign(vals, i);
    s21_set_sign(vals + 1, (i + 1) % 2);
    for (int j = 0; j < 2; j++) {
      s21_decimal result;
      ck_assert(!s21_sub(vals[j], vals[(j + 1) % 2], &result));
      ck_assert(s21_is_m_equal(&result, &tresult));
      if (!s21_is_zero(&result)) {
        ck_assert(s21_get_power(&result) == pr);
        ck_assert(s21_get_sign(&result) == s21_get_sign(vals + j));
      }
    }
  }
}

static void common_sub_test(int m1[3], int p1, int m2[3], int p2, int mr[3],
                            int pr, int sr) {
  s21_decimal vals[] = {s21_ints_to_decimal(m1, p1, 0),
                        s21_ints_to_decimal(m2, p2, 0)};
  s21_decimal tresult = s21_ints_to_decimal(mr, pr, sr);
  for (int i = 0; i < 2; i++) {
    s21_set_sign(vals, i);
    s21_set_sign(vals + 1, i);
    for (int j = 0; j < 2; j++) {
      s21_decimal result;
      ck_assert(!s21_sub(vals[j], vals[(j + 1) % 2], &result));
      ck_assert(s21_is_m_equal(&result, &tresult));
      if (!s21_is_zero(&result)) {
        ck_assert(s21_get_power(&result) == pr);
        ck_assert(s21_get_sign(&result) == (i ^ ((j + sr) % 2)));
      }
    }
  }
}

static int t_false_1_val[][3] = {
    {-1, -1, -1}, {1}, {-1986853888, -1569605072, 718}, {1}};
static int t_false_1_pow[] = {0, 0, 8, 14};

static int t_false_2_val[][3] = {{-1, -1, -1},
                                 {268435456, 1042612833, 542101086},
                                 {-2016870400, -683204809, 718634547},
                                 {1}};
static int t_false_2_pow[] = {0, 28, 14, 14};

static int t_true_1_ne_s_v[][3] = {{1}, {-1986853888, -1569605072, 718}};
static int t_true_1_ne_s_p[] = {4, 8};

static int t_true_2_ne_s_v[][3] = {{1}, {-2016870400, -683204809, 718634547}};
static int t_true_2_ne_s_p[] = {4, 14};

static int t_true_1_ne_p_v[][3] = {{1253261375, -278597179, -1408087420}, {1}};
static int t_true_1_ne_p_p[] = {15, 1};

static int t_true_2_ne_p_v[][3] = {{1253261375, -278597179, -1408087420},
                                   {268435456, 1042612833, 542101086}};
static int t_true_2_ne_p_p[] = {14, 28};

static int t_true_1_ne_o_v[][3] = {
    {10}, {-1, -1, -1}, {4, 4, 4}, {-134217728, -571112803, 596311194}};
static int t_true_1_ne_o_p[] = {0, 0, 15, 28};
static int t_true_1_ne_o_s[] = {0, 0, 0, 1};

static int t_true_2_ne_o_v[][3] = {
    {268435456, 1042612833, 542101086}, {-1, -1, -2}, {2, 2, 2}, {1}};
static int t_true_2_ne_o_p[] = {28, 0, 1, 0};
static int t_true_2_ne_o_s[] = {0, 0, 1, 1};

START_TEST(s21_is_equal_eq) {
  s21_decimal vals[2] = {
      s21_ints_to_decimal(t_false_1_val[_i], t_false_1_pow[_i], 0),
      s21_ints_to_decimal(t_false_2_val[_i], t_false_2_pow[_i], 0)};
  for (int j = 0; j < 2; j++) {
    for (int i = 0; i < 2; i++) {
      s21_set_sign(vals, i);
      s21_set_sign(vals + 1, i);
      ck_assert(s21_is_equal(vals[j], vals[(j + 1) % 2]));
    }
  }
}
END_TEST

START_TEST(s21_is_equal_zeros) {
  s21_decimal val1 = s21_zero();
  s21_decimal val2 = s21_zero();
  for (int i = 0; i < 4; i++) {
    s21_set_sign(&val1, s21_get_bit(i, 0));
    s21_set_sign(&val2, s21_get_bit(i, 1));
    for (int j = 0; j < 29; j++) {
      s21_set_power(&val1, j);
      s21_set_power(&val2, 28 - j);
      ck_assert(s21_is_equal(val1, val2));
    }
  }
}
END_TEST

START_TEST(s21_is_equal_ne_s) {
  s21_decimal vals[2] = {
      s21_ints_to_decimal(t_true_1_ne_s_v[_i], t_true_1_ne_s_p[_i], 0),
      s21_ints_to_decimal(t_true_2_ne_s_v[_i], t_true_2_ne_s_p[_i], 0)};
  for (int j = 0; j < 2; j++) {
    for (int i = 0; i < 2; i++) {
      s21_set_sign(vals, i);
      s21_set_sign(vals + 1, (i + 1) % 2);
      ck_assert(!s21_is_equal(vals[j], vals[(j + 1) % 2]));
    }
  }
}
END_TEST

START_TEST(s21_is_equal_ne_p) {
  s21_decimal vals[2] = {
      s21_ints_to_decimal(t_true_1_ne_p_v[_i], t_true_1_ne_p_p[_i], 0),
      s21_ints_to_decimal(t_true_2_ne_p_v[_i], t_true_2_ne_p_p[_i], 0)};
  for (int j = 0; j < 2; j++) {
    for (int i = 0; i < 2; i++) {
      s21_set_sign(vals, i);
      s21_set_sign(vals + 1, i);
      ck_assert(!s21_is_equal(vals[j], vals[(j + 1) % 2]));
    }
  }
}
END_TEST

START_TEST(s21_is_equal_ne_zero) {
  s21_decimal val1 = s21_zero();
  s21_set_power(&val1, 28);
  s21_set_sign(&val1, 1);
  s21_decimal val2 = s21_one();
  s21_set_power(&val2, 28);
  s21_set_sign(&val2, 1);
  ck_assert(!s21_is_equal(val1, val2));
  ck_assert(!s21_is_equal(val2, val1));
}
END_TEST

START_TEST(s21_is_equal_ne_o) {
  s21_decimal val1 = s21_ints_to_decimal(
      t_true_1_ne_o_v[_i], t_true_1_ne_o_p[_i], t_true_1_ne_o_s[_i]);
  s21_decimal val2 = s21_ints_to_decimal(
      t_true_2_ne_o_v[_i], t_true_2_ne_o_p[_i], t_true_2_ne_o_s[_i]);
  ck_assert(!s21_is_equal(val1, val2));
  ck_assert(!s21_is_equal(val2, val1));
}
END_TEST

Suite *s21_is_equal_suite() {
  Suite *s = suite_create("s21_is_equal");

  TCase *tc_true = tcase_create("TRUE");
  tcase_add_loop_test(tc_true, s21_is_equal_eq, 0, LENGTH(t_false_1_pow));
  tcase_add_test(tc_true, s21_is_equal_zeros);
  suite_add_tcase(s, tc_true);

  TCase *tc_false = tcase_create("FALSE");
  tcase_add_loop_test(tc_false, s21_is_equal_ne_s, 0, LENGTH(t_true_1_ne_s_p));
  tcase_add_loop_test(tc_false, s21_is_equal_ne_p, 0, LENGTH(t_true_1_ne_p_p));
  tcase_add_test(tc_false, s21_is_equal_ne_zero);
  tcase_add_loop_test(tc_false, s21_is_equal_ne_o, 0, LENGTH(t_true_1_ne_o_p));
  suite_add_tcase(s, tc_false);

  return s;
}

static int t_less_v1[][3] = {{0},
                             {-1, -1, -1},
                             {1198760915, -265923153, 1318580950},
                             {1198760916, -265923153, 1318580950},
                             {5},
                             {-1, -1, -1},
                             {-2342, 234235, 23423455},
                             {1, 2, 3},
                             {12, 34, 56},
                             {6578}};
static int t_less_p1[] = {0, 28, 21, 21, 0, 28, 15, 14, 1, 2};
static int t_less_s1[] = {1, 1, 0, 1, 1, 0, 0, 1, 1, 0};
static int t_less_v2[][3] = {{1},
                             {0},
                             {1198760916, -265923153, 1318580950},
                             {1198760915, -265923153, 1318580950},
                             {5},
                             {1073741824, -24903193, 433680868},
                             {-2342, 234235, 23423455},
                             {1, 2, 3},
                             {123, 344, 565},
                             {657845}};
static int t_less_p2[] = {28, 15, 21, 21, 0, 27, 14, 15, 0, 3};
static int t_less_s2[] = {0, 0, 0, 1, 0, 0, 0, 1, 0, 0};

static int t_equal_v1[][3] = {
    {101000}, {3, 235342, 53525425}, {1073741824, -24903193, 433680868}};
static int t_equal_p1[] = {4, 0, 27};
static int t_equal_v2[][3] = {{101}, {3, 235342, 53525425}, {800000}};
static int t_equal_p2[] = {1, 0, 5};

START_TEST(less) {
  s21_decimal val1 =
      s21_ints_to_decimal(t_less_v1[_i], t_less_p1[_i], t_less_s1[_i]);
  s21_decimal val2 =
      s21_ints_to_decimal(t_less_v2[_i], t_less_p2[_i], t_less_s2[_i]);
  ck_assert(!s21_is_greater_or_equal(val1, val2));
}
END_TEST

START_TEST(equal) {
  s21_decimal val1 = s21_ints_to_decimal(t_equal_v1[_i], t_equal_p1[_i], 0);
  s21_decimal val2 = s21_ints_to_decimal(t_equal_v2[_i], t_equal_p2[_i], 0);
  ck_assert(s21_is_greater_or_equal(val1, val2));
  ck_assert(s21_is_greater_or_equal(val2, val1));
  s21_set_sign(&val1, 1);
  s21_set_sign(&val2, 1);
  ck_assert(s21_is_greater_or_equal(val1, val2));
  ck_assert(s21_is_greater_or_equal(val2, val1));
}
END_TEST

START_TEST(equal_zero) {
  s21_decimal val1 = s21_zero();
  s21_decimal val2 = s21_zero();
  for (int i = 0; i < 4; i++) {
    s21_set_sign(&val1, s21_get_bit(i, 0));
    s21_set_sign(&val2, s21_get_bit(i, 1));
    for (int j = 0; j < 29; j++) {
      s21_set_power(&val1, j);
      s21_set_power(&val2, 28 - j);
      ck_assert(s21_is_greater_or_equal(val1, val2));
    }
  }
}
END_TEST

START_TEST(greater) {
  s21_decimal val1 =
      s21_ints_to_decimal(t_less_v1[_i], t_less_p1[_i], t_less_s1[_i]);
  s21_decimal val2 =
      s21_ints_to_decimal(t_less_v2[_i], t_less_p2[_i], t_less_s2[_i]);
  ck_assert(s21_is_greater_or_equal(val2, val1));
}
END_TEST

Suite *s21_is_greater_or_equal_suite() {
  Suite *s = suite_create("s21_is_greater_or_equal");

  TCase *tc_true = tcase_create("TRUE");
  tcase_add_loop_test(tc_true, greater, 0, LENGTH(t_less_p1));
  tcase_add_loop_test(tc_true, equal, 0, LENGTH(t_equal_p1));
  tcase_add_test(tc_true, equal_zero);
  suite_add_tcase(s, tc_true);

  TCase *tc_false = tcase_create("FALSE");
  tcase_add_loop_test(tc_false, less, 0, LENGTH(t_less_p1));
  suite_add_tcase(s, tc_false);

  return s;
}

static int t_less_v1[][3] = {{0},
                             {-1, -1, -1},
                             {1198760915, -265923153, 1318580950},
                             {1198760916, -265923153, 1318580950},
                             {5},
                             {-1, -1, -1},
                             {-2342, 234235, 23423455},
                             {1, 2, 3},
                             {12, 34, 56},
                             {6578}};
static int t_less_p1[] = {0, 28, 21, 21, 0, 28, 15, 14, 1, 2};
static int t_less_s1[] = {1, 1, 0, 1, 1, 0, 0, 1, 1, 0};
static int t_less_v2[][3] = {{1},
                             {0},
                             {1198760916, -265923153, 1318580950},
                             {1198760915, -265923153, 1318580950},
                             {5},
                             {1073741824, -24903193, 433680868},
                             {-2342, 234235, 23423455},
                             {1, 2, 3},
                             {123, 344, 565},
                             {657845}};
static int t_less_p2[] = {28, 15, 21, 21, 0, 27, 14, 15, 0, 3};
static int t_less_s2[] = {0, 0, 0, 1, 0, 0, 0, 1, 0, 0};

static int t_equal_v1[][3] = {
    {101000}, {3, 235342, 53525425}, {1073741824, -24903193, 433680868}};
static int t_equal_p1[] = {4, 0, 27};
static int t_equal_v2[][3] = {{101}, {3, 235342, 53525425}, {800000}};
static int t_equal_p2[] = {1, 0, 5};

START_TEST(less) {
  s21_decimal val1 =
      s21_ints_to_decimal(t_less_v1[_i], t_less_p1[_i], t_less_s1[_i]);
  s21_decimal val2 =
      s21_ints_to_decimal(t_less_v2[_i], t_less_p2[_i], t_less_s2[_i]);
  ck_assert(s21_is_less(val1, val2));
}
END_TEST

START_TEST(equal) {
  s21_decimal val1 = s21_ints_to_decimal(t_equal_v1[_i], t_equal_p1[_i], 0);
  s21_decimal val2 = s21_ints_to_decimal(t_equal_v2[_i], t_equal_p2[_i], 0);
  ck_assert(!s21_is_less(val1, val2));
  ck_assert(!s21_is_less(val2, val1));
  s21_set_sign(&val1, 1);
  s21_set_sign(&val2, 1);
  ck_assert(!s21_is_less(val1, val2));
  ck_assert(!s21_is_less(val2, val1));
}
END_TEST

START_TEST(equal_zero) {
  s21_decimal val1 = s21_zero();
  s21_decimal val2 = s21_zero();
  for (int i = 0; i < 4; i++) {
    s21_set_sign(&val1, s21_get_bit(i, 0));
    s21_set_sign(&val2, s21_get_bit(i, 1));
    for (int j = 0; j < 29; j++) {
      s21_set_power(&val1, j);
      s21_set_power(&val2, 28 - j);
      ck_assert(!s21_is_less(val1, val2));
    }
  }
}
END_TEST

START_TEST(greater) {
  s21_decimal val1 =
      s21_ints_to_decimal(t_less_v1[_i], t_less_p1[_i], t_less_s1[_i]);
  s21_decimal val2 =
      s21_ints_to_decimal(t_less_v2[_i], t_less_p2[_i], t_less_s2[_i]);
  ck_assert(!s21_is_less(val2, val1));
}
END_TEST

Suite *s21_is_greater_suite() {
  Suite *s = suite_create("s21_is_greater");

  TCase *tc_true = tcase_create("TRUE");
  tcase_add_loop_test(tc_true, greater, 0, LENGTH(t_less_p1));
  suite_add_tcase(s, tc_true);

  TCase *tc_false = tcase_create("FALSE");
  tcase_add_loop_test(tc_false, equal, 0, LENGTH(t_equal_p1));
  tcase_add_test(tc_false, equal_zero);
  tcase_add_loop_test(tc_false, less, 0, LENGTH(t_less_p1));
  suite_add_tcase(s, tc_false);

  return s;
}

static int t_less_v1[][3] = {{0},
                             {-1, -1, -1},
                             {1198760915, -265923153, 1318580950},
                             {1198760916, -265923153, 1318580950},
                             {5},
                             {-1, -1, -1},
                             {-2342, 234235, 23423455},
                             {1, 2, 3},
                             {12, 34, 56},
                             {6578}};
static int t_less_p1[] = {0, 28, 21, 21, 0, 28, 15, 14, 1, 2};
static int t_less_s1[] = {1, 1, 0, 1, 1, 0, 0, 1, 1, 0};
static int t_less_v2[][3] = {{1},
                             {0},
                             {1198760916, -265923153, 1318580950},
                             {1198760915, -265923153, 1318580950},
                             {5},
                             {1073741824, -24903193, 433680868},
                             {-2342, 234235, 23423455},
                             {1, 2, 3},
                             {123, 344, 565},
                             {657845}};
static int t_less_p2[] = {28, 15, 21, 21, 0, 27, 14, 15, 0, 3};
static int t_less_s2[] = {0, 0, 0, 1, 0, 0, 0, 1, 0, 0};

static int t_equal_v1[][3] = {
    {101000}, {3, 235342, 53525425}, {1073741824, -24903193, 433680868}};
static int t_equal_p1[] = {4, 0, 27};
static int t_equal_v2[][3] = {{101}, {3, 235342, 53525425}, {800000}};
static int t_equal_p2[] = {1, 0, 5};

START_TEST(less) {
  s21_decimal val1 =
      s21_ints_to_decimal(t_less_v1[_i], t_less_p1[_i], t_less_s1[_i]);
  s21_decimal val2 =
      s21_ints_to_decimal(t_less_v2[_i], t_less_p2[_i], t_less_s2[_i]);
  ck_assert(s21_is_less_or_equal(val1, val2));
}
END_TEST

START_TEST(equal) {
  s21_decimal val1 = s21_ints_to_decimal(t_equal_v1[_i], t_equal_p1[_i], 0);
  s21_decimal val2 = s21_ints_to_decimal(t_equal_v2[_i], t_equal_p2[_i], 0);
  ck_assert(s21_is_less_or_equal(val1, val2));
  ck_assert(s21_is_less_or_equal(val2, val1));
  s21_set_sign(&val1, 1);
  s21_set_sign(&val2, 1);
  ck_assert(s21_is_less_or_equal(val1, val2));
  ck_assert(s21_is_less_or_equal(val2, val1));
}
END_TEST

START_TEST(equal_zero) {
  s21_decimal val1 = s21_zero();
  s21_decimal val2 = s21_zero();
  for (int i = 0; i < 4; i++) {
    s21_set_sign(&val1, s21_get_bit(i, 0));
    s21_set_sign(&val2, s21_get_bit(i, 1));
    for (int j = 0; j < 29; j++) {
      s21_set_power(&val1, j);
      s21_set_power(&val2, 28 - j);
      ck_assert(s21_is_less_or_equal(val1, val2));
    }
  }
}
END_TEST

START_TEST(greater) {
  s21_decimal val1 =
      s21_ints_to_decimal(t_less_v1[_i], t_less_p1[_i], t_less_s1[_i]);
  s21_decimal val2 =
      s21_ints_to_decimal(t_less_v2[_i], t_less_p2[_i], t_less_s2[_i]);
  ck_assert(!s21_is_less_or_equal(val2, val1));
}
END_TEST

Suite *s21_is_less_or_equal_suite() {
  Suite *s = suite_create("s21_is_less_or_equal");

  TCase *tc_true = tcase_create("TRUE");
  tcase_add_loop_test(tc_true, less, 0, LENGTH(t_less_p1));
  tcase_add_loop_test(tc_true, equal, 0, LENGTH(t_equal_p1));
  tcase_add_test(tc_true, equal_zero);
  suite_add_tcase(s, tc_true);

  TCase *tc_false = tcase_create("FALSE");
  tcase_add_loop_test(tc_false, greater, 0, LENGTH(t_less_p1));
  suite_add_tcase(s, tc_false);

  return s;
}

static int t_less_v1[][3] = {{0},
                             {-1, -1, -1},
                             {1198760915, -265923153, 1318580950},
                             {1198760916, -265923153, 1318580950},
                             {5},
                             {-1, -1, -1},
                             {-2342, 234235, 23423455},
                             {1, 2, 3},
                             {12, 34, 56},
                             {6578}};
static int t_less_p1[] = {0, 28, 21, 21, 0, 28, 15, 14, 1, 2};
static int t_less_s1[] = {1, 1, 0, 1, 1, 0, 0, 1, 1, 0};
static int t_less_v2[][3] = {{1},
                             {0},
                             {1198760916, -265923153, 1318580950},
                             {1198760915, -265923153, 1318580950},
                             {5},
                             {1073741824, -24903193, 433680868},
                             {-2342, 234235, 23423455},
                             {1, 2, 3},
                             {123, 344, 565},
                             {657845}};
static int t_less_p2[] = {28, 15, 21, 21, 0, 27, 14, 15, 0, 3};
static int t_less_s2[] = {0, 0, 0, 1, 0, 0, 0, 1, 0, 0};

static int t_equal_v1[][3] = {
    {101000}, {3, 235342, 53525425}, {1073741824, -24903193, 433680868}};
static int t_equal_p1[] = {4, 0, 27};
static int t_equal_v2[][3] = {{101}, {3, 235342, 53525425}, {800000}};
static int t_equal_p2[] = {1, 0, 5};

START_TEST(less) {
  s21_decimal val1 =
      s21_ints_to_decimal(t_less_v1[_i], t_less_p1[_i], t_less_s1[_i]);
  s21_decimal val2 =
      s21_ints_to_decimal(t_less_v2[_i], t_less_p2[_i], t_less_s2[_i]);
  ck_assert(s21_is_less(val1, val2));
}
END_TEST

START_TEST(equal) {
  s21_decimal val1 = s21_ints_to_decimal(t_equal_v1[_i], t_equal_p1[_i], 0);
  s21_decimal val2 = s21_ints_to_decimal(t_equal_v2[_i], t_equal_p2[_i], 0);
  ck_assert(!s21_is_less(val1, val2));
  ck_assert(!s21_is_less(val2, val1));
  s21_set_sign(&val1, 1);
  s21_set_sign(&val2, 1);
  ck_assert(!s21_is_less(val1, val2));
  ck_assert(!s21_is_less(val2, val1));
}
END_TEST

START_TEST(equal_zero) {
  s21_decimal val1 = s21_zero();
  s21_decimal val2 = s21_zero();
  for (int i = 0; i < 4; i++) {
    s21_set_sign(&val1, s21_get_bit(i, 0));
    s21_set_sign(&val2, s21_get_bit(i, 1));
    for (int j = 0; j < 29; j++) {
      s21_set_power(&val1, j);
      s21_set_power(&val2, 28 - j);
      ck_assert(!s21_is_less(val1, val2));
    }
  }
}
END_TEST

START_TEST(greater) {
  s21_decimal val1 =
      s21_ints_to_decimal(t_less_v1[_i], t_less_p1[_i], t_less_s1[_i]);
  s21_decimal val2 =
      s21_ints_to_decimal(t_less_v2[_i], t_less_p2[_i], t_less_s2[_i]);
  ck_assert(!s21_is_less(val2, val1));
}
END_TEST

Suite *s21_is_less_suite() {
  Suite *s = suite_create("s21_is_less");

  TCase *tc_true = tcase_create("TRUE");
  tcase_add_loop_test(tc_true, less, 0, LENGTH(t_less_p1));
  suite_add_tcase(s, tc_true);

  TCase *tc_false = tcase_create("FALSE");
  tcase_add_loop_test(tc_false, equal, 0, LENGTH(t_equal_p1));
  tcase_add_test(tc_false, equal_zero);
  tcase_add_loop_test(tc_false, greater, 0, LENGTH(t_less_p1));
  suite_add_tcase(s, tc_false);

  return s;
}

static int t_false_1_val[][3] = {
    {-1, -1, -1}, {1}, {-1986853888, -1569605072, 718}, {1}};
static int t_false_1_pow[] = {0, 0, 8, 14};

static int t_false_2_val[][3] = {{-1, -1, -1},
                                 {268435456, 1042612833, 542101086},
                                 {-2016870400, -683204809, 718634547},
                                 {1}};
static int t_false_2_pow[] = {0, 28, 14, 14};

static int t_true_1_ne_s_v[][3] = {{1}, {-1986853888, -1569605072, 718}};
static int t_true_1_ne_s_p[] = {4, 8};

static int t_true_2_ne_s_v[][3] = {{1}, {-2016870400, -683204809, 718634547}};
static int t_true_2_ne_s_p[] = {4, 14};

static int t_true_1_ne_p_v[][3] = {{1253261375, -278597179, -1408087420}, {1}};
static int t_true_1_ne_p_p[] = {15, 1};

static int t_true_2_ne_p_v[][3] = {{1253261375, -278597179, -1408087420},
                                   {268435456, 1042612833, 542101086}};
static int t_true_2_ne_p_p[] = {14, 28};

static int t_true_1_ne_o_v[][3] = {
    {10}, {-1, -1, -1}, {4, 4, 4}, {-134217728, -571112803, 596311194}};
static int t_true_1_ne_o_p[] = {0, 0, 15, 28};
static int t_true_1_ne_o_s[] = {0, 0, 0, 1};

static int t_true_2_ne_o_v[][3] = {
    {268435456, 1042612833, 542101086}, {-1, -1, -2}, {2, 2, 2}, {1}};
static int t_true_2_ne_o_p[] = {28, 0, 1, 0};
static int t_true_2_ne_o_s[] = {0, 0, 1, 1};

START_TEST(s21_is_equal_eq) {
  s21_decimal vals[2] = {
      s21_ints_to_decimal(t_false_1_val[_i], t_false_1_pow[_i], 0),
      s21_ints_to_decimal(t_false_2_val[_i], t_false_2_pow[_i], 0)};
  for (int j = 0; j < 2; j++) {
    for (int i = 0; i < 2; i++) {
      s21_set_sign(vals, i);
      s21_set_sign(vals + 1, i);
      ck_assert(!s21_is_not_equal(vals[j], vals[(j + 1) % 2]));
    }
  }
}
END_TEST

START_TEST(s21_is_equal_zeros) {
  s21_decimal val1 = s21_zero();
  s21_decimal val2 = s21_zero();
  for (int i = 0; i < 4; i++) {
    s21_set_sign(&val1, s21_get_bit(i, 0));
    s21_set_sign(&val2, s21_get_bit(i, 1));
    for (int j = 0; j < 29; j++) {
      s21_set_power(&val1, j);
      s21_set_power(&val2, 28 - j);
      ck_assert(!s21_is_not_equal(val1, val2));
    }
  }
}
END_TEST

START_TEST(s21_is_equal_ne_s) {
  s21_decimal vals[2] = {
      s21_ints_to_decimal(t_true_1_ne_s_v[_i], t_true_1_ne_s_p[_i], 0),
      s21_ints_to_decimal(t_true_2_ne_s_v[_i], t_true_2_ne_s_p[_i], 0)};
  for (int j = 0; j < 2; j++) {
    for (int i = 0; i < 2; i++) {
      s21_set_sign(vals, i);
      s21_set_sign(vals + 1, (i + 1) % 2);
      ck_assert(s21_is_not_equal(vals[j], vals[(j + 1) % 2]));
    }
  }
}
END_TEST

START_TEST(s21_is_equal_ne_p) {
  s21_decimal vals[2] = {
      s21_ints_to_decimal(t_true_1_ne_p_v[_i], t_true_1_ne_p_p[_i], 0),
      s21_ints_to_decimal(t_true_2_ne_p_v[_i], t_true_2_ne_p_p[_i], 0)};
  for (int j = 0; j < 2; j++) {
    for (int i = 0; i < 2; i++) {
      s21_set_sign(vals, i);
      s21_set_sign(vals + 1, i);
      ck_assert(s21_is_not_equal(vals[j], vals[(j + 1) % 2]));
    }
  }
}
END_TEST

START_TEST(s21_is_equal_ne_zero) {
  s21_decimal val1 = s21_zero();
  s21_set_power(&val1, 28);
  s21_set_sign(&val1, 1);
  s21_decimal val2 = s21_one();
  s21_set_power(&val2, 28);
  s21_set_sign(&val2, 1);
  ck_assert(s21_is_not_equal(val1, val2));
  ck_assert(s21_is_not_equal(val2, val1));
}
END_TEST

START_TEST(s21_is_equal_ne_o) {
  s21_decimal val1 = s21_ints_to_decimal(
      t_true_1_ne_o_v[_i], t_true_1_ne_o_p[_i], t_true_1_ne_o_s[_i]);
  s21_decimal val2 = s21_ints_to_decimal(
      t_true_2_ne_o_v[_i], t_true_2_ne_o_p[_i], t_true_2_ne_o_s[_i]);
  ck_assert(s21_is_not_equal(val1, val2));
  ck_assert(s21_is_not_equal(val2, val1));
}
END_TEST

Suite *s21_is_not_equal_suite() {
  Suite *s = suite_create("s21_is_not_equal");

  TCase *tc_true = tcase_create("TRUE");
  tcase_add_loop_test(tc_true, s21_is_equal_eq, 0, LENGTH(t_false_1_pow));
  tcase_add_test(tc_true, s21_is_equal_zeros);
  suite_add_tcase(s, tc_true);

  TCase *tc_false = tcase_create("FALSE");
  tcase_add_loop_test(tc_false, s21_is_equal_ne_s, 0, LENGTH(t_true_1_ne_s_p));
  tcase_add_loop_test(tc_false, s21_is_equal_ne_p, 0, LENGTH(t_true_1_ne_p_p));
  tcase_add_test(tc_false, s21_is_equal_ne_zero);
  tcase_add_loop_test(tc_false, s21_is_equal_ne_o, 0, LENGTH(t_true_1_ne_o_p));
  suite_add_tcase(s, tc_false);

  return s;
}

START_TEST(s21_from_decimal_to_float_minus) {
  float n = -22344.213;
  s21_decimal var;
  float value = 0;
  s21_from_float_to_decimal(n, &var);
  s21_from_decimal_to_float(var, &value);
  ck_assert_float_eq_tol(n, value, 10);
}
END_TEST

START_TEST(s21_from_decimal_to_float_big_num) {
  float n = powl(2, 97);
  s21_decimal var;
  int x = s21_from_float_to_decimal(n, &var);
  ck_assert_int_eq(x, 1);
}
END_TEST

START_TEST(s21_from_decimal_to_float_small_power) {
  float n = 1E-29;
  s21_decimal var;
  int x = s21_from_float_to_decimal(n, &var);
  ck_assert_int_eq(x, 1);
}
END_TEST

START_TEST(s21_from_decimal_to_float_1) {
  s21_decimal var;
  float value = 0;
  s21_from_float_to_decimal(5.0, &var);
  s21_from_decimal_to_float(var, &value);
  ck_assert_float_eq_tol(5.0, value, 10e-5);
}
END_TEST

START_TEST(s21_from_decimal_to_float_2) {
  float n = Rand_R(-8388608, 8388608);
  s21_decimal var;
  float value = 0;
  s21_from_float_to_decimal(n, &var);
  s21_from_decimal_to_float(var, &value);
  ck_assert_float_eq_tol(n, value, 10);
}
END_TEST

START_TEST(s21_from_decimal_to_float_3) {
  float n = Rand_R(-1e-6 / 3, 1e-6 / 3);
  s21_decimal var;
  float value = 0;
  s21_from_float_to_decimal(n, &var);
  s21_from_decimal_to_float(var, &value);
  ck_assert_float_eq_tol(n, value, 10);
}
END_TEST

Suite *s21_from_decimal_to_float_suite() {
  Suite *s;
  TCase *tc;
  s = suite_create("s21_float_conversion");
  tc = tcase_create("case_from_decimal_to_float");

  tcase_add_test(tc, s21_from_decimal_to_float_minus);
  tcase_add_test(tc, s21_from_decimal_to_float_big_num);
  tcase_add_test(tc, s21_from_decimal_to_float_small_power);
  tcase_add_test(tc, s21_from_decimal_to_float_1);
  tcase_add_loop_test(tc, s21_from_decimal_to_float_2, 0, 100);
  tcase_add_loop_test(tc, s21_from_decimal_to_float_3, 0, 100);

  suite_add_tcase(s, tc);
  return s;
}

static int t_default_vals[][3] = {
    {0},
    {0},
    {0},
    {0},
    {0x7FFFFFFF},
    {0x80000000},
    {123452345},
    {123452345},
    {268435455, 1042612833, 542101086},     // 0.9999999999999999999999999999
    {-1, 1156841471, 1164153218},           // 2147483647.9999999999999999999
    {-1981284353, -809819388, 1164153218},  // 2147483648.9999999999999999999
    {1}};
static int t_default_pows[] = {0, 28, 0, 28, 0, 0, 0, 0, 28, 19, 19, 0};
static int t_default_signs[] = {0, 0, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1};
static int t_default_res[] = {0,          0,          0,          0,
                              0x7FFFFFFF, 0x80000000, 123452345,  -123452345,
                              0,          0x7FFFFFFF, 0x80000000, 0xFFFFFFFF};

static int t_err_vals[][3] = {{0x80000000}, {0x80000001}, {-1, -1, -1}};
static int t_err_pows[] = {0, 0, 19};
static int t_err_signs[] = {0, 1, 1};

START_TEST(s21_from_decimal_to_int_default) {
  s21_decimal val = s21_ints_to_decimal(t_default_vals[_i], t_default_pows[_i],
                                        t_default_signs[_i]);
  int result;
  ck_assert(!s21_from_decimal_to_int(val, &result));
  ck_assert(result == t_default_res[_i]);
}
END_TEST

START_TEST(s21_from_decimal_to_int_err) {
  s21_decimal val =
      s21_ints_to_decimal(t_err_vals[_i], t_err_pows[_i], t_err_signs[_i]);
  int result;
  ck_assert(s21_from_decimal_to_int(val, &result));
}
END_TEST

Suite *s21_from_decimal_to_int_suite() {
  Suite *s = suite_create("s21_from_decimal_to_int");

  TCase *tc_default = tcase_create("DEFAULT");
  tcase_add_loop_test(tc_default, s21_from_decimal_to_int_default, 0,
                      LENGTH(t_default_pows));
  suite_add_tcase(s, tc_default);

  TCase *tc_err = tcase_create("ERROR");
  tcase_add_loop_test(tc_err, s21_from_decimal_to_int_err, 0,
                      LENGTH(t_err_pows));
  suite_add_tcase(s, tc_err);

  return s;
}

static int pos_args[] = {0, -0, 12909, INT32_MAX};
static int neg_args[] = {-328976, INT32_MIN};

START_TEST(s21_from_int_to_decimal_pos) {
  s21_decimal val;
  ck_assert(!s21_from_int_to_decimal(pos_args[_i], &val));
  ck_assert(val.bits[0] == pos_args[_i]);
  ck_assert(!s21_get_sign(&val));
}
END_TEST

START_TEST(s21_from_int_to_decimal_neg) {
  s21_decimal val;
  ck_assert(!s21_from_int_to_decimal(neg_args[_i], &val));
  ck_assert(val.bits[0] == -neg_args[_i]);
  ck_assert(s21_get_sign(&val));
}
END_TEST

Suite *s21_from_int_to_decimal_suite() {
  Suite *s = suite_create("s21_from_int_to_decimal");

  TCase *tc = tcase_create("DEFAULT");
  tcase_add_loop_test(tc, s21_from_int_to_decimal_pos, 0, LENGTH(pos_args));
  tcase_add_loop_test(tc, s21_from_int_to_decimal_neg, 0, LENGTH(neg_args));
  suite_add_tcase(s, tc);

  return s;
}

s21_decimal s21_ints_to_decimal(int *value, int power, int sign) {
  s21_decimal out = {
      {value[0], value[1], value[2], (power << 16) | (sign << 31)}};
  return out;
}

s21_decimal s21_long_to_decimal(long long value, int power, int sign) {
  s21_decimal out = {{0, 0, 0, (power << 16) | (sign << 31)}};
  *(long long *)out.bits = value;
  return out;
}

float Rand_R(float a, float b) {
  float m = (float)rand() / RAND_MAX;
  float num = a + m * (b - a);
  return num;
}

// Add unit test`s suites here
Suite *s21_from_int_to_decimal_suite();
Suite *s21_round_suite();
Suite *s21_mul_suite();
Suite *s21_div_suite();
Suite *s21_from_decimal_to_int_suite();
Suite *s21_from_decimal_to_float_suite();
Suite *s21_is_equal_suite();
Suite *s21_is_not_equal_suite();
Suite *s21_is_less_suite();
Suite *s21_is_less_or_equal_suite();
Suite *s21_is_greater_suite();
Suite *s21_is_greater_or_equal_suite();
Suite *s21_add_suite();
Suite *s21_sub_suite();
Suite *s21_floor_suite();
Suite *s21_truncate_suite();
Suite *s21_negate_suite();

int main() {
  int result = 0;
  SRunner *runner = srunner_create(suite_create("s21_decimal"));
#ifdef S21_NOFORK
  srunner_set_fork_status(runner, CK_NOFORK);
#endif
  // And here
  srunner_add_suite(runner, s21_from_decimal_to_float_suite());
  srunner_add_suite(runner, s21_from_int_to_decimal_suite());
  srunner_add_suite(runner, s21_round_suite());
  srunner_add_suite(runner, s21_mul_suite());
  srunner_add_suite(runner, s21_div_suite());
  srunner_add_suite(runner, s21_from_decimal_to_int_suite());
  srunner_add_suite(runner, s21_is_equal_suite());
  srunner_add_suite(runner, s21_is_not_equal_suite());
  srunner_add_suite(runner, s21_is_less_suite());
  srunner_add_suite(runner, s21_is_less_or_equal_suite());
  srunner_add_suite(runner, s21_is_greater_suite());
  srunner_add_suite(runner, s21_is_greater_or_equal_suite());
  srunner_add_suite(runner, s21_add_suite());
  srunner_add_suite(runner, s21_sub_suite());
  srunner_add_suite(runner, s21_floor_suite());
  srunner_add_suite(runner, s21_truncate_suite());
  srunner_add_suite(runner, s21_negate_suite());

  srunner_run_all(runner, CK_NORMAL);

  result = srunner_ntests_failed(runner) > 0;
  srunner_free(runner);
  return result;
}