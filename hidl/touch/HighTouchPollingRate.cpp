/*
 * Copyright (C) 2022 The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "vendor.lineage.touch@1.0-service.oplus"

#include "HighTouchPollingRate.h"

#include <android-base/file.h>

#ifdef HTPR_ENABLE_NODE
#include <aidl/vendor/oplus/hardware/touch/IOplusTouch.h>
#include <android/binder_manager.h>

using ::aidl::vendor::oplus::hardware::touch::IOplusTouch;
#endif

using ::android::base::ReadFileToString;
using ::android::base::WriteStringToFile;

namespace {

constexpr const char* kGameSwitchEnablePath = "/proc/touchpanel/game_switch_enable";

#ifdef HTPR_ENABLE_NODE
std::shared_ptr<IOplusTouch> getOplusTouch() {
    static const auto service = IOplusTouch::fromBinder(ndk::SpAIBinder(AServiceManager_waitForService(
            (std::string(IOplusTouch::descriptor) + "/default").c_str())));
    return service;
}
#endif

}  // anonymous namespace

namespace vendor {
namespace lineage {
namespace touch {
namespace V1_0 {
namespace implementation {

Return<bool> HighTouchPollingRate::isEnabled() {
    std::string value;
#ifdef HTPR_ENABLE_NODE
    const auto touch = getOplusTouch();
    return touch && touch->touchReadNodeFile(0, HTPR_ENABLE_NODE, &value).isOk() &&
           !value.empty() && value[0] != '0';
#else
    return ReadFileToString(kGameSwitchEnablePath, &value) && value[0] != '0';
#endif
}

Return<bool> HighTouchPollingRate::setEnabled(bool enabled) {
#ifdef HTPR_ENABLE_NODE
    const auto touch = getOplusTouch();
    int result = 0;
    return touch &&
           touch->touchWriteNodeFile(0, HTPR_ENABLE_NODE, enabled ? HTPR_ENABLE_VALUE : "0", &result)
                   .isOk() &&
           result >= 0;
#else
    return WriteStringToFile(enabled ? "1" : "0", kGameSwitchEnablePath, true);
#endif
}

}  // namespace implementation
}  // namespace V1_0
}  // namespace touch
}  // namespace lineage
}  // namespace vendor
