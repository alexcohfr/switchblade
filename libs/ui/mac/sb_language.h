// Resolve against the bundle's advertised languages so macOS can honor an app-specific choice.
#pragma once
#import <Foundation/Foundation.h>
#include <stdbool.h>

static inline bool sb_language_tag_is_french(NSString *tag) {
    if (![tag isKindOfClass:[NSString class]]) return false;
    NSString *s = tag.lowercaseString;
    return [s isEqualToString:@"fr"] || [s hasPrefix:@"fr-"] || [s hasPrefix:@"fr_"] ||
           [s hasPrefix:@"fr."] || [s hasPrefix:@"fr@"];
}

static inline NSString *sb_ui_language(void) {
    NSString *forced = NSProcessInfo.processInfo.environment[@"SWITCHBLADE_LANGUAGE"];
    if (forced.length > 0) return forced;
    NSArray *supported = [NSBundle.mainBundle objectForInfoDictionaryKey:@"CFBundleLocalizations"];
    if (!supported.count) return NSLocale.preferredLanguages.firstObject ?: @"en";
    return [NSBundle preferredLocalizationsFromArray:supported forPreferences:NSLocale.preferredLanguages].firstObject ?: @"en";
}

static inline bool sb_language_is_french(void) {
    return sb_language_tag_is_french(sb_ui_language());
}

// Menu commands exist before the launcher's first frame or network request.
static inline NSString *sb_menu_text(NSString *key) {
    NSBundle *bundle = NSBundle.mainBundle;
    NSArray *supported = [bundle objectForInfoDictionaryKey:@"CFBundleLocalizations"];
    if (!supported.count) return key;
    NSString *tag = [NSBundle preferredLocalizationsFromArray:supported forPreferences:@[sb_ui_language()]].firstObject;
    if (!tag || [tag isEqualToString:@"en"]) return key;
    NSString *path = [bundle pathForResource:tag ofType:@"lproj"];
    return path ? [[NSBundle bundleWithPath:path] localizedStringForKey:key value:key table:@"Menus"] ?: key : key;
}
