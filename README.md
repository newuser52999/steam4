# MTBStudioX Steam Integration

Independent workstream for Steam platform integration. This repository is a development workspace, not the master application.

## Scope
- Steamworks SDK integration boundaries and optional adapter design.
- Steam platform detection and capability checks.
- Controller/input integration compatibility (Steam Input where applicable).
- Achievements, cloud-save hooks, overlay hooks, and build-time feature flags.
- Documentation and isolated tests/mocks for the integration layer.

## Safety and integration rules
- Do not copy proprietary Steamworks SDK files or credentials into this repository.
- Keep Steam integration optional; the core application must build without Steamworks.
- Do not modify MTBStudioX-Pro, its Windows build branch, or the graphics workstream.
- Keep changes isolated, documented, and integration-ready for review in MTBStudioX-Pro.
- Record commit IDs, files changed, and test results for each completed task.

## Master project
https://github.com/newuser52999/MTBStudioX-Pro


## Initial implementation

Added a vendor-neutral optional capability contract:
- `include/mtb/platform/steam_capabilities.hpp`
- `tests/steam_capabilities_test.cpp`

The contract distinguishes Unknown, Unavailable and Available for the Steam runtime, overlay, user stats, cloud storage and Steam Input. Feature checks require the runtime to be available. It has no Steamworks SDK dependency, so the core application can build without Steam.

Local validation:
```sh
g++ -std=c++14 -Wall -Wextra -Werror -pedantic -Iinclude tests/steam_capabilities_test.cpp -o steam_capabilities_test
./steam_capabilities_test
```
Result: PASS.

This is a policy contract test, not proof of live Steam client or Steamworks connectivity. Runtime detection and SDK adapter implementation remain future tasks.
