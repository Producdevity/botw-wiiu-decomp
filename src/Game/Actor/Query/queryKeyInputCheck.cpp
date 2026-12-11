// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryKeyInputCheck.h"

namespace uking::query {

s32 KeyInputCheck::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* mgr = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x104640d0u));
    bool no_btn_hit = false;
    if (static_cast<u32>(mButtonMask) == 0u) {
        no_btn_hit = true;
    } else if (mgr != nullptr) {
        botw::GuestLocal<be<u32>> mode;
        *mode = 2u;
        const auto* state = botw::abi::call<const be<u32>*>(0x02de2e08u, mgr, mode.ptr());
        if (state != nullptr) {
            if ((static_cast<u32>(mButtonMask) & static_cast<u32>(*state)) != 0u)
                return 1;
            no_btn_hit = true;
        }
    }

    bool no_type_hit = false;
    if (static_cast<u32>(mInputType) == 0u) {
        no_type_hit = true;
    } else if (mgr != nullptr) {
        const auto* state = botw::abi::call<const be<u32>*>(0x02de2e40u, mgr);
        if (state != nullptr) {
            if ((static_cast<u32>(mInputType) & static_cast<u32>(*state)) != 0u)
                return 1;
            no_type_hit = true;
        }
    }

    if (no_btn_hit && no_type_hit)
        return 0;
    const auto* vtbl = reinterpret_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 fn = static_cast<u32>(vtbl[0x4c / 4]);
    return botw::abi::call<s32>(fn, this);
#else
    return 0;
#endif
}

void KeyInputCheck::loadParams() { getDynamicParam(&mValidInput, "ValidInput"); }

void KeyInputCheck::loadParams(const evfl::QueryArg& arg) {
    const auto* accessor = &arg.param_accessor;
    if (!accessor)
        return;
    loadInt(*accessor, "ValidInput");
    switch (static_cast<u32>(static_cast<s32>(*mValidInput))) {
    case 0:
        mButtonMask = 0x623bu;
        mInputType = 0u;
        break;
    case 1:
        mButtonMask = 0u;
        mInputType = 1u;
        break;
    case 2:
        mButtonMask = 1u;
        mInputType = 0u;
        break;
    case 3:
        mButtonMask = 1u;
        mInputType = 1u;
        break;
    default:
        mButtonMask = 0x0fffffffu;
        mInputType = 0u;
        break;
    }
}

BOTW_EXPORT(0x02aa4a00, &KeyInputCheck::doQuery);
BOTW_EXPORT_OVERLOAD(0x02aa4b44, void (KeyInputCheck::*)(const evfl::QueryArg&),
                     &KeyInputCheck::loadParams);
BOTW_EXPORT_OVERLOAD(0x02aa4c14, void (KeyInputCheck::*)(), &KeyInputCheck::loadParams);

} // namespace uking::query
