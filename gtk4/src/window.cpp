#include "window.hpp"
#include "decoder.hpp"

#include <gdk/gdk.h>
#include <unistd.h>
#include <cstdlib>

gboolean Window::on_drop(
          GtkDropTarget *target,
    const GValue        *value,
          double         x,
          double         y,
          gpointer       user_data
) {
    Window *window = static_cast<Window*>(user_data);

    if(G_VALUE_HOLDS(value, GDK_TYPE_FILE_LIST)) {
        GSList *file_list = static_cast<GSList*>(g_value_get_boxed(value));

        if(file_list) {
            GFile *file = static_cast<GFile*>(file_list->data);

            char *path = g_file_get_path(file);

            if(path) {
                window->load_image_from_file(path);

                g_free(path);
            }
        }
    } else if(G_VALUE_HOLDS(value, G_TYPE_STRING)) {
        const char *uri = g_value_get_string(value);

        if(uri) {
            if(g_str_has_prefix(uri, "file://")) {
                GFile *file = g_file_new_for_uri(uri);

                char *path = g_file_get_path(file);

                if(path) {
                    window->load_image_from_file(path);

                    g_free(path);
                }

                g_object_unref(file);
            } else if(g_str_has_prefix(uri, "http://") || g_str_has_prefix(uri, "https://")) {
                GFile *remote_file = g_file_new_for_uri(uri);

                char temp_path[] = "/tmp/qrdecode_download_XXXXXX.png";

                int fd = mkstemps(temp_path, 4);

                if(fd != -1) {
                    close(fd);

                    GFile  *local_file = g_file_new_for_path(temp_path);
                    GError *error      = nullptr;

                    if(g_file_copy(remote_file, local_file, G_FILE_COPY_OVERWRITE, nullptr, nullptr, nullptr, &error)) {
                        window->load_image_from_file(temp_path);
                    } else {
                        if(error)
                            g_error_free(error);
                    }

                    unlink(temp_path);

                    g_object_unref(local_file);
                }

                g_object_unref(remote_file);
            } else if(g_file_test(uri, G_FILE_TEST_EXISTS)) {
                window->load_image_from_file(uri);
            }
        }
    }

    return TRUE;
}

gboolean Window::on_key_pressed(
    GtkEventControllerKey *controller,
    guint                  keyval,
    guint                  keycode,
    GdkModifierType        state,
    gpointer               user_data
) {
    Window *window = static_cast<Window*>(user_data);

    if((state & GDK_CONTROL_MASK) && (keyval == GDK_KEY_v || keyval == GDK_KEY_V)) {
        window->process_clipboard_image();

        return TRUE;
    }

    return FALSE;
}

void Window::on_paste_button_clicked(GtkButton *button, gpointer user_data) {
    Window *window = static_cast<Window*>(user_data);

    window->process_clipboard_image();
}

void Window::on_context_menu_paste(GSimpleAction *action, GVariant *parameter, gpointer user_data) {
    Window *window = static_cast<Window*>(user_data);

    window->process_clipboard_image();
}

void Window::on_context_menu_clear(GSimpleAction *action, GVariant *parameter, gpointer user_data) {
    Window *window = static_cast<Window*>(user_data);

    window->clear_image();
}

