#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <gtk/gtk.h>
#include "rocketsim.h"
// changing max storage with 20 increments
// #define MAX_STORAGE 20
long max_storage = 0;
#define STORAGE_INCREMENT 20

#define MONITOR_LINE_LEN 32
#define MONITOR_FLUSH_THRESOLD 21
#define MNEMONIC_LEN 5
#define DESC_LEN 15
#define ROCKET_EVENT_REC_LEN 21

const char* rocket_events[] =
{
    "SYSOKSYSTEM CHECK OK",
    "CGAFLCHANGE AIR FLTR",
    "FPSTGFLAPS STAGING  ",
    "SRSOKALL SENSORS OK ",
    "2BUSASWITCH TO BUS A",
    "2BUSBSWITCH TO BUS B",
    "ETMOKENGINE TEMP WNL",
    "FEL80FUEL LEVEL 80  ",
    "EG1LOENG 1 PRSSR LOW",
    "DPVOPDUMP VALVE OPEN",
    "DPVCLDUMP VALVE CLSE",
    "EG2LOENG 2 PRSSR LOW",
    "BATOKBATT PACK OK   ",
    "FUFLTFUSE PNEL FAULT",
    "UHFXXUHF TRX RECEIVE",
    "MTDETMICOMET DETECTD",
    "SOLARSOLAR WND DETED"
};

// char message_log[MAX_STORAGE][MONITOR_LINE_LEN + 1];
char* message_log;

long message_count = 0;
int monitor_line_count = 0;

GtkWidget *monitor_text_view;

void save_formatted_message(const char* msg) {
    g_print("save_formatted_message() called\n");

    g_print("message_count %li\n", message_count);

    //changing max storage with 20 increments
         if (message_count == max_storage) {
        char* newptr = (char *) realloc(message_log, (max_storage + STORAGE_INCREMENT) * (MONITOR_LINE_LEN + 1));
        if (newptr) {
            message_log = newptr;
            max_storage += STORAGE_INCREMENT;
            g_print("Storage expanded to %li\n", max_storage); 
       }
        else {
            g_print("Error: Failed to expand message storage\n");
        }
    }


// changing max storage with 20 increments
    // if (message_count < MAX_STORAGE) {
    if (message_count < max_storage) {
        // changing to dynamic allocation
        // strcpy(message_log[message_count], msg);
        strcpy(message_log + message_count*(MONITOR_LINE_LEN + 1), msg);
        message_count += 1;
    }
    else {
        g_print("Message log full, cannot save new message\n");
    }
}

char* format_message(int event_index) {
    g_print("format_message() called\n");

    int database_size = sizeof(rocket_events) / sizeof(char *);
    g_print("database_size = %d\n", database_size);

    if (event_index > database_size - 1) {
        g_print("Invalid index %i passed to format_message()", event_index);
        return NULL;
    }

        time_t now = time(NULL);
    char* template = "%H:%M:%S";
    char time_string[strlen(template) + 1];
    strftime(time_string, strlen(template) + 1, template, localtime(&now));

    char* new_msg_buffer = (char*) malloc(MONITOR_LINE_LEN + 1);

    if (!new_msg_buffer) {
        g_print("cannot allocate buffer for new message string\n");
        return NULL;
    }

    // strcpy(new_msg_buffer, rocket_events[event_index]);

    char mnemonic[MNEMONIC_LEN + 1];
    strncpy(mnemonic, rocket_events[event_index], MNEMONIC_LEN);
    mnemonic[MNEMONIC_LEN] = '\0';

    char desc[DESC_LEN + 1];
    strncpy(desc, rocket_events[event_index] + MNEMONIC_LEN, DESC_LEN);
    desc[DESC_LEN] = '\0'; 

    snprintf(new_msg_buffer, MONITOR_LINE_LEN + 1, "%s %s - %s", time_string, mnemonic, desc );

    g_print("format_message() result: %s\n", new_msg_buffer);

    return new_msg_buffer;
}

