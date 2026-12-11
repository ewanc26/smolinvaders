#ifndef SPACE_INVADERS_SUPPORT_NOTICE_H
#define SPACE_INVADERS_SUPPORT_NOTICE_H

#include "gui.h"

#include <filesystem>
#include <string>

// An occasional, dismissible support card drawn over the playfield. Presentation only: it never touches
// game state and is never shown under the SDL dummy video driver (smoke tests and CI). Shown no sooner than two
// weeks after the first launch, at most once every 180 days, and it hides itself after a while. D dismisses it;
// O turns it off for good. State is kept in ~/.ewanc26/smolinvaders/support-notice.
struct SupportState {
  long long first_seen_ms{-1};
  long long last_shown_ms{-1};
  bool opted_out{};
};

bool support_is_due(const SupportState &state, long long now_ms);
SupportState support_parse(const std::string &text);
std::string support_serialise(const SupportState &state);
std::filesystem::path support_path();

void support_notice_begin(Gui *gui);
void support_notice_frame(Gui *gui);
void support_notice_dismiss(Gui *gui);
void support_notice_opt_out(Gui *gui);
void support_notice_draw(const Gui *gui);

#endif
