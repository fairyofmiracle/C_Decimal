#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_decimal *lp, *gp;
  int s1 = s21_get_sign(&value_1), s2 = s21_get_sign(&value_2);
  int dp = s21_normalize(&value_1, &value_2, &lp, &gp);
  int rs, p = s21_get_power(lp);
  s21_decimal divider = s21_m_pow(s21_ten(), dp);
  s21_decimal high2, rem = s21_m_div(*gp, divider, &high2);
  if (s1 == s2) {
    rs = s1;
    if (s21_m_add(*lp, high2, result)) {
      p--;
      dp++;
      s21_decimal high1, low1 = s21_m_div(*lp, s21_ten(), &high1);
      s21_decimal low2 = s21_m_div(high2, s21_ten(), &high2);
      s21_m_add(high1, high2, result);
      s21_m_add(low1, low2, &rem);
      rem = s21_m_div(rem, s21_ten(), &high2);
      s21_m_add(*result, high2, result);
    }
  } else if (dp) {
    rs = s21_get_sign(lp);
    s21_m_sub(*lp, s21_one(), lp);
    s21_m_sub(*lp, high2, result);
    s21_m_sub(divider, rem, &rem);
  } else if (s21_is_m_less(&value_1, &value_2)) {
    s21_m_sub(value_2, value_1, result);
    rs = s2;
  } else {
    s21_m_sub(value_1, value_2, result);
    rs = s1;
  }
  int out = 0;
  if (dp) {
    s21_decimal tmp;
    high2 = s21_m_div(*result, s21_ten(), &tmp);
    if (s21_bank_round_cond(&high2, rem, dp, 0))
      out = s21_m_add(*result, s21_one(), result);
  }
  if (out || p < 0) {
    if (rs) {
      out = 2;
    } else {
      out = 1;
    }
  } else {
    s21_set_power(result, p);
    s21_set_sign(result, rs);
  }
  return out;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_set_sign(&value_2, !s21_get_sign(&value_2));
  return s21_add(value_1, value_2, result);
}

void s21_product_parts(s21_decimal *value_1, s21_decimal *value_2,
                       s21_decimal *p1, s21_decimal *p2, s21_decimal *p3,
                       s21_decimal *p4, s21_decimal *p5) {
  s21_decimal h_del = s21_m_pow(s21_ten(), 20);
  s21_decimal m_del = s21_m_pow(s21_ten(), 10);
  s21_decimal a, d;
  s21_decimal b = s21_m_div(*value_1, h_del, &a);
  s21_decimal c = s21_m_div(b, m_del, &b);
  s21_decimal e = s21_m_div(*value_2, h_del, &d);
  s21_decimal f = s21_m_div(e, m_del, &e);
  s21_m_mul(a, d, p1);

  s21_m_mul(a, e, p2);
  s21_m_mul(b, d, p5);
  s21_m_add(*p2, *p5, p2);

  s21_m_mul(b, e, p3);
  s21_m_mul(c, d, p5);
  s21_m_add(*p3, *p5, p3);
  s21_m_mul(a, f, p5);
  s21_m_add(*p3, *p5, p3);

  s21_m_mul(b, f, p4);
  s21_m_mul(c, e, p5);
  s21_m_add(*p4, *p5, p4);

  s21_m_mul(c, f, p5);
}

int s21_part_to_term(s21_decimal *value, int pow, int dpow, int cont) {
  int out = 0;
  int rpow = s21_abs(dpow - pow);
  if (!s21_is_zero(value)) {
    if (dpow > pow) {
      if (rpow < 22) {
        s21_bank_round(value, rpow, cont);
      } else {
        *value = s21_zero();
      }
    } else if (rpow > 20) {
      out = 1;
    } else {
      out = s21_m_mul(*value, s21_m_pow(s21_ten(), rpow), value);
    }
  }
  return out;
}

