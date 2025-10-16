/**
 * @file val.c
 *
 * @brief Input validators utilities implementation
 */

/* System includes */
#include <ctype.h>      /* isspace */
#include <errno.h>      /* ERANGE */
#include <limits.h>     /* INT_MIN, INT_MAX */
#include <stdbool.h>    /* bool, true, false */
#include <stdlib.h>     /* NULL, strtol */

/* Local includes */
#include <val.h>


/* Parse a string into an integer with specified range and error
 * handling policy */
int parse_int_with_policy(const char *s,
        int min_allowed, int max_allowed, bool error_policy)
{
    char *end;
    long val;

    if (s == NULL || *s == '\0') {
        return ((error_policy) ? -1 : 0);
    }

    errno = 0;
    val = strtol(s, &end, 10);

    /* No other char is converted */
    if (end == s) {
        return ((error_policy) ? -1 : 0);
    }

    /* Accept final blank spaces, but not other characters */
    while (*end != '\0') {
        if (!isspace((unsigned char) *end)) {
            return ((error_policy) ? -1 : 0);
        }
        end++;
    }

    /* Overflow/underflow */
    if (errno == ERANGE) {
        if (val < 0) {
            val = min_allowed;
        } else {
            val = max_allowed;
        }
    }

    /* Limita to 'int' (if needed, for security) */
    if (val < INT_MIN) {
        val = INT_MIN;
    }
    if (val > INT_MAX) {
        val = INT_MAX;
    }

    /* Refuse negative numbers if 'min_allowed' >= 0 */
    if (val < min_allowed) {
        return ((error_policy) ? -1 : min_allowed);
    }
    if (val > max_allowed) {
        return ((error_policy) ? -1 : max_allowed);
    }

    return (int) val;
}
