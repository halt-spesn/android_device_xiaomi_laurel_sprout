/*
 * Copyright (C) 2024 LibreMobileOS Foundation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "LaurelTorch"

#include "CameraProviderExtension.h"

#include <algorithm>
#include <fstream>
#include <log/log.h>

namespace {
constexpr char kTorchBrightness[] = "/sys/class/leds/led:torch_0/brightness";
constexpr char kTorchMaxBrightness[] = "/sys/class/leds/led:torch_0/max_brightness";
constexpr int32_t kDefaultStrength = 60;

int32_t readStrength(const char* path, int32_t fallback) {
    int32_t value;
    if (std::ifstream(path) >> value) {
        return value;
    }
    ALOGE("Failed to read %s", path);
    return fallback;
}
}  // namespace

bool supportsTorchStrengthControlExt() {
    return true;
}

int32_t getTorchDefaultStrengthLevelExt() {
    return std::min(kDefaultStrength, getTorchMaxStrengthLevelExt());
}

int32_t getTorchMaxStrengthLevelExt() {
    return std::max(1, readStrength(kTorchMaxBrightness, 1));
}

int32_t getTorchStrengthLevelExt() {
    const int32_t strength = readStrength(kTorchBrightness, 0);
    return strength > 0 ? strength : getTorchDefaultStrengthLevelExt();
}

void setTorchStrengthLevelExt(int32_t torchStrength, bool enabled) {
    // The camera HAL controls the switch and turns the LED off through its trigger.
    if (!enabled) {
        return;
    }

    std::ofstream file(kTorchBrightness);
    file << torchStrength;
    file.close();
    if (!file) {
        ALOGE("Failed to write torch strength %d to %s", torchStrength, kTorchBrightness);
    }
}
