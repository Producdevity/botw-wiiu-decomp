// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCutGrass.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

void CutGrass::calc() {
    auto* mgr = detail::readGlobalPtr<void>(0x1047bf14u);
    if (mgr == nullptr || (detail::readField<u32>(mgr, 0x944) & 2u) == 0u)
        return;

    botw::GuestLocal<sead::Vector3f> pos(actorView(mActor)->getPosition());
    auto* grass = botw::abi::call<void*>(0x036f3c04u, mgr);
    const f32 range = *mCutRange_s;
    const f32 intensity = *mIntensity_s;
    if (detail::readBool(*mIsCallEffect_s))
        botw::abi::call<void>(
            0x037004f0u, grass, pos.ptr(),
            static_cast<u32>(detail::readField<u8>(detail::ptrOf(mIsCallEffect_s), 0)), 0u, 1u,
            range, intensity);
    else
        botw::abi::call<void>(0x036ffaecu, grass, pos.ptr(), 0u, range, intensity);
}

BOTW_EXPORT(0x029b57cc, &CutGrass::calc);

} // namespace uking::behavior
