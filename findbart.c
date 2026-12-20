// Libraries - need the standards along with string and time access
#include "worlds.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// function prototype
size_t get_world_choice(size_t count);

int main(void) {
  struct WorldList list = load_worlds("data/worlds.json");
  if (list.worlds == NULL) {
    return EXIT_FAILURE;
  }
  //  Seed the random selection to be random by getting current time. NULL looks
  //  scary but it means it doesn't need to be save other than to the seed.
  srand((unsigned int)time(NULL));
  // Game loop
  while (1) {
    // Choose Bart's world first so the clue matches his hiding place.
    size_t bart_index = rand() % list.count;
    printf("Bart the mischievous cat has stolen our spaceship and crashed into "
           "one of the planets in our star system. We have to find him! Where "
           "will you land to help Bart?\n");
    printf("\nClue: %s\n\n", list.worlds[bart_index].clue);
    // Loop over 3 times to select the row based on i(+1 to offest), then %s by
    // how it's programmed will loop and display the characters in the column of
    // i
    for (size_t i = 0; i < list.count; i++) {
      printf("Choice %zu: %s — %s.\n", i + 1, list.worlds[i].name,
             list.worlds[i].description);
    }
    // Find the users choice, it's own function
    size_t selected_index = get_world_choice(list.count);

    printf("You search %s\n", list.worlds[selected_index].name);
    printf("%s\n", list.worlds[selected_index].search_scene);
    // Checking to see if user selection marches the location of Bart.
    if (selected_index == bart_index) {
      printf(
          "Bart is here. He is sorry for stealing our stuff, he just wanted a "
          "licky stick and pats!\n");
    } else {
      printf("You search and call, but no answering meow comes. "
             "Bart isn't on this world.\n");
    }
    printf("The search is over\n");
    // adding replay function
    char replay[16];
    printf("Would you like to play again? Enter y to replay, or anything else "
           "to quit: ");
    // fflush to make sure we actually  print this before fgets
    fflush(stdout);
    if (fgets(replay, sizeof replay, stdin) == NULL) {
      printf("Could not read input. The program will now exit.\n");
      exit(EXIT_FAILURE);
    }
    if (replay[0] != 'y' && replay[0] != 'Y') {
      printf("Bart will miss you. He looks up to you.\n");
      break;
    }
  }
  return 0;
}

size_t get_world_choice(size_t count) {
  // Define the input char
  char input[20];
  // Using while to keep asking until a valid choice(1 to 3) let's the program
  // return it.
  while (1) {
    printf("Enter your choice: ");
    fflush(stdout);
    // Read input here; exit if fgets returns NULL.
    if (fgets(input, sizeof input, stdin) == NULL) {
      printf("Could not read input. The program will now exit.\n");
      exit(EXIT_FAILURE);
    }
    // Have to clear the standard input buffer
    char *end;
    unsigned long number = strtoul(input, &end, 10);
    if (end == input || *end != '\n' || number < 1 || number > count) {
      printf("Please type a number between 1 and %zu\n", count);
    }
    if (strchr(input, '\n') == NULL) {
      int character = getchar();

      while (character != '\n' && character != EOF) {
        character = getchar();
      }

      continue;
    }
    return number - 1;
  }
}