void Window::show_context_menu(GtkGestureClick *gesture, int n_press, double x, double y, gpointer user_data) {
    Window *window = static_cast<Window*>(user_data);

    if(gtk_gesture_single_get_current_button(GTK_GESTURE_SINGLE(gesture)) != 3)
        return;

    GMenu     *menu       = g_menu_new();
    GMenuItem *paste_item = g_menu_item_new("Paste", "win.paste");
    GMenuItem *clear_item = g_menu_item_new("Clear", "win.clear");
    GtkWidget *popover    = gtk_popover_menu_new_from_model(G_MENU_MODEL(menu));

    g_menu_item_set_attribute(paste_item, "accel", "s", "<Ctrl>v");

    g_menu_append_item(menu, paste_item);
    g_menu_append_item(menu, clear_item);

    g_object_unref(paste_item);
    g_object_unref(clear_item);

    gtk_popover_set_has_arrow(GTK_POPOVER(popover), FALSE);
    gtk_popover_set_autohide(GTK_POPOVER(popover), TRUE);

    gtk_widget_set_parent(popover, GTK_WIDGET(gtk_event_controller_get_widget(GTK_EVENT_CONTROLLER(gesture))));

    GdkRectangle rect = {
        (int)x,
        (int)y,
        1,
        1
    };

    gtk_popover_set_pointing_to(GTK_POPOVER(popover), &rect);
    gtk_popover_popup(GTK_POPOVER(popover));

    g_object_unref(menu);
}

void Window::load_image_from_file(const char *path) {
    std::string result = Decoder::decode_from_file(path);

    gtk_text_buffer_set_text(text_buffer, result.c_str(), -1);

    GError     *error   = nullptr;
    GdkTexture *texture = gdk_texture_new_from_file(g_file_new_for_path(path), &error);

    if(texture) {
        gtk_image_set_from_paintable(GTK_IMAGE(image_widget), GDK_PAINTABLE(texture));

        gtk_image_set_pixel_size(GTK_IMAGE(image_widget), 300);

        gtk_widget_set_visible(drop_target_widget, FALSE);
        
        g_simple_action_set_enabled(clear_action, TRUE);

        g_object_unref(texture);
    }
}

void Window::process_clipboard_image() {
    GdkClipboard *clipboard = gdk_display_get_clipboard(gdk_display_get_default());

    gdk_clipboard_read_texture_async(clipboard, nullptr, [](GObject *source, GAsyncResult *result, gpointer user_data) {
        Window     *window  = static_cast<Window*>(user_data);
        GError     *error   = nullptr;
        GdkTexture *texture = gdk_clipboard_read_texture_finish(GDK_CLIPBOARD(source), result, &error);

        if(texture) {
            char temp_path[] = "/tmp/qrdecode_clipboard_XXXXXX.png";

            int fd = mkstemps(temp_path, 4);

            if(fd != -1) {
                close(fd);

                if(gdk_texture_save_to_png(texture, temp_path))
                    window->load_image_from_file(temp_path);

                unlink(temp_path);
            }

            g_object_unref(texture);
        }

        if(error)
            g_error_free(error);
    }, this);
}

void Window::clear_image() {
    gtk_image_clear(GTK_IMAGE(image_widget));
    
    gtk_text_buffer_set_text(text_buffer, "No QR code scanned yet", -1);
    
    gtk_widget_set_visible(drop_target_widget, TRUE);

    g_simple_action_set_enabled(clear_action, FALSE);
}

