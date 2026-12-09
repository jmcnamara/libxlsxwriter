/*
 * Tests for the libxlsxwriter library.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright 2014-2026, John McNamara, jmcnamara@cpan.org.
 *
 */

#include "../ctest.h"
#include "../helper.h"

#include "../../../include/xlsxwriter/utility.h"


// Test _datetime_to_excel_date().
CTEST(utility, lxw_quote_sheetname) {

    ASSERT_STR("Sheet1",     lxw_quote_sheetname("Sheet1"));
    ASSERT_STR("Sheet.2",    lxw_quote_sheetname("Sheet.2"));
    ASSERT_STR("Sheet_3",    lxw_quote_sheetname("Sheet_3"));
    ASSERT_STR("'Sheet4'",   lxw_quote_sheetname("'Sheet4'"));
    ASSERT_STR("'Sheet 5'",  lxw_quote_sheetname("Sheet 5"));
    ASSERT_STR("'Sheet!6'",  lxw_quote_sheetname("Sheet!6"));
    ASSERT_STR("'Sheet''7'", lxw_quote_sheetname("Sheet'7"));
    ASSERT_STR("'a''''''''''''''''''''''''''''''''''''''''''''''''''''''''''b'",
               lxw_quote_sheetname("a'''''''''''''''''''''''''''''b"));

    /* Names with non-word characters. */
    ASSERT_STR("'Sheet-1'",               lxw_quote_sheetname("Sheet-1"));
    ASSERT_STR("'#Sheet1'",               lxw_quote_sheetname("#Sheet1"));
    ASSERT_STR("_",                       lxw_quote_sheetname("_"));
    ASSERT_STR("'.'",                     lxw_quote_sheetname("."));

    /* Names that start with a digit or ".". */
    ASSERT_STR("_Sheet1",                 lxw_quote_sheetname("_Sheet1"));
    ASSERT_STR("'.Sheet1'",               lxw_quote_sheetname(".Sheet1"));
    ASSERT_STR("'1Sheet1'",               lxw_quote_sheetname("1Sheet1"));
    ASSERT_STR("'1'",                     lxw_quote_sheetname("1"));
    ASSERT_STR("'1234'",                  lxw_quote_sheetname("1234"));

    /* Names that look like A1 style cell references, within the Excel limits. */
    ASSERT_STR("A0",                      lxw_quote_sheetname("A0"));
    ASSERT_STR("'A1'",                    lxw_quote_sheetname("A1"));
    ASSERT_STR("'a1'",                    lxw_quote_sheetname("a1"));
    ASSERT_STR("XFD",                     lxw_quote_sheetname("XFD"));
    ASSERT_STR("XFE1",                    lxw_quote_sheetname("XFE1"));
    ASSERT_STR("ZZZ1",                    lxw_quote_sheetname("ZZZ1"));
    ASSERT_STR("'XFD1'",                  lxw_quote_sheetname("XFD1"));
    ASSERT_STR("'A1048576'",              lxw_quote_sheetname("A1048576"));
    ASSERT_STR("A1048577",                lxw_quote_sheetname("A1048577"));
    ASSERT_STR("B1048576a",               lxw_quote_sheetname("B1048576a"));
    ASSERT_STR("'XFD1048576'",            lxw_quote_sheetname("XFD1048576"));
    ASSERT_STR("'XFD01048576'",           lxw_quote_sheetname("XFD01048576"));
    ASSERT_STR("XFD01048577",             lxw_quote_sheetname("XFD01048577"));
    ASSERT_STR("A123456789012345678901",  lxw_quote_sheetname("A123456789012345678901"));

    /* Names that start with R1C1 style references, within the Excel limits. */
    ASSERT_STR("A",                       lxw_quote_sheetname("A"));
    ASSERT_STR("'C'",                     lxw_quote_sheetname("C"));
    ASSERT_STR("'r'",                     lxw_quote_sheetname("r"));
    ASSERT_STR("'RC'",                    lxw_quote_sheetname("RC"));
    ASSERT_STR("CR",                      lxw_quote_sheetname("CR"));
    ASSERT_STR("RCZ",                     lxw_quote_sheetname("RCZ"));
    ASSERT_STR("RRC",                     lxw_quote_sheetname("RRC"));
    ASSERT_STR("R0C0",                    lxw_quote_sheetname("R0C0"));
    ASSERT_STR("'C8'",                    lxw_quote_sheetname("C8"));
    ASSERT_STR("'R4C'",                   lxw_quote_sheetname("R4C"));
    ASSERT_STR("'rc2z'",                  lxw_quote_sheetname("rc2z"));
    ASSERT_STR("bR1C1",                   lxw_quote_sheetname("bR1C1"));
    ASSERT_STR("'R1C1'",                  lxw_quote_sheetname("R1C1"));
    ASSERT_STR("'R1C1b'",                 lxw_quote_sheetname("R1C1b"));
    ASSERT_STR("'C16384Z'",               lxw_quote_sheetname("C16384Z"));
    ASSERT_STR("C16385Z",                 lxw_quote_sheetname("C16385Z"));
    ASSERT_STR("RC16385Z",                lxw_quote_sheetname("RC16385Z"));
    ASSERT_STR("'R1048576C'",             lxw_quote_sheetname("R1048576C"));
    ASSERT_STR("R1048577C1",              lxw_quote_sheetname("R1048577C1"));
    ASSERT_STR("R1048577C16384",          lxw_quote_sheetname("R1048577C16384"));
    ASSERT_STR("C123456789012345678901Z", lxw_quote_sheetname("C123456789012345678901Z"));
    ASSERT_STR("R123456789012345678901Z", lxw_quote_sheetname("R123456789012345678901Z"));
}
