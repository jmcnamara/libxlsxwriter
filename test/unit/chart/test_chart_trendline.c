/*
 * Tests for the libxlsxwriter library.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright 2014-2026, John McNamara, jmcnamara@cpan.org.
 *
 */

#include "../ctest.h"
#include "../helper.h"

#include "../../../include/xlsxwriter/workbook.h"


/* Test the polynomial trendline order range. */
CTEST(chart, trendline_polynomial_order) {
    uint8_t orders[] = { 1, 2, 6, 7 };
    uint8_t is_ok[]  = { 0, 1, 1, 0 };
    int i;

    for (i = 0; i < 4; i++) {
        lxw_workbook *workbook = workbook_new(NULL);
        lxw_chart *chart = workbook_add_chart(workbook, LXW_CHART_LINE);
        lxw_chart_series *series =
            chart_add_series(chart, NULL, "=Sheet1!$A$1:$A$8");

        chart_series_set_trendline(series, LXW_CHART_TRENDLINE_TYPE_POLY,
                                   orders[i]);

        ASSERT_EQUAL(is_ok[i], series->has_trendline);

        lxw_workbook_free(workbook);
    }
}


/* Test the moving average trendline period range. */
CTEST(chart, trendline_moving_average_period) {
    uint8_t periods[] = { 1, 2, 4, 255 };
    uint8_t is_ok[]   = { 0, 1, 1, 1 };
    int i;

    for (i = 0; i < 4; i++) {
        lxw_workbook *workbook = workbook_new(NULL);
        lxw_chart *chart = workbook_add_chart(workbook, LXW_CHART_LINE);
        lxw_chart_series *series =
            chart_add_series(chart, NULL, "=Sheet1!$A$1:$A$300");

        chart_series_set_trendline(series, LXW_CHART_TRENDLINE_TYPE_AVERAGE,
                                   periods[i]);

        ASSERT_EQUAL(is_ok[i], series->has_trendline);

        lxw_workbook_free(workbook);
    }
}
