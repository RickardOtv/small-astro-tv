#include "CommuteMode.h"
#include <Arduino_GFX_Library.h>
#include <time.h>
#include "Gfx.h"
#include "Clock.h"
#include "Net.h"
#include "Platform.h"
#include "CommuteClient.h"
#include "CommutePages.h"
#include "CommuteStrip.h"
#include "CommutePlants.h"

CommuteMode g_commuteMode;

static const uint32_t kInfoRefreshMs = 5000;   // the info screen's live values

static const uint32_t kSplashMs = 2500;   // "Watered!" stays this long

static void drawPage(Arduino_GFX* g, uint8_t page, const Settings& s, const struct tm* t,
                     time_t now, uint8_t watered) {
  g->fillScreen(C_BLACK);
  g->setTextSize(1);
  switch (page) {
    case PAGE_HOURS: cpHours(g, s, t); break;
    case PAGE_WEEK:  cpWeek(g, s); break;
    case PAGE_TRIPS: if (t) cpTrips(g, s, now); break;
    case PAGE_PLANTS: cpPlants(g, s, t ? now : 0, watered); break;
    case PAGE_INFO: {
      String ssid = netSSID(), ip = netIP();
      CommuteInfo in = {ssid.c_str(), ip.c_str(), s.hostname.c_str(), netRSSI(),
                        FW_VERSION " mod", millis() / 1000, ESP.getFreeHeap(), millis()};
      cpInfo(g, s, in);
      break;
    }
    default: cpHome(g, s, t, now); break;
  }
}

// The screen is drawn in strips (CommuteStrip.h) so it never flashes black.
// The 29 KB buffer is borrowed for the redraw only; without it, draw directly.
static const int16_t kStripRows = 60;

// What render() draws instead of a page while a meeting is on.
struct MeetingView { bool on, camera; time_t since, until; };

static void drawScreen(Arduino_GFX* g, uint8_t page, const Settings& s, const struct tm* t,
                       time_t now, uint8_t watered, const MeetingView& mv) {
  if (mv.on) { g->fillScreen(C_BLACK); cpMeeting(g, mv.camera, mv.since, mv.until); }
  else drawPage(g, page, s, t, now, watered);
}

// Draws the screen strip by strip and hands each finished strip to `sink`,
// top down or bottom up. False if there is no memory for the strip buffer.
static bool renderStrips(uint8_t page, const Settings& s, uint8_t watered, const MeetingView& mv,
                         bool bottomUp, CommuteMode::StripSink sink, void* ctx) {
  Arduino_GFX* out = gfxDev();
  if (!out) return false;
  struct tm t;
  bool haveTime = clockNow(t);
  struct tm tc = t;
  time_t now = haveTime ? mktime(&tc) : 0;   // same clock as the minute shown
  const struct tm* tp = haveTime ? &t : nullptr;

  int16_t w = out->width(), h = out->height();
  uint16_t* buf = (uint16_t*)malloc((size_t)w * kStripRows * 2);
  if (!buf) return false;
  CommuteStrip strip(w, h, buf, kStripRows);
  int16_t strips = (h + kStripRows - 1) / kStripRows;
  for (int16_t i = 0; i < strips; i++) {
    int16_t y0 = (bottomUp ? strips - 1 - i : i) * kStripRows;
    int16_t rows = h - y0 < kStripRows ? h - y0 : kStripRows;
    strip.setStrip(y0);
    drawScreen(&strip, page, s, tp, now, watered, mv);
    if (bottomUp)                            // and the rows inside the strip too
      for (int16_t a = 0, b = rows - 1; a < b; a++, b--)
        for (int16_t x = 0; x < w; x++) { uint16_t v = buf[a * w + x]; buf[a * w + x] = buf[b * w + x]; buf[b * w + x] = v; }
    sink(buf, w, y0, rows, ctx);
  }
  free(buf);
  return true;
}

static void panelSink(uint16_t* buf, int16_t w, int16_t y0, int16_t rows, void*) {
  gfxDev()->draw16bitRGBBitmap(0, y0, buf, w, rows);
}

static void render(uint8_t page, const Settings& s, uint8_t watered, const MeetingView& mv) {
  Arduino_GFX* out = gfxDev();
  if (!out) return;
  if (!renderStrips(page, s, watered, mv, false, panelSink, nullptr)) {
    struct tm t;                             // no buffer: draw straight to the panel
    bool haveTime = clockNow(t);
    struct tm tc = t;
    drawScreen(out, page, s, haveTime ? &t : nullptr, haveTime ? mktime(&tc) : 0, watered, mv);
  }
  out->setFont((const GFXfont*)nullptr);   // back to the built-in font for everything else
}

