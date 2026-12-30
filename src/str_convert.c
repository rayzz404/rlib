#pragma once

#include <stdlib.h>

//several functions to convert string into something

/*
 * counts the number of tens of unsigned integer
 *
 * 1e1 = 10
 * 1e2 = 100 etc
 */

unsigned char unum_tens(unsigned long num)
{
        unsigned char tens = 0;

        if (num < 10)
                tens = 1;
        else if (num < 1e2)
                tens = 2;
        else if (num < 1e3)
                tens = 3;
        else if (num < 1e4)
                tens = 4;
        else if (num < 1e5)
                tens = 5;
        else if (num < 1e6)
                tens = 6;
        else if (num < 1e7)
                tens = 7;
        else if (num < 1e8)
                tens = 8;
        else if (num < 1e9)
                tens = 9;
        else if (num < 1e10)
                tens = 10;
        else if (num < 1e11)
                tens = 11;
        else if (num < 1e12)
                tens = 12;
        else if (num < 1e13)
                tens = 13;
        else if (num < 1e14)
                tens = 14;
        else if (num < 1e15)
                tens = 15;
        else if (num < 1e16)
                tens = 16;
        else if (num < 1e17)
                tens = 17;
        else if (num < 1e18)
                tens = 18;
        else if (num < 1e19)
                tens = 19;
        else
                tens = 20;

        return tens;
}

// same for negative integer

unsigned char neg_tens(long num)
{
        num = -num;

        return unum_tens((unsigned long)num);
}

// for general signed/unsigned number

unsigned char num_tens(long num)
{
        if (num < 0) num = -num;

        return unum_tens((unsigned long)num);
}

/*
 * converts unsigned integer into a string
 *
 * it uses previous function to recognize how long string should be
 *
 * mods by 10 and adds '0' to get the 'last digit' of integer until the integer is 0
 */

char* uts(unsigned long num)
{
	unsigned long tens = unum_tens(num);

	char* string = malloc(tens);

	if (string == NULL) return string;

	do
	{
		if (tens == 0) break;

		string[tens - 1] = num % 10 + '0';

		num /= 10;

		tens--;
	}
	while (1);

	return string;
}

char* unum_to_string(unsigned long num, unsigned char tens)
{
        char* string = malloc(tens);

        if (string == NULL) return string;

        do {
                if (tens == 0) break;

                string[tens - 1] = num % 10 + '0';

                num /= 10;

                tens--;
        }
        while (1);

        return string;
}

// same functions but with null

char* uts_null(unsigned long num)
{
	unsigned long tens = unum_tens(num);

	char* string = malloc(tens + 1);

	if (string == NULL) return string;

	string[tens] = '\0';

	do
	{
		if (tens == 0) break;

		string[tens - 1] = num % 10 + '0';

		num /= 10;

		tens--;
	}
	while (1);

	return string;
}

char* unum_to_string_null(unsigned long num, unsigned char tens)
{
        char* string = malloc(tens + 1);

        if (string == NULL) return string;

        string[tens] = '\0';

        do {
                if (tens == 0) break;

                string[tens - 1] = num % 10 + '0';

                num /= 10;

                tens--;
        }
        while (1);

        return string;
}

// same for negative integer but we convert it to positive and add '-' at the start of the string
//
// notice that length is tens + 1, not tens so for the loop this will be like
// for (int i = 0; i < tens + 1; i++) ...

char* nts(long num)
{
	unsigned long tens = neg_tens(num);

	num = -num;

	char* string = malloc(tens + 1);

	if (string == NULL) return string;

	string[0] = '-';

	do
	{
		if (tens == 0) break;

		string[tens] = num % 10 + '0';

		num /= 10;

		tens--;
	}
	while (1);

	return string;
}

char* neg_to_string(long num, unsigned char tens)
{
        num = -num;

        char* string = malloc(tens + 1);

        if (string == NULL) return string;

        string[0] = '-';

        do {
                if (tens == 0) break;

                string[tens] = num % 10 + '0';

                num /= 10;

                tens--;
        }
        while (1);

        return string;
}

// same but with '\0'

