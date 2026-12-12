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

/* Check a sheetname against the expected quoted/unquoted result. */
static void
_check_quote_sheetname(const char *sheetname, const char *exp)
{
    char *got = lxw_quote_sheetname(sheetname);

    ASSERT_STR(exp, got);

    free(got);
}


/* Test lxw_quote_sheetname(). */
CTEST(utility, lxw_quote_sheetname) {

    _check_quote_sheetname("Sheet1",     "Sheet1");
    _check_quote_sheetname("Sheet.2",    "Sheet.2");
    _check_quote_sheetname("Sheet_3",    "Sheet_3");
    _check_quote_sheetname("'Sheet4'",   "'Sheet4'");
    _check_quote_sheetname("Sheet 5",    "'Sheet 5'");
    _check_quote_sheetname("Sheet!6",    "'Sheet!6'");
    _check_quote_sheetname("Sheet'7",    "'Sheet''7'");
    _check_quote_sheetname("a'''''''''''''''''''''''''''''b",
        "'a''''''''''''''''''''''''''''''''''''''''''''''''''''''''''b'");
}


/*
 * Test lxw_quote_sheetname() with the ASCII cases from the rust_xlsxwriter
 * quote_sheet_name() tests. The unquoted and quoted names were extracted
 * from Excel files.
 */
