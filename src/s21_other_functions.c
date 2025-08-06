#include "s21_decimal.h"

#define MAX_UINT32_T 4294967295

int main() {
    // s21_decimal a = {{101112, 12345, 6789, 0}};
    // s21_decimal b = {{101112, 12345, 6789, 0}};
    // s21_decimal value_1 = {{0xFF, 1234, 6989, 0}};
    // s21_decimal value_2 = {{0xFF, 12345, 6989, 0}};
    s21_decimal value_1 = {{98705, MAX_UINT32_T, 0, 5 << 16 | 1 << 31}};
    // s21_decimal value_2 = {{9, 0, 0, 4 << 16 | 1 << 31}};
    s21_decimal result = {{0, 0, 0, 0}};
    // printf("Rezult: %d\n",  s21_truncate(value_1, &result));
    printf("Rezult: %d\n",  s21_round(value_1, &result));
    s21_print_decimal(&value_1);
    s21_print_decimal(&result);
    return 0;
}

// Установка степени
void s21_set_scale(s21_decimal *d, int scale) {
    d->bits[3] = scale << 16 | s21_get_sign(d) << 31;
}

// проверка на корректность степени у s21_decimal
int s21_correct_decimal(s21_decimal *value) {
    return s21_get_scale(value) > 28;
}

void s21_decimal_div_by10(s21_decimal *d) { // Функция Ахмада
  uint64_t rem = 0;
  for (int i = 2; i >= 0; --i) {
    uint64_t cur = (rem << 32) | d->bits[i];
    d->bits[i] = (uint32_t)(cur / 10);
    rem = cur % 10;
  }
}

// возвращает последнюю цифру числа
int s21_decimal_get_last_number(s21_decimal *d) {
    uint64_t rem = 0;
    for (int i = 2; i >= 0; --i) {
        uint64_t cur = (rem << 32) | d->bits[i];
        rem = cur % 10;
    }
    return (int)rem;
}

int s21_floor(s21_decimal value, s21_decimal *result) { // в сторону отрицательной бесконечности
    int output = 0;
    
    if (result == NULL) {
        output = 1;
    } else if (s21_correct_decimal(&value)) { 
        output = 1;
    } else {
        int scale = s21_get_scale(&value);
        int sign = s21_get_sign(&value);
        s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale, s21_get_sign(&value));
        for (int i = 0; i < scale - 1; i++) s21_decimal_div_by10(result); 
        int last_number = s21_decimal_get_last_number(result);
        if (!sign || last_number == 0) {
            // если число положительное или если после запятой идет 0, то в любом случае остается то же целое число
            s21_decimal_div_by10(result); 
        } else if (last_number != 0) {
            // если число отрицательное, и после запятой не 0 то округляем вниз, в данном случае это будет +1
            s21_decimal_div_by10(result); 
            result->bits[0] = result->bits[0] + 1;
        }
        s21_set_scale(result, 0);
    }
    return output;
}

int s21_truncate(s21_decimal value, s21_decimal *result) { // Возвращает целые цифры (доходит до скейла == 0)
    int output = 0;

    if (result == NULL) {
        output = 1;
    } else if (s21_correct_decimal(&value)) { 
        output = 1;
    } else {
        int scale = s21_get_scale(&value);
        s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale, s21_get_sign(&value));
        for (int i = 0; i < scale; i++) {
            s21_decimal_div_by10(result);
        }
        s21_set_scale(result, 0);
    }
    return output;
}

int s21_negate(s21_decimal value, s21_decimal *result) { //  результат умножения указанного Decimal на -1
    int output = 0;

    if (result == NULL) {
        output = 1;
    } else if (s21_correct_decimal(&value)) { 
        output = 1;
    } else {
        int sign = s21_get_sign(&value);
        if (sign) {
            s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], s21_get_scale(&value), !sign);
        } else {
            s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], s21_get_scale(&value), sign);
        }
    }

    return output;
}

int s21_round(s21_decimal value, s21_decimal *result) { // до ближайшего целого числа
    int output = 0;
    
    if (result == NULL) {
        output = 1;
    } else if (s21_correct_decimal(&value)) { 
        output = 1;
    } else {
        int scale = s21_get_scale(&value);
        int sign = s21_get_sign(&value);
        s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale, s21_get_sign(&value));
       
        for (int i = 0; i < scale - 1; i++) s21_decimal_div_by10(result); 
        int last_number = s21_decimal_get_last_number(result);
        if ( last_number < 5) {
            s21_decimal_div_by10(result);
        } else {
            s21_decimal_div_by10(result); 
            result->bits[0] = result->bits[0] + 1;
        }
        s21_set_scale(result, 0);
    }
    return output;
}