#include "window.hpp"

#include <gtk/gtk.h>

static void activate(GtkApplication *app, gpointer user_data) {
    Window *scanner = new Window(app);

    scanner->show();
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("io.cytodev.qrdecode.gtk", G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(app, "activate", G_CALLBACK(activate), nullptr);

    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return status;
}
