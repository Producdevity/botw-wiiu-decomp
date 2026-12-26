// Access to saved game data (flags). Verified against Wii U v208.
#pragma once

#include "Game/Actor/Action/actionCommon.h"
#include "prim/seadSafeString.h"

namespace uking::actor {

/// ksys::gdt::Manager
struct GameDataMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<gptr<void>> mBuffer;
    u8 mCheckPermissions;

    void* getBuffer() const { return action::detail::ptrOf(*action::detail::ptrOf(mBuffer)); }
};
BOTW_CHECK_OFFSET(GameDataMgrView, mBuffer, 0x710);
BOTW_CHECK_OFFSET(GameDataMgrView, mCheckPermissions, 0x714);

inline GameDataMgrView* getGameDataMgr() {
    return action::detail::readGlobalPtr<GameDataMgrView>(0x1046d5b0u);
}

/// Reads a flag. The function is the getter for the type of the flag.
template <u32 Getter, typename T>
bool getGameData(const GameDataMgrView& mgr, be<T>* value, const sead::SafeString& name) {
    return botw::abi::call<u32>(Getter, mgr.getBuffer(), value, &name, mgr.mCheckPermissions, 1) !=
           0u;
}

} // namespace uking::actor
