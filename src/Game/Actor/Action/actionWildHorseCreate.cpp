// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWildHorseCreate.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseInfoMgrView {
    BOTW_PAD(0x00, 0x11c);
    be<u32> mInitialized{};
};
BOTW_CHECK_OFFSET(HorseInfoMgrView, mInitialized, 0x11c);

} // namespace

bool WildHorseCreate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aff8u, 0x1048affcu, 0x100bc970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc950u>>(type);
}

void WildHorseCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* mgr = detail::readGlobalPtr<HorseInfoMgrView>(0x1047c318u);
    if (!mgr || static_cast<u32>(mgr->mInitialized) == 0)
        return;
    botw::GuestLocal<sead::SafeString> name("GameRomHorse01");
    f32 radius = botw::abi::call<f32>(0x03143a18u, name.ptr(), 1.0f);
    mCreateRadiusSq = radius * radius;
}

void WildHorseCreate::loadParams_() {
    getStaticParam(&mMinCreateNum_s, "MinCreateNum");
    getStaticParam(&mMaxCreateNum_s, "MaxCreateNum");
    getMapUnitParam(&mWildHorseCreateNum_m, "WildHorseCreateNum");
}

BOTW_EXPORT(0x02464070, &WildHorseCreate::enter_);
BOTW_EXPORT(0x02465344, &WildHorseCreate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02464f10, &WildHorseCreate::loadParams_);

} // namespace uking::action
