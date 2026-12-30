// ****************************************************************************
// ***                        O S C I L L A T O R S                         ***
// ****************************************************************************
//  The band-limited wave shapes the synthesizer and the generator share:
//  phase 0..1, dt the phase increment per sample. Steps are rounded with
//  PolyBLEP, corners (steps in the slope) with PolyBLAMP.
// ----------------------------------------------------------------------------

#ifndef OSCILLATORS_H
#define OSCILLATORS_H

#include <stdint.h>

// the residual that removes a step's aliasing: t is the phase (0..1), dt
// the increment; non-zero only within one sample of the step
static inline float polyBlep(float t, float dt) {
  if (t < dt) {
    t /= dt;
    return t + t - t * t - 1.0f;
  }
  if (t > 1.0f - dt) {
    t = (t - 1.0f) / dt;
    return t * t + t + t + 1.0f;
  }
  return 0.0f;
}

// a rectangle high for the first `width` of the cycle, with both steps
// band-limited and its mean removed (a 25 % pulse would sit at -0.5)
static inline float rectangle(float phase, float dt, float width) {
  float value = phase < width ? 1.0f : -1.0f;
  float fall = phase - width;
  if (fall < 0.0f) fall += 1.0f;
  return value + polyBlep(phase, dt) - polyBlep(fall, dt) + (1.0f - 2.0f * width);
}

// the residual that rounds a corner (a step in the slope): t the phase
// since the corner, dt the increment; the integral of polyBlep's
static inline float polyBlamp(float t, float dt) {
  if (t < dt) {
    float x = t / dt - 1.0f;
    return -x * x * x * (1.0f / 3.0f);
  }
  if (t > 1.0f - dt) {
    float x = (t - 1.0f) / dt + 1.0f;
    return x * x * x * (1.0f / 3.0f);
  }
  return 0.0f;
}

// a triangle falling from the top over 1 - rise of the cycle and rising
// over rise (0.5: a symmetric triangle), both corners band-limited
static inline float triangle(float phase, float dt, float rise) {
  const float fall = 1.0f - rise;
  float value = phase < fall ? 1.0f - 2.0f * phase / fall : -1.0f + 2.0f * (phase - fall) / rise;
  const float corner = (2.0f / rise + 2.0f / fall) * dt;
  float sinceTrough = phase - fall;
  if (sinceTrough < 0.0f) sinceTrough += 1.0f;
  return value - corner * polyBlamp(phase, dt) + corner * polyBlamp(sinceTrough, dt);
}

// white noise from a 32-bit xorshift, -1 .. 1
static inline float noise(uint32_t &state) {
  state ^= state << 13;
  state ^= state >> 17;
  state ^= state << 5;
  return (int32_t)state * (1.0f / 2147483648.0f);
}

// ----------------------------------------------------------------------------
//  Fast functions for the audio tasks. The C library's sinf, exp2f and tanf
//  compute in double precision, which the ESP32 has no hardware for: one
//  sinf per sample took more than half of the time a sample has.
// ----------------------------------------------------------------------------

// sin(2 pi phase) for a phase of 0..1 (and a little beyond): folded onto a
// quarter wave, then the series up to x^11; the error is below 1e-6
static inline float fastSine(float phase) {
  float x = phase - 0.5f;                   // sin(2 pi phase) = -sin(2 pi x)
  if (x > 0.25f) x = 0.5f - x;
  else if (x < -0.25f) x = -0.5f - x;
  const float z = -6.2831853f * x;          // -pi/2 .. pi/2
  const float z2 = z * z;
  return z * (1.0f + z2 * (-1.6666667e-1f + z2 * (8.3333333e-3f + z2 * (-1.9841270e-4f
         + z2 * (2.7557319e-6f - z2 * 2.5052108e-8f)))));
}

// 2^x for -30 .. 30: the whole part through the float's exponent, the rest
// by the series of e^y around the half; within 5e-6 of the true value
static inline float fastExp2(float x) {
  if (x > 30.0f) x = 30.0f;
  else if (x < -30.0f) x = -30.0f;
  const int whole = (int)(x + 64.0f) - 64;  // floor, without the library
  const float y = (x - (float)whole - 0.5f) * 0.69314718f;
  const float e = 1.0f + y * (1.0f + y * (0.5f + y * (1.6666667e-1f + y * (4.1666667e-2f + y * 8.3333333e-3f))));
  union {
    uint32_t bits;
    float value;
  } scale;
  scale.bits = (uint32_t)(whole + 127) << 23;
  return 1.41421356f * e * scale.value;
}

// tan(pi x) for 0 .. 0.45, the ladder's g from cutoff / sample rate
static inline float fastTanPi(float x) {
  return fastSine(0.5f * x) / fastSine(0.5f * x + 0.25f);
}

#endif
