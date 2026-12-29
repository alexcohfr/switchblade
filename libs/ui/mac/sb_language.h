// Shared macOS UI language check for native menus, notifications, file panels and alerts.
// SWITCHBLADE_LANGUAGE (fr, fr-FR, en, ...) wins; unset falls back to NSLocale.preferredLanguages.firstObject.
#pragma once
#import <Foundation/Foundation.h>
#include <stdbool.h>

static inline bool sb_language_tag_is_french(NSString *tag) {
    if (![tag isKindOfClass:[NSString class]]) return false;
    NSString *s = tag.lowercaseString;
    return [s isEqualToString:@"fr"] || [s hasPrefix:@"fr-"] || [s hasPrefix:@"fr_"] ||
           [s hasPrefix:@"fr."] || [s hasPrefix:@"fr@"];
}

static inline bool sb_language_is_french(void) {
    NSString *forced = NSProcessInfo.processInfo.environment[@"SWITCHBLADE_LANGUAGE"];
    if (forced.length > 0) return sb_language_tag_is_french(forced);
    return sb_language_tag_is_french(NSLocale.preferredLanguages.firstObject);
}