void display_message(const char *msg) {
    g_print ("display_message() called\n");

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(monitor_text_view));
    if (buffer) {
        g_print("monitor_line_count = %i\n", monitor_line_count);

        if (monitor_line_count > MONITOR_FLUSH_THRESOLD) {
            gtk_text_buffer_set_text(buffer, "", 1);
            monitor_line_count = 0;
        }

        GtkTextIter start, end;
        gtk_text_buffer_get_bounds(buffer, &start, &end);

        // text already in buffer
        char* existing_text = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);

        // concatenate the strings here
        char *new_text = malloc(strlen(existing_text) + strlen(msg) + 2);

        if (!new_text) {
            g_print("display_message(): Unable to allocate memory for new_text\n");
            free(existing_text);
            return;
        }

        strcpy(new_text, existing_text);
        strcat(new_text, msg);
        strcat(new_text, "\n");
                
        gtk_text_buffer_set_text(buffer, new_text, strlen(new_text));

        free(existing_text);
        free(new_text);

        monitor_line_count++;
    }
}

void process_message(int event_index) {
    char* formatted_message = format_message(event_index);

    if (!formatted_message) {
        g_print("cannot format message with event_index %i\n", event_index);
        return;
    }

    save_formatted_message(formatted_message);
    display_message(formatted_message);

    free(formatted_message);
}

void monitor_power_up() {
    g_print("monitor_power_up() called\n");
    int code = rocket_power_up();
    process_message(code);
}

void handle_check_sensors() {
    g_print("handle_check_sensors() called\n");
    int code = rocket_check_sensors();
    process_message(code);
}

void handle_eng_temp_check() {
    g_print("handle_eng_temp() called\n");
    int code = rocket_check_eng_temp();
    process_message(code);
}

void handle_fuel_check() {
    g_print("handle_fuel_check() called\n");
    int code = rocket_check_fuel();
    process_message(code);
}

void handle_perform_system_check() {
    handle_eng_temp_check();
    handle_check_sensors();
    handle_fuel_check();
}

void handle_transmit_all() {
    g_print("-----------ALL MSGS-------------\n");

    typedef char MessageLine[MONITOR_LINE_LEN + 1];

    MessageLine* ptr = (MessageLine*) message_log;
    for (int i = 0; i < message_count; i++, ptr++) {
        g_print("%s\n", (char *)ptr);
    }

    g_print("--------------------------------\n");
}

void print_last_messages() {
    g_print("print_last_messages() called\n");

    long start_at = message_count - 10;
    if (start_at < 0) { start_at = 0; }

    g_print("start_at = %li\n", start_at);
    g_print("------------LAST 10-------------\n");

    // for (int i = start_at; i < message_count; i++) {
    //     g_print("%p ", &message_log[i]);
    //     g_print("%s\n", message_log[i]);
    // }

        for (int i = start_at; i < message_count; i++) {
        g_print("%s\n", (message_log + i * (MONITOR_LINE_LEN + 1)));
    }

    g_print("--------------------------------\n");
}

gboolean timer_task(gpointer data) {
    int random_number = rand() % (sizeof(rocket_events)/sizeof(char*));
    g_print("Timer task ... %i\n", random_number);
    process_message(random_number);
    return TRUE;
}

