#include <float.h>
#include <math.h>

#include "s21_decimal.h"

// Установка переменной к 0
void s21_set_null(s21_decimal *d) {
  d->bits[0] = 0;
  d->bits[1] = 0;
  d->bits[2] = 0;
  d->bits[3] = 0;
}

// Установка значения Decimal
void s21_set_decimal(s21_decimal *d, int low, int mid, int high, int scale,
                     int sign) {
  d->bits[0] = low;   // Младшие 32 бита
  d->bits[1] = mid;   // Средние 32 бита
  d->bits[2] = high;  // Старшие 32 бита
  d->bits[3] = (scale << 16) | (sign << 31);
}

// Установка знака
void s21_set_sign(s21_decimal *d, const int sign) {
  if (sign != 0 && sign != 1) return;

  d->bits[3] &= ~(1 << 31);  // Обнуляем знак
  d->bits[3] |= sign << 31;
}

// Получение знака (0 = положительный, 1 = отрицательный)
int s21_get_sign(s21_decimal *d) { return (d->bits[3] >> 31) & 1; }

// Получение масштаба (степень 10, от 0 до 28)
int s21_get_scale(s21_decimal *d) { return (d->bits[3] >> 16) & 0xFF; }

// Печать Decimal в двоичном виде
void s21_print_binary(s21_decimal *d) {
  for (int i = 0; i < 4; i++) {
    printf("bits[%d]: ", i);
    for (int j = 31; j >= 0; j--) {
      printf("%d", (d->bits[i] >> j) & 1);
      if (j % 8 == 0) printf(" ");  // Разделение на байты
    }
    printf("\n");
  }
}

// Печать Decimal в читаемом виде
void s21_print_decimal(s21_decimal *d) {
  printf("Decimal: %s ", s21_get_sign(d) ? "-" : "+");
  printf("Mantissa: %u%u%u ", (int)d->bits[2], (int)d->bits[1],
         (int)d->bits[0]);
  printf("Scale: 10^%d\n", s21_get_scale(d));
}

// Проверка равенства двух decimal
int s21_dec_eq(s21_decimal a, s21_decimal b) {
  int flag = 1;
  for (int i = 0; i < 4 && flag; i++) {
    if (a.bits[i] != b.bits[i]) flag = 0;
  }
  return flag;
}

// проверка на то, что все значения 0 у s21_decimal value
int s21_checking_zeros(s21_decimal value) {
  int result = 1;
  for (int i = 2; i >= 0 && result; i--) {
    if (value.bits[i] != 0) {
      result = 0;
    }
  }
  return result;
}

// выравнивание степеней
// если степень превышает 28, то уменьшаем ее до 28
// после уравниваем до большей степени (максимум 28)
void s21_normalize(s21_decimal *value_1, s21_decimal *value_2) {
  int slace1 = s21_get_scale(value_1);  // степень
  int slace2 = s21_get_scale(value_2);  // степень
  // if (slace1 > 28) {
  //     slace1 = reduce_degree(valuе_1, slace1 - 28);
  // }
  // if (slace2 > 28) {
  //     slace2 = reduce_degree(valuе_2, slace2 - 28);
  // }
  int slace = slace1 - slace2;
  if (slace > 0) {
    s21_equalize_degree(value_2, slace);
  } else {
    s21_equalize_degree(value_1, abs(slace));
  }
}

// увеличение степени
void s21_equalize_degree(s21_decimal *value, int slace) {
  for (int t = 0; t < slace; t++) {
    // умножаем на 2 побитово
    s21_decimal old = {{0, 0, 0, 0}};
    old.bits[2] = (value->bits[2] << 1) | (value->bits[1] >> 31);
    old.bits[1] = (value->bits[1] << 1) | (value->bits[0] >> 31);
    old.bits[0] = (value->bits[0] << 1);

    // умножаем на 8 побитово
    for (int j = 0; j < 3; j++) {
      value->bits[2] = (value->bits[2] << 1) | (value->bits[1] >> 31);
      value->bits[1] = (value->bits[1] << 1) | (value->bits[0] >> 31);
      value->bits[0] = (value->bits[0] << 1);
    }

    // складываем value * 2 + value * 8
    unsigned sum = 0;
    unsigned int carry = 0;
    for (int i = 0; i < 3; i++) {
      sum = value->bits[i] + old.bits[i] + carry;
      value->bits[i] = sum & 0xFFFFFFFF;
      carry = (sum >> 31) & 1;
    }
  }

  // устанавливаем новую степень в value
  // valuе->bits[3] &= ~(0xFF << 16);
  // unsigned int new = ((s21_get_scale(valuе) + slace)) << 16;
  value->bits[3] |= ((s21_get_scale(value) + slace)) << 16;
  printf("ОЖИДАЕМАЯ СТЕПЕНЬ: %d\n", s21_get_scale(value));
}

void s21_decimal_div_by10(s21_decimal *d) {
  uint64_t rem = 0;
  for (int i = 2; i >= 0; --i) {
    uint64_t cur = (rem << 32) | d->bits[i];
    d->bits[i] = (uint32_t)(cur / 10);
    rem = cur % 10;
  }
}

int s21_mul_by10(s21_decimal *d) {
  uint32_t carry = 0;

  for (int i = 0; i < 3; i++) {
    uint64_t temp = (uint64_t)d->bits[i] * 10 + carry;
    carry = (uint32_t)(temp >> 32);
    d->bits[i] = (uint32_t)temp;
  }

  return carry > 0;
}

uint32_t s21_double_banker_round(double d) {
  uint32_t rounded = 0;

  double whole = floor(d);
  double fraction = d - whole;

  rounded = (uint32_t)whole;
  if (fraction > 0.5 + DBL_EPSILON) {
    rounded++;
  } else if (fraction >= 0.5 - DBL_EPSILON) {
    int is_odd = rounded & 1;
    rounded += is_odd;
  }

  return rounded;
}

/**
 * Возвращает биты значения float в формате uint32_t
 *
 * Использовал для проверки равенства ожидаемой и результирующей
 * последовательностей битов
 *
 * Можно удалить в финальной версии проекта
 */
uint32_t s21_get_float_bit_pattern(const float f) { return *(uint32_t *)&f; }

// уменьшение степени
// int s21_reduce_degree(s21_decimal *value, int slace) {

//     // устанавливаем новую степень в value
//     return s21_get_scale(value);
// }