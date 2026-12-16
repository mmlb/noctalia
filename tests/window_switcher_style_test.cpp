#include "shell/switcher/window_switcher_carousel_style.h"
#include "shell/switcher/window_switcher_compact_style.h"
#include "shell/switcher/window_switcher_grid_style.h"
#include "tests/test_check.h"

#include <cmath>
#include <cstddef>

namespace {

  WindowSwitcherStyleContext landscape(float cardScale, std::size_t windowCount) {
    return WindowSwitcherStyleContext{
        .screenWidth = 1920.0F, .screenHeight = 1080.0F, .cardScale = cardScale, .windowCount = windowCount
    };
  }

  bool near(float actual, float expected) { return std::abs(actual - expected) < 1.0F; }

  void testCarouselCardScale() {
    const auto normal = computeWindowSwitcherCarouselLayout(landscape(1.0F, 7));
    TEST_CHECK(normal.visibleCards == 5);
    TEST_CHECK(near(normal.cards[0].width, 500.0F));

    // Still room for five, so the cards only grow until the strip fills the screen.
    const auto larger = computeWindowSwitcherCarouselLayout(landscape(1.5F, 7));
    TEST_CHECK(larger.visibleCards == 5);
    TEST_CHECK(near(larger.cards[0].width, 587.0F));

    // Past that point the outer cards go away and the rest grow into their room.
    const auto largest = computeWindowSwitcherCarouselLayout(landscape(1.75F, 7));
    TEST_CHECK(largest.visibleCards == 3);
    TEST_CHECK(near(largest.cards[0].width, 814.0F));
    TEST_CHECK(largest.panelWidth <= 1920.0F);
    TEST_CHECK(largest.panelHeight <= 1080.0F);
  }

  void testCompactCardScale() {
    TEST_CHECK(near(computeWindowSwitcherCompactLayout(landscape(1.0F, 7)).cards[0].width, 220.0F));
    const auto larger = computeWindowSwitcherCompactLayout(landscape(2.5F, 7));
    TEST_CHECK(larger.cards[0].width > 220.0F);
    TEST_CHECK(larger.panelWidth <= 1920.0F);
  }

  void testGridCardScale() {
    const auto normal = computeWindowSwitcherGridLayout(landscape(1.0F, 7));
    TEST_CHECK(normal.gridColumns == 5);
    TEST_CHECK(near(normal.cards[0].width, 220.0F));

    // Fewer columns instead of shrinking the cards back down.
    const auto larger = computeWindowSwitcherGridLayout(landscape(2.0F, 7));
    TEST_CHECK(larger.gridColumns == 4);
    TEST_CHECK(near(larger.cards[0].width, 440.0F));
    TEST_CHECK(larger.panelWidth <= 1920.0F);
  }

} // namespace

int main() {
  testCarouselCardScale();
  testCompactCardScale();
  testGridCardScale();
  return 0;
}
