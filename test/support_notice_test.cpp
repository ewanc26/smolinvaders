#include "space_invaders/support_notice.h"

#include <cassert>
#include <cstdio>

namespace {
constexpr long long DAY = 24LL * 60 * 60 * 1000;
constexpr long long T0 = 1000000000000LL;
} // namespace

int main() {
  SupportState fresh;
  assert(!support_is_due(fresh, T0 + 1000 * DAY));

  SupportState s;
  s.first_seen_ms = T0;
  assert(!support_is_due(s, T0 + 13 * DAY));
  assert(support_is_due(s, T0 + 14 * DAY));

  s.last_shown_ms = T0 + 14 * DAY;
  assert(!support_is_due(s, T0 + 14 * DAY + 179 * DAY));
  assert(support_is_due(s, T0 + 14 * DAY + 180 * DAY));

  s.opted_out = true;
  assert(!support_is_due(s, T0 + 1000 * DAY));

  SupportState round = support_parse(support_serialise(s));
  assert(round.first_seen_ms == s.first_seen_ms && round.last_shown_ms == s.last_shown_ms && round.opted_out);

  SupportState damaged = support_parse("first_seen_ms=nope\nlast_shown_ms=-3\nopted_out=yes\n");
  assert(damaged.first_seen_ms < 0 && damaged.last_shown_ms < 0 && !damaged.opted_out);

  std::puts("support notice rules: ok");
  return 0;
}
