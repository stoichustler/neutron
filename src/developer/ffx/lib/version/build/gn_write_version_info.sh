#!/bin/sh
# Copyright 2020 The Fuchsia Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

set -e
OUTFILE="$1"
GIT_DIR="$2"

# Frozen identity from the last integration commit before git metadata
# was removed from this checkout.
FALLBACK_VERSION="a262c14d07dee9f68f19ac5200d718806adc982d-1660495815"

VERSION_INFO=""
if [ -d "$GIT_DIR" ]; then
  # The --no-optional-locks is used to ensure that git read-only
  # operations do not modify the index (https://fxbug.dev/93875).
  GIT_REV="$(git --no-optional-locks --git-dir=${GIT_DIR} rev-parse HEAD 2>/dev/null)" || true
  if [ -n "$GIT_REV" ]; then
    VERSION_INFO="$(TZ=UTC git --no-optional-locks --git-dir=${GIT_DIR} show --no-patch --no-notes --pretty='%H-%ct' ${GIT_REV} 2> /dev/null)" || true
  fi
fi
if [ -z "$VERSION_INFO" ]; then
  VERSION_INFO="${FALLBACK_VERSION}"
fi

# Update the existing file only if it's changed.
if [ ! -r "$OUTFILE" ] || [ "$(<"$OUTFILE")" != "$VERSION_INFO" ]; then
  echo "$VERSION_INFO" > "$OUTFILE"
fi
