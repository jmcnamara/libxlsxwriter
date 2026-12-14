/*
 * Tests for the lib_xlsx_writer library.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright 2014-2026, John McNamara, jmcnamara@cpan.org.
 *
 */

#include "../ctest.h"
#include "../helper.h"

#include "../../../include/xlsxwriter/worksheet.h"

#include <string.h>

// Test that _validation_list_to_csv() allocates for the UTF-8 byte length of
// the list. The 0xA9 bytes below are UTF-8 continuation bytes, which
// lxw_utf16_strlen() doesn't count, so the list is within the Excel limit of
// 255 characters that worksheet_data_validation_cell() checks.
CTEST(worksheet, validation_list_to_csv) {

    char item[2001];
    char exp[sizeof(item) + 2];
    const char *list[2];
    char *got;

    memset(item, 0xA9, sizeof(item) - 1);
    item[0] = 'A';
    item[sizeof(item) - 1] = '\0';

    list[0] = item;
    list[1] = NULL;

    ASSERT_EQUAL(1, (long) lxw_utf16_strlen(item));
    ASSERT_EQUAL(2000, (long) strlen(item));

    exp[0] = '"';
    memcpy(&exp[1], item, sizeof(item) - 1);
    exp[sizeof(item)] = '"';
    exp[sizeof(item) + 1] = '\0';

    got = _validation_list_to_csv(list);

    ASSERT_NOT_NULL(got);
    ASSERT_STR(exp, got);

    free(got);
}
