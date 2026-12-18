#include <gtk/gtk.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define NOTA_MINIMA 1.0
#define NOTA_MAXIMA 10.0
#define NOTA_APROBACION 6.0

typedef struct {
    GtkWidget *entradas[3];
    GtkWidget *resultado;
} DatosAplicacion;

static void aplicar_estilos(void)
{
    static const gchar css[] =
        "window { background-color: #f3f6fb; }"
        ".contenedor { padding: 28px; }"
        ".titulo { color: #17243b; font-size: 25px; font-weight: 700; }"
        ".subtitulo { color: #64748b; font-size: 13px; }"
        ".etiqueta-nota { color: #34445e; font-size: 14px; font-weight: 600; }"
        ".tarjeta { background-color: #ffffff; border: 1px solid #e1e8f0;"
        " border-radius: 12px; padding: 16px; }"
        ".resultado { background-color: #eaf0f8; border-radius: 12px;"
        " padding: 18px; color: #334155; font-size: 15px; }"
        ".aprobado { background-color: #e5f7ed; color: #17653a; }"
        ".reprobado { background-color: #fff0ed; color: #a63c2b; }"
        ".error { color: #b42318; font-size: 13px; }"
        "entry { min-height: 38px; border-radius: 8px; border: 1px solid #cbd5e1;"
        " padding: 0 10px; font-size: 15px; }"
        "entry:focus { border-color: #4f74e8; }"
        "button { min-height: 40px; border-radius: 8px; padding: 0 16px;"
        " font-weight: 600; }"
        "button.accion { background-color: #3157d5; color: #ffffff; }"
        "button.accion:hover { background-color: #2548bd; }";

    GtkCssProvider *proveedor = gtk_css_provider_new();
    GError *error = NULL;

    if (!gtk_css_provider_load_from_data(proveedor, css, -1, &error)) {
        g_warning("No se pudieron cargar los estilos: %s", error->message);
        g_clear_error(&error);
    }

    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(proveedor),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(proveedor);
}

static gboolean leer_nota(GtkWidget *entrada, gdouble *nota)
{
    const gchar *texto = gtk_entry_get_text(GTK_ENTRY(entrada));
    gchar *normalizado = g_strdup(texto);
    gchar *cursor;
    gchar *fin;
    gdouble valor;

    g_strstrip(normalizado);
    for (cursor = normalizado; *cursor != '\0'; cursor++) {
        if (*cursor == ',') {
            *cursor = '.';
        }
    }

    valor = g_ascii_strtod(normalizado, &fin);
    while (g_ascii_isspace(*fin)) {
        fin++;
    }

    if (normalizado[0] == '\0' || fin == normalizado || *fin != '\0' ||
        !isfinite(valor) ||
        valor < NOTA_MINIMA || valor > NOTA_MAXIMA) {
        g_free(normalizado);
        return FALSE;
    }

    *nota = valor;
    g_free(normalizado);
    return TRUE;
}

static void calcular_promedio(GtkButton *boton, gpointer datos)
{
    DatosAplicacion *app = datos;
    gdouble notas[3];
    gdouble promedio;
    gchar mensaje[160];
    GtkStyleContext *estilo;
    guint i;

    (void)boton;
    for (i = 0; i < 3; i++) {
        if (!leer_nota(app->entradas[i], &notas[i])) {
            gtk_label_set_text(GTK_LABEL(app->resultado),
                               "Revisa las notas: cada valor debe estar entre 1 y 10.");
            estilo = gtk_widget_get_style_context(app->resultado);
            gtk_style_context_remove_class(estilo, "aprobado");
            gtk_style_context_add_class(estilo, "reprobado");
            return;
        }
    }

    promedio = notas[0] * 0.25 + notas[1] * 0.35 + notas[2] * 0.40;
    if (promedio >= NOTA_APROBACION) {
        g_snprintf(mensaje, sizeof mensaje,
                   "¡Aprobaste! Tu promedio es %.2f sobre 10.", promedio);
    } else {
        g_snprintf(mensaje, sizeof mensaje,
                   "No aprobaste. Tu promedio es %.2f sobre 10.", promedio);
    }

    gtk_label_set_text(GTK_LABEL(app->resultado), mensaje);
    estilo = gtk_widget_get_style_context(app->resultado);
    gtk_style_context_remove_class(estilo, "reprobado");
    gtk_style_context_add_class(estilo,
                                promedio >= NOTA_APROBACION ? "aprobado" : "reprobado");
}

static void limpiar_formulario(GtkButton *boton, gpointer datos)
{
    DatosAplicacion *app = datos;
    GtkStyleContext *estilo;
    guint i;

    (void)boton;
    for (i = 0; i < 3; i++) {
        gtk_entry_set_text(GTK_ENTRY(app->entradas[i]), "");
    }

    gtk_label_set_text(GTK_LABEL(app->resultado),
                       "Ingresa tus tres notas para consultar el resultado.");
    estilo = gtk_widget_get_style_context(app->resultado);
    gtk_style_context_remove_class(estilo, "aprobado");
    gtk_style_context_remove_class(estilo, "reprobado");
    gtk_widget_grab_focus(app->entradas[0]);
}

