#include "worlds.h"
#include <jansson.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// static helpers signatures

static bool load_one_world(json_t *json_world, struct World *world);
static void free_world(struct World *world);
static char *copy_field(json_t *json_world, const char *key);

// The worlds loader
struct WorldList load_worlds(const char *path) {
  struct WorldList list = {NULL, 0};
  // Open the json file and check that it's loaded(not NULL). If it's NULL,
  // return the empty list (worlds is NULL) and let main handle it.
  json_error_t error;
  json_t *document = json_load_file(path, 0, &error);
  if (document == NULL) {
    fprintf(stderr, "Could not load worlds: %s (line %d)\n", error.text,
            error.line);
    return list;
  }
  // Check that we got an array in the JSON. json_worlds is Jansson's array
  // (still in Jansson's memory), not the worlds struct.
  json_t *json_worlds = json_object_get(document, "worlds");
  if (!json_is_array(json_worlds)) {
    fprintf(stderr, "%s: \"worlds\" must be an array\n", path);
    json_decref(document);
    return list;
  }
  // json_count is how many worlds the JSON array holds(entires). It goes into
  // list.count once worlds exist.
  size_t json_count = json_array_size(json_worlds);
  // Create my world struct. It will be the count of the number of worlds times
  // one world struct. number of worlds * one world data structure. it mallocs
  // the memory to the worlds pointer.
  struct World *worlds = malloc(json_count * sizeof(struct World));
  // NULL check
  if (worlds == NULL) {
    fprintf(stderr, "Out of memory while loading worlds\n");
    json_decref(document);
    return list;
  }
  // Loop over every world in the JSON array (json_count of them, so the story
  // can grow without code changes). For now it only prints each name to show
  // the loop works. Next: each turn calls a helper (load_one_world) that copies
  // one JSON world into worlds[i]; on failure, clean up and return the empty
  // list. The print goes away then: a loader loads, it doesn't display.
  for (size_t i = 0; i < json_count; i++) {
    json_t *json_world = json_array_get(json_worlds, i);
    json_t *json_name = json_object_get(json_world, "name");
    const char *name = json_string_value(json_name);
    printf("Found world: %s\n", name);
  }

  // Hand over only after the loop: list is filled once all worlds are
  // complete, so a failure can never leave a half-filled list.
  list.worlds = worlds;
  list.count = json_count;

  json_decref(document);
  return list;
}

// Helper function to load one world at at time. What I would like to do here is
// create a loop which will have loop over the json_t and assign it to the world
// sruct using the helper functions free_world to free memory and copy fieled to
// copy

static bool load_one_world(json_t *json_world, struct World *world) {
  // a struct that hosts each field
  struct Field {
    const char *key; // this will host the json key name
    char **slot;     // two * means this a pointer to the pointer of the World
                     // struct, two arrow signs!
  };
  // an array if Field. Each containing the json key in brackets and a address
  // for the pointers
  struct Field fields[] = {
      {"id", &world->id},
      {"name", &world->name},
      {"description", &world->description},
      {"clue", &world->clue},
      {"search_scene", &world->search_scene},
  };
  size_t field_count = sizeof fields / sizeof fields[0];

  bool ok = true;
  for (size_t i = 0; i < field_count; i++) {
    *fields[i].slot = copy_field(json_world, fields[i].key);

    if (*fields[i].slot == NULL) {
      ok = false;
    }
  }
  if (!ok) {
    free_world(world);
  }
  return ok;
}
// Function to free one world(Function to free all worlds will call it in a
// loop)
static void free_world(struct World *world) {
  free(world->id);
  free(world->name);
  free(world->description);
  free(world->clue);
  free(world->search_scene);
}

static char *copy_field(json_t *json_world, const char *key) {
  const char *tmp_string = json_string_value(json_object_get(json_world, key));
  if (tmp_string == NULL) {
    fprintf(stderr, "%s was NULL or not a string\n", key);
    return NULL;
  }
  char *copy = strdup(tmp_string);
  if (copy == NULL) {
    fprintf(stderr, "Not enough memory\n");
  }
  return copy;
}
