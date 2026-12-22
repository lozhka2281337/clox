#include "map.h"

static int get_value_index(const Map map, const char *key, void **value);

int map_init(Map *map) {
	map->arr = malloc(sizeof(Map_entry) * START_MAP_SIZE);
	// TODO handle error
	map->capacity = START_MAP_SIZE;
	map->count = 0;

	return 0;
}

int map_put(Map *map, const char *key, void *value) {
	int index;
	Map_entry el, *temp;
	void *dummy = NULL;

	index = get_value_index(*map, key, &dummy);
	if (index >= 0) {
		map->arr[index].value = value;
		return 0;
	}

	el.key = key;
	el.value = value;

	if (map->count >= map->capacity) {
		temp = realloc(map->arr, sizeof(Map_entry) * map->capacity * 2);
		// TODO handle error
		if (temp == NULL) {
			return 1;
		}

		map->arr = temp;
		map->capacity *= 2;
	}

	map->arr[map->count] = el;
	map->count++;

	return 0;
}

int map_get(const Map map, const char *key, void **value) {
	int res = get_value_index(map, key, value);

	return res == -1;
}

static int get_value_index(const Map map, const char *key, void **value) {
	for (int i = 0; i < (int)map.count; i++) {
		if (strcmp(map.arr[i].key, key) == 0) {
			*value = map.arr[i].value;
			return i;
		}
	}

	return -1;
}
