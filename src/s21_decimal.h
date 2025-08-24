#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  uint32_t bits[4];
} s21_decimal;

// arithmetic
// Kод ошибок
// 0 — OK;
// 1 — число слишком велико или равно бесконечности;
// 2 — число слишком мало или равно отрицательной бесконечности;
// 3 — деление на 0.
int s21_add(s21_decimal value_1, s21_decimal value_2,
            s21_decimal *result);  // +
int s21_sub(s21_decimal value_1, s21_decimal value_2,
            s21_decimal *result);  // -
int s21_mul(s21_decimal value_1, s21_decimal value_2,
            s21_decimal *result);  // *
int s21_div(s21_decimal value_1, s21_decimal value_2,
            s21_decimal *result);  // /

// comparison
// Возвращаемое значение:
// 0 — FALSE;
// 1 — TRUE.
int s21_is_less(s21_decimal value_1, s21_decimal value_2);              // <
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);     // <=
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);           // >
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);  // >=
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);             // ==
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);         // !=

// сonverters
// Возвращаемое значение — код ошибки:
// 0 — OK;
// 1 — ошибка конвертации.
int s21_from_int_to_decimal(int src, s21_decimal *dst);  // Из int в decimal
int s21_from_float_to_decimal(float src,
                              s21_decimal *dst);  // Из float в decimal
int s21_from_decimal_to_int(s21_decimal src, int *dst);  // Из decimal в int
int s21_from_decimal_to_float(s21_decimal src,
                              float *dst);  // Из decimal в float

// other_functions
// Возвращаемое значение — код ошибки:
// 0 — OK;
// 1 — ошибка вычисления.
int s21_floor(s21_decimal value,
              s21_decimal *result);  // в сторону отрицательной бесконечности
int s21_round(s21_decimal value,
              s21_decimal *result);  // до ближайшего целого числа
int s21_truncate(s21_decimal value,
                 s21_decimal *result);  // Возвращает целые цифры
int s21_negate(
    s21_decimal value,
    s21_decimal *result);  //  результат умножения указанного Decimal на -1

// вспомогательные функции
void s21_set_null(s21_decimal *d);
void s21_set_decimal(s21_decimal *d, uint32_t low, uint32_t mid, uint32_t high,
                     int scale, int sign);
void s21_set_sign(s21_decimal *d, const int sign);
void s21_set_scale(s21_decimal *d, int scale);
int s21_get_sign(s21_decimal *d);
int s21_get_scale(s21_decimal *d);
void s21_print_binary(s21_decimal *d);
void s21_print_decimal(s21_decimal *d);
int s21_checking_zeros(s21_decimal value);
void s21_normalize(s21_decimal *valuе_1, s21_decimal *valuе_2);
int s21_decimal_div_by10(s21_decimal *d);
int s21_mul_by10(s21_decimal *d);
uint32_t s21_double_banker_round(double d);
int s21_correct_decimal(s21_decimal *value);
int s21_decimal_get_last_number(s21_decimal *d);
int s21_big_decimal_div_by10(uint64_t *d);
void s21_big_dec_mul_by_10(uint64_t *temp);
void s21_left_shift(s21_decimal *d);
int s21_normalize_temps(uint64_t *temp_1, uint64_t *temp_2, int scale_1,
                        int scale_2);
void add_result(uint64_t *temp, int *scale, int *error_code,
                s21_decimal *result, int sign1);
void s21_long_div(s21_decimal dividend, s21_decimal divisor,
                  s21_decimal *result, int scale1, int scale2, int *scale_diff);
#endif