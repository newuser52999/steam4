#include "mtb/platform/steam_runtime_adapter.hpp"
#include <cassert>

using namespace mtb::platform;

struct FakeSteamProbe : SteamRuntimeProbe {
    bool runtime=true, overlay=true, stats=true, cloud=true, input=true;
    bool runtime_available() const override { return runtime; }
    bool overlay_available() const override { return overlay; }
    bool user_stats_available() const override { return stats; }
    bool cloud_storage_available() const override { return cloud; }
    bool input_available() const override { return input; }
};

int main() {
    auto missing=detect_steam_capabilities(nullptr);
    assert(missing.runtime==Availability::Unavailable);
    assert(!missing.can_use_overlay());

    FakeSteamProbe fake;
    auto all=detect_steam_capabilities(&fake);
    assert(all.runtime==Availability::Available);
    assert(all.can_use_overlay()&&all.can_use_achievements());
    assert(all.can_use_cloud_saves()&&all.can_use_steam_input());

    fake.runtime=false;
    auto stopped=detect_steam_capabilities(&fake);
    assert(stopped.runtime==Availability::Unavailable);
    assert(!stopped.can_use_overlay()&&!stopped.can_use_achievements());
    assert(!stopped.can_use_cloud_saves()&&!stopped.can_use_steam_input());

    fake.runtime=true;fake.overlay=false;fake.stats=false;fake.cloud=false;fake.input=false;
    auto partial=detect_steam_capabilities(&fake);
    assert(partial.runtime==Availability::Available);
    assert(!partial.can_use_overlay()&&!partial.can_use_achievements());
    assert(!partial.can_use_cloud_saves()&&!partial.can_use_steam_input());
    return 0;
}
