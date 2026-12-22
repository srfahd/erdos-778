// Optional transcript. A file is opened only by the certificate builder.
#pragma once
#include <cstdio>
#include <cstdlib>
inline void emit15(int value) {
#ifdef RECORD15
  static FILE *out = [] {
    auto path = std::getenv("TRANSCRIPT15");
    auto f = path ? std::fopen(path, "wb") : nullptr;
    if (!f) std::abort();
    return f;
  }();
  if (value < 0 || value > 255 || std::fputc(value, out) == EOF) std::abort();
#else
  (void)value;
#endif
}
inline void target15(int t, int i, int j, int k) {
  emit15(11 * i + j + 1);
  emit15(11 * (t - 2) + k + 1);
}