bool CommuteMode::screenshot(const Settings& s, StripSink sink, void* ctx) {
  bool ok = renderStrips(page_, s, page_ == PAGE_PLANTS ? wateredMask_ : 0,
                         {meeting_, meetingCam_, meetingSince_, meetingUntil_}, true, sink, ctx);
  if (gfxDev()) gfxDev()->setFont((const GFXfont*)nullptr);
  return ok;
}

void CommuteMode::nextPage() {
  if (meeting_) return;   // a tap, or a noise blip, must not hide the meeting
  page_ = (page_ + 1) % PAGE_COUNT;
  needRender_ = true;
}

void CommuteMode::setPage(uint8_t page) {
  page_ = page < PAGE_COUNT ? page : PAGE_HOME;
  needRender_ = true;
}

void CommuteMode::setMeeting(bool on, bool camera) {
  if (on && !meeting_) meetingSince_ = clockSynced() ? time(nullptr) : 0;
  meeting_ = on;
  meetingCam_ = camera;
  if (!on) { page_ = PAGE_HOME; meetingUntil_ = 0; }
  needRender_ = true;
}

void CommuteMode::setMeetingUntil(time_t until) {
  meetingUntil_ = until;
  needRender_ = true;
}

bool CommuteMode::longPress(Settings& s) {
  if (meeting_) { setMeeting(false, false); return true; }
  if (page_ != PAGE_PLANTS) return false;
  uint8_t mask = plantsWater(s.commute, -1, clockSynced() ? time(nullptr) : 0);
  if (mask) saveSettings(s);
  showWatered(mask ? mask : kPlantsNoneDue);
  needRender_ = true;
  return true;
}

void CommuteMode::showWatered(uint8_t mask) {
  wateredMask_ = mask;
  wateredAtMs_ = millis();
  needRender_ = true;
}

void CommuteMode::home() {
  page_ = PAGE_HOME;
  needRender_ = true;
}

void CommuteMode::begin(const Settings& s) {
  (void)s;
  commuteInit();
  needRender_ = true;
}

void CommuteMode::invalidate(const Settings& s) {
  (void)s;
  commuteInit();
  needRender_ = true;
}

void CommuteMode::service(const Settings& s) {
  commuteService(s);

  // What changes on each screen: data everywhere, the minute where a clock or
  // a countdown shows, live values on the info screen.
  struct tm t;
  int minute = clockNow(t) ? t.tm_hour * 60 + t.tm_min : -1;
  uint32_t seq = commuteChangeSeq();
  if (meeting_ && meetingUntil_ && clockSynced() && time(nullptr) >= meetingUntil_)
    setMeeting(false, false);              // the end time has come

  // Nothing on the meeting screen changes but the astronaut.
  bool usesMinute = page_ == PAGE_HOME || page_ == PAGE_TRIPS || page_ == PAGE_PLANTS;
  if (!meeting_) {
    if (seq != renderedSeq_) needRender_ = true;
    if (usesMinute && minute != renderedMin_) needRender_ = true;
    if (page_ == PAGE_INFO && millis() - renderedAtMs_ >= kInfoRefreshMs) needRender_ = true;
  }
  if (wateredMask_ && millis() - wateredAtMs_ >= kSplashMs) { wateredMask_ = 0; needRender_ = true; }

  if (needRender_) {
    render(page_, s, page_ == PAGE_PLANTS ? wateredMask_ : 0,
           {meeting_, meetingCam_, meetingSince_, meetingUntil_});
    renderedSeq_ = seq;
    renderedMin_ = minute;
    renderedAtMs_ = millis();
    needRender_ = false;
    animAtMs_ = millis();
    return;
  }

  // Home and meeting screens: animate the astronaut corner only.
  bool astroShown = meeting_ || (page_ == PAGE_HOME && commuteWeather().valid);
  if (astroShown && millis() - animAtMs_ >= COMMUTE_ANIM_MS) {
    animAtMs_ = millis();
    Arduino_GFX* out = gfxDev();
    if (!out) return;
    if (!astro_) {
      astro_ = new Arduino_Canvas(kAstroW, kAstroH, out, kAstroX, kAstroY);
      if (!astro_->begin(GFX_SKIP_OUTPUT_BEGIN)) { delete astro_; astro_ = nullptr; return; }
    }
    time_t now = clockSynced() ? time(nullptr) : 0;
    cpAstronaut(astro_, ++animStep_, meeting_ ? cpMeetingLook(now) : cpAstroLook(s, now), 0, 0);
    astro_->flush();
  }
}
