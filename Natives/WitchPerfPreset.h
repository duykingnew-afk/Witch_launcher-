#pragma once

#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>

NS_ASSUME_NONNULL_BEGIN

// Low-RAM preset for Minecraft 1.21.1 (iPhone 8 Plus class, 3 GB RAM).
// It is on by default (video.perf_preset_1211) and acts only when the device
// has less than 4 GB RAM and the launched version is 1.21.1. It only lowers
// settings: a lower value the player picked is kept.

/// Largest render scale (fraction of the physical pixels) while the preset is active.
extern const CGFloat WitchPerfResolutionCap;

/// Frame-rate ceiling while the preset is active (AMETHYST_MAX_FPS and options.txt maxFps).
extern const NSInteger WitchPerfMaxFps;

/// YES when the preset applies to the current launch.
BOOL WitchPerfPresetActive(void);

/// video.resolution as a scale (1.0 = 100%), capped at WitchPerfResolutionCap
/// while the preset is active. Every place that derives the game surface size
/// from the setting must use this, so the drawable, the window size and the
/// cursor and touch mapping stay in step.
CGFloat WitchPerfResolutionScale(void);

NS_ASSUME_NONNULL_END
