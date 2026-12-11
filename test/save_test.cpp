#include "space_invaders/save.h"
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <fstream>

int main() {
  setenv("HOME", "/tmp/smolinvaders-save-test", 1);
  unsetenv("XDG_STATE_HOME");
  Game original;
  game_init_seed(&original, 7331);
  original.room = 7;
  original.score = 42;
  original.credits = 19;
  original.modules = MODULE_SIGNAL | MODULE_BARRIER;
  original.shields[1][3] = 1;
  original.flawless_streak = 2;
  assert(game_save(&original));

  Game loaded;
  game_init_seed(&loaded, 1);
  assert(game_load(&loaded));
  assert(loaded.seed == original.seed && loaded.room == original.room);
  assert(loaded.score == original.score && loaded.credits == original.credits);
  assert(loaded.modules == original.modules);
  assert(loaded.shields[1][3] == 1);
  assert(loaded.flawless_streak == original.flawless_streak);

  // A save from the old ~/.ewanc26 location is moved to the XDG folder on first use.
  namespace fs = std::filesystem;
  const fs::path legacy_home = "/tmp/smolinvaders-legacy-test";
  fs::remove_all(legacy_home);
  fs::create_directories(legacy_home / ".ewanc26/smolinvaders/save");
  fs::copy_file("/tmp/smolinvaders-save-test/.local/state/ewanc26/smolinvaders/save/run.json",
                legacy_home / ".ewanc26/smolinvaders/save/run.json");
  setenv("HOME", legacy_home.c_str(), 1);
  Game migrated;
  game_init_seed(&migrated, 1);
  assert(game_load(&migrated));
  assert(migrated.score == original.score);
  assert(!fs::exists(legacy_home / ".ewanc26"));
  assert(fs::exists(legacy_home / ".local/state/ewanc26/smolinvaders/save/run.json"));
  setenv("HOME", "/tmp/smolinvaders-save-test", 1);

  std::ofstream invalid("/tmp/smolinvaders-save-test/.local/state/ewanc26/smolinvaders/save/run.json",
                        std::ios::trunc);
  invalid << "{\"format\": 99}";
  invalid.close();
  Game preserved = loaded;
  assert(!game_load(&preserved));
  assert(preserved.seed == loaded.seed && preserved.score == loaded.score);
  return 0;
}
