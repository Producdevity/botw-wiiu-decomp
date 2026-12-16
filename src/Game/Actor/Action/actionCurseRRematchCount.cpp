// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCurseRRematchCount.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void CurseRRematchCount::loadParams_() {
    getDynamicParam(&mRematchCount_d, "RematchCount");
    getDynamicParam(&mCurseRType_d, "CurseRType");
    getDynamicParam(&mGameDataStringCounterName_d, "GameDataStringCounterName");
}

bool CurseRRematchCount::init_(sead::Heap* heap) { return true; }

bool CurseRRematchCount::oneShot_() {
    auto* mgr = detail::readGlobalPtr<void>(0x10463804u);
    if (!mgr)
        return false;
    const u32 idx = static_cast<u32>(*detail::ptrOf(mCurseRType_d));
    if (idx > 3u)
        return false;
    const u8 boss_id = detail::readGlobal<u8>(0x1000c0c4u + idx);
    const u32 mode = static_cast<u32>(*detail::ptrOf(mRematchCount_d));
    if (mode == 0u) {
        botw::abi::call<void>(0x02a3a78cu, mgr, boss_id);
    } else if (mode == 1u) {
        botw::abi::call<void>(0x02a3a72cu, mgr, 0u, boss_id);
    } else {
        return false;
    }
    if (static_cast<u8>(mGameDataStringCounterName_d.cstr()[0]) !=
        detail::readGlobal<u8>(0x10263a00u)) {
        auto* gd = detail::readGlobalPtr<void>(0x1046d5b0u);
        if (!gd)
            return false;
        const u32 count = botw::abi::call<u32>(0x02a3a760u, mgr, boss_id);
        botw::abi::call<void>(0x0320400cu, gd, count, &mGameDataStringCounterName_d);
    }
    return true;
}

bool CurseRRematchCount::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e68u, 0x10486e6cu, 0x1000c0b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c0a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c094u>>(type);
}

BOTW_EXPORT(0x020716a4, &CurseRRematchCount::loadParams_);

BOTW_EXPORT(0x020714f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207154c, &CurseRRematchCount::oneShot_);
BOTW_EXPORT(0x0207169c, &CurseRRematchCount::init_);
BOTW_EXPORT(0x02071eac, &CurseRRematchCount::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
