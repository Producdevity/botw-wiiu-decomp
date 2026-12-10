// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCanMarkMapPin.h"

namespace uking::query {

s32 CanMarkMapPin::doQuery() {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(botw::abi::call<u32>(0x03077c54u) ^ 1u);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a433c0, &CanMarkMapPin::doQuery);

} // namespace uking::query
