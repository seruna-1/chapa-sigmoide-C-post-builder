#include <cairo.h>
#include <cairo-svg.h>
#include <pango/pangocairo.h>
#include <stdio.h>

#define CPB_BORDER_THICKNESS 8

void
cpb_pango_layout_get_size_in_cairo_unit
(
	PangoLayout *layout,
	double *cairo_width,
	double *cairo_height
)
{
	int text_width_pango_units, text_height_pango_units;
	pango_layout_get_size(layout, &text_width_pango_units, &text_height_pango_units);
	*cairo_width = (double)text_width_pango_units / PANGO_SCALE;
	*cairo_height = (double)text_height_pango_units / PANGO_SCALE;
}

void
draw_canva
(
	cairo_t *cairo_context
)
{
	double width = 1000.0;
	double height = 1000.0;
	// Outer
	cairo_set_source_rgb(cairo_context, 0.0, 0.6, 0.0);
	cairo_rectangle(cairo_context, 0, 0, width, height);
	cairo_fill(cairo_context);
	// Inner
	cairo_set_source_rgb(cairo_context, 0.0, 0.0, 0.2);
	cairo_rectangle(
		cairo_context,
		CPB_BORDER_THICKNESS,
		CPB_BORDER_THICKNESS,
		(width - 2*CPB_BORDER_THICKNESS),
		(height - 2*CPB_BORDER_THICKNESS)
	);
	cairo_fill(cairo_context);

	return;
}

void
draw_logo
(
	cairo_t *cairo_context
)
{
	double shield_width, shield_height, shield_x, shield_y;
	cairo_pattern_t *text_pattern; // Draws before shield, but on top of it
	double text_width, text_height, text_x, text_y;
	PangoLayout *layout;

	cairo_push_group(cairo_context); // Text

	cairo_set_source_rgb(cairo_context, 0.0, 0.6, 0.0);
	layout = pango_cairo_create_layout(cairo_context);
	pango_layout_set_text(layout, "C ∫ Σ", -1);
	PangoFontDescription *pango_description = pango_font_description_from_string("Iosevka Bold 48");
	pango_layout_set_font_description(layout, pango_description);
	pango_font_description_free(pango_description);

	cpb_pango_layout_get_size_in_cairo_unit(layout, &text_width, &text_height);
	text_x = (1000.0 - text_width) - 60;
	text_y = 60.0 ;

	cairo_move_to(cairo_context, text_x, text_y);
	pango_cairo_show_layout(cairo_context, layout);

	text_pattern = cairo_pop_group(cairo_context); // Store text

	// Shield

	shield_width = text_width + 60;
	shield_height = text_height + 60;
	shield_x = text_x - 30;
	shield_y = text_y - 30;

	// Outer
	cairo_set_source_rgb(cairo_context, 0.0, 0.6, 0.0);
	cairo_rectangle(cairo_context, shield_x, shield_y, shield_width, shield_height);
	cairo_fill(cairo_context);

	// Inner
	cairo_set_source_rgb(cairo_context, 0.0, 0.0, 0.2);
	cairo_rectangle(
		cairo_context,
		(shield_x + CPB_BORDER_THICKNESS),
		(shield_y + CPB_BORDER_THICKNESS),
		(shield_width - 2*CPB_BORDER_THICKNESS),
		(shield_height - 2*CPB_BORDER_THICKNESS)
	);
	cairo_fill(cairo_context);

	// Draw stored text
	cairo_set_source(cairo_context, text_pattern);
	cairo_paint(cairo_context);
	cairo_pattern_destroy(text_pattern);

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

	draw_canva(cairo_context);
	draw_logo(cairo_context);

    cairo_destroy(cairo_context);
    cairo_surface_destroy(surface);

    printf("✅ SVG file '%s' cairo_contexteated successfully with a green rectangle.\n", filename);

    return 0;
}