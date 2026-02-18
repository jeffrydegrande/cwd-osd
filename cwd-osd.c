#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <stdlib.h>

/* 90s Sony Trinitron OSD: green on black, no bullshit */
static const char *CSS =
    "window {"
    "  background-color: transparent;"
    "}"
    ".osd-box {"
    "  background-color: transparent;"
    "  border-radius: 0;"
    "  padding: 24px 48px;"
    "}"
    ".osd-label {"
    "  color: #33ff33;"
    "  font-family: 'Terminus', 'Terminus (TTF)', 'Liberation Mono', monospace;"
    "  font-size: 64px;"
    "  font-weight: bold;"
    "  letter-spacing: 4px;"
    "}";

static const char *display_text;

static gboolean on_timeout(gpointer data) {
    gtk_window_close(GTK_WINDOW(data));
    return G_SOURCE_REMOVE;
}

static void on_click(GtkGestureClick *gesture, int n_press, double x, double y,
                     gpointer data) {
    (void)gesture;
    (void)n_press;
    (void)x;
    (void)y;
    gtk_window_close(GTK_WINDOW(data));
}

static void activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;

    /* CSS */
    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_string(css, CSS);
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(), GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    /* Window */
    GtkWindow *win = GTK_WINDOW(gtk_application_window_new(app));
    gtk_window_set_decorated(win, FALSE);

    /* Layer shell */
    gtk_layer_init_for_window(win);
    gtk_layer_set_layer(win, GTK_LAYER_SHELL_LAYER_OVERLAY);
    gtk_layer_set_namespace(win, "cwd-osd");
    gtk_layer_set_anchor(win, GTK_LAYER_SHELL_EDGE_BOTTOM, TRUE);
    gtk_layer_set_anchor(win, GTK_LAYER_SHELL_EDGE_RIGHT, TRUE);
    gtk_layer_set_margin(win, GTK_LAYER_SHELL_EDGE_BOTTOM, 16);
    gtk_layer_set_margin(win, GTK_LAYER_SHELL_EDGE_RIGHT, 16);
    gtk_layer_set_exclusive_zone(win, -1);
    gtk_layer_set_keyboard_mode(win, GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);

    /* OSD box with label */
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_add_css_class(box, "osd-box");

    GtkWidget *label = gtk_label_new(display_text);
    gtk_widget_add_css_class(label, "osd-label");
    gtk_box_append(GTK_BOX(box), label);

    gtk_window_set_child(win, box);

    /* Click to dismiss */
    GtkGesture *click = gtk_gesture_click_new();
    g_signal_connect(click, "pressed", G_CALLBACK(on_click), win);
    gtk_widget_add_controller(GTK_WIDGET(win), GTK_EVENT_CONTROLLER(click));

    /* Auto-dismiss after 2.5s */
    g_timeout_add(2500, on_timeout, win);

    gtk_window_present(win);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        g_printerr("Usage: cwd-osd \"text to display\"\n");
        return EXIT_FAILURE;
    }

    display_text = argv[1];

    GtkApplication *app = gtk_application_new(NULL, G_APPLICATION_NON_UNIQUE);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    int status = g_application_run(G_APPLICATION(app), 1, argv);
    g_object_unref(app);
    return status;
}
