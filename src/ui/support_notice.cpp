#include "space_invaders/support_notice.h"

#include <chrono>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>

namespace {
constexpr long long FIRST_LAUNCH_DELAY_MS = 14LL * 24 * 60 * 60 * 1000;
constexpr long long SHOW_INTERVAL_MS = 180LL * 24 * 60 * 60 * 1000;
constexpr int VISIBLE_FRAMES = 60 * 10; // about ten seconds at the 70 ms tick

long long now_ms() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::system_clock::now().time_since_epoch())
      .count();
}

bool dummy_video() {
  const char *driver = SDL_GetCurrentVideoDriver();
  return driver && std::strcmp(driver, "dummy") == 0;
}
} // namespace

bool support_is_due(const SupportState &state, long long now) {
  if (state.opted_out || state.first_seen_ms < 0) return false;
  if (now - state.first_seen_ms < FIRST_LAUNCH_DELAY_MS) return false;
  return state.last_shown_ms < 0 || now - state.last_shown_ms >= SHOW_INTERVAL_MS;
}

SupportState support_parse(const std::string &text) {
  SupportState state;
  std::istringstream lines(text);
  std::string line;
  while (std::getline(lines, line)) {
    auto eq = line.find('=');
    if (eq == std::string::npos) continue;
    std::string key = line.substr(0, eq), value = line.substr(eq + 1);
    try {
      if (key == "first_seen_ms") {
        long long v = std::stoll(value);
        if (v >= 0) state.first_seen_ms = v;
      } else if (key == "last_shown_ms") {
        long long v = std::stoll(value);
        if (v >= 0) state.last_shown_ms = v;
      } else if (key == "opted_out") {
        state.opted_out = value == "1";
      }
    } catch (const std::exception &) {
      // A damaged line is ignored.
    }
  }
  return state;
}

std::string support_serialise(const SupportState &state) {
  std::ostringstream out;
  if (state.first_seen_ms >= 0) out << "first_seen_ms=" << state.first_seen_ms << "\n";
  if (state.last_shown_ms >= 0) out << "last_shown_ms=" << state.last_shown_ms << "\n";
  out << "opted_out=" << (state.opted_out ? 1 : 0) << "\n";
  return out.str();
}

std::filesystem::path support_path() {
  const char *home = std::getenv("HOME");
  return (home ? std::filesystem::path(home) : std::filesystem::path(".")) /
         ".ewanc26/smolinvaders/support-notice";
}

static SupportState load_state(const std::filesystem::path &path) {
  std::ifstream in(path);
  if (!in) return {};
  return support_parse(std::string(std::istreambuf_iterator<char>(in), {}));
}

static void save_state(const SupportState &state) {
  std::error_code ec;
  std::filesystem::create_directories(support_path().parent_path(), ec);
  std::ofstream(support_path()) << support_serialise(state);
}

void support_notice_begin(Gui *gui) {
  gui->support_card = false;
  gui->support_frames = 0;
  if (dummy_video()) return;
  SupportState state = load_state(support_path());
  long long now = now_ms();
  if (state.first_seen_ms < 0) state.first_seen_ms = now;
  if (support_is_due(state, now)) {
    state.last_shown_ms = now;
    gui->support_card = true;
    gui->support_frames = VISIBLE_FRAMES;
  }
  save_state(state);
}

void support_notice_frame(Gui *gui) {
  if (gui->support_card && --gui->support_frames <= 0) gui->support_card = false;
}

void support_notice_dismiss(Gui *gui) { gui->support_card = false; }

void support_notice_opt_out(Gui *gui) {
  SupportState state = load_state(support_path());
  state.opted_out = true;
  save_state(state);
  gui->support_card = false;
}

void support_notice_draw(const Gui *gui) {
  if (!gui->support_card) return;
  static constexpr SDL_Color white{225, 232, 245, 255};
  static constexpr SDL_Color muted{150, 164, 190, 255};
  gui_box(gui, 560, 470, 360, 100, {22, 30, 56, 255});
  gui_text(gui, "Enjoying Smol Invaders? It's free and open source.", 575, 485, white);
  gui_text(gui, "Support links are in the README under Support.", 575, 510, muted);
  gui_text(gui, "D dismiss   O don't show again", 575, 540, muted);
}
