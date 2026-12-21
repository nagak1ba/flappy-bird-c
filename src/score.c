#include "score.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int score_load(const char *path) {
    if (path == NULL) {
        return 0;
    }
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        /* Missing file on first run is normal. */
        return 0;
    }

    char buf[64];
    if (fgets(buf, sizeof(buf), fp) == NULL) {
        fclose(fp);
        fprintf(stderr, "Warning: high-score file '%s' is empty or unreadable; using 0.\n", path);
        return 0;
    }
    fclose(fp);

    /* Strip trailing newline/whitespace. */
    size_t len = strlen(buf);
    while (len > 0 && isspace((unsigned char)buf[len - 1])) {
        buf[--len] = '\0';
    }
    /* Skip leading whitespace. */
    const char *p = buf;
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '\0') {
        fprintf(stderr, "Warning: high-score file '%s' is malformed; using 0.\n", path);
        return 0;
    }

    errno = 0;
    char *end = NULL;
    long val = strtol(p, &end, 10);
    if (errno != 0 || end == p || *end != '\0' || val < 0 || val > INT_MAX) {
        fprintf(stderr, "Warning: high-score file '%s' is malformed; using 0.\n", path);
        return 0;
    }
    return (int)val;
}

bool score_save(const char *path, int best_score) {
    if (path == NULL || best_score < 0) {
        return false;
    }
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        fprintf(stderr, "Warning: could not open '%s' for saving high score.\n", path);
        return false;
    }
    if (fprintf(fp, "%d\n", best_score) < 0) {
        fclose(fp);
        fprintf(stderr, "Warning: failed writing high score to '%s'.\n", path);
        return false;
    }
    if (fclose(fp) != 0) {
        fprintf(stderr, "Warning: failed closing '%s' after saving high score.\n", path);
        return false;
    }
    return true;
}
