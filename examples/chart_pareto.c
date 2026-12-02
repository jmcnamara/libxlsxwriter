/*
 * An example of creating an Excel Pareto chart, from a combined Column and
 * Line chart, using the libxlsxwriter library.
 *
 * Copyright 2014-2026, John McNamara, jmcnamara@cpan.org
 *
 */

#include "xlsxwriter.h"

int main() {

    lxw_workbook     *workbook  = workbook_new("chart_pareto.xlsx");
    lxw_worksheet    *worksheet = workbook_add_worksheet(workbook, NULL);
    lxw_chart        *column_chart;
    lxw_chart        *line_chart;
    lxw_chart_series *series;
    int               row;

    /* Data for the chart. */
    char  *reasons[]  = {"Traffic", "Child care", "Public Transport",
                         "Weather", "Overslept",  "Emergency"};
    double numbers[]  = {60, 40, 20, 15, 10, 5};
    double percents[] = {0.44, 0.667, 0.8, 0.9, 0.967, 1};

    /* Add some formats for the data. */
    lxw_format *bold = workbook_add_format(workbook);
    format_set_bold(bold);

    lxw_format *percent_format = workbook_add_format(workbook);
    format_set_num_format(percent_format, "0%");

    /* Widen the columns for visibility. */
    worksheet_set_column(worksheet, COLS("A:A"), 15, NULL);
    worksheet_set_column(worksheet, COLS("B:C"), 10, NULL);

    /* Write the data for the chart. */
    worksheet_write_string(worksheet, CELL("A1"), "Reason",     bold);
    worksheet_write_string(worksheet, CELL("B1"), "Number",     bold);
    worksheet_write_string(worksheet, CELL("C1"), "Percentage", bold);

    for (row = 0; row < 6; row++) {
        worksheet_write_string(worksheet, row + 1, 0, reasons[row], NULL);
        worksheet_write_number(worksheet, row + 1, 1, numbers[row], NULL);
        worksheet_write_number(worksheet, row + 1, 2, percents[row],
                               percent_format);
    }

    /* Create a column chart. This will be the primary chart. */
    column_chart = workbook_add_chart(workbook, LXW_CHART_COLUMN);

    /* Add a data series to the primary chart. */
    chart_add_series(column_chart, "=Sheet1!$A$2:$A$7", "=Sheet1!$B$2:$B$7");

    /* Add a chart title and turn off the legend. */
    chart_title_set_name(column_chart, "Reasons for lateness");
    chart_legend_set_position(column_chart, LXW_CHART_LEGEND_NONE);

    /* Set the name and scale of the primary Y axis. */
    chart_axis_set_name(column_chart->y_axis, "Respondents (number)");
    chart_axis_set_min(column_chart->y_axis, 0);
    chart_axis_set_max(column_chart->y_axis, 120);

    /* Create a line chart. This will be the secondary chart. */
    line_chart = workbook_add_chart(workbook, LXW_CHART_LINE);

    /* Add a data series to the secondary chart on the secondary Y axis. */
    series = chart_add_series(line_chart, "=Sheet1!$A$2:$A$7",
                              "=Sheet1!$C$2:$C$7");
    chart_series_set_secondary_axis(series);

    /* Set the maximum of the secondary Y axis to 100%. Note, this is set via
     * the secondary chart, since it owns the secondary axis. */
    chart_axis_set_max(line_chart->y2_axis, 1);

    /* Combine the charts. */
    chart_combine(column_chart, line_chart);

    /* Insert the primary chart into the worksheet. */
    worksheet_insert_chart(worksheet, CELL("F2"), column_chart);

    return workbook_close(workbook);
}
