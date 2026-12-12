/*
    Copyright (C) 2007, The Android Open Source Project
    Copyright (c) 2016, The CyanogenMod Project
    Copyright (c) 2017-2024, The LineageOS Project

    SPDX-License-Identifier: BSD-3-Clause
 */

#include <android-base/logging.h>
#include <android-base/properties.h>

#include "vendor_init.h"

#include "libinit_utils.h"
#include "libinit_variant.h"

using android::base::GetProperty;

#define PROPERTY_LGE_MODEL "ro.boot.vendor.lge.model.name"

static variant_info_t caymanlm_info = {
    .brand = "lge",
    .device = "caymanlm",
    .build_fingerprint = "lge/caymanlm/caymanlm:13/TKQ1.220829.002/231811419f557:user/release-keys",
};

static variant_info_t winglm_info = {
    .brand = "lge",
    .device = "winglm",
    .build_fingerprint = "lge/winglm/winglm:13/TKQ1.220829.002/231840951a1fb:user/release-keys",
};

void init_target_properties()
{
    std::string model;
    variant_info_t variant;

    if(GetProperty("ro.boot.vendor.lge.sim_num", "1") == "2")
    {
        property_override("persist.radio.multisim.config", "dsds");
    }

    model = GetProperty("ro.boot.vendor.lge.model.name", "UNKNOWN");
    if (model.starts_with("LM-F100"))
        variant = winglm_info;
    else
        // default to caymanlm
        variant = caymanlm_info;

    variant.model = model;
    set_variant_props(variant);
}

void vendor_load_properties() {
    LOG(INFO) << "Loading vendor specific properties";
    init_target_properties();
}
