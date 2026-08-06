#pragma once

#include <Preferences.h>

#include "state/RuntimeState.h"

// Persists RuntimeState to NVS (flash), debounced so rapid slider drags
// don't wear the flash out with a write per request.
class Persistence {
 public:
  void begin();

  // Loads persisted values into state, falling back to state's existing
  // defaults for anything never saved (first boot / corrupted NVS).
  void load(RuntimeState& state);

  // Call after any RuntimeState mutation. Actual flash write is deferred.
  void markDirty();

  // Call every loop() iteration. Commits to flash once the state has been
  // idle (no further markDirty calls) for kCommitDelayMs.
  void tick();

 private:
  Preferences prefs_;
  bool dirty_ = false;
  uint32_t dirtySinceMs_ = 0;

  void commit();
};

extern Persistence g_persistence;
