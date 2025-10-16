/**
 * @file main.c
 *
 * @brief Main entry
 */

#include <gtk/gtk.h>
#include <ui.h>


#define PROG_NAME "GTempo (GTK Timer)"
#define PROG_VERSION "0.1.0"


/* Main entry */
int main(int argc, char *argv[])
{
    timer_td timer;
    memset(&timer, 0, sizeof(timer_td));

    timer.is_running = false;

    /* Timer start to zero */
    timer.total_seconds = 0;
    timer.remaining_seconds = 0;

    /* Init GTK, draw the UI and run the GTK loop */
    gtk_init(&argc, &argv);
    ui_draw(&timer, PROG_NAME);
    gtk_main(); /* Main event loop */

    return 0;
}
