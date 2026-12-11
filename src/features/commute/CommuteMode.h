// CommuteMode.h — the commute screens: home (time, weather, quickest trip,
// astronaut), the next hours, the week, trips in detail and device info. A
// button tap steps to the next screen (nextPage), a long press returns home.
// Nothing rotates on its own. A meeting, started from the web UI, takes the
// screen over until it is ended there or by a long press. Screens are drawn off-screen, then sent to the
// panel in one go, so they never flicker.
#pragma once
#include <time.h>
#include "Mode.h"
#include "config.h"

class Arduino_Canvas;

class CommuteMode : public DisplayMode {
 public:
  const char* id() const override { return "commute"; }
  uint8_t     modeConst() const override { return MODE_COMMUTE; }

  void begin(const Settings& s) override;
  void service(const Settings& s) override;
  void invalidate(const Settings& s) override;
  void wake(const Settings& s) override { needRender_ = true; }   // repaint only

  void nextPage();
  void home();
  void setPage(uint8_t page);
  // A long press: on the Plants screen it waters what is due (and saves);
  // returns false elsewhere, where a long press goes home.
  bool longPress(Settings& s);
  void showWatered(uint8_t mask);   // splash after watering from the web UI
  uint8_t page() const { return page_; }
  // Meeting screen: on/off, and whether the camera is on. An end time
  // (0 = none) ends the meeting by itself.
  void setMeeting(bool on, bool camera);
  void setMeetingUntil(time_t until);
  bool meeting() const { return meeting_; }
  bool meetingCamera() const { return meetingCam_; }
  time_t meetingSince() const { return meetingSince_; }
  time_t meetingUntil() const { return meetingUntil_; }

  // The screen as it is now, strip by strip from the bottom row up (the order
  // a BMP wants). False, with nothing sent, if the strip buffer does not fit.
  typedef void (*StripSink)(uint16_t* buf, int16_t w, int16_t y0, int16_t rows, void* ctx);
  bool screenshot(const Settings& s, StripSink sink, void* ctx);

 private:
  uint8_t  page_ = 0;
  uint32_t renderedSeq_ = 0xFFFFFFFF;
  int      renderedMin_ = -1;
  uint32_t renderedAtMs_ = 0;
  uint32_t animStep_ = 0;
  uint32_t animAtMs_ = 0;
  bool     needRender_ = true;
  Arduino_Canvas* astro_ = nullptr;   // off-screen buffer for the astronaut corner
  uint8_t  wateredMask_ = 0;          // plants in the watering splash
  uint32_t wateredAtMs_ = 0;
  bool     meeting_ = false;
  bool     meetingCam_ = false;
  time_t   meetingSince_ = 0;         // 0: the clock was not set at the start
  time_t   meetingUntil_ = 0;         // 0: no end time
};

extern CommuteMode g_commuteMode;
