/*
 * Copyright 2015 The Native Client Authors. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "gtest/gtest.h"

namespace {

/*
 * Test that the C library defines the variables timezone, daylight and
 * tzname and that in Fuchsia they are GMT and there is no DST.
 *
 */

TEST(TimezoneTests, TZSetIsGMT) {
  tzset();

  ASSERT_EQ(strcmp(tzname[0], "GMT"), 0);
  ASSERT_EQ(strcmp(tzname[1], ""), 0);
  ASSERT_EQ(timezone, 0);
  ASSERT_EQ(daylight, 0);
}

/*
 * Test that the C library localtime_r() is GMT.
 *
 */

TEST(TimezoneTests, LocalTimeIsGMTTime) {
  time_t t = time(NULL);
  struct tm lt = {};
  localtime_r(&t, &lt);

  ASSERT_GT(lt.tm_mday, 0);
  ASSERT_LT(lt.tm_mday, 32);
  ASSERT_EQ(lt.tm_gmtoff, 0);
  ASSERT_EQ(strcmp(lt.tm_zone, "GMT"), 0);
}

/*
 * Test that tzset() sets the timezone correctly based on the "TZ"
 * environment variable. This is not supported in Fuchsia.
 */

TEST(TimezoneTests, DISABLED_SetTimezoneViaTZEnvVar) {
  int rc = setenv("TZ", "BLAH+5:30", 1);
  ASSERT_EQ(rc, 0);

  tzset();

  ASSERT_EQ(timezone, 60 * (60 * 5 + 30)); /* 5h30m in seconds */
  ASSERT_EQ(daylight, 0);
  ASSERT_EQ(strcmp(tzname[0], "BLAH"), 0);
  ASSERT_EQ(strcmp(tzname[1], "BLAH"), 0);
}

}  // namespace
