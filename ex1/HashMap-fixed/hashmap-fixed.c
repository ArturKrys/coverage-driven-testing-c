/* Copyright (C) 2014  Richard Wiedenhöft <richard.wiedenhoeft@gmail.com>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#include "hashmap-fixed.h"
#include <assert.h>
#include <string.h>

unsigned long int hashmap_fnv1a(void *data, unsigned long int len) {
  unsigned char *p = (unsigned char *)data;
  unsigned long int h = 2166136261UL;
  unsigned long int i;

  for (i = 0; i < len; i++) {
    h = (h ^ p[i]) * 16777619;
  }

  return h;
}

int hashmap_hash(char *str, int max_hash) {
  unsigned long int fnv1a_hash = hashmap_fnv1a((void *)str, strlen(str));
  int hash = (int)(fnv1a_hash % (max_hash + 1));
  return hash;
}

struct hashmap_s {
  int size;
  struct hashmap_field *fields;
};

struct hashmap_field {
  int size;
  struct hashmap_entry *entries;
};

struct hashmap_entry {
  char *key;
  void *val;
  size_t len;
};

hashmap_t hashmap_new(int size) {
  hashmap_t map = (hashmap_t)malloc(sizeof(struct hashmap_s));
  
  // fixes bug #01
  if(map == NULL) {
    return NULL;
  }

  struct hashmap_field *fields =
      (struct hashmap_field *)malloc(sizeof(struct hashmap_field) * size);

  if (!fields) {
    free(map);
    // fixes bug #05 and #06
    exit(1); // bug #17: exit with error code if malloc fails
  }

  for (int i = 0; i < size; i++) {
    struct hashmap_field *field = &fields[i];
    // bug #05 and #06 -> null dereference
    field->size = 0;
    field->entries = NULL;
  }
  
  map->size = size; // bug #01 -> null dereference
  map->fields = fields;

  return map;
}

void hashmap_free(hashmap_t map) {
  for (int i = 0; i < map->size; i++) {
    struct hashmap_field *field = map->fields + i;
    if (field->entries != 0) {
      int j;
      for (j = 0; j < field->size; j++) {
        struct hashmap_entry *entry = field->entries + j;
        free(entry->key);
        free(entry->val);
      }
      free(field->entries);
    }
  }
  free(map->fields);
  free(map);
}

void hashmap_set(hashmap_t map, char *key, void *value, size_t length) {
  int hash = hashmap_hash(key, map->size - 1);
  struct hashmap_field *field = map->fields + hash;
  struct hashmap_entry *entry;

  int i;
  for (i = 0; i < field->size; i++) {
    entry = field->entries + i;
    if (strcmp(entry->key, key) == 0) {
      free(entry->val);
      goto set_val;
    }
  }

  if (value == NULL) {
    return;
  }

  field->size++;
  struct hashmap_entry *entries = (struct hashmap_entry *)malloc(
      field->size * sizeof(struct hashmap_entry));
  // bug #15 -> null dereference if malloc fails
  if(entries == NULL) {
    field->size--; // revert size increment on malloc failure
    return;
  }
  memcpy(entries, field->entries,
         (field->size - 1) * sizeof(struct hashmap_entry));

  entry = &entries[field->size - 1];

  // bug #08 -> incorrect size for key allocation
  // bug #14 -> entry->key is not checked for NULL after malloc
  entry->key = (char *)malloc(strlen(key) + 1); // fixes bug #08: +1 for null terminator
  strcpy(entry->key, key); // bug #09: strcpy_s for safe string copy -> gera um warning C99!!!

  // fixes bug #14: null dereference if malloc fails
  if(entry->key == NULL) {
    free(entries);
    return;
  }

  field->entries = entries;

set_val:
  if (value != NULL) {
    void *val = malloc(length);
    // bug #16 -> null dereference if malloc fails
    if(val == NULL) {
      return;     // fixes bug #16
    }
    entry->val = memcpy(val, value, length);;
    entry->len = length;
  } else {
    free(entry->key);
    field->size--;
    if (entry != (field->entries + field->size)) {
      memcpy((void *)entry, (void *)(field->entries + field->size),
             sizeof(struct hashmap_entry));
    }
    // fixes bug #18: free entries array if field is empty after deletion
    if (field->size == 0) {
      free(field->entries);
      field->entries = NULL;
    } else {
      struct hashmap_entry *tmp = (struct hashmap_entry *)realloc(
          (void *)field->entries,
          field->size * sizeof(struct hashmap_entry));
      if (tmp == NULL) {
        field->size++; // restore size on failure
      } else {
        field->entries = tmp;
      }
    }
  }
}

void *hashmap_get(hashmap_t map, char *key) {
  int hash = hashmap_hash(key, map->size - 1);
  struct hashmap_field *field = map->fields + hash;
  struct hashmap_entry *entry;

  int i;
  for (i = 0; i < field->size; i++) {
    entry = field->entries + i;
    if (strcmp(entry->key, key) == 0) {
      void *val = malloc(entry->len);     // bug #04 -> null dereference
      // fixes bug #04
      if (val == NULL) {
        return NULL;
      }
      return val;   // bug #03 -> memory leak: we previously returned memcpy(val, entry->val, entry->len);
    }
  }
  return NULL;
}

int main() {
  hashmap_t map = hashmap_new(8);

  if(!map) {
    return 1; // failed to create hashmap; falta dizer o numero do bug
  }
  
  char *key = "42";
  int value = 42;
  hashmap_set(map, key, &value, sizeof(int));

  int *ret = (int *)hashmap_get(map, key);
  assert(*ret == value);

  hashmap_free(map);
  return 0;
}
