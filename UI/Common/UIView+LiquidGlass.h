#import <UIKit/UIKit.h>

extern NSString * const LiquidGlassDidChangeNotification;
extern NSString * const kLiquidGlassTag;

@interface UIView (LiquidGlass)

// Liquid Glass is offered on every iOS version. iOS 26+ uses the native
// UIGlassEffect; older systems get a frosted fallback (thin material, faint
// tint and a light rim) that reads as glass.
+ (BOOL)lg_isAvailable;      // always YES; kept for existing call sites
+ (BOOL)lg_hasNativeGlass;   // YES only where UIGlassEffect exists (iOS 26+)
+ (BOOL)lg_isEnabled;
+ (UIVisualEffect *)lg_makeEffectWithTint:(UIColor *)tintColor;
+ (void)lg_configureGlassEffectView:(UIVisualEffectView *)effectView
                       cornerRadius:(CGFloat)radius
                      maskedCorners:(CACornerMask)maskedCorners;

// Applies a real UIGlassEffect background. The original background colour is
// remembered and restored when Liquid Glass is switched off.
- (UIVisualEffectView *)lg_addGlassEffect;
- (UIVisualEffectView *)lg_addGlassEffectWithTint:(UIColor *)tintColor cornerRadius:(CGFloat)radius;
- (UIVisualEffectView *)lg_addGlassEffectWithTint:(UIColor *)tintColor cornerRadius:(CGFloat)radius maskedCorners:(CACornerMask)maskedCorners;

// Registers the view as a Liquid Glass surface and applies/removes the effect
// according to the current preference. Safe to call before or after the
// toggle changes; the category observes the preference notifications.
- (void)lg_enableLiquidGlassWithTint:(UIColor *)tintColor cornerRadius:(CGFloat)radius maskedCorners:(CACornerMask)maskedCorners;
- (void)lg_refreshLiquidGlass;
- (void)lg_setLiquidGlassBaseColor:(UIColor *)color;
- (void)lg_removeGlassEffect;
- (BOOL)lg_hasGlassEffect;
+ (void)lg_refreshAllInWindows;

@end
