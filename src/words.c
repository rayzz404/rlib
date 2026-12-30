#include "../include/word_pos.h"
#include <stdlib.h>

char* find_word_pos(const struct WordPos* words, unsigned long pos)
{
	unsigned long word_id = 0;

	do
	{
		if (words[word_id].string == NULL) break;

		if (words[word_id].position != NULL)
		{
			unsigned long pos_id = 0;

			do
			{
				if (pos_id == words[word_id].pos_count) break;

				if (words[word_id].position[pos_id] == pos) return words[word_id].string;

				pos_id++;
			}
			while (1);
		}

		word_id++;
	}
	while (1);

	return NULL;
}

//same thing but this functions returns position instead of string. we're finding position by a string.
//and if we found nothing we just return the last position

unsigned long find_word_str(const struct WordPos* words, const char* string)
{
	unsigned long word_id = 0;

	do
	{
		if (words[word_id].string == NULL) break;

		unsigned long cur_char = 0;

		//compare the strings

		do {
			if (words[word_id].string[cur_char] == string[cur_char] && words[word_id].string[cur_char] != '\0')
				cur_char++;
			else
				break;
		}
		while (1);
		
		//string has been found. quit the outer loops

		if (words[word_id].string[cur_char] == string[cur_char]) return word_id;

		word_id++;
	}
	while (1);

	return word_id;
}
