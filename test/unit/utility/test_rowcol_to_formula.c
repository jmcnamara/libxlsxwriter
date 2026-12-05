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

#include <string.h>


// Test lxw_rowcol_to_formula_abs().
CTEST(utility, lxw_rowcol_to_formula_abs) {

    char got[LXW_MAX_FORMULA_RANGE_LENGTH];

    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 0, 0, 0, 1, "Sheet1!$A$1:$B$1");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 0, 2, 0, 9, "Sheet1!$C$1:$J$1");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 1, 0, 2, 0, "Sheet1!$A$2:$A$3");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 9, 0, 1, 24, "Sheet1!$A$10:$Y$2");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 7, 25, 9, 26, "Sheet1!$Z$8:$AA$10");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 1, 254, 1, 255, "Sheet1!$IU$2:$IV$2");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 1, 256, 0, 16383, "Sheet1!$IW$2:$XFD$1");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 0, 0, 1048576, 16384, "Sheet1!$A$1:$XFE$1048577");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 1048575, 16383, 1048576, 16384, "Sheet1!$XFD$1048576:$XFE$1048577");

    TEST_ROWCOL_TO_FORMULA_ABS("New data",   1, 2, 8, 2, "'New data'!$C$2:$C$9");
    TEST_ROWCOL_TO_FORMULA_ABS("'New data'", 1, 2, 8, 2, "'New data'!$C$2:$C$9");


    // Test ranges that resolve to single cells.
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 0, 0, 0, 0, "Sheet1!$A$1");
    TEST_ROWCOL_TO_FORMULA_ABS("Sheet1", 1048576, 16384, 1048576, 16384, "Sheet1!$XFE$1048577");

}

// Test that lxw_rowcol_to_formula_abs() stays within the bounds of the
// LXW_MAX_FORMULA_RANGE_LENGTH buffer when the sheetname is overlong.
CTEST(utility, lxw_rowcol_to_formula_abs_long_sheetname) {

    char buffer[LXW_MAX_FORMULA_RANGE_LENGTH + 32];
    char expected[LXW_MAX_FORMULA_RANGE_LENGTH];
    char sheetname[200];
    size_t i;

    memset(sheetname, 'A', sizeof(sheetname) - 1);
    sheetname[sizeof(sheetname) - 1] = '\0';

    // Add a guard area after the part of the buffer that the function owns.
    memset(buffer, 0, sizeof(buffer));
    memset(&buffer[LXW_MAX_FORMULA_RANGE_LENGTH], '~', 32);

    lxw_rowcol_to_formula_abs(buffer, sheetname, 0, 0, 5, 0);

    // The sheetname is truncated to the space reserved for it.
    memset(expected, 'A', LXW_MAX_SHEETNAME_LENGTH - 1);
    strcpy(&expected[LXW_MAX_SHEETNAME_LENGTH - 1], "!$A$1:$A$6");

    ASSERT_STR(expected, buffer);

    for (i = LXW_MAX_FORMULA_RANGE_LENGTH; i < sizeof(buffer); i++)
        ASSERT_EQUAL('~', buffer[i]);
}
