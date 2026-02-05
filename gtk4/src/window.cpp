#include "window.hpp"
#include "decoder.hpp"

#include <gdk/gdk.h>
#include <unistd.h>
#include <cstdlib>

void Window::load_image_from_file(const char *path) {
    std::string result = Decoder::decode_from_file(path);

    gtk_text_buffer_set_text(text_buffer, result.c_str(), -1);

    GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file_at_scale(path, 300, 300, TRUE, nullptr);

    if(pixbuf) {
        GdkTexture *texture = gdk_texture_new_for_pixbuf(pixbuf);

        gtk_image_set_from_paintable(GTK_IMAGE(image_widget), GDK_PAINTABLE(texture));

        gtk_image_set_pixel_size(GTK_IMAGE(image_widget), 300);

        gtk_widget_set_visible(drop_target_widget, FALSE);

        g_object_unref(pixbuf);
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

                int width  = gdk_texture_get_width(texture);
                int height = gdk_texture_get_height(texture);

                GdkPixbuf *pixbuf = gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, width, height);

                gdk_texture_download(texture, gdk_pixbuf_get_pixels(pixbuf), gdk_pixbuf_get_rowstride(pixbuf));

                GError *save_error = nullptr;

                gdk_pixbuf_save(pixbuf, temp_path, "png", &save_error, nullptr);

                if(!save_error) {
                    window->load_image_from_file(temp_path);
                }

                g_object_unref(pixbuf);

                unlink(temp_path);
            }

            g_object_unref(texture);
        }

        if(error) {
            g_error_free(error);
        }
    }, this);
}

void Window::on_paste_button_clicked(GtkButton *button, gpointer user_data) {
    Window *window = static_cast<Window*>(user_data);

    window->process_clipboard_image();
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
    }

    return TRUE;
}

Window::Window(GtkApplication *app) {
    window = gtk_application_window_new(app);

    gtk_window_set_title(GTK_WINDOW(window), "QR Scanner");
    gtk_window_set_default_size(GTK_WINDOW(window), 320, 480);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);
    gtk_window_set_icon_name(GTK_WINDOW(window), "qrdecode");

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

    image_widget = gtk_image_new();

    gtk_widget_set_hexpand(image_widget, TRUE);
    gtk_widget_set_vexpand(image_widget, TRUE);

    gtk_widget_set_size_request(image_widget, 300, 300);

    gtk_overlay_set_child(GTK_OVERLAY(overlay), image_widget);

    drop_target_widget = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    gtk_widget_set_halign(drop_target_widget, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(drop_target_widget, GTK_ALIGN_CENTER);
    
    GtkWidget *label = gtk_label_new("Drag and drop an image file here");
    GtkWidget *paste_button = gtk_button_new_with_label("Paste from Clipboard (Ctrl+V)");

    gtk_box_append(GTK_BOX(drop_target_widget), label);

    gtk_widget_set_margin_top(paste_button, 10);

    g_signal_connect(paste_button, "clicked", G_CALLBACK(on_paste_button_clicked), this);

    gtk_box_append(GTK_BOX(drop_target_widget), paste_button);

    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), drop_target_widget);

    GtkDropTarget *drop_target = gtk_drop_target_new(GDK_TYPE_FILE_LIST, GDK_ACTION_COPY);

    g_signal_connect(drop_target, "drop", G_CALLBACK(on_drop), this);

    gtk_widget_add_controller(drop_frame, GTK_EVENT_CONTROLLER(drop_target));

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

    text_view = gtk_text_view_new();

    gtk_text_view_set_editable(GTK_TEXT_VIEW(text_view), FALSE);

    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(text_view), GTK_WRAP_WORD_CHAR);

    gtk_text_view_set_top_margin(GTK_TEXT_VIEW(text_view), 8);
    gtk_text_view_set_right_margin(GTK_TEXT_VIEW(text_view), 8);
    gtk_text_view_set_bottom_margin(GTK_TEXT_VIEW(text_view), 8);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(text_view), 8);

    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), text_view);

    text_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));

    gtk_text_buffer_set_text(text_buffer, "No QR code scanned yet", -1);
}

void Window::show() {
    gtk_widget_set_visible(window, TRUE);
}