char* nts_null(long num)
{
	unsigned long tens = neg_tens(num);

	num = -num;

	char* string = malloc(tens + 2);

	if (string == NULL) return string;

        string[tens + 1] = '\0';

	string[0] = '-';

	do
	{
		if (tens == 0) break;

		string[tens] = num % 10 + '0';

		num /= 10;

		tens--;
	}
	while (1);

	return string;
}

char* neg_to_string_null(long num, unsigned char tens)
{
        num = -num;

        char* string = malloc(tens + 2);

        if (string == NULL) return string;

        string[tens + 1] = '\0';

        string[0] = '-';

        do {
                if (tens == 0) break;

                string[tens] = num % 10 + '0';

                num /= 10;

                tens--;
        }
        while (1);

        return string;
}

/*
 * this function converts string into unsigned integer
 *
 * it just substracts '0' from each character of the string and multiplies the integer by 10
 *
 * 'len' is char because we don't have numbers so big for other types
 *
 * so this only works with size of the string
 * check function below for '\0'
 */

unsigned long string_to_unum(const char* string, const char len)
{
        unsigned long num = 0;

        char string_id = 0;

        do {
                num += string[string_id] - '0';

                string_id++;

                if (string_id == len) break;

                num *= 10;
        }
        while (1);

        return num;
}

// same thing but it uses '\0' instead of size

unsigned long string_to_unum_null(const char* string)
{
        unsigned long num = 0;

        char string_id = 0;

        do {
                num += string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0') break;

                num *= 10;
        }
        while (1);

        return num;
}

// same thing but for signed value

long string_to_neg(const char* string, const char len)
{
        long num = 0;

        char string_id = 1;

        do {
                num -= string[string_id] - '0';

                string_id++;

                if (string_id == len) break;

                num *= 10;
        }
        while (1);

        return num;
}

// same as previous but for signed

long string_to_neg_null(const char* string)
{
        long num = 0;

        char string_id = 1;

        do {
                num -= string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0') break;

                num *= 10;
        }
        while (1);

        return num;
}

/*
 * function to convert string into a float number
 *
 * it does almost same thing as I did in string_to_unum and string_to_neg but it looks for '.'
 * and divides number by the additional integer 'dot_num' that basically shows how long the string after '.'
 */

double string_to_ufloat(const char* string, const unsigned long len)
{
        double float_num = 0;

        unsigned long string_id = 0;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string_id == len)
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {

                                if (string_id == len)
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// same but for '\0'

double string_to_ufloat_null(const char* string)
{
        double float_num = 0;

        unsigned long string_id = 0;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0')
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {
                                if (string[string_id] == '\0')
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// same function for negative

double string_to_nfloat(const char* string, const unsigned long len)
{
        double float_num = 0;

        unsigned long string_id = 1;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string_id == len)
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {

                                if (string_id == len)
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// same but for '\0'

double string_to_nfloat_null(const char* string)
{
        double float_num = 0;

        unsigned long string_id = 1;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0')
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {
                                if (string[string_id] == '\0')
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// still same function for both negative and positive

double string_to_float(const char* string, const unsigned long len)
{
        double float_num = 0;

        unsigned long string_id = 0;

        if (string[string_id] == '-') string_id++;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string_id == len)
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {

                                if (string_id == len)
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}

// same but for '\0'

double string_to_float_null(const char* string)
{
        double float_num = 0;

        unsigned long string_id = 0;

        if (string[string_id] == '-') string_id++;

        do {
                float_num += string[string_id] - '0';

                string_id++;

                if (string[string_id] == '\0')
                {
                        if (string[0] == '-') return -float_num;
                        return float_num;
                }

                if (string[string_id] == '.')
                {
                        string_id++;

                        unsigned long dot_num = 10;

                        do {
                                if (string[string_id] == '\0')
                                {
                                        if (string[0] == '-') return -float_num;
                                        return float_num;
                                }

                                float_num += (double)(string[string_id] - '0') / dot_num;

                                string_id++;

                                dot_num *= 10;
                        }
                        while (1);
                }

                float_num *= 10;
        }
        while (1);
}
