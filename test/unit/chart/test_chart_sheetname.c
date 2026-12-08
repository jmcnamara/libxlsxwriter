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

/* A 31 character sheetname, the Excel maximum, and a 32 character one. */
#define NAME_31 "abcdefghijklmnopqrstuvwxyz01234"
#define NAME_32 "abcdefghijklmnopqrstuvwxyz012345"

/*
 * Call each of the chart functions that take a sheetname and check whether
 * the range formula was set.
 */
static void
_check_sheetname(const char *sheetname, uint8_t is_ok)
{
    lxw_workbook *workbook = workbook_new(NULL);
    lxw_chart *chart = workbook_add_chart(workbook, LXW_CHART_LINE);
    lxw_chart_series *series = chart_add_series(chart, NULL, NULL);

    chart_series_set_values(series, sheetname, 0, 0, 4, 0);
    chart_series_set_categories(series, sheetname, 0, 1, 4, 1);
    chart_series_set_name_range(series, sheetname, 0, 2);
    chart_axis_set_name_range(chart->x_axis, sheetname, 0, 3);
    chart_title_set_name_range(chart, sheetname, 0, 4);

    ASSERT_EQUAL(is_ok, series->values->formula != NULL);
    ASSERT_EQUAL(is_ok, series->categories->formula != NULL);
    ASSERT_EQUAL(is_ok, series->title.range->formula != NULL);
    ASSERT_EQUAL(is_ok, chart->x_axis->title.range->formula != NULL);
    ASSERT_EQUAL(is_ok, chart->title.range->formula != NULL);

    lxw_workbook_free(workbook);
}


/* Test valid sheetnames. */
CTEST(chart, sheetname_valid) {
    _check_sheetname("Sheet1", LXW_TRUE);
    _check_sheetname(NAME_31, LXW_TRUE);

    /* 31 UTF-8 characters, 2 bytes each. */
    _check_sheetname("\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9"
                     "\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9"
                     "\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9"
                     "\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9"
                     "\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9\xc3\xa9"
                     "\xc3\xa9", LXW_TRUE);

    /* Already quoted names are measured without the quotes. */
    _check_sheetname("'" NAME_31 "'", LXW_TRUE);
    _check_sheetname("'Tom''s " "abcdefghijklmnopqrstuvwxy'", LXW_TRUE);
}


/* Test invalid sheetnames. */
CTEST(chart, sheetname_invalid) {
    _check_sheetname(NULL, LXW_FALSE);
    _check_sheetname(NAME_32, LXW_FALSE);
    _check_sheetname("'" NAME_32 "'", LXW_FALSE);
    _check_sheetname("'Tom''s " "abcdefghijklmnopqrstuvwxyz'", LXW_FALSE);
}
