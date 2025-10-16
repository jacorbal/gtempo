/**
 * @file val.h
 *
 * @brief Input validator utilities declaration
 */

#ifndef VAL_H
#define VAL_H


/* System includes */
#include <stdbool.h>


#define VAL_ERROR_POLICY (true) /* If 'false', do not check for error;
                                   if 'true', then validate input */


/* Public interface */
/**
 * @brief Parse integer from string with bounds and error policy
 *
 * Attempts to convert the input string to an integer, trimming it to
 * the specified range [@p min_allowed, @p max_allowed].
 *
 * @param s            Input C string to parse
 * @param min_allowed  Minimum allowed value
 * @param max_allowed  Maximum allowed value
 * @param error_policy @c true to return -1 on invalid input,
 *                     @c false to coerce
 *
 * @return Parsed integer, or -1 when @p error_policy is @c true and
 *         parsing fails
 *
 * @note Accepts whitespace after the number and does not support
 *       negative numbers if @p min_allowed is non-negative
 * @note Complexity: @e O(n) where @e n is length of input string
 */
int parse_int_with_policy(const char *s,
        int min_allowed, int max_allowed, bool error_policy);


#endif  /* ! VAL_H */
