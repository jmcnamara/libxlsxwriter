/*
 * An example of creating an Excel Line chart with a secondary axis using the
 * libxlsxwriter library.
 *
 * Copyright 2014-2026, John McNamara, jmcnamara@cpan.org
 *
 */

#include "xlsxwriter.h"

/*
 * Write some data to the worksheet.
 */
void write_worksheet_data(lxw_worksheet *worksheet, lxw_format *bold) {

    int row, col;
    uint8_t data[6][2] = {
        /* Two columns of data. */
        {2, 10},
        {3, 40},
        {4, 50},
        {5, 20},
        {6, 10},
        {7, 50}
    };

    worksheet_write_string(worksheet, CELL("A1"), "Aliens", bold);
    worksheet_write_string(worksheet, CELL("B1"), "Humans", bold);

    for (row = 0; row < 6; row++)
        for (col = 0; col < 2; col++)
            worksheet_write_number(worksheet, row + 1, col, data[row][col], NULL);
}

/*
 * Create a worksheet with a chart that has a secondary Y axis.
 */
int main() {

    lxw_workbook     *workbook  = workbook_new("chart_secondary_axis.xlsx");
    lxw_worksheet    *worksheet = workbook_add_worksheet(workbook, NULL);
    lxw_chart_series *series;

    /* Add a bold format to use to highlight the header cells. */
    lxw_format *bold = workbook_add_format(workbook);
    format_set_bold(bold);

    /* Write some data for the chart. */
    write_worksheet_data(worksheet, bold);

    /* Create a line chart. */
    lxw_chart *chart = workbook_add_chart(workbook, LXW_CHART_LINE);

    /* Add the first series to the chart and plot it on the secondary axis. */
    series = chart_add_series(chart, NULL, "=Sheet1!$A$2:$A$7");
    chart_series_set_name(series, "=Sheet1!$A$1");
    chart_series_set_secondary_axis(series);

    /* Add the second series to the chart, on the default primary axis. */
    series = chart_add_series(chart, NULL, "=Sheet1!$B$2:$B$7");
    chart_series_set_name(series, "=Sheet1!$B$1");

    /* Add a chart title and position the legend. */
    chart_title_set_name(chart, "Survey results");
    chart_legend_set_position(chart, LXW_CHART_LEGEND_RIGHT);

    /* Add the axis names, including the secondary Y axis on the right. */
    chart_axis_set_name(chart->x_axis,  "Days");
    chart_axis_set_name(chart->y_axis,  "Population");
    chart_axis_set_name(chart->y2_axis, "Laser wounds");

    /* Turn off the major gridlines for the primary Y axis. */
    chart_axis_major_gridlines_set_visible(chart->y_axis, LXW_FALSE);

    /* Insert the chart into the worksheet, with an offset. */
    lxw_chart_options options = {.x_offset = 25, .y_offset = 10};
    worksheet_insert_chart_opt(worksheet, CELL("D2"), chart, &options);

    return workbook_close(workbook);
}
