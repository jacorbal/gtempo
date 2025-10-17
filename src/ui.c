/**
 * @file ui.c
 *
 * @brief UI callbacks and helpers for the timer application
 *        implementation
 */

/* System includes */
#include <stdbool.h>    /* bool, true, false */
#include <stdlib.h>     /* NULL, system */
#include <string.h>     /* strlen */

/* External includes */
#include <gtk/gtk.h>
#include <gdk/gdkkeysyms.h> /* GTK3; in GTK4 use 'GDK_KEY_': <gdk/gdk.h> */

/* Project includes */
#include <val.h>

/* Local includes */
#include <ui.h>


/* Handle the start button click */
void ui_on_start_clicked(GtkButton *button, gpointer user_data)
{
    timer_td *timer = (timer_td *) user_data;

    (void) button;

    /* "Start" only if not is_running */
    if (!timer->is_running) {
        /* If it's running, calls 'ui_on_reset_clicked' that makes the
         * input fields validation */
        ui_on_reset_clicked(button, user_data);
        timer->remaining_seconds = timer->total_seconds;
        ui_update_time_label(timer);
        timer->timer_id = g_timeout_add_seconds(1, ui_countdown, timer);
        timer->is_running = true;
        gtk_widget_set_sensitive(timer->button_start, FALSE);
        ui_set_pause_label_and_state(timer, GTEMPO_LABEL_PAUSE, TRUE);
        gtk_widget_set_sensitive(timer->button_reset, FALSE);
    }
}


/* Toggle pause/resume state */
void ui_on_pause_clicked(GtkButton *button, gpointer user_data)
{
    timer_td *timer = (timer_td *) user_data;

    (void) button;

    if (timer->is_running) {
        /* Pause: stop timeout, change to "Resume" */
        g_source_remove(timer->timer_id);
        timer->is_running = false;
        gtk_widget_set_sensitive(timer->button_start, TRUE);
        gtk_widget_set_sensitive(timer->button_reset, TRUE);
        ui_set_pause_label_and_state(timer, GTEMPO_LABEL_RESUME, TRUE);
    } else {
        /* Resume: restart timeout, set to "Pause" */
        if (timer->remaining_seconds > 0) {
            timer->timer_id = g_timeout_add_seconds(1, ui_countdown, timer);
            timer->is_running = true;
            gtk_widget_set_sensitive(timer->button_start, FALSE);
            gtk_widget_set_sensitive(timer->button_reset, FALSE);
            ui_set_pause_label_and_state(timer, GTEMPO_LABEL_PAUSE, TRUE);
        } else {
            /* Nothing to resume: keep disabled */
            ui_set_pause_label_and_state(timer, GTEMPO_LABEL_PAUSE, FALSE);
        }
    }
}


/* Handle the reset button click and validate inputs
 * It's also ivoked by 'on_start_clicked' if 'timer->is_running' */
void ui_on_reset_clicked(GtkButton *button, gpointer user_data)
{
    bool error_policy = VAL_ERROR_POLICY;

    (void) button;

    timer_td *timer = (timer_td *) user_data;
    if (timer->is_running) {
        g_source_remove(timer->timer_id);
        timer->is_running = false;
    }

    /* Read and convert input */
    const gchar *h_str =
        gtk_entry_get_text(GTK_ENTRY(timer->entry_hours));
    const gchar *m_str =
        gtk_entry_get_text(GTK_ENTRY(timer->entry_minutes));
    const gchar *s_str =
        gtk_entry_get_text(GTK_ENTRY(timer->entry_seconds));

    /* 'error_policy':
     *  - false: silent mode (invalid -> 0/truncate),
     *  - true = strict mode (show error dialog and don't reset)
     */
    int h = parse_int_with_policy(h_str, 0, 99999, error_policy);
    int m = parse_int_with_policy(m_str, 0, 59, error_policy);
    int s = parse_int_with_policy(s_str, 0, 59, error_policy);

    if (error_policy && (h == -1 || m == -1 || s == -1)) {
        /* Show dialog and do not reset */
        GtkWidget *dialog =
            gtk_message_dialog_new(
                    GTK_WINDOW(gtk_widget_get_toplevel(GTK_WIDGET(button))),
                    GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                    GTEMPO_DIALOG_INPUT_ERR);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return; /* Return without resetting */
    }

    /* Safe calculation for 'total_seconds' with overflow check */
    long total = (long) h * 3600L + (long) m * 60L + (long) s;
    if (total > INT_MAX) total = INT_MAX;

    timer->total_seconds = (int) total;
    timer->remaining_seconds = timer->total_seconds;

    ui_update_time_label(timer);

    gtk_widget_set_sensitive(timer->button_start, TRUE);
    ui_set_pause_label_and_state(timer, GTEMPO_LABEL_PAUSE, FALSE);
    gtk_widget_set_sensitive(timer->button_reset, TRUE);
}


/* Handle the exit button click and quit main loop */
void ui_on_exit_clicked(GtkButton *button, gpointer user_data)
{
    (void) button;
    (void) user_data;

    gtk_main_quit();
}


/* Setup keyboard accelerators (hotkeys) for window buttons (Mod1==Alt) */
void ui_setup_accelerators(GtkWindow *window, timer_td *timer)
{
    GtkAccelGroup *accel_group;

    if (!window || !timer) {
        return;
    }

    accel_group = gtk_accel_group_new();
    gtk_window_add_accel_group(window, accel_group);

   /* Link accelerators to buttons (use 'gtk_widget_add_accelerator') */
    if (timer->button_pause) {
        gtk_widget_add_accelerator(timer->button_pause, "clicked",
                accel_group, GDK_KEY_p, GDK_MOD1_MASK, GTK_ACCEL_VISIBLE);
        gtk_widget_add_accelerator(timer->button_pause, "clicked",
                accel_group, GDK_KEY_Return, 0, GTK_ACCEL_VISIBLE);
    }
    if (timer->button_start) {
        gtk_widget_add_accelerator(timer->button_start, "clicked",
                accel_group, GDK_KEY_s, GDK_MOD1_MASK, GTK_ACCEL_VISIBLE);
        gtk_widget_add_accelerator(timer->button_start, "clicked",
                accel_group, GDK_KEY_Return, 0, GTK_ACCEL_VISIBLE);
    }
    if (timer->button_reset) {
        gtk_widget_add_accelerator(timer->button_reset, "clicked",
                accel_group, GDK_KEY_r, GDK_MOD1_MASK, GTK_ACCEL_VISIBLE);
    }
    if (timer->button_exit) {
        gtk_widget_add_accelerator(timer->button_exit, "clicked",
                accel_group, GDK_KEY_q, GDK_MOD1_MASK, GTK_ACCEL_VISIBLE);
    }
    if (timer->button_help) {
        gtk_widget_add_accelerator(timer->button_help, "clicked",
                accel_group, GDK_KEY_h, GDK_MOD1_MASK, GTK_ACCEL_VISIBLE);
    }
}


/* Show help dialog modal to the given parent window */
void ui_on_help_clicked(GtkWidget *widget, gpointer user_data)
{
    (void) widget;

    GtkWidget *dialog = gtk_message_dialog_new(
            GTK_WINDOW(user_data),
            GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            GTEMPO_DIALOG_HELP);

    gtk_window_set_resizable(GTK_WINDOW(dialog), FALSE);
    gtk_window_set_transient_for(GTK_WINDOW(dialog),
            GTK_WINDOW(user_data));
    gtk_window_set_modal(GTK_WINDOW(dialog), TRUE);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}


/* Update the time label from 'remaining_seconds' */
void ui_update_time_label(timer_td *timer)
{
    int h = timer->remaining_seconds / 3600;
    int m = (timer->remaining_seconds % 3600) / 60;
    int s = timer->remaining_seconds % 60;
    gchar *time_str = g_strdup_printf("%02d:%02d:%02d", h, m, s);

    gtk_label_set_text(GTK_LABEL(timer->label_time), time_str);
    g_free(time_str);
}


/* Set pause button label when changing state on "Pause"/"Resume" */
void ui_set_pause_label_and_state(timer_td *timer, const char *label, 
        gboolean sensitive)
{
    if (!timer) {
        return;
    }

    if (timer->button_pause && GTK_IS_BUTTON(timer->button_pause)) {
        gtk_button_set_label(GTK_BUTTON(timer->button_pause), label);
        gtk_widget_set_sensitive(timer->button_pause, sensitive);
    }
}


/* Countdown handler called each second by the timeout */
gboolean ui_countdown(gpointer user_data)
{
    timer_td *timer = (timer_td *) user_data;

    if (timer->remaining_seconds > 0) {
        timer->remaining_seconds--;
        ui_update_time_label(timer);
    } else {
        /* Time is zero */
        if (timer->window) {
            //gtk_window_present(GTK_WINDOW(timer->window));  /* Focus it */
            gtk_window_set_urgency_hint(GTK_WINDOW(timer->window), TRUE);
        }

        /* Enable start button, making it responsive */
        if (timer->button_start && GTK_IS_WIDGET(timer->button_start)) {
            gtk_widget_set_sensitive(timer->button_start, TRUE);
        }

        /* Deactivate and restore label for "Pause/Resume" */
        ui_set_pause_label_and_state(timer, GTEMPO_LABEL_PAUSE, FALSE);
        if (timer->button_reset && GTK_IS_WIDGET(timer->button_reset)) {
            gtk_widget_set_sensitive(timer->button_reset, TRUE);
        }

        /* Set current state of timer: not running */
        timer->is_running = 0;

        /* Execute command if any */
        if (timer->entry_command && GTK_IS_ENTRY(timer->entry_command)) {
            const char *cmd =
                gtk_entry_get_text(GTK_ENTRY(timer->entry_command));
            if (strlen(cmd) > 0) {
                system(cmd);
            }
        }
        return FALSE;   /* Stop timer */
    }
    return TRUE;    /* Keep calling each second */
}


/* Handle main window destroy event and cleanup timer */
void ui_on_window_destroy(GtkWidget *widget, gpointer user_data)
{
    timer_td *timer = (timer_td *) user_data;

    (void) widget;
    if (timer->is_running) {
        g_source_remove(timer->timer_id);
    }
    gtk_main_quit();
}


/* Build and display the UI for the timer application */
void ui_draw(timer_td *timer, const char *window_title)
{
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    timer->window = window;

    gtk_window_set_title(GTK_WINDOW(window), window_title);
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 200);

    /* Avoid resizing */
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);
    g_signal_connect(window, "destroy",
            G_CALLBACK(ui_on_window_destroy), timer);

    /* Create layout */
    GtkWidget *grid = gtk_grid_new();

    gtk_container_add(GTK_CONTAINER(window), grid);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 5);
    gtk_container_set_border_width(GTK_CONTAINER(grid), 10);

    /* Input: hours, minutes, seconds */
    timer->entry_hours = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(timer->entry_hours), "0");
    gtk_entry_set_placeholder_text(GTK_ENTRY(timer->entry_hours),
            GTEMPO_LABEL_HOURS);
    gtk_grid_attach(GTK_GRID(grid), timer->entry_hours, 0, 0, 1, 1);

    timer->entry_minutes = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(timer->entry_minutes), "0");
    gtk_entry_set_placeholder_text(GTK_ENTRY(timer->entry_minutes),
            GTEMPO_LABEL_MINUTES);
    gtk_grid_attach(GTK_GRID(grid), timer->entry_minutes, 1, 0, 1, 1);

    timer->entry_seconds = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(timer->entry_seconds), "0");
    gtk_entry_set_placeholder_text(GTK_ENTRY(timer->entry_seconds),
            GTEMPO_LABEL_SECONDS);
    gtk_grid_attach(GTK_GRID(grid), timer->entry_seconds, 2, 0, 1, 1);

    /* Label for remaining time */
    timer->label_time = gtk_label_new("00:00:00");
    gtk_label_set_xalign(GTK_LABEL(timer->label_time), 0.5);
    gtk_grid_attach(GTK_GRID(grid), timer->label_time, 0, 1, 3, 1);

    /* Start, Pause & Reset buttons */
    timer->button_start = gtk_button_new_with_label(GTEMPO_LABEL_START);
    gtk_grid_attach(GTK_GRID(grid), timer->button_start, 0, 2, 1, 1);
    g_signal_connect(timer->button_start, "clicked", 
            G_CALLBACK(ui_on_start_clicked), timer);

    timer->button_pause = gtk_button_new_with_label(GTEMPO_LABEL_PAUSE);
    /* Start disabled until starts */
    gtk_widget_set_sensitive(timer->button_pause, FALSE);
    gtk_grid_attach(GTK_GRID(grid), timer->button_pause, 1, 2, 1, 1);
    g_signal_connect(timer->button_pause, "clicked", 
            G_CALLBACK(ui_on_pause_clicked), timer);

    timer->button_reset = gtk_button_new_with_label(GTEMPO_LABEL_RESET);
    gtk_grid_attach(GTK_GRID(grid), timer->button_reset, 2, 2, 1, 1);
    g_signal_connect(timer->button_reset, "clicked", 
            G_CALLBACK(ui_on_reset_clicked), timer);

    /* Command text field */
    timer->entry_command = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(timer->entry_command),
            GTEMPO_LABEL_CMD);
    gtk_grid_attach(GTK_GRID(grid), timer->entry_command, 0, 3, 3, 1);

    /* Help & Quit buttons */
    timer->button_help = gtk_button_new_with_label(GTEMPO_LABEL_HELP);
    gtk_grid_attach(GTK_GRID(grid), timer->button_help, 0, 4, 1, 1);
    g_signal_connect(timer->button_help, "clicked",
            G_CALLBACK(ui_on_help_clicked), (gpointer) window);

    timer->button_exit = gtk_button_new_with_label(GTEMPO_LABEL_QUIT);
    gtk_grid_attach(GTK_GRID(grid), timer->button_exit, 1, 4, 2, 1);
    g_signal_connect(timer->button_exit, "clicked",
            G_CALLBACK(ui_on_exit_clicked), NULL);

    ui_setup_accelerators(GTK_WINDOW(window), timer);
    gtk_widget_show_all(window);
}
