#pragma once
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define DICT_FR_URL "https://fr.wiktionary.org/w/api.php?action=query&titles=%s&prop=extracts&explaintext=1&redirects=1&format=json&formatversion=2"
#define DICT_FR_MISS "DICT_V1\tMISS\tWiktionnaire\n"

// Wiktionnaire's plain-text extracts separate the headword and its pronunciation
// from the first definition. Subsequent lines can be quotations or examples.
static size_t dict_fr_tsv(const char *word, char *extract, char *out, size_t cap) {
    char *pos = NULL, *definition = NULL, *etym = NULL;
    const char *synonyms[18];
    size_t count = 0;
    bool french = false, origin = false, synonyms_section = false, head = false;
    for (char *line = extract; line && *line;) {
        char *s = line;
        line = strchr(s, '\n');
        if (line) *line++ = 0;
        for (char *p = s; *p; p++) if ((unsigned char)*p < ' ') *p = ' ';
        s += strspn(s, " ");
        if (!*s) continue;
        if (!strncmp(s, "== ", 3)) {
            if (french) break;
            french = !strcmp(s, "== Français ==");
            continue;
        }
        if (!french) continue;
        if (!strncmp(s, "===", 3)) {
            origin = !strcmp(s, "=== Étymologie ===");
            synonyms_section = definition && !strcmp(s, "==== Synonymes ====");
            head = false;
            if (!strncmp(s, "=== ", 4)) {
                if (definition) break;
                char *end = strstr(s + 4, " ===");
                pos = NULL;
                if (!origin && end && end > s + 4 && end - s <= 64) {
                    *end = 0;
                    pos = s + 4;
                }
            }
        } else if (origin && !etym && strlen(s) <= 4096) {
            etym = s;
        } else if (synonyms_section && count < sizeof(synonyms) / sizeof(*synonyms)) {
            char *note = strstr(s, " (");
            if (note) *note = 0;
            if (*s != '(' && !strchr(s, ':') && strcmp(s, word) && strlen(s) <= 80) synonyms[count++] = s;
        } else if (pos && !definition) {
            if (strchr(s, '\\')) head = true;
            else if (head && strlen(s) <= 4096) definition = s;
        }
    }
    if (!definition) return 0;
    int n = snprintf(out, cap, "DICT_V1\tOK\tWiktionnaire\nHEAD\t%s\t\t\t\nPOS\t%s\t\nDEF\t1\t0\t\t%s\t\t\n%s%s%s",
                     word, pos, definition, etym ? "ETYM\t\t" : "", etym ? etym : "", etym ? "\n" : "");
    if (n < 0 || (size_t)n >= cap) return 0;
    size_t len = (size_t)n;
    for (size_t i = 0; i < count; i++) {
        n = snprintf(out + len, cap - len, "SYN\t0\t1\t\t%s\n", synonyms[i]);
        if (n < 0 || (size_t)n >= cap - len) return 0;
        len += (size_t)n;
    }
    return len;
}
