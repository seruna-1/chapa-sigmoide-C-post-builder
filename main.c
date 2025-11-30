#include <cairo.h>
#include <cairo-svg.h>
#include <stdio.h>

void
draw_box
(
	cairo_t *cairo_context,
	double x,
	double y
)
{
	double width = 900.0;
	double height = 500.0;
	// Outer
	cairo_set_source_rgb(cairo_context, 0.0, 0.6, 0.0);
	cairo_rectangle(cairo_context, x, y, width, height);
	cairo_fill(cairo_context);
	// Inner
	cairo_set_source_rgb(cairo_context, 0.0, 0.0, 0.2);
	cairo_rectangle(cairo_context, x+15, y+15, width-30, height-30);
	cairo_fill(cairo_context);
	return;
}

int
main
(
	int argc,
	char *argv[]
)
{
    cairo_surface_t *surface;
    cairo_t *cairo_context;
    const char *filename = "banner.svg";
    double width = 1000.0;
    double height = 1000.0;

    surface = cairo_svg_surface_create(filename, width, height);

    if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS) {
        fprintf(
			stderr, "Error cairo_contexteating cairo SVG surface: %s\n",
			cairo_status_to_string(cairo_surface_status(surface))
		);
        return 1;
    }

    cairo_context = cairo_create(surface);

    if (cairo_status(cairo_context) != CAIRO_STATUS_SUCCESS) {
        fprintf(
			stderr, "Error cairo_contexteating cairo context: %s\n", 
            cairo_status_to_string(cairo_status(cairo_context))
		);
        cairo_surface_destroy(surface);
        return 1;
    }

	draw_box(cairo_context, 0, 0);

    cairo_destroy(cairo_context);
    cairo_surface_destroy(surface);

    printf("✅ SVG file '%s' cairo_contexteated successfully with a green rectangle.\n", filename);

    return 0;
}