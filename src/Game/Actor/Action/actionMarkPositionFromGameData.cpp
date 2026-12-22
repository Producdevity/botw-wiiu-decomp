// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMarkPositionFromGameData.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool MarkPositionFromGameData::oneShot_() {
    void* gdm = detail::readGlobalPtr(0x1046d5b0u);
    void* flag_mgr = detail::readPtr(detail::readPtr(gdm, 0x710), 0x00);
    const u8 flag_714 = detail::readField<u8>(gdm, 0x714);
    botw::GuestLocal<sead::Vector3f> pos{};
    botw::abi::call<void>(0x0320fcd0u, flag_mgr, pos.ptr(), &mGameDataVec3_d,
                          static_cast<u32>(flag_714), 1u);
    botw::abi::call<void>(0x02ea8710u, detail::readGlobalPtr(0x104698f8u), pos.ptr());
    return true;
}

void MarkPositionFromGameData::loadParams_() {
    getDynamicParam(&mPinColorIdx_d, "PinColorIdx");
    getDynamicParam(&mGameDataVec3_d, "GameDataVec3");
}

bool MarkPositionFromGameData::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a50u, 0x10489a54u, 0x1007bfa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007bf90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007bf80u>>(type);
}

BOTW_EXPORT(0x022f5070, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f50c4, &MarkPositionFromGameData::oneShot_);
BOTW_EXPORT(0x022f5120, &MarkPositionFromGameData::loadParams_);
BOTW_EXPORT(0x022f59e8, &MarkPositionFromGameData::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
