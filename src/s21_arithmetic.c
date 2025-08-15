#include "s21_decimal.h"

// int main() {
//     s21_decimal a, b, result, expected;
//     s21_set_decimal(&a, 5603, 0, 0, 10, 0);
//     s21_set_decimal(&b, 3, 0, 0, 2, 0);
//     int status = s21_add(a, b, &result);

//     printf("status = %d\n", status);
//     s21_print_decimal(&result);
//     return 0;
// }

int s21_add(s21_decimal value_1, s21_decimal value_2,
            s21_decimal *result) {  // +
  int error_code = 0;               // код ошибки

//   s21_normalize_add_and_sub(&value_1, &value_2); // в этом месте нужна функция для выравнивания степни
  int sign1 = s21_get_sign(&value_1),
      sign2 = s21_get_sign(&value_2);  // получаем знаки

  // Получаем масштабы
  int scale1 = s21_get_scale(&value_1);
  int scale2 = s21_get_scale(&value_2);
  int result_scale = (scale1 > scale2) ? scale1 : scale2;

  uint64_t sum = 0;
  uint32_t carry = 0;
  s21_set_null(result);  // обнуляем результат

  if (sign1 == sign2) {
    for (int i = 0; i < 3; i++) {
      sum = (uint64_t)value_1.bits[i] + (uint64_t)value_2.bits[i] + carry;
      result->bits[i] = (uint32_t)(sum & 0xFFFFFFFF);
      carry = (uint32_t)(sum >> 32) & 1;
    }
    if (carry != 0) {
      error_code =
          sign1 ? 2 : 1;  // Отрицательное или положительное переполнение
    } else
      result->bits[3] =
          (sign1 << 31) |
          (result_scale << 16);  // устанавливаем масштаб и знак для результата
  } else if (sign1 && !sign2) {
    s21_set_sign(&value_1, 0);
    error_code = s21_sub(value_2, value_1, result);
  } else if (!sign1 && sign2) {
    s21_set_sign(&value_2, 0);
    error_code = s21_sub(value_1, value_2, result);
  }
  return error_code;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2,
            s21_decimal *result) {  // -
  int error_code = 0;
  //   s21_normalize_add_and_sub(&value_1, &value_2); // в этом месте нужна функция для выравнивания степни

  int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);

  // Получаем масштабы
  int scale1 = s21_get_scale(&value_1);
  int scale2 = s21_get_scale(&value_2);
  int result_scale = (scale1 > scale2) ? scale1 : scale2;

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
        result->bits[3] = result_scale << 16;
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
  int result_sign = sign1 ^ sign2;  // получаем результирующий знак

  // Получаем масштабы
  int scale1 = s21_get_scale(&value_1);
  int scale2 = s21_get_scale(&value_2);
  int result_scale = (value_1.bits[0] == 0 || value_2.bits[0] == 0)? 0 : scale1 + scale2;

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

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) { // не совсем корректно работает
  int error_code = 0;
  int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);
  int result_sign = sign1 ^ sign2;

  int scale1 = s21_get_scale(&value_1);
  int scale2 = s21_get_scale(&value_2);
  int result_scale = (scale1 == 0) ? scale1 : scale1 - scale2;

  uint64_t div;
  uint64_t remain;
  uint64_t temp[6] = {0};
  s21_set_null(result);
  if (s21_checking_zeros(value_2))
    error_code = 3;
  else {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        if ((uint64_t)value_2.bits[j] != 0) {
          div = (uint64_t)value_1.bits[i] / (uint64_t)value_2.bits[j];
          remain = (uint64_t)value_1.bits[i] % (uint64_t)value_2.bits[j];
          temp[i + j] += div & 0xFFFFFFFF;
          temp[i + j + 1] += div >> 32;
        }
      }
    }
    // printf("div = %ld remain = %ld\n",div, remain);

    // for (int i = 0; i < 5; i++) {
    //   temp[i + 1] += temp[i] >> 32;
    //   temp[i] &= 0xFFFFFFFF;
    // }
    if (temp[3] != 0 || temp[4] != 0 || temp[5] != 0) {
      error_code = result_sign ? 2 : 1;
    } else {
      for (int i = 0; i < 3; i++) {
        result->bits[i] = (uint32_t)temp[i];
      }
      if (scale1 == 0 && scale2 != 0) result->bits[0] *= pow(10, scale2);
      result->bits[3] = (result_sign << 31) | (result_scale << 16);
    }
  }

  return error_code;
}