Window::Window(GtkApplication *app) {
    /* non-local */ window = gtk_application_window_new(app);

    gtk_window_set_title(GTK_WINDOW(window), "QR Scanner");
    gtk_window_set_default_size(GTK_WINDOW(window), 320, 480);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);
    gtk_window_set_icon_name(GTK_WINDOW(window), "qrdecode");
    
    GSimpleAction   *paste_action = g_simple_action_new("paste", nullptr);
    /* non-local */  clear_action = g_simple_action_new("clear", nullptr);

    g_signal_connect(paste_action, "activate", G_CALLBACK(on_context_menu_paste), this);
    g_signal_connect(clear_action, "activate", G_CALLBACK(on_context_menu_clear), this);

    g_action_map_add_action(G_ACTION_MAP(window), G_ACTION(paste_action));
    g_action_map_add_action(G_ACTION_MAP(window), G_ACTION(clear_action));
    
    g_simple_action_set_enabled(clear_action, FALSE);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);

    gtk_widget_set_margin_top(vbox, 10);
    gtk_widget_set_margin_end(vbox, 10);
    gtk_widget_set_margin_bottom(vbox, 10);
    gtk_widget_set_margin_start(vbox, 10);

    gtk_window_set_child(GTK_WINDOW(window), vbox);

    GtkWidget *drop_frame = gtk_frame_new(nullptr);

    gtk_widget_set_size_request(drop_frame, 300, 300);

    gtk_box_append(GTK_BOX(vbox), drop_frame);

    GtkWidget *overlay = gtk_overlay_new();

    gtk_frame_set_child(GTK_FRAME(drop_frame), overlay);

    /* non-local */ image_widget = gtk_image_new();

    gtk_widget_set_hexpand(image_widget, TRUE);
    gtk_widget_set_vexpand(image_widget, TRUE);

    gtk_widget_set_size_request(image_widget, 300, 300);

    gtk_overlay_set_child(GTK_OVERLAY(overlay), image_widget);

    /* non-local */ drop_target_widget = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    gtk_widget_set_halign(drop_target_widget, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(drop_target_widget, GTK_ALIGN_CENTER);
    
    GtkWidget *label        = gtk_label_new("Drag and drop an image file here");
    GtkWidget *paste_button = gtk_button_new_with_label("Paste from Clipboard (Ctrl+V)");

    gtk_box_append(GTK_BOX(drop_target_widget), label);

    gtk_widget_set_margin_top(paste_button, 10);

    g_signal_connect(paste_button, "clicked", G_CALLBACK(on_paste_button_clicked), this);

    gtk_box_append(GTK_BOX(drop_target_widget), paste_button);

    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), drop_target_widget);

    GType types[] = {
        GDK_TYPE_FILE_LIST,
        G_TYPE_STRING
    };

    GtkDropTarget *drop_target = gtk_drop_target_new(G_TYPE_INVALID, GDK_ACTION_COPY);

    gtk_drop_target_set_gtypes(drop_target, types, 2);

    gtk_drop_target_set_preload(drop_target, TRUE);

    g_signal_connect(drop_target, "drop", G_CALLBACK(on_drop), this);

    gtk_widget_add_controller(drop_frame, GTK_EVENT_CONTROLLER(drop_target));

    GtkGesture *right_click = gtk_gesture_click_new();

    gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(right_click), 3);

    g_signal_connect(right_click, "released", G_CALLBACK(show_context_menu), this);

    gtk_widget_add_controller(overlay, GTK_EVENT_CONTROLLER(right_click));

    GtkEventController *key_controller = gtk_event_controller_key_new();

    gtk_event_controller_set_propagation_phase(key_controller, GTK_PHASE_CAPTURE);

    g_signal_connect(key_controller, "key-pressed", G_CALLBACK(on_key_pressed), this);

    gtk_widget_add_controller(window, key_controller);

    GtkWidget *result_frame = gtk_frame_new(nullptr);

    gtk_widget_set_vexpand(result_frame, TRUE);

    gtk_box_append(GTK_BOX(vbox), result_frame);

    GtkWidget *scrolled = gtk_scrolled_window_new();

    gtk_widget_set_size_request(scrolled, 300, 150);

    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

    gtk_frame_set_child(GTK_FRAME(result_frame), scrolled);

    /* non-local */ text_view = gtk_text_view_new();

    gtk_text_view_set_editable(GTK_TEXT_VIEW(text_view), FALSE);

    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(text_view), GTK_WRAP_WORD_CHAR);

    gtk_text_view_set_top_margin(GTK_TEXT_VIEW(text_view), 8);
    gtk_text_view_set_right_margin(GTK_TEXT_VIEW(text_view), 8);
    gtk_text_view_set_bottom_margin(GTK_TEXT_VIEW(text_view), 8);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(text_view), 8);

    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), text_view);

    /* non-local */ text_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));

    gtk_text_buffer_set_text(text_buffer, "No QR code scanned yet", -1);
}

void Window::show() {
    gtk_widget_set_visible(window, TRUE);
}
