/* Frame clock and moving average adapted from raylib 6.2 rcore.c.
 * ZX exposes its host clock in milliseconds. See RAYLIB-LICENSE. */
#include <time.h>
#if !defined(ZIRAN_TIME_H) && !defined(_WIN32)
#include <sys/time.h>
#include <sys/select.h>
#endif
#if defined(_WIN32) && !defined(ZIRAN_TIME_H)
#include <sys/timeb.h>
#endif

static inline double zr_seconds(void) {
#ifdef ZIRAN_TIME_H
  return zxv_now() * 0.001;
#elif defined(_WIN32)
  struct _timeb now;
  _ftime(&now);
  return now.time + now.millitm * 0.001;
#elif defined(CLOCK_MONOTONIC)
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  return now.tv_sec + now.tv_nsec * 1e-9;
#else
  struct timeval now;
  gettimeofday(&now, NULL);
  return now.tv_sec + now.tv_usec * 1e-6;
#endif
}

static inline double GetTime(void) {
  return zr_seconds() - CORE.Time.base;
}

/* Only a program using callback streams installs this pump. The ZX executor
 * owns user callbacks, so a device thread must never invoke them directly. */
static void (*zr_pump_audio)(void);

/* The window host sleeps for a ZX program. It returns at once without a window. */
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
static inline void zr_window_sleep(double seconds);
#else
static inline void zr_window_sleep(double seconds) {
  (void)seconds;
}
#endif

static inline void WaitTime(double seconds) {
  if (seconds <= 0) {
    return;
  }
  double deadline = zr_seconds() + seconds;
  double nextPump = 0;
  while (seconds > 0) {
    if (zr_pump_audio && zr_seconds() >= nextPump) {
      zr_pump_audio();
      nextPump = zr_seconds() + 0.005;
    }
#if !defined(ZIRAN_TIME_H) && !defined(_WIN32)
    struct timeval timeout;
    timeout.tv_sec = (long)seconds;
    timeout.tv_usec = (long)((seconds - timeout.tv_sec) * 1000000.0);
    select(0, NULL, NULL, NULL, &timeout);
#else
    zr_window_sleep(zr_pump_audio && seconds > 0.005 ? 0.005 : seconds);
#endif
    seconds = deadline - zr_seconds();
  }
}

static inline void SetTargetFPS(int fps) {
  CORE.Time.target = fps > 0 ? 1.0 / fps : 0.0;
}

static inline float GetFrameTime(void) {
  return CORE.Time.frame;
}

static inline int GetFPS(void) {
  if (!CORE.Time.frameCounter || CORE.Time.frame <= 0) {
    return 0;
  }
  double now = GetTime();
  if (now - CORE.Time.lastSample > 0.5 / 30) {
    int i = CORE.Time.nextSample;
    CORE.Time.total -= CORE.Time.samples[i];
    CORE.Time.samples[i] = CORE.Time.frame;
    CORE.Time.total += CORE.Time.frame;
    CORE.Time.nextSample = (i + 1) % 30;
    if (CORE.Time.count < 30) {
      CORE.Time.count++;
    }
    CORE.Time.lastSample = now;
  }
  return CORE.Time.total > 0 ? (int)round(CORE.Time.count / CORE.Time.total) : 0;
}