static void activate (GtkApplication *app, gpointer user_data) {
    GtkWidget *window;
    GtkWidget *grid;
    GtkWidget *button;

    /* create a new window, and set its title */
    window = gtk_application_window_new (app);
    gtk_window_set_title (GTK_WINDOW (window), "MFC");
    gtk_window_set_default_size(GTK_WINDOW(window), 350, 500);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);

    /* Here we construct the container that is going pack our buttons */
    grid = gtk_grid_new ();

    /* Pack the container in the window */
    gtk_window_set_child (GTK_WINDOW (window), grid);

    monitor_text_view = gtk_text_view_new();
    gtk_text_view_set_monospace(GTK_TEXT_VIEW (monitor_text_view), TRUE);
    gtk_text_view_set_bottom_margin(GTK_TEXT_VIEW (monitor_text_view), 15);
    gtk_text_view_set_top_margin(GTK_TEXT_VIEW (monitor_text_view), 15);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW (monitor_text_view), 15);
    gtk_text_view_set_right_margin(GTK_TEXT_VIEW (monitor_text_view), 15);
    gtk_widget_set_size_request(GTK_WIDGET (monitor_text_view), 360, 450);
    gtk_text_view_set_editable(GTK_TEXT_VIEW (monitor_text_view), FALSE);

    /* CSS Loading - Fixed for GTK4 */
    GtkCssProvider *css_provider = gtk_css_provider_new();
    /* Note: gtk_css_provider_load_from_file in GTK4 takes 2 args, no error pointer */
    GFile *css_file = g_file_new_for_path("./styles.css");
    gtk_css_provider_load_from_file(css_provider, css_file);
    g_object_unref(css_file); // Clean up the GFile object

    gtk_style_context_add_provider_for_display(gdk_display_get_default(),
      GTK_STYLE_PROVIDER(css_provider), GTK_STYLE_PROVIDER_PRIORITY_USER);
    g_object_unref(css_provider);

    /* Scrolled Window - Fixed for GTK4 */
    GtkWidget *scrolled_window = gtk_scrolled_window_new(); // No arguments in GTK4
    gtk_widget_set_vexpand(scrolled_window, FALSE);
    gtk_widget_set_hexpand(scrolled_window, FALSE);
    gtk_widget_set_size_request(scrolled_window, 360, 450);
    
    // Fixed Enum types instead of TRUE/FALSE
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled_window), 
                                   GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled_window), monitor_text_view);
  
    gtk_grid_attach (GTK_GRID (grid), scrolled_window, 0, 0, 2, 10);
  
    button = gtk_button_new_with_label ("PRINT LAST 10 MSG");
    g_signal_connect (button, "clicked", G_CALLBACK (print_last_messages), NULL);
    gtk_grid_attach (GTK_GRID (grid), button, 0, 11, 1, 1);

    button = gtk_button_new_with_label ("CHECK SENSORS");
    g_signal_connect (button, "clicked", G_CALLBACK (handle_check_sensors), NULL);
    gtk_grid_attach (GTK_GRID (grid), button, 1, 11, 1, 1);

    button = gtk_button_new_with_label ("PERFORM SYS CHK");
    g_signal_connect (button, "clicked", G_CALLBACK (handle_perform_system_check), NULL);
    gtk_grid_attach (GTK_GRID (grid), button, 0, 12, 2, 1);

    button = gtk_button_new_with_label ("TRANSMIT ALL MSGS");
    g_signal_connect (button, "clicked", G_CALLBACK (handle_transmit_all), NULL);
    gtk_grid_attach (GTK_GRID (grid), button, 0, 13, 2, 1);

    gtk_window_present (GTK_WINDOW (window));

    monitor_power_up();

    g_timeout_add(7000, timer_task, NULL);
}

int main (int argc, char **argv) {
    GtkApplication *app;
    int status;
// changing to dynamic allocation
        message_log = calloc(STORAGE_INCREMENT, MONITOR_LINE_LEN + 1);
    if (!message_log) { 
        g_print("Initial memory allocation failed, quitting\n");
       exit(-1);
    }

    max_storage = STORAGE_INCREMENT;

    app = gtk_application_new ("org.coursera.rocketmon", 0);
    g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);

    status = g_application_run (G_APPLICATION (app), argc, argv);
    g_object_unref (app);
// changing to dynamic allocation

    if (message_log) { 
       g_print("Freeing memory for message log ...\n"); 
       free(message_log);
    }

    return status;
}