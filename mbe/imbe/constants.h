// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

namespace imbe::detail::constants {
// Exact binary32 values retained from the inherited codec tables.
// Preserve these coefficients and arithmetic order for reference compatibility.
inline constexpr float kSpectrumEpsilon = 0x1.197998p-40f;
inline constexpr float kEnergyEpsilon = 0x1.203afap-50f;
inline constexpr float kLargeError = 0x1.c363ccp+127f;
inline constexpr float kToneFrequency425Hz = 0x1.a9p+8f;
inline constexpr float kToneAmplitudeLog2Step = 0x1.e353f8p-4f;
inline constexpr float kToneAmplitudeScale = 0x1.562p+11f;
inline constexpr float kSqrtTwo = 0x1.6a09e6p+0f;
inline constexpr float kInverseTwoPi = 0x1.45f306p-3f;
inline constexpr float kDecibelsToLog2Amplitude = 0x1.542a5ap-3f;
inline constexpr float kInverseSqrtTwo = 0x1.6a09e6p-1f;
inline constexpr float kInverseFrameSamples = 0x1.99999ap-8f;
inline constexpr float kLog2PowerToDecibels = 0x1.815182p+1f;
inline constexpr float kPcmPeak = 0x1.fff8p+14f;
inline constexpr float kEnhancementOffset = -0x1.4cccccp-1f;
inline constexpr float kEnhancementRange = 0x1.666668p-2f;
inline constexpr float kEnhancementScale = 0x1.19999ap-1f;
inline constexpr float kSpectralEnhancementCoefficient = 0x1.8209f6p+1f;
inline constexpr float kHalfInverseSqrtTwo = 0x1.6a09e6p-2f;
inline constexpr float kTwoPi = 0x1.921fb6p+2f;
inline constexpr float kOctaveSearchTolerance = 0x1.eb851ep-5f;
inline constexpr float kSearchInfinity = 0x1.93e594p+99f;
inline constexpr float kNegativeSearchInfinity = -0x1.93e594p+99f;
inline constexpr float kSmallEpsilon = 0x1.0c6f7ap-20f;
inline constexpr float kOneTenth = 0x1.99999ap-4f;
inline constexpr float kPitchTransitionScale = 0x1.aaaaaap+2f;
inline constexpr float kNegativeLog2E = -0x1.715476p+0f;
inline constexpr float kFrequencyTo500HzBands = 0x1.0624dep-9f;
inline constexpr float kOneSeventh = 0x1.24924ap-3f;
inline constexpr float kSubharmonicTolerance = 0x1.47ae14p-4f;
inline constexpr float kNegativeDecibelsToLog2Amplitude = -0x1.542a5ap-3f;
inline constexpr float kNoiseFloorRise = 0x1.99999ap-5f;
inline constexpr float kTwoSevenths = 0x1.24924ap-2f;
inline constexpr float kOneFiftieth = 0x1.47ae14p-6f;
inline constexpr float kHarmonicLimitScale = 0x1.d9ce08p-1f;
inline constexpr float kPredictorMinimumWeight = 0x1.99999ap-2f;
inline constexpr float kPredictorMaximumWeight = 0x1.666666p-1f;
inline constexpr float kPredictorWeightSlope = 0x1.eb851ep-6f;
inline constexpr float kPredictorWeightOffset = -0x1.99999ap-5f;
inline constexpr float kInverseFactorialThree = 0x1.555556p-3f;
inline constexpr float kOneNinth = 0x1.c71c72p-4f;
inline constexpr float kOneFifth = 0x1.99999ap-3f;
inline constexpr float kOneThird = 0x1.555556p-2f;
inline constexpr float kTwoOverLnTwo = 0x1.715476p+1f;
inline constexpr float kLnTwo = 0x1.62e43p-1f;
inline constexpr float kInverseFactorialSeven = 0x1.a01a02p-13f;
inline constexpr float kInverseFactorialSix = 0x1.6c16c2p-10f;
inline constexpr float kInverseFactorialFive = 0x1.111112p-7f;
inline constexpr float kInverseFactorialFour = 0x1.555556p-5f;
inline constexpr float kLog2E = 0x1.715476p+0f;
inline constexpr float kNoiseTransformScale = 0x1.186f18p-2f;
inline constexpr float kSqrtThree = 0x1.bb67aep+0f;
inline constexpr float kCorrelationEpsilon = 0x1.12e0bep-30f;
inline constexpr float kNegativeSpectrumEpsilon = -0x1.197998p-40f;
inline constexpr float kNegativeEnhancementScale = -0x1.19999ap-1f;
inline constexpr float kQuantizerWeightScale = 0x1.1c71c8p+1f;
inline constexpr float kReconstructionEpsilon = 0x1.79ca1p-67f;
inline constexpr float kPitchNetworkInputScale = 0x1.ecc05ep+3f;
inline constexpr float kPitchNetworkLayerOneScale = 0x1.0a001p-4f;
inline constexpr float kPitchNetworkLayerTwoScale = 0x1.918048p-3f;
inline constexpr float kPitchNetworkOutputScale = 0x1.1defbap-3f;
inline constexpr float kNegativeLargeError = -0x1.c363ccp+127f;
} // namespace imbe::detail::constants
