# rlib is general-purpose standalone library that provides several functions for different purposes such as: 

1. string editing
2. lexing & parsing 
3. and more

the library is written without any ai. 0 lines was vibecoded.

also you can watch the showcase on my yt channel
<https://www.youtube.com/watch?v=xHFumVJIino>

# examples

## binary manipulations
```c
	unsigned long number = 503;

	printf("number = %lu\n", number);

	//our number (for example 503)

	unsigned long count = count_bits(number);

	//count the bits 

	printf("bit count = %lu\n", count);

	char* num = dec_to_bin(count, number);

	//convert our decimal to binary

	printf("bits = %s\n", num);

	char* num_copy = reverse_string_copy(num, count);

	//reverse it to look correct 

	printf("reversed = %s\n", num_copy);

	free(num);
	num = NULL;

	char* full = fill_bin(num_copy, count);

	//fill with zeros

	printf("filled = %s\n", full);

	free(num_copy);
	num_copy = NULL;
```
## count the charactes & repeats of them
```c
	struct Char* chars = count_chars(full);

	//how many times single characters been repeated in binary

	free(full);
	full = NULL;	

	print_chars_names(chars);

	print_chars(chars);

	free_chars(&chars);
```
## count the words & repeats of them in a string
```c
	char* word_string = "test test idk\0";

	printf("string = %s\n", word_string);

	struct Word* words = count_words(word_string);

	//how many times words been repeated in the word_string

	print_words_names(words);

	print_words(words);
	
	free_words(&words);
```
### count with positions 
```c
    char* hi = "hiiidii\0";

	struct CharPos* poschar = chars_pos(hi);

	print_chpos_names(poschar);

	free_chars_pos(&poschar);
	poschar = NULL;

    //the characters

	char* hi2 = "hello world hello\0";

	struct WordPos* posword = words_pos(hi2);

	print_wordpos_names(posword);

	free_words_pos(&posword);
	posword = NULL;

    //strings(words)
```
## lexing & parsing (don't know what is this language)
```c
	char* string = "a = 5 * (3 * 2) - 1\0";

	printf("input = %s\n", string);

	unsigned long string_size = strlen(string);

	//get the length of the string

	char* string1 = malloc(string_size + 1);
	
	memcpy(string1, string, string_size);

	//copy the string so we can edit this

	string1[string_size] = '\0';

	struct Token* tokens = lex(string1, string_size);

	//tokenize the string

	print_tokens(tokens);

	struct Node* root = parse(tokens);

	//parse the string

	print_nodes(root, 0);

	free_nodes(&root);

	free_tokens(&tokens);
```
## several string manipulations

### get the keyword from string
```c
	char* only = keyword_only(string, "(3 * 2)\0");

	//get only keyword from the string

	printf("only keyword: %s\n", only);

	free(only);
	only = NULL;
```
### cut keyword
```c
	char* no_string = cut_string(string1, "*\0");

	//cut * from this

	printf("cutted = %s\n", no_string);

	free(no_string);
	no_string = NULL;
```
### remove substring from string
```c
	//another string

	char* string2 = "hello my name is ivan\0";

	printf("string = %s\n", string2);

	unsigned long string2_size = strlen(string2);

	char* str2 = malloc(string2_size + 1);

	memcpy(str2, string2, string2_size);

	//copy the string so we can edit it

	str2[string2_size] = '\0';

	char* rem_string = remove_string(str2, "name\0");

	//remove "name" from string

	printf("removed = %s\n", rem_string);

	free(rem_string);
	rem_string = NULL;
```
### combine two strings into one
```c
	char* comb = comb_strings_two(string1, string2);

	//combine "a = 5 * (3 * 2) - 1" with "hello my name is ivan"

	printf("combined = %s\n", comb);

	free(comb);
	comb = NULL;

	free(string1);
	string1 = NULL;

	free(str2);
	str2 = NULL;
```
### trim string or idk how to call it
```c
	//some another string obviously

	char* some_string = "string string string\0";

	printf("string = %s\n", some_string);

	char* trimmed = trim_string(some_string, 7, 13);

	//trim string

	printf("second string = %s\n", trimmed);

	free(trimmed);
	trimmed = NULL;
```
### trim lines
```c
	char* lines = "line1\nline2\nline3\0";

	char* trim_lines = string_lines(lines, 4, 2);

	//trim lines

	printf("trimmed lines = %s\n", trim_lines);

	free(trim_lines);
	trim_lines = NULL;

	char* trim_lines2 = string_lines2(lines, 1, 3);
```
### trim only lines
```c
	//trim only lines (not starting from character, just lines)

	if (trim_lines2 != NULL) printf("trimmed lines 2 = %s\n", trim_lines2);

	free(trim_lines2);
	trim_lines2 = NULL;
```
### replace substring with another substring
```c

	char* some_string2 = malloc(9);
	
	memcpy(some_string2, "im tired\0", 9);

	repl_string(&some_string2, 0, "no\0");

	//replace im with no

	printf("replaced = %s\n", some_string2);

	free(some_string2);
	some_string = NULL;
```
## number manipulations

### convert positive number without sign to a string
```c
	unsigned char tens = unum_tens(number);

	char* unum_string = unum_to_string_null(number, tens);

	//convert 503 into "503" string

	printf("unsigned number string = %s\n", unum_string);
```
### do the same with length
```c
	char msg[23] = "unsigned with length = ";

	char* unum_string_len = unum_to_string(number, tens);
	
	//convert 503 into "503" string using length

	write(1, msg, 23);

	write(1, unum_string_len, tens);

	putchar('\n');
```
### convert negative 
```c
	long neg = -503;

	unsigned char negtens = neg_tens(neg);

	char* neg_string = neg_to_string_null(neg, negtens);
	
	//convert -503 into "-503" string

	printf("negative number string = %s\n", neg_string);
```
### same with length
```c

	char msg2[23] = "negative with length = ";

	char* neg_string_len = neg_to_string(neg, negtens);
	
	//convert -503 into "-503" string using length

	write(1, msg2, 23);

	write(1, neg_string_len, negtens + 1);

	putchar('\n');
	
	//convert "-503" into -503 string using length
```
### do the same as we just did but for string
```c
	long neg_num = string_to_neg(neg_string_len, negtens + 1);

	printf("negative number = %ld\n", neg_num);

	free(neg_string_len);
	neg_string_len = NULL;
	
	//convert "-503" into -503 string using '\0'
```
### use '\0' instead of length
```c
	long neg_num_null = string_to_neg_null(neg_string);

	printf("negative number with null = %ld\n", neg_num_null);

	free(neg_string);
	neg_string = NULL;
	
	//convert "503" into 503 string using length
```
### convert string to a positive unsigned number
```c
	unsigned long unum = string_to_unum(unum_string_len, tens);

	printf("unsigned number = %lu\n", unum);

	free(unum_string_len);
	unum_string_len = NULL;
	
	//convert "503" into 503 string using null
```
### same with '\0'
```c
	unsigned long unum_null = string_to_unum_null(unum_string);

	printf("unsigned number with null = %lu\n", unum_null);

	free(unum_string);
	unum_string = NULL;
```
### a little manipulation with float number
```c
	//convert string as float number to an actual float number

	char* fstring = "-1.5\0";

	double fnum = string_to_float_null(fstring);

	printf("float number = %f\n", fnum);
```
