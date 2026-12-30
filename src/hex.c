#pragma once

#include <stdio.h>
#include <stdlib.h>

//reads hex

void read_hex()
{
	char ch = 0;

	unsigned long value_size = 2;

	char* value = malloc(value_size);

	if (value == NULL) return;

	unsigned long value_ind = 0;

	do
	{
		scanf("%c", &ch);

		if (
		(ch >= '0' && ch <= '9')
		|| 
		(ch >= 'A' && ch <= 'F')
		|| 
		(ch >= 'a' && ch <= 'f')
		)
		value[value_ind] = ch;
		else if (ch == '\n') break;
		
		value_ind++;

		if (value_ind == value_size)
		{
			value_size *= 2;

			char* temp_value = realloc(value, value_size);

			if (temp_value == NULL) break;

			value = temp_value;
		}
	}
	while (1);

	ch = 0;

	unsigned long char_ind = 0;
       
	char num_count = 0;

	do
	{
		if (char_ind == value_ind) break;

		if (value[char_ind] >= '0' && value[char_ind] <= '9') ch += value[char_ind] - '0';
		else if (value[char_ind] >= 'A' && value[char_ind] <= 'F') ch += value[char_ind] - 'A' + 10;
		else if (value[char_ind] >= 'a' && value[char_ind] <= 'f') ch += value[char_ind] - 'a' + 10;
		else 
		{
			char_ind++;
			continue;
		}

		char_ind++; num_count++;

		if (num_count >= 2)
		{
			printf("%d ", ch);	
			ch = 0; num_count = 0;
		}
		else ch *= 16;
	}
	while (1);

	free(value);
}
