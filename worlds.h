#ifndef WORLDS_H
#define WORLDS_H
#include <stddef.h>

// Individual world struct
struct World {
  char *id;
  char *name;
  char *description;
  char *clue;
  char *search_scene;
};

// A struct for the worlds(holds the world struct and a count)
struct WorldList {
  struct World *worlds;
  size_t count;
};
// Functions declrations:

// Loader function, it returns a loaded worlds list struct with pretty much all
// the information about the worlds calling it needs a file path for it to load
// the information from(like worlds.json). The path is a const
struct WorldList load_worlds(const char *path);
#endif
