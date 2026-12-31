#pragma once

// The native chooser has closed. Show the complete Blood plan before the only write.
// Cancel is the default; Return carried over from the picker must never accept it.
static uint64_t launcher_import_review(uint64_t host, const uint8_t *lines, uint64_t len,
                                       uint64_t ready, uint64_t skipped, uint64_t expanding) {
    SwitchbladeDesktop *d = desktop_for(host);
    if (!d || d->headless || !lines || !len || !NSThread.isMainThread) return 0;
    @autoreleasepool {
        NSString *review = [[NSString alloc] initWithBytes:lines length:len encoding:NSUTF8StringEncoding];
        if (!review) return 0;
        bool fr = sb_language_is_french();
        NSAlert *a = [[NSAlert alloc] init];
        a.messageText = ready ? (fr ? @"Vérifier l’import" : @"Review Import")
                              : (fr ? @"Rien à importer" : @"Nothing to Import");
        NSString *counts;
        if (fr) {
            NSString *r = [NSString stringWithFormat:@"%llu %@", ready, ready <= 1 ? @"prêt" : @"prêts"];
            NSString *s = [NSString stringWithFormat:@"%llu %@", skipped, skipped <= 1 ? @"ignoré" : @"ignorés"];
            counts = [NSString stringWithFormat:@"%@ · %@", r, s];
        } else {
            counts = [NSString stringWithFormat:@"%llu ready · %llu skipped", ready, skipped];
        }
        a.informativeText = expanding && ready
            ? [counts stringByAppendingString:(fr
                ? @"\nLe remplacement automatique est activé. Dans les autres apps, les mots-clés reconnus seront remplacés par vos extraits pendant la saisie."
                : @"\nAutomatic snippet expansion is on. Eligible keywords will expand as you type in other apps.")]
            : counts;
        NSScrollView *scroll = [[NSScrollView alloc] initWithFrame:NSMakeRect(0, 0, 470, 270)];
        scroll.borderType = NSBezelBorder;
        scroll.hasVerticalScroller = YES;
        NSTextView *text = [[NSTextView alloc] initWithFrame:NSMakeRect(0, 0, scroll.contentSize.width, 270)];
        text.editable = NO;
        text.selectable = YES;
        text.verticallyResizable = YES;
        text.horizontallyResizable = NO;
        text.autoresizingMask = NSViewWidthSizable;
        text.maxSize = NSMakeSize(CGFLOAT_MAX, CGFLOAT_MAX);
        text.textContainer.widthTracksTextView = YES;
        text.textContainerInset = NSMakeSize(8, 8);
        text.font = [NSFont systemFontOfSize:NSFont.systemFontSize];
        text.string = review;
        [text setAccessibilityLabel:(fr ? @"Éléments à ajouter et motifs d’exclusion"
                                        : @"Items to add and reasons for skipping items")];
        scroll.documentView = text;
        a.accessoryView = scroll;
        NSButton *cancel = [a addButtonWithTitle:ready ? (fr ? @"Annuler" : @"Cancel")
                                                 : (fr ? @"Terminé" : @"Done")];
        cancel.keyEquivalent = @"\r";
        if (ready) {
            NSButton *accept = [a addButtonWithTitle:(fr
                ? [NSString stringWithFormat:@"Importer %llu", ready]
                : [NSString stringWithFormat:@"Import %llu", ready])];
            accept.keyEquivalent = @"\r";
            accept.keyEquivalentModifierMask = NSEventModifierFlagCommand;
        }
        NSWindow *panel = desktop_window(d);
        a.window.level = MAX(NSModalPanelWindowLevel, panel.level + 1);
        if (!launcher_import_begin()) return 0;
        [NSApp activate];
        NSModalResponse choice = [a runModal];
        launcher_import_end();
        if (desktop_current() != d) return 0;
        (void)switchblade_mac_reassert_panel_key(host);
        return ready && choice == NSAlertSecondButtonReturn;
    }
}
