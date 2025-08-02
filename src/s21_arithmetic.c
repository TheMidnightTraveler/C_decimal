#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) { // +
    int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2); // получаем знаки
    int sum = 0;
    int carry = 0;
    if (sign1 == sign2)
    {
        for (int i = 0; i < 3; i++)
        {
            sum = value_1.bits[i] + value_2.bits[i] + carry;
            result->bits[i] = sum & 0xFFFFFFFF;
            carry = (sum >> 31) & 1;
        }
        
    }
    result->bits[3] = value_1.bits[3] & 0xFFFF0000; // устанавливаем масштаб для результата

    // printf("%d\n", s21_get_scale(&value_1));
    // printf("%d\n", s21_get_scale(&value_2));
    // printf("%d\n", s21_get_scale(result));
    return 0;
}

/*int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) { // -

}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) { // *

}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) { // /

}*/
