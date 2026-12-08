// Copyright 2020 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef WEAVEPLATFORMCONFIG_H
#define WEAVEPLATFORMCONFIG_H

#include <zircon/status.h>

// ==================== General Platform Adaptations ====================

#define WEAVE_CONFIG_ERROR_TYPE zx_status_t
#define WEAVE_CONFIG_NO_ERROR ZX_OK
#define WEAVE_CONFIG_ERROR_MIN 4000000
#define WEAVE_CONFIG_ERROR_MAX 4000999

#define ASN1_CONFIG_ERROR_TYPE zx_status_t
#define ASN1_CONFIG_NO_ERROR ZX_OK
#define ASN1_CONFIG_ERROR_MIN 5000000
#define ASN1_CONFIG_ERROR_MAX 5000999

// Override logging functions to support file and line count.
namespace nl::Weave::Logging {
extern void Log(uint8_t module, uint8_t category, const char * file, uint32_t line, const char * msg, ...);
} // namespace nl::Weave::Logging

#ifndef WEAVE_ERROR_LOGGING
#define WEAVE_ERROR_LOGGING 1
#endif

#ifndef WEAVE_PROGRESS_LOGGING
#define WEAVE_PROGRESS_LOGGING 1
#endif

#ifndef WEAVE_DETAIL_LOGGING
#define WEAVE_DETAIL_LOGGING 1
#endif

#ifndef WEAVE_RETAIN_LOGGING
#define WEAVE_RETAIN_LOGGING 1
#endif

#if WEAVE_ERROR_LOGGING
#define WeaveLogError(MOD, MSG, ...)                                                                                               \
    nl::Weave::Logging::Log(nl::Weave::Logging::kLogModule_##MOD, nl::Weave::Logging::kLogCategory_Error, __FILE__, __LINE__, MSG, \
                            ##__VA_ARGS__)
#endif

#if WEAVE_PROGRESS_LOGGING
#define WeaveLogProgress(MOD, MSG, ...)                                                                                            \
    nl::Weave::Logging::Log(nl::Weave::Logging::kLogModule_##MOD, nl::Weave::Logging::kLogCategory_Progress, __FILE__, __LINE__,   \
                            MSG, ##__VA_ARGS__)
#endif

#if WEAVE_DETAIL_LOGGING
#define WeaveLogDetail(MOD, MSG, ...)                                                                                              \
    nl::Weave::Logging::Log(nl::Weave::Logging::kLogModule_##MOD, nl::Weave::Logging::kLogCategory_Detail, __FILE__, __LINE__,     \
                            MSG, ##__VA_ARGS__)
#endif

#if WEAVE_RETAIN_LOGGING
#define WeaveLogRetain(MOD, MSG, ...)                                                                                              \
    nl::Weave::Logging::Log(nl::Weave::Logging::kLogModule_##MOD, nl::Weave::Logging::kLogCategory_Retain, __FILE__, __LINE__,     \
                            MSG, ##__VA_ARGS__)
#endif

// ==================== Security Adaptations ====================

/* Use uECC for elliptic curve support. This is required to support the
 * prime192v1 EC curve, which is not supported by BoringSSL. */
#define WEAVE_CONFIG_USE_OPENSSL_ECC 0
#define WEAVE_CONFIG_USE_MICRO_ECC 1

#endif /* WEAVEPLATFORMCONFIG_H */
