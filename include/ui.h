/**
 * @file ui.h
 *
 * @brief UI callbacks and helpers for the timer application declaration
 */

#ifndef UI_H
#define UI_H

/* System includes */
#include <stdbool.h>

/* External includes */
#include <gtk/gtk.h>


/* Constant definitions */
#define GTEMPO_LABEL_START "Start"
#define GTEMPO_LABEL_PAUSE "Pause"
#define GTEMPO_LABEL_RESUME "Resume"
#define GTEMPO_LABEL_RESET "Reset"
#define GTEMPO_LABEL_QUIT "Quit"
#define GTEMPO_LABEL_CMD "Command"
#define GTEMPO_LABEL_HOURS "Hours"
#define GTEMPO_LABEL_MINUTES "Minutes"
#define GTEMPO_LABEL_SECONDS "Seconds"
#define GTEMPO_LABEL_HELP "Help"
#define GTEMPO_DIALOG_HELP \
    "Help\n\n" \
    "Keyboard shortcuts:\n" \
    "  Alt+H: show this help\n" \
    "  Alt+S: start\n" \
    "  Alt+P: pause/resume\n" \
    "  Alt+R: reset\n" \
    "  Alt+Q: quit\n" \
    "  Enter: toggle start/pause/resume"
#define GTEMPO_DIALOG_INPUT_ERR \
    "Invalid input\n" \
    "Only non-negative integers are allowed\n\n" \
    "Also, must: \n" \
    "  Minutes < 60\n" \
    "  Seconds < 60" \


/**
 * @struct timer_td
 *
 * @brief Hold all widgets and runtime state for the countdown timer UI
 *
 * Groups GTK widgets used by the timer interface (input fields, labels
 * and control buttons) with runtime fields that track the active
 * timeout, configured duration and remaining time, and whether the
 * timer is currently running.  It is passed as @a user_data to
 * callbacks so they can update UI and state consistently.
 */
typedef struct {
    GtkWidget *entry_hours;     /**< Entry for hours input */
    GtkWidget *entry_minutes;   /**< Entry for minutes input */
    GtkWidget *entry_seconds;   /**< Entry for seconds input */
    GtkWidget *label_time;      /**< Label showing remaining time */
    GtkWidget *button_start;    /**< Start button widget */
    GtkWidget *button_pause;    /**< Pause/Resume button widget */
    GtkWidget *button_reset;    /**< Reset button widget */
    GtkWidget *button_help;     /**< Help button widget */
    GtkWidget *entry_command;   /**< Entry for command to run at end */
    GtkWidget *button_exit;     /**< Exit button widget */
    guint timer_id;             /**< GSource ID for the active timeout */
    int total_seconds;          /**< Total configured seconds for timer */
    int remaining_seconds;      /**< Current remaining seconds */
    bool is_running;            /**< Flag indicating if timer is running */
    GtkWidget *window;          /**< Pointer to the main window */
} timer_td;


/* Public interface */
/**
 *
 * @brief Handle the start button click
 *
 * @param button    Pointer to the clicked @a GtkButton
 * @param user_data Pointer to @a timer_td instance
*/
void ui_on_start_clicked(GtkButton *button, gpointer user_data);

/**
 * @brief Toggle the pause or resume state
 *
 * @param button    Pointer to the clicked @a GtkButton
 * @param user_data Pointer to @a timer_td instance
*/
void ui_on_pause_clicked(GtkButton *button, gpointer user_data);

/**
 * @brief Handle the reset button click and validate inputs
 *
 * @param button    Pointer to the clicked @a GtkButton
 * @param user_data Pointer to @a timer_td instance
 */
void ui_on_reset_clicked(GtkButton *button, gpointer user_data);

/**
 * @brief Handle the exit button click and quit main loop
 *
 * @param button    Pointer to the clicked @a GtkButton
 * @param user_data User data pointer (unused)
 */
void ui_on_exit_clicked(GtkButton *button, gpointer user_data);

/**
 * @brief Setup keyboard accelerators (hotkeys) for window buttons
 *
 * @param window Pointer to @a GtkWindow to attach accelerators
 * @param timer  Pointer to @a timer_td instance holding buttons
 */
void ui_on_help_clicked(GtkWidget *parent, gpointer user_data);

/**
 * @brief Show help dialog modal to the given parent window
 *
 * @param widget    Widget that triggered the help (unused)
 * @param user_data Pointer to parent @e GtkWindow
*/
void ui_setup_accelerators(GtkWindow *window, timer_td *timer);

/**
 * @brief Update the time label from @a remaining_seconds
 *
 * @param timer Pointer to @a timer_td instance
 */
void ui_update_time_label(timer_td *timer);

/**
 * @brief Set pause button label and sensitivity if present
 *
 * @param timer     Pointer to timer_td instance
 * @param label     New label for the pause button
 * @param sensitive GTK sensitivity flag for the button
 *
 * @note Time complexity: @e O(1)
 */
void ui_set_pause_label_and_state(timer_td *timer, const char *label, 
        gboolean sensitive);

/**
 * @brief Countdown handler called each second by the timeout
 * 
 * @param user_data Pointer to @a timer_td instance
 *
 * @return @c TRUE to continue calling, @c FALSE to stop the timeout
 */
gboolean ui_countdown(gpointer user_data);

/**
 * @brief Handle main window destroy event and cleanup timer
 *
 * @param widget    Widget that emitted destroy (unused)
 * @param user_data Pointer to @a timer_td instance
*/
void ui_on_window_destroy(GtkWidget *widget, gpointer user_data);

/**
 * @brief Build and display the UI for the timer application
 *
 * @param timer        Pointer to @a timer_td instance to populate widgets
 * @param window_title Title string for the main window
 *
 * @note Complexity: @e O(n) where @e n is number of widgets created
 *       (constant in this program)
 */
void ui_draw(timer_td *timer, const char *window_title);


#endif  /* ! UI_H */