CTEST(utility, lxw_quote_sheetname_rules) {

    /* A sheetname that is already quoted. */
    _check_quote_sheetname("'Sheet 1'", "'Sheet 1'");

    /* Rule 1. */

    /* Some simple variants on standard sheet names. */
    _check_quote_sheetname("Sheet1",  "Sheet1");
    _check_quote_sheetname("Sheet.1", "Sheet.1");
    _check_quote_sheetname("Sheet_1", "Sheet_1");
    _check_quote_sheetname("Sheet-1", "'Sheet-1'");
    _check_quote_sheetname("Sheet 1", "'Sheet 1'");
    _check_quote_sheetname("Sheet#1", "'Sheet#1'");

    /* Sheetnames with single quotes. */
    _check_quote_sheetname("Sheet'1",  "'Sheet''1'");
    _check_quote_sheetname("Sheet''1", "'Sheet''''1'");

    /* Single special chars that are unquoted in sheetnames. These are
     * variants of the first char rule. */
    _check_quote_sheetname("_", "_");
    _check_quote_sheetname(".", "'.'");

    /* White space only. */
    _check_quote_sheetname(" ",    "' '");
    _check_quote_sheetname("    ", "'    '");

    /* Rule 2. */

    /* Sheetnames starting with non-word characters. */
    _check_quote_sheetname("_Sheet1", "_Sheet1");
    _check_quote_sheetname(".Sheet1", "'.Sheet1'");
    _check_quote_sheetname("1Sheet1", "'1Sheet1'");
    _check_quote_sheetname("-Sheet1", "'-Sheet1'");
    _check_quote_sheetname("#Sheet1", "'#Sheet1'");

    /* Sheetnames that are digits only also start with a non word char. */
    _check_quote_sheetname("1",        "'1'");
    _check_quote_sheetname("2",        "'2'");
    _check_quote_sheetname("1234",     "'1234'");
    _check_quote_sheetname("12345678", "'12345678'");

    /* Rule 3. */

    /* Worksheet names that look like A1 style references (with the
     * row/column number in the Excel allowable range). These are case
     * insensitive. */
    _check_quote_sheetname("A0",          "A0");
    _check_quote_sheetname("A1",          "'A1'");
    _check_quote_sheetname("a1",          "'a1'");
    _check_quote_sheetname("XFD",         "XFD");
    _check_quote_sheetname("xfd",         "xfd");
    _check_quote_sheetname("XFE1",        "XFE1");
    _check_quote_sheetname("ZZZ1",        "ZZZ1");
    _check_quote_sheetname("XFD1",        "'XFD1'");
    _check_quote_sheetname("xfd1",        "'xfd1'");
    _check_quote_sheetname("B1048577",    "B1048577");
    _check_quote_sheetname("A1048577",    "A1048577");
    _check_quote_sheetname("A1048576",    "'A1048576'");
    _check_quote_sheetname("B1048576",    "'B1048576'");
    _check_quote_sheetname("B1048576a",   "B1048576a");
    _check_quote_sheetname("XFD048576",   "'XFD048576'");
    _check_quote_sheetname("XFD1048576",  "'XFD1048576'");
    _check_quote_sheetname("XFD01048577", "XFD01048577");
    _check_quote_sheetname("XFD01048576", "'XFD01048576'");
    _check_quote_sheetname("A123456789012345678901",
                           "A123456789012345678901");

    /* Sheet names where the characters before the digits aren't column
     * letters aren't treated as cell references. */
    _check_quote_sheetname("Q.1", "Q.1");
    _check_quote_sheetname("_1",  "_1");

    /* Rule 4. */

    /* Sheet names that *start* with RC style references (with the
     * row/column number in the Excel allowable range). These are case
     * insensitive. */
    _check_quote_sheetname("A",                "A");
    _check_quote_sheetname("B",                "B");
    _check_quote_sheetname("D",                "D");
    _check_quote_sheetname("Q",                "Q");
    _check_quote_sheetname("S",                "S");
    _check_quote_sheetname("c",                "'c'");
    _check_quote_sheetname("C",                "'C'");
    _check_quote_sheetname("CR",               "CR");
    _check_quote_sheetname("CZ",               "CZ");
    _check_quote_sheetname("r",                "'r'");
    _check_quote_sheetname("R",                "'R'");
    _check_quote_sheetname("C8",               "'C8'");
    _check_quote_sheetname("rc",               "'rc'");
    _check_quote_sheetname("RC",               "'RC'");
    _check_quote_sheetname("RCZ",              "RCZ");
    _check_quote_sheetname("RRC",              "RRC");
    _check_quote_sheetname("R0C0",             "R0C0");
    _check_quote_sheetname("R4C",              "'R4C'");
    _check_quote_sheetname("R5C",              "'R5C'");
    _check_quote_sheetname("rc2",              "'rc2'");
    _check_quote_sheetname("RC2",              "'RC2'");
    _check_quote_sheetname("RC8",              "'RC8'");
    _check_quote_sheetname("bR1C1",            "bR1C1");
    _check_quote_sheetname("R1C1",             "'R1C1'");
    _check_quote_sheetname("r1c2",             "'r1c2'");
    _check_quote_sheetname("rc2z",             "'rc2z'");
    _check_quote_sheetname("bR1C1b",           "bR1C1b");
    _check_quote_sheetname("R1C1b",            "'R1C1b'");
    _check_quote_sheetname("R1C1R",            "'R1C1R'");
    _check_quote_sheetname("C16384",           "'C16384'");
    _check_quote_sheetname("C16385",           "'C16385'");
    _check_quote_sheetname("C16385Z",          "C16385Z");
    _check_quote_sheetname("C16386",           "'C16386'");
    _check_quote_sheetname("C16384Z",          "'C16384Z'");
    _check_quote_sheetname("PC16384Z",         "PC16384Z");
    _check_quote_sheetname("RC16383",          "'RC16383'");
    _check_quote_sheetname("RC16385Z",         "RC16385Z");
    _check_quote_sheetname("R1048576",         "'R1048576'");
    _check_quote_sheetname("R1048577C",        "R1048577C");
    _check_quote_sheetname("R1C16384",         "'R1C16384'");
    _check_quote_sheetname("R1C16385",         "'R1C16385'");
    _check_quote_sheetname("RC16384Z",         "'RC16384Z'");
    _check_quote_sheetname("R1048576C",        "'R1048576C'");
    _check_quote_sheetname("R1048577C1",       "R1048577C1");
    _check_quote_sheetname("R1C16384Z",        "'R1C16384Z'");
    _check_quote_sheetname("R1048575C1",       "'R1048575C1'");
    _check_quote_sheetname("R1048576C1",       "'R1048576C1'");
    _check_quote_sheetname("R1048577C16384",   "R1048577C16384");
    _check_quote_sheetname("R1048576C16384",   "'R1048576C16384'");
    _check_quote_sheetname("R1048576C16385",   "'R1048576C16385'");
    _check_quote_sheetname("ZR1048576C16384",  "ZR1048576C16384");
    _check_quote_sheetname("C123456789012345678901Z",
                           "C123456789012345678901Z");
    _check_quote_sheetname("R123456789012345678901Z",
                           "R123456789012345678901Z");

    /* Rule 5. */
    _check_quote_sheetname("TRUE",   "'TRUE'");
    _check_quote_sheetname("FALSE",  "'FALSE'");
    _check_quote_sheetname("true",   "'true'");
    _check_quote_sheetname("False",  "'False'");
    _check_quote_sheetname("TRUE1",  "TRUE1");
    _check_quote_sheetname("FALSEY", "FALSEY");
    _check_quote_sheetname("TRUE_",  "TRUE_");
}
