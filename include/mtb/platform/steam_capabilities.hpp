#pragma once
#include <cstdint>

namespace mtb { namespace platform {

enum class Availability : std::uint8_t { Unknown, Unavailable, Available };

struct SteamCapabilities {
    Availability runtime = Availability::Unknown;
    Availability overlay = Availability::Unknown;
    Availability user_stats = Availability::Unknown;
    Availability cloud_storage = Availability::Unknown;
    Availability input = Availability::Unknown;

    bool can_use_overlay() const noexcept {
        return runtime == Availability::Available && overlay == Availability::Available;
    }
    bool can_use_achievements() const noexcept {
        return runtime == Availability::Available && user_stats == Availability::Available;
    }
    bool can_use_cloud_saves() const noexcept {
        return runtime == Availability::Available && cloud_storage == Availability::Available;
    }
    bool can_use_steam_input() const noexcept {
        return runtime == Availability::Available && input == Availability::Available;
    }
};

}} // namespace mtb::platform
