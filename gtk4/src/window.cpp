#include "window.hpp"
#include "decoder.hpp"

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
                std::string result = Decoder::decode_from_file(path);

                gtk_text_buffer_set_text(window->text_buffer, result.c_str(), -1);
                
                GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file_at_scale(path, 300, 300, TRUE, nullptr);

                if(pixbuf) {
                    GdkTexture *texture = gdk_texture_new_for_pixbuf(pixbuf);

                    gtk_image_set_from_paintable(GTK_IMAGE(window->image_widget), GDK_PAINTABLE(texture));
                    gtk_image_set_pixel_size(GTK_IMAGE(window->image_widget), 300);
                    
                    gtk_widget_set_visible(window->drop_target_widget, FALSE);
                    
                    g_object_unref(pixbuf);
                    g_object_unref(texture);
                }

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

    drop_target_widget = gtk_label_new("Drag and drop an image file here");

    gtk_widget_set_halign(drop_target_widget, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(drop_target_widget, GTK_ALIGN_CENTER);

    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), drop_target_widget);

    GtkDropTarget *drop_target = gtk_drop_target_new(GDK_TYPE_FILE_LIST, GDK_ACTION_COPY);

    g_signal_connect(drop_target, "drop", G_CALLBACK(on_drop), this);

    gtk_widget_add_controller(drop_frame, GTK_EVENT_CONTROLLER(drop_target));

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
