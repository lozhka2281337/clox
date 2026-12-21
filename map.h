#ifndef LOX_MAP_H
#define LOX_MAP_H

#define START_MAP_SIZE 256

#include <string.h>
#include <stdlib.h>

typedef struct {
	const char *key;
	void *value;
} Map_entry;

typedef struct {
	size_t capacity;
	size_t count;
	Map_entry *arr;
} Map;

int map_init(Map *map);
int map_put(Map *map, const char *key, void *value);
int map_get(const Map map, const char *key, void **value);

#endif
