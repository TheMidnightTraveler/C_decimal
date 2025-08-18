#include "s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) { // в сторону отрицательной бесконечности
    int output = 0;
    s21_set_null(result);

    if (!s21_correct_decimal(&value)) { 
        output = 1;
    } else {
        int scale = s21_get_scale(&value);
        int sign = s21_get_sign(&value);
        s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale, s21_get_sign(&value));
        int flag_number_not_zerro = 0;
        for (int i = 0; i < scale - 1; i++) {
            
            if (s21_decimal_get_last_number(result) != 0) {
                flag_number_not_zerro = 1;
            };
            s21_decimal_div_by10(result);
        }
        
        if (!sign) {
            // если число положительное
            s21_decimal_div_by10(result); 
        } else {
            // если число отрицательное, и flag_number_not_zerro показывает - все нули после запятой или есть числа > 0
            // если есть где-то не ноль - (-1234.000001) при округлении будет -1235
            s21_decimal_div_by10(result); 
            result->bits[0] = result->bits[0] + flag_number_not_zerro;
        }
        s21_set_scale(result, 0);
    }
    return output;
}

int s21_truncate(s21_decimal value, s21_decimal *result) { // Возвращает целые цифры (доходит до скейла == 0)
    int output = 0;
    s21_set_null(result);
    
    if (!s21_correct_decimal(&value)) { 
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
    s21_set_null(result);

    if (!s21_correct_decimal(&value)) { 
        output = 1;
    } else {
        int sign = s21_get_sign(&value);
        int scale = s21_get_scale(&value);
        s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale, !sign);
    }

    return output;
}

int s21_round(s21_decimal value, s21_decimal *result) { // до ближайшего целого числа
    int output = 0;
    s21_set_null(result);

    if (!s21_correct_decimal(&value)) { 
        output = 1;
    } else {
        int scale = s21_get_scale(&value);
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