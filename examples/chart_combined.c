/*
 * An example of creating combined Excel charts, from two different chart
 * types, using the libxlsxwriter library.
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
    uint8_t data[6][3] = {
        /* Three columns of data. */
        {2, 10, 30},
        {3, 40, 60},
        {4, 50, 70},
        {5, 20, 50},
        {6, 10, 40},
        {7, 50, 30}
    };

    worksheet_write_string(worksheet, CELL("A1"), "Number", bold);
    worksheet_write_string(worksheet, CELL("B1"), "Sample", bold);
    worksheet_write_string(worksheet, CELL("C1"), "Target", bold);

    for (row = 0; row < 6; row++)
        for (col = 0; col < 3; col++)
            worksheet_write_number(worksheet, row + 1, col, data[row][col], NULL);
}

/*
 * Create a worksheet with examples of combined charts.
 */
int main() {

    lxw_workbook     *workbook  = workbook_new("chart_combined.xlsx");
    lxw_worksheet    *worksheet = workbook_add_worksheet(workbook, NULL);
    lxw_chart        *column_chart;
    lxw_chart        *line_chart;
    lxw_chart_series *series;

    /* Add a bold format to use to highlight the header cells. */
    lxw_format *bold = workbook_add_format(workbook);
    format_set_bold(bold);

    /* Write some data for the chart. */
    write_worksheet_data(worksheet, bold);


    /*
     * Chart 1. Create a combined column and line chart that share the same X
     * and Y axes.
     */

    /* Create a column chart. This will be the primary chart. */
    column_chart = workbook_add_chart(workbook, LXW_CHART_COLUMN);

    /* Configure the data series for the primary chart. */
    series = chart_add_series(column_chart, "=Sheet1!$A$2:$A$7",
                              "=Sheet1!$B$2:$B$7");
    chart_series_set_name(series, "=Sheet1!$B$1");

    /* Create a line chart. This will be the secondary chart. */
    line_chart = workbook_add_chart(workbook, LXW_CHART_LINE);

    /* Configure the data series for the secondary chart. */
    series = chart_add_series(line_chart, "=Sheet1!$A$2:$A$7",
                              "=Sheet1!$C$2:$C$7");
    chart_series_set_name(series, "=Sheet1!$C$1");

    /* Combine the charts. */
    chart_combine(column_chart, line_chart);

    /* Add a chart title and some axis labels. Note, this is done via the
     * primary chart. */
    chart_title_set_name(column_chart, "Combined chart with same Y axis");
    chart_axis_set_name(column_chart->x_axis, "Test number");
    chart_axis_set_name(column_chart->y_axis, "Sample length (mm)");

    /* Insert the primary chart into the worksheet. */
    worksheet_insert_chart(worksheet, CELL("E2"), column_chart);


    /*
     * Chart 2. Create a similar combined column and line chart except that
     * the secondary chart has a secondary Y axis.
     */

    /* Create a column chart. This will be the primary chart. */
    column_chart = workbook_add_chart(workbook, LXW_CHART_COLUMN);

    /* Configure the data series for the primary chart. */
    series = chart_add_series(column_chart, "=Sheet1!$A$2:$A$7",
                              "=Sheet1!$B$2:$B$7");
    chart_series_set_name(series, "=Sheet1!$B$1");

    /* Create a line chart. This will be the secondary chart. */
    line_chart = workbook_add_chart(workbook, LXW_CHART_LINE);

    /* Configure the data series for the secondary chart and put it on the
     * secondary Y axis. This is the main difference from the first chart. */
    series = chart_add_series(line_chart, "=Sheet1!$A$2:$A$7",
                              "=Sheet1!$C$2:$C$7");
    chart_series_set_name(series, "=Sheet1!$C$1");
    chart_series_set_secondary_axis(series);

    /* Combine the charts. */
    chart_combine(column_chart, line_chart);

    /* Add a chart title and some axis labels via the primary chart. */
    chart_title_set_name(column_chart, "Combined chart with secondary Y axis");
    chart_axis_set_name(column_chart->x_axis, "Test number");
    chart_axis_set_name(column_chart->y_axis, "Sample length (mm)");

    /* Note: the secondary Y axis properties are set via the secondary chart,
     * since it owns the secondary axis. */
    chart_axis_set_name(line_chart->y2_axis, "Target length (mm)");

    /* Insert the primary chart into the worksheet. */
    worksheet_insert_chart(worksheet, CELL("E18"), column_chart);

    return workbook_close(workbook);
}
