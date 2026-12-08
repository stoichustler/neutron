// Copyright 2021 The Fuchsia Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

namespace nl {
namespace Weave {
namespace Profiles {
namespace DataManagement_Current {
namespace Platform {

// Dummy implementations of CriticalSection platform methods. When using the
// subset of openweave that does not require CriticalSection to operate, but
// must still satisfy the linker, these implementations can be used instead.
//
// NOTE: Do *NOT* use this implementation if the full functionality of
// OpenWeave is used, this is intended only as a way to satisfy the linker
// for uses that use a small, limited subset of OpenWeave that do not require
// these to be implemented.

void CriticalSectionEnter() {}
void CriticalSectionExit() {}

}  // namespace Platform
}  // namespace DataManagement_Current
}  // namespace Profiles
}  // namespace Weave
}  // namespace nl

