#include "s21_decimal.h"

int main() {
    s21_decimal a, b, result, expected;
    s21_set_decimal(&a, 3, 0, 0, 0, 0);
    s21_set_decimal(&b, 3, 0, 0, 2, 0);
    s21_set_decimal(&expected, 0, 0, 0, 0, 0);
    int status = s21_sub(a, b, &result);

    printf("status = %d\n", status);
    s21_print_decimal(&result);
    return 0;
}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;
  s21_normalize(&value_1, &value_2);

  int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);
  int scale = s21_get_scale(&value_1);

  uint64_t sum = 0;
  uint32_t carry = 0;
  s21_set_null(result);

  if (sign1 == sign2) {
    for (int i = 0; i < 3; i++) {
      sum = (uint64_t)value_1.bits[i] + (uint64_t)value_2.bits[i] + carry;
      result->bits[i] = (uint32_t)(sum & 0xFFFFFFFF);
      carry = (uint32_t)(sum >> 32) & 1;
    }

    if (carry != 0) {
      error_code = sign1 ? 2 : 1;
    } else
      result->bits[3] = (sign1 << 31) | (scale << 16);
  } else if (sign1 && !sign2) {
    s21_set_sign(&value_1, 0);
    error_code = s21_sub(value_2, value_1, result);
  } else if (!sign1 && sign2) {
    s21_set_sign(&value_2, 0);
    error_code = s21_sub(value_1, value_2, result);
  }
  return error_code;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;
  s21_normalize(&value_1, &value_2);

  int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);
  int scale = s21_get_scale(&value_1);

  uint64_t sub = 0;
  uint32_t borrow = 0;
  s21_set_null(result);

  if (sign1 == sign2) {
    if (!s21_is_equal(value_1, value_2)) {
      s21_set_sign(&value_1, 0);
      s21_set_sign(&value_2, 0);
      if (s21_is_less(value_1, value_2)) {
        error_code = s21_sub(value_2, value_1, result);
        s21_set_sign(result, !sign1);
      } else {
        for (int i = 0; i < 3; i++) {
          sub = (uint64_t)value_1.bits[i] - (uint64_t)value_2.bits[i] - borrow;
          result->bits[i] = (uint32_t)(sub & 0xFFFFFFFF);
          borrow = (sub >> 32) & 1;
        }
        result->bits[3] = scale << 16;
        s21_set_sign(result, sign1);
      }
    }
  } else if (sign1 != sign2) {
    s21_set_sign(&value_2, !sign2);
    error_code = s21_add(value_1, value_2, result);
  }
  return error_code;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;
  int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);
  int result_sign = sign1 ^ sign2;

  int scale1 = s21_get_scale(&value_1);
  int scale2 = s21_get_scale(&value_2);
  int result_scale =
      (value_1.bits[0] == 0 || value_2.bits[0] == 0) ? 0 : scale1 + scale2;

  uint64_t mul;
  uint64_t temp[6] = {0};
  s21_set_null(result);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      mul = (uint64_t)value_1.bits[i] * (uint64_t)value_2.bits[j];
      temp[i + j] += mul & 0xFFFFFFFF;
      temp[i + j + 1] += mul >> 32;
    }
  }

  for (int i = 0; i < 5; i++) {
    temp[i + 1] += temp[i] >> 32;
    temp[i] &= 0xFFFFFFFF;
  }

  if (temp[3] != 0 || temp[4] != 0 || temp[5] != 0) {
    error_code = result_sign ? 2 : 1;
  } else {
    for (int i = 0; i < 3; i++) {
      result->bits[i] = (uint32_t)temp[i];
    }
    result->bits[3] = (result_sign << 31) | (result_scale << 16);
  }

  return error_code;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;
  s21_set_null(result);
  if (s21_checking_zeros(value_2))
    error_code = 3;
  // if (s21_checking_zeros(value_1)) {
  //   error_code = 0;
  // } 
  else {
    int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);
    int result_sign = sign1 ^ sign2;

    int scale1 = s21_get_scale(&value_1);
    int scale2 = s21_get_scale(&value_2);
    int scale_diff = scale1 - scale2;

    s21_decimal dividend = value_1, divisor = value_2;
    s21_set_scale(&dividend, 0);
    s21_set_scale(&divisor, 0);
    if (s21_is_equal(dividend, divisor)) {
      result->bits[0] = 1;
      s21_set_scale(result, 0);
      s21_set_sign(result, result_sign);
    } else {
      s21_long_div(dividend, divisor, result, scale1, scale2, &scale_diff);
      if (scale_diff < 0) {
        for (int i = 0; i < -scale_diff; i++) {
          s21_mul_by10(result);
        }
        scale_diff = 0;
      }

      s21_set_scale(result, scale_diff);
      s21_set_sign(result, result_sign);
    }
  }
  return error_code;
}

void s21_long_div(s21_decimal dividend, s21_decimal divisor,
                  s21_decimal *result, int scale1, int scale2,
                  int *scale_diff) {
  if (dividend.bits[1] == 0 && dividend.bits[2] == 0 && divisor.bits[1] == 0 &&
      divisor.bits[2] == 0) {
    uint64_t num = dividend.bits[0];
    uint64_t den = divisor.bits[0];
    uint64_t quot = num / den;
    uint64_t rem = num % den;
    if (quot <= 0xFFFFFFFF) {
      result->bits[0] = (uint32_t)quot;

      if (rem != 0 && *scale_diff < 28) {
        s21_decimal temp = {0};
        temp.bits[0] = (uint32_t)rem;
        s21_set_scale(&temp, 0);

        for (int i = 0; rem != 0 && i < 28 - (scale1 - scale2); i++) {
          s21_mul_by10(&temp);
          s21_mul_by10(result);
          (*scale_diff)++;
          uint64_t new_num = temp.bits[0];
          uint64_t new_quot = new_num / den;
          rem = new_num % den;

          result->bits[0] += (uint32_t)new_quot;
          temp.bits[0] = (uint32_t)rem;
        }
      }
    }
  } else {
    s21_decimal quotient = {0}, remainder = {0};

    for (int i = 95; i >= 0; i--) {
      s21_left_shift(&remainder);
      remainder.bits[0] |= (dividend.bits[i / 32] >> (i % 32)) & 1;

      if (s21_is_greater_or_equal(remainder, divisor)) {
        s21_sub(remainder, divisor, &remainder);
        quotient.bits[i / 32] |= 1 << (i % 32);
      }
    }
    *result = quotient;
  }
}