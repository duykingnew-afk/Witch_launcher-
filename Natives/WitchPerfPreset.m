#import "WitchPerfPreset.h"
#import "LauncherPreferences.h"
#import "PLProfiles.h"

const CGFloat WitchPerfResolutionCap = 0.75;
const NSInteger WitchPerfMaxFps = 60;

// Same boundary MobileGLConfig.isLowMemoryDevice uses for its clamps.
static const unsigned long long kWitchPerfLowRamBytes = 4ULL * 1024 * 1024 * 1024;

// Version ids are dash-separated: "1.21.1", "1.21.1-forge-52.0.x",
// "fabric-loader-0.16.9-1.21.1". Matching a whole token keeps "1.21.10" out.
static BOOL WitchPerfIsMinecraft1211(NSString *versionId) {
    if (![versionId isKindOfClass:NSString.class] || versionId.length == 0) {
        return NO;
    }
    for (NSString *token in [versionId componentsSeparatedByString:@"-"]) {
        if ([token isEqualToString:@"1.21.1"]) {
            return YES;
        }
    }
    // NeoForge names its 1.21.1 profiles after the loader build (21.1.x).
    return [versionId hasPrefix:@"neoforge-21.1."];
}

BOOL WitchPerfPresetActive(void) {
    if (!getPrefBool(@"video.perf_preset_1211")) {
        return NO;
    }
    if (NSProcessInfo.processInfo.physicalMemory >= kWitchPerfLowRamBytes) {
        return NO;
    }
    NSString *versionId = [PLProfiles resolveKeyForCurrentProfile:@"lastVersionId"];
    return WitchPerfIsMinecraft1211(versionId);
}

CGFloat WitchPerfResolutionScale(void) {
    CGFloat scale = getPrefFloat(@"video.resolution") / 100.0;
    if (scale > WitchPerfResolutionCap && WitchPerfPresetActive()) {
        scale = WitchPerfResolutionCap;
    }
    return scale;
}
