#pragma once
#include "steam_capabilities.hpp"

namespace mtb { namespace platform {

// Implement this interface in an optional Steamworks-SDK adapter.
// The core application and tests do not include or link the proprietary SDK.
class SteamRuntimeProbe {
public:
    virtual ~SteamRuntimeProbe() {}
    virtual bool runtime_available() const = 0;
    virtual bool overlay_available() const = 0;
    virtual bool user_stats_available() const = 0;
    virtual bool cloud_storage_available() const = 0;
    virtual bool input_available() const = 0;
};

inline SteamCapabilities detect_steam_capabilities(const SteamRuntimeProbe* probe) {
    SteamCapabilities result;
    if (!probe) {
        result.runtime = Availability::Unavailable;
        result.overlay = Availability::Unavailable;
        result.user_stats = Availability::Unavailable;
        result.cloud_storage = Availability::Unavailable;
        result.input = Availability::Unavailable;
        return result;
    }
    if (!probe->runtime_available()) {
        result.runtime = Availability::Unavailable;
        result.overlay = Availability::Unavailable;
        result.user_stats = Availability::Unavailable;
        result.cloud_storage = Availability::Unavailable;
        result.input = Availability::Unavailable;
        return result;
    }
    result.runtime = Availability::Available;
    result.overlay = probe->overlay_available() ? Availability::Available : Availability::Unavailable;
    result.user_stats = probe->user_stats_available() ? Availability::Available : Availability::Unavailable;
    result.cloud_storage = probe->cloud_storage_available() ? Availability::Available : Availability::Unavailable;
    result.input = probe->input_available() ? Availability::Available : Availability::Unavailable;
    return result;
}

}} // namespace mtb::platform
