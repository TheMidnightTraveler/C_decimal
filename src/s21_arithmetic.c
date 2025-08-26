#include "s21_decimal.h"

// int main() {

// s21_decimal a, b, result, expected;
// s21_set_decimal(&a, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
// s21_set_decimal(&b, 2000001, 0, 0, 6, 0);
// s21_set_decimal(&expected, 2011714430, 1111163318, 2147482574, 0, 0); // 39614061450101443746050102142
// // 39614061450101443746050
// int status = s21_div(a, b , &result);

//   printf("STATUS = %d\n", status);
//   s21_print_decimal(&result);
//   s21_print_decimal(&expected);
//   return 0;
// }

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;

  // инициализируем временные переменные
  uint64_t temp_1[6] = {(uint64_t)value_1.bits[0],
                        (uint64_t)value_1.bits[1],
                        (uint64_t)value_1.bits[2],
                        0,
                        0,
                        0};
  uint64_t temp_2[6] = {(uint64_t)value_2.bits[0],
                        (uint64_t)value_2.bits[1],
                        (uint64_t)value_2.bits[2],
                        0,
                        0,
                        0};

  int scale =
      s21_normalize_temps(temp_1, temp_2, s21_get_scale(&value_1),
                          s21_get_scale(&value_2));  // Приводим к одной степени

  int sign1 = s21_get_sign(&value_1);
  int sign2 = s21_get_sign(&value_2);

  s21_set_null(result);

  if (sign1 == sign2) {
    uint64_t temp[6] = {0};

    for (int i = 0; i < 6; i++) {
      uint64_t sum = (uint64_t)temp_1[i] + (uint64_t)temp_2[i];
      temp[i] = (uint64_t)sum;
    }

    add_result(temp, &scale, &error_code, result, sign1);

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
  // инициализируем временные переменные
  uint64_t temp_1[6] = {(uint64_t)value_1.bits[0],
                        (uint64_t)value_1.bits[1],
                        (uint64_t)value_1.bits[2],
                        0,
                        0,
                        0};
  uint64_t temp_2[6] = {(uint64_t)value_2.bits[0],
                        (uint64_t)value_2.bits[1],
                        (uint64_t)value_2.bits[2],
                        0,
                        0,
                        0};

  int scale =
      s21_normalize_temps(temp_1, temp_2, s21_get_scale(&value_1),
                          s21_get_scale(&value_2));  // Приводим к одной степени

  int sign1 = s21_get_sign(&value_1);
  int sign2 = s21_get_sign(&value_2);
  s21_set_null(result);

  if (sign1 == sign2) {
    s21_set_sign(&value_1, 0);
    s21_set_sign(&value_2, 0);
    if (s21_is_less(value_1, value_2)) {
      error_code = s21_sub(value_2, value_1, result);
      s21_set_sign(result, !sign1);
    } else {
      uint64_t temp[6] = {0};
      for (int i = 0; i < 6; i++) {
        uint64_t sub = (uint64_t)temp_1[i] - (uint64_t)temp_2[i];
        temp[i] = (uint64_t)sub;
      }
      add_result(temp, &scale, &error_code, result, sign1);
      result->bits[3] = (sign1 << 31) | (scale << 16);
    }
  } else if (sign1 != sign2) {
    s21_set_sign(&value_2, !sign2);
    error_code = s21_add(value_1, value_2, result);
  }
  return error_code;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;

  int sign1 = s21_get_sign(&value_1);
  int sign2 = s21_get_sign(&value_2);
  int result_sign = sign1 ^ sign2;

  int scale1 = s21_get_scale(&value_1);
  int scale2 = s21_get_scale(&value_2);
  int result_scale =
      (value_1.bits[0] == 0 || value_2.bits[0] == 0) ? 0 : scale1 + scale2;

  s21_set_null(result);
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

  add_result(temp, &result_scale, &error_code, result, result_sign);
  result->bits[3] = (result_sign << 31) | (result_scale << 16);

  return error_code;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;
  s21_set_null(result);
  if (s21_checking_zeros(value_2))
    error_code = 3;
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
        for (int i = 0; i < -scale_diff; i++) s21_mul_by10(result);
        scale_diff = 0;
      }

      s21_set_scale(result, scale_diff);
      s21_set_sign(result, result_sign);
    }
  }
  return error_code;
}