int s21_sum_parts(s21_decimal p1, s21_decimal p2, s21_decimal p3,
                  s21_decimal p4, s21_decimal p5, int dpow, s21_decimal *res) {
  return s21_part_to_term(&p5, 0, dpow, 0) ||
         s21_part_to_term(&p4, 10, dpow, !s21_is_zero(&p5)) ||
         s21_part_to_term(&p3, 20, dpow, !s21_is_zero(&p4)) ||
         s21_part_to_term(&p2, 30, dpow, !s21_is_zero(&p3)) ||
         s21_part_to_term(&p1, 40, dpow, !s21_is_zero(&p2)) ||
         s21_m_add(p1, p2, res) || s21_m_add(*res, p3, res) ||
         s21_m_add(*res, p4, res) || s21_m_add(*res, p5, res);
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int out = 0;
  *result = s21_zero();
  if (!((s21_is_zero(&value_1) || s21_is_zero(&value_2)))) {
    int res_sign = s21_get_sign(&value_1) ^ s21_get_sign(&value_2);
    int mdpow = s21_log(value_1) + s21_log(value_2) - 28;
    if (mdpow < 0) mdpow = 0;
    int spows = s21_get_power(&value_1) + s21_get_power(&value_2);
    int pow = spows - mdpow;
    int dpow = pow - 28;
    if (dpow < 0) dpow = 0;
    int shrink_pow = dpow + mdpow;
    s21_decimal p1, p2, p3, p4, p5;
    s21_product_parts(&value_1, &value_2, &p1, &p2, &p3, &p4, &p5);
    if (s21_sum_parts(p1, p2, p3, p4, p5, shrink_pow, result)) {
      pow--;
      shrink_pow++;
      s21_sum_parts(p1, p2, p3, p4, p5, shrink_pow, result);
    }
    s21_set_sign(result, res_sign);
    pow -= dpow;
    s21_set_power(result, pow);
    if (pow < 0) {
      if (res_sign) {
        out = 2;
      } else {
        out = 1;
      }
    }
  }
  return out;
}

static void s21_div_round(s21_decimal *result, s21_decimal rem,
                          s21_decimal *value_2, int rs, int rp, int *out) {
  if (rp < 0) {
    if (s21_m_mul(*result, s21_m_pow(s21_ten(), -rp), result)) {
      if (rs) {
        *out = 2;
      } else {
        *out = 1;
      }
    } else {
      s21_set_power(result, 0);
    }
  } else if (rp > 28) {
    int shr_pow = rp - 28;
    if (shr_pow == 1) {
      s21_bank_round(result, 1, !s21_is_zero(&rem));
    } else if (shr_pow < 30) {
      s21_bank_round(result, shr_pow, 0);
    } else {
      *result = s21_zero();
    }
    s21_set_power(result, 28);
  } else if (rp == 28) {
    s21_decimal out_m;
    rem = s21_m_div(rem, *value_2, &out_m);
    s21_bank_round(&out_m, s21_log(out_m) + 1, !s21_is_zero(&rem));
    s21_m_add(*result, out_m, result);
    s21_set_power(result, 28);
  } else {
    s21_set_power(result, rp);
  }
  s21_set_sign(result, rs);
}

static void s21_shrink_value(s21_decimal *value_1, s21_decimal *value_2,
                             s21_decimal *result, int *ddpow) {
  if (s21_is_m_less(value_1, value_2)) {
    if (s21_m_mul(*result, s21_ten(), result)) {
      s21_bank_round(value_2, 1, 1);
    } else {
      *value_1 = *result;
    }
    (*ddpow)++;
  }
}

int s21_scale(s21_decimal *value_1, s21_decimal *value_2, s21_decimal *res,
              int *dpow) {
  int out = 0;
  s21_decimal result;
  int ddpow = s21_log(*value_2) - s21_log(*value_1);
  if (!ddpow) ddpow = 1;
  if (s21_is_m_less(value_1, value_2)) {
    if (s21_m_mul(*value_1, s21_m_pow(s21_ten(), ddpow), &result)) {
      s21_m_mul(*value_1, s21_m_pow(s21_ten(), ddpow - 1), value_1);
      s21_bank_round(value_2, 1, 1);
    } else {
      *value_1 = result;
      s21_shrink_value(value_1, value_2, &result, &ddpow);
    }
    if (s21_m_mul(*res, s21_m_pow(s21_ten(), ddpow), &result)) {
      out = 1;
    } else {
      *dpow += ddpow;
      *res = result;
    }
  }
  return out;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  *result = s21_zero();
  int out = 0;
  if (s21_is_zero(&value_2)) {
    out = 3;
  } else {
    int rs = s21_get_sign(&value_1) ^ s21_get_sign(&value_2);
    s21_decimal rem = value_1;
    int dpow = 0;
    int rp = s21_get_power(&value_1) - s21_get_power(&value_2);
    for (s21_decimal step_res = s21_zero();
         !(s21_is_zero(&rem) || s21_scale(&rem, &value_2, result, &dpow));
         s21_m_add(*result, step_res, result)) {
      rem = s21_m_div(rem, value_2, &step_res);
    }
    rp += dpow;
    s21_div_round(result, rem, &value_2, rs, rp, &out);
  }
  return out;
}