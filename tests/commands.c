/* ziran run modules/raylib/tests/commands.c
 * Verify the exact window command bytes without rasterization or display time. */
#include "../raylib.h"
#include <assert.h>
#ifdef NDEBUG
#error Tests require assertions
#endif

static const zr_vertex corners[4] = {
    {{-12.5f, 7.25f}, {0, 0}, {255, 71, 16, 230}, 0.25f},
    {{-12.5f, 31}, {0, 1}, {179, 112, 83, 255}, 0.5f},
    {{11, 31}, {1, 1}, {13, 14, 15, 16}, -0.5f},
    {{11, 7.25f}, {1, 0}, {0, 0, 128, 64}, 0.125f}};

static void check(int mode, int state) {
  int start = zr_word_count;
  rlBegin(mode);
  assert(zr_remote_submit(corners));
  rlEnd();
  int at = start + state * (1 + ZR_STATE_WORDS);
  assert(zr_word_count == at + 1 + mode * 5);
  if (state) {
    assert(zr_words[start] == 2);
    assert(zr_words[start + 1] == (mode == RL_LINES ? 0 : (int)zr_texture_id));
  }
  assert(zr_words[at++] == (3 | (mode << 8)));
  for (int i = 0; i < mode; i++) {
    const zr_vertex *v = corners + i;
    assert(!memcmp(zr_words + at, &v->p, 8));
    assert(!memcmp(zr_words + at + 2, &v->uv, 8));
    assert(!memcmp(zr_words + at + 4, &v->tint, 4));
    at += 5;
  }
}

static void measure(unsigned int a, unsigned int b, int alternating) {
  rlBegin(RL_QUADS);
  double start = GetTime();
  for (int j = 0; j < 100; j++) {
    zr_word_count = 0;
    zr_state_sent = false;
    for (int i = 0; i < 1000; i++) {
      rlSetTexture(alternating && (i & 1) ? b : a);
      assert(zr_remote_submit(corners));
    }
    assert(zr_word_count == 21000 + (alternating ? 1000 : 1) * 16);
  }
  printf("%s 100000 quads %.2f ms\n", alternating ? "alternating" : "shared",
         (GetTime() - start) * 1000);
  rlEnd();
}

int main(void) {
  Image pixels = GenImageColor(4, 4, WHITE);
  Texture2D a = LoadTextureFromImage(pixels), b = LoadTextureFromImage(pixels);
  UnloadImage(pixels);
  assert(a.id && b.id && zr_words_ready());
  zr_find(a.id)->sent = zr_find(b.id)->sent = true;
  zr_remote = true;
  rlSetTexture(a.id);
  check(RL_QUADS, 1);
  check(RL_QUADS, 0);
  check(RL_TRIANGLES, 0);
  check(RL_LINES, 1);
  check(RL_LINES, 0);
  BeginScissorMode(0, 5, 7, 8);
  check(RL_QUADS, 1);
  check(RL_QUADS, 0);
  BeginScissorMode(1, 5, 7, 8);
  check(RL_QUADS, 1);
  measure(a.id, b.id, 0);
  measure(a.id, b.id, 1);
  EndScissorMode();
  zr_remote_close();
  UnloadTexture(a);
  UnloadTexture(b);
  return 0;
}
