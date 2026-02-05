#pragma once

#include <gtk/gtk.h>

class Window {
private:
    GtkWidget     *window;
    GtkWidget     *drop_target_widget;
    GtkWidget     *image_widget;
    GtkWidget     *text_view;
    GtkTextBuffer *text_buffer;
    GSimpleAction *clear_action;

    static gboolean on_drop(
              GtkDropTarget *target,
        const GValue        *value,
              double         x,
              double         y,
              gpointer       user_data
    );

    static gboolean on_key_pressed(
        GtkEventControllerKey *controller,
        guint                  keyval,
        guint                  keycode,
        GdkModifierType        state,
        gpointer               user_data
    );

    static void on_paste_button_clicked(GtkButton *button, gpointer user_data);

    static void on_context_menu_paste(GSimpleAction *action, GVariant *parameter, gpointer user_data);

    static void on_context_menu_clear(GSimpleAction *action, GVariant *parameter, gpointer user_data);

    static void show_context_menu(GtkGestureClick *gesture, int n_press, double x, double y, gpointer user_data);

    void load_image_from_file(const char *path);

    void process_clipboard_image();

    void clear_image();

public:
    Window(GtkApplication *app);

    void show();
};
