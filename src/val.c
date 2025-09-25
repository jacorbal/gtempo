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


/* Return:
   - error_policy == 0: valid value trimming the range to
     [min_allowed..max_allowed], or 0 if cannot be converted
   - error_policy == 1: valid range value, or -1 as error.
*/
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

    /* Ningún carácter convertido */
    if (end == s) {
        return ((error_policy) ? -1 : 0);
    }

    /* Aceptar espacios en blanco finales pero no otros caracteres */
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

    /* Si fuera necesario limitar a int (por seguridad) */
    if (val < INT_MIN) {
        val = INT_MIN;
    }
    if (val > INT_MAX) {
        val = INT_MAX;
    }

    /* Rechazar negativos si min_allowed >= 0 */
    if (val < min_allowed) {
        return ((error_policy) ? -1 : min_allowed);
    }
    if (val > max_allowed) {
        return ((error_policy) ? -1 : max_allowed);
    }

    return (int) val;
}
