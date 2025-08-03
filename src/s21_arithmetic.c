#include "s21_decimal.h"

void s21_change_sign(
    s21_decimal *value,
    int sign) {  // меняем знак, нужно добавить в help_functions.c
  uint32_t scale = value->bits[3] & 0x7FFF0000;
  value->bits[3] = scale | ((sign ? 1 : 0) << 31);
}

int s21_add(s21_decimal value_1, s21_decimal value_2,
            s21_decimal *result) {  // +
  int error_code = 0;
  int sign1 = s21_get_sign(&value_1),
      sign2 = s21_get_sign(&value_2);  // получаем знаки

  uint64_t sum = 0;
  uint32_t carry = 0;
  for (int i = 0; i < 4; i++) result->bits[i] = 0;

  if (sign1 == sign2) {
    for (int i = 0; i < 3; i++) {
      sum = (uint64_t)value_1.bits[i] + (uint64_t)value_2.bits[i] + carry;
      result->bits[i] = (uint32_t)(sum & 0xFFFFFFFF);
      carry = (uint32_t)(sum >> 32) & 1;
    }
    if (carry != 0)
      error_code =
          sign1 ? 2 : 1;  // Отрицательное или положительное переполнение
    else
      result->bits[3] =
          (sign1 << 31) |
          (value_1.bits[3] &
           0xFFFF0000);  // устанавливаем масштаб и знак для результата
  } else if (sign1 && !sign2) {
    s21_change_sign(&value_1, 0);
    error_code = s21_sub(value_2, value_1, result);
  } else if (!sign1 && sign2) {
    s21_change_sign(&value_2, 0);
    error_code = s21_sub(value_1, value_2, result);
  }
  return error_code;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2,
            s21_decimal *result) {  // -
  int error_code = 0;
  int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);

  uint64_t sub = 0;
  uint32_t borrow = 0;
  for (int i = 0; i < 4; i++) result->bits[i] = 0;

  if (sign1 == sign2) {
    if (!s21_is_equal(value_1, value_2)) {
      s21_change_sign(&value_1, 0);
      s21_change_sign(&value_2, 0);
      if (s21_is_less(value_1, value_2)) {
        error_code = s21_sub(value_2, value_1, result);
        s21_change_sign(result, !sign1);
      } else {
        for (int i = 0; i < 3; i++) {
          sub = (uint64_t)value_1.bits[i] - (uint64_t)value_2.bits[i] - borrow;
          result->bits[i] = (uint32_t)(sub & 0xFFFFFFFF);
          borrow = (sub >> 32) & 1;
        }
        // printf("borrow = %d\n", borrow);
        // if (borrow != 0) error_code = sign1 ? 2 : 1;
      }
    }
  } else if (sign1 != sign2) {
    s21_change_sign(&value_2, !sign2);
    error_code = s21_add(value_1, value_2, result);
  }
  return error_code;
}

/*int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
// *

}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) { //
/

}*/
