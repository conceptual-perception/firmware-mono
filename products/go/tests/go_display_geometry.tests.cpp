#include <catch2/catch_test_macros.hpp>

#include <string>

#include "go_display_geometry.h"

TEST_CASE("Display geometry selects the body-only partial span") {
  const auto region = go_display_geometry::partial_region(false);

  CHECK(region.y == 18);
  CHECK(region.height == 232);
  CHECK(region.byte_offset == 288);
  CHECK(region.byte_count == 3712);
  CHECK(region.byte_offset + region.byte_count == go_display_geometry::PHYSICAL_BYTES);
}

TEST_CASE("Display geometry selects the full-canvas partial span") {
  const auto region = go_display_geometry::partial_region(true);

  CHECK(region.y == 0);
  CHECK(region.height == 250);
  CHECK(region.byte_offset == 0);
  CHECK(region.byte_count == 4000);
  CHECK(region.byte_count < go_display_geometry::RENDER_BYTES);
}

TEST_CASE("Interval label uses the shortest exact unit") {
  using go_display_geometry::format_interval_label;
  char label[8];
  const struct {
    uint16_t seconds;
    const char *expected;
  } cases[] = {{3, "3s"},   {10, "10s"},  {30, "30s"}, {60, "60s"},  {90, "90s"}, {120, "2m"},
               {300, "5m"}, {900, "15m"}, {3600, "1h"}, {7200, "2h"}, {3599, "3599s"}, {5400, "90m"}};
  for (const auto &c : cases) {
    format_interval_label(c.seconds, label, sizeof(label));
    CHECK(std::string(label) == c.expected);
  }
  format_interval_label(0, label, sizeof(label));
  CHECK(std::string(label).empty());
}
