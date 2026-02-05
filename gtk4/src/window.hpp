#pragma once

#include <gtk/gtk.h>

class Window {
private:
    GtkWidget     *window;
    GtkWidget     *drop_target_widget;
    GtkWidget     *image_widget;
    GtkWidget     *text_view;
    GtkTextBuffer *text_buffer;

    static gboolean on_drop(
              GtkDropTarget *target,
        const GValue        *value,
              double         x,
              double         y,
              gpointer       user_data
    );

public:
    Window(GtkApplication *app);

    void show();
};
