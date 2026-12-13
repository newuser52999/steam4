#include "mtb/platform/steam_capabilities.hpp"
#include <cassert>

using namespace mtb::platform;

int main() {
    SteamCapabilities steam;
    assert(!steam.can_use_overlay());
    assert(!steam.can_use_achievements());
    assert(!steam.can_use_cloud_saves());
    assert(!steam.can_use_steam_input());

    steam.runtime = Availability::Available;
    steam.overlay = Availability::Available;
    steam.user_stats = Availability::Available;
    steam.cloud_storage = Availability::Unavailable;
    steam.input = Availability::Available;
    assert(steam.can_use_overlay());
    assert(steam.can_use_achievements());
    assert(!steam.can_use_cloud_saves());
    assert(steam.can_use_steam_input());

    steam.runtime = Availability::Unavailable;
    assert(!steam.can_use_overlay());
    assert(!steam.can_use_achievements());
    assert(!steam.can_use_steam_input());
    return 0;
}