static GtkWidget *crear_tarjeta_nota(const gchar *titulo,
                                     const gchar *ponderacion,
                                     GtkWidget **entrada)
{
    GtkWidget *tarjeta = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    GtkWidget *etiqueta = gtk_label_new(titulo);
    GtkWidget *detalle = gtk_label_new(ponderacion);

    gtk_widget_set_halign(etiqueta, GTK_ALIGN_START);
    gtk_widget_set_halign(detalle, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(etiqueta), "etiqueta-nota");
    gtk_style_context_add_class(gtk_widget_get_style_context(tarjeta), "tarjeta");
    gtk_style_context_add_class(gtk_widget_get_style_context(detalle), "subtitulo");

    *entrada = gtk_entry_new();
    gtk_entry_set_input_purpose(GTK_ENTRY(*entrada), GTK_INPUT_PURPOSE_NUMBER);
    gtk_entry_set_placeholder_text(GTK_ENTRY(*entrada), "1 a 10");
    gtk_entry_set_max_length(GTK_ENTRY(*entrada), 8);
    gtk_entry_set_activates_default(GTK_ENTRY(*entrada), TRUE);

    gtk_box_pack_start(GTK_BOX(tarjeta), etiqueta, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(tarjeta), detalle, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(tarjeta), *entrada, FALSE, FALSE, 4);
    return tarjeta;
}

static void activar(GtkApplication *aplicacion, gpointer usuario_datos)
{
    DatosAplicacion *datos = usuario_datos;
    GtkWidget *ventana = gtk_application_window_new(aplicacion);
    GtkWidget *contenedor = gtk_box_new(GTK_ORIENTATION_VERTICAL, 18);
    GtkWidget *encabezado = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    GtkWidget *titulo = gtk_label_new("Calculadora de notas");
    GtkWidget *subtitulo = gtk_label_new(
        "Promedio ponderado · apruebas con 6.00 o más.");
    GtkWidget *rejilla = gtk_grid_new();
    GtkWidget *botonera = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *calcular = gtk_button_new_with_label("Calcular promedio");
    GtkWidget *limpiar = gtk_button_new_with_label("Limpiar");
    GtkWidget *resultado = gtk_label_new(
        "Ingresa tus tres notas para consultar el resultado.");
    const gchar *titulos[] = {"Nota 1", "Nota 2", "Nota 3"};
    const gchar *ponderaciones[] = {"Pondera 25 %", "Pondera 35 %", "Pondera 40 %"};
    guint i;

    (void)usuario_datos;
    aplicar_estilos();
    gtk_window_set_title(GTK_WINDOW(ventana), "Calculadora de notas");
    gtk_window_set_default_size(GTK_WINDOW(ventana), 520, 440);
    gtk_window_set_resizable(GTK_WINDOW(ventana), FALSE);

    gtk_container_set_border_width(GTK_CONTAINER(contenedor), 28);
    gtk_style_context_add_class(gtk_widget_get_style_context(contenedor), "contenedor");
    gtk_style_context_add_class(gtk_widget_get_style_context(titulo), "titulo");
    gtk_style_context_add_class(gtk_widget_get_style_context(subtitulo), "subtitulo");
    gtk_widget_set_halign(titulo, GTK_ALIGN_START);
    gtk_widget_set_halign(subtitulo, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(encabezado), titulo, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(encabezado), subtitulo, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(contenedor), encabezado, FALSE, FALSE, 4);

    gtk_grid_set_column_spacing(GTK_GRID(rejilla), 12);
    gtk_grid_set_row_spacing(GTK_GRID(rejilla), 12);
    for (i = 0; i < 3; i++) {
        GtkWidget *tarjeta = crear_tarjeta_nota(titulos[i], ponderaciones[i],
                                                &datos->entradas[i]);
        gtk_grid_attach(GTK_GRID(rejilla), tarjeta, (gint)i, 0, 1, 1);
    }
    gtk_box_pack_start(GTK_BOX(contenedor), rejilla, FALSE, FALSE, 0);

    gtk_style_context_add_class(gtk_widget_get_style_context(calcular), "accion");
    gtk_style_context_add_class(gtk_widget_get_style_context(resultado), "resultado");
    gtk_label_set_line_wrap(GTK_LABEL(resultado), TRUE);
    gtk_label_set_xalign(GTK_LABEL(resultado), 0.0f);
    gtk_widget_set_halign(resultado, GTK_ALIGN_FILL);
    gtk_box_pack_start(GTK_BOX(botonera), calcular, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(botonera), limpiar, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(contenedor), botonera, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(contenedor), resultado, FALSE, FALSE, 0);

    datos->resultado = resultado;
    gtk_container_add(GTK_CONTAINER(ventana), contenedor);
    gtk_window_set_default(GTK_WINDOW(ventana), calcular);
    g_signal_connect(calcular, "clicked", G_CALLBACK(calcular_promedio), datos);
    g_signal_connect(limpiar, "clicked", G_CALLBACK(limpiar_formulario), datos);

    gtk_widget_show_all(ventana);
    gtk_widget_grab_focus(datos->entradas[0]);
}

int main(int argc, char **argv)
{
    DatosAplicacion datos = {{NULL, NULL, NULL}, NULL};
    GtkApplication *aplicacion;
    int estado;

    aplicacion = gtk_application_new("org.ejercicio.calculadoranotas",
                                     G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(aplicacion, "activate", G_CALLBACK(activar), &datos);
    estado = g_application_run(G_APPLICATION(aplicacion), argc, argv);
    g_object_unref(aplicacion);
    return estado;
}
