// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	size_t i = 0;

	for (; source[i] != '\0'; i++)
		destination[i] = source[i];
	destination[i] = '\0';

	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	size_t i = 0;

	for (; source[i] != '\0' && i <= len; i++)
		destination[i] = source[i];
	destination[i] = '\0';

	return destination;
}

char *strcat(char *destination, const char *source)
{
	size_t i = 0;
	size_t len = strlen(destination);

	for (; source[i] != '\0'; i++)
		destination[i + len] = source[i];
	destination[i + len] = '\0';

	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	size_t i = 0;
	size_t len1 = strlen(destination);

	for (; source[i] != '\0' && i < len; i++)
		destination[i + len1] = source[i];
	destination[i + len1] = '\0';

	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	for (; *str1 != '\0' && *str2 != '\0'; str1++, str2++)
		if (*str1 != *str2) {
			return *str1 - *str2;
		}

    return *str1 - *str2;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	size_t i = 0;
	for (; *str1 != '\0' && *str2 != '\0' && i < len; str1++, str2++, i++)
		if (*str1 != *str2) return *str1 - *str2;

	if(i == len) return 0;
	return *str1 - *str2;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	for (; *str != '\0'; str++)
		if(*str == c) return (char *)str;

	if (c == '\0') return (char *)str;
	return NULL;
}

char *strrchr(const char *str, int c)
{
	int i = strlen(str);
	for (; i >= 0; i--)
		if(str[i] == c) return (char *)str + i;

	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	if (*needle == '\0') return (char *)haystack;

	for (; *haystack != '\0'; haystack++)
		if(strncmp(haystack, needle, strlen(needle)) == 0) return (char *)haystack;

	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	int hay_sz = strlen(haystack);
	int needle_sz = strlen(needle);

	if (needle_sz == 0) return (char *)haystack + hay_sz;
	if (hay_sz < needle_sz) return NULL;

	for (int i = hay_sz - needle_sz; i >= 0; i--)
		if(strncmp(haystack + i, needle, strlen(needle)) == 0) return (char *)haystack + i;

	return NULL;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	unsigned char *dest = destination;
    const unsigned char *src = source;

	size_t i = 0;
	for (; i < num; i++)
		dest[i] = src[i];

	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	unsigned char *dest = destination;
    const unsigned char *src = source;

	size_t i = 0;
	if (dest < src) {
		for (; i < num; i++)
			dest[i] = src[i];
	} else if (dest > src) {
		for (i = num; i > 0; i--)
			dest[i - 1] = src[i - 1];
	}
	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	const unsigned char *aux1 = ptr1;
    const unsigned char *aux2 = ptr2;

	size_t i = 0;
	for (; *aux1 != '\0' && *aux2 != '\0' && i < num; aux1++, aux2++, i++)
		if (*aux1 != *aux2) return *aux1 - *aux2;

	if (i == num) return 0;
	return *aux1 - *aux2;
}

void *memset(void *source, int value, size_t num)
{
	unsigned char *aux = source;

	size_t i = 0;
	for (; i < num; i++)
		aux[i] = value;

	return source;
}
