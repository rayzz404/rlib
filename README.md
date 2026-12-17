# rlib is general-purpose standalone library that provides several functions for different purposes such as: 

1. string editing
2. lexing & parsing 
3. and more

the library is written without any ai. 0 lines was vibecoded.

# examples

binary manipulations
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
count the characters & repeats of them in a string
```c

	struct Char* chars = count_chars(full);

	//how many times single characters been repeated in binary

	free(full);
	full = NULL;	

	print_chars_names(chars);

	print_chars(chars);

	free_chars(&chars);
```
count the words & repeats of them in a strings
```c
	char* word_string = "test test idk\0";

	printf("string = %s\n", word_string);

	struct Word* words = count_words(word_string);

	//how many times words been repeated in the word_string

	print_words_names(words);

	print_words(words);
	
	free_words(&words);
```
lexing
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
```
parse the tokens
```c
	struct Node* root = parse(tokens);

	//parse the string

	print_nodes(root, 0);

	free_nodes(&root);

	free_tokens(&tokens);
```
several string manipulations
```c
	char* only = keyword_only(string, "(3 * 2)\0");

	//get only keyword from the string

	printf("only keyword: %s\n", only);

	free(only);
	only = NULL;

	char* no_string = cut_string(string1, "*\0");

	//cut * from this

	printf("cutted = %s\n", no_string);

	free(no_string);
	no_string = NULL;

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

	char* comb = comb_strings_two(string1, string2);

	//combine "a = 5 * (3 * 2) - 1" with "hello my name is ivan"

	printf("combined = %s\n", comb);

	free(comb);
	comb = NULL;

	free(string1);
	string1 = NULL;

	free(str2);
	str2 = NULL;

	//some another string obviously

	char* some_string = "string string string\0";

	printf("string = %s\n", some_string);

	char* trimmed = trim_string(some_string, 7, 13);

	printf("second string = %s\n", trimmed);

	free(trimmed);
	trimmed = NULL;

	char* lines = "line1\nline2\nline3\0";

	char* trim_lines = string_lines(lines, 4, 2);

	printf("trimmed lines = %s\n", trim_lines);

	free(trim_lines);
	trim_lines = NULL;

	char* trim_lines2 = string_lines2(lines, 1, 3);

	if (trim_lines2 != NULL) printf("trimmed lines 2 = %s\n", trim_lines2);

	free(trim_lines2);
	trim_lines2 = NULL;

	char* some_string2 = malloc(9);
	
	memcpy(some_string2, "im tired\0", 9);

	repl_string(&some_string2, 0, "no\0");

	printf("replaced = %s\n", some_string2);

	free(some_string2);
	some_string = NULL;
```
number manipulations
```c
	unsigned char tens = uint_tens(number);

	char* uint_string = uint_to_string_null(number, tens);

	printf("unsigned number string = %s\n", uint_string);

	char msg[23] = "unsigned with length = ";

	char* uint_string_len = uint_to_string(number, tens);

	write(1, msg, 23);

	write(1, uint_string_len, tens);

	putchar('\n');

	long negnum = -503;

	unsigned char neg_tens = negnum_tens(negnum);

	char* negnum_string = negnum_to_string_null(negnum, neg_tens);

	printf("negative number string = %s\n", negnum_string);

	char msg2[23] = "negative with length = ";

	char* negnum_string_len = negnum_to_string(negnum, neg_tens);

	write(1, msg2, 23);

	write(1, negnum_string_len, neg_tens + 1);

	putchar('\n');

	long neg_num = string_to_negnum(negnum_string_len, neg_tens + 1);

	printf("negative number = %ld\n", neg_num);

	free(negnum_string_len);
	negnum_string_len = NULL;

	long neg_num_null = string_to_negnum_null(negnum_string);

	printf("negative number with null = %ld\n", neg_num_null);

	free(negnum_string);
	negnum_string = NULL;

	unsigned long uint = string_to_uint(uint_string_len, tens);

	printf("unsigned number = %lu\n", uint);

	free(uint_string_len);
	uint_string_len = NULL;
	
	unsigned long uint_null = string_to_uint_null(uint_string);

	printf("unsigned number with null = %lu\n", uint_null);

	free(uint_string);
	uint_string = NULL;

	//do some manipulation with the float string

	char* fstring = "-1.5";

	double fnum = string_to_float_null(fstring);

	printf("float = %f\n", fnum);

```
