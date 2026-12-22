// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCalcVecLengthToGameData.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const gptr<T>& ptr) noexcept { return static_cast<T*>(ptr); }
#endif

} // namespace

bool CalcVecLengthToGameData::oneShot_() {
    void* gdm = detail::readGlobalPtr(0x1046d5b0u);
    if (!gdm) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return false;
    }

    botw::GuestLocal<sead::Vector3f> vec;
    std::memcpy(vec.ptr(), detail::globalPtr<u8>(0x10549dd0u), sizeof(sead::Vector3f));
    void* flag_mgr = detail::readPtr(detail::readPtr(gdm, 0x710), 0x00);
    const u8 flag_714 = detail::readField<u8>(gdm, 0x714);
    if (botw::abi::call<s32>(0x0320fcd0u, flag_mgr, vec.ptr(), &mGameDataVec3fSrcName_d,
                             static_cast<u32>(flag_714), 1u) != 0) {
        if (!rawPtr(mCalcY_d))
            vec->y = detail::readGlobal<f32>(0x10028b18u);
        const f32 len = botw::abi::call<f32>(0x03c6fcf0u, vec.ptr());
        botw::abi::call<void>(0x032040f0u, gdm, &mGameDataFloatToName_d, len);
    }
    return true;
}

void CalcVecLengthToGameData::loadParams_() {
    getDynamicParam(&mCalcY_d, "CalcY");
    getDynamicParam(&mGameDataVec3fSrcName_d, "GameDataVec3fSrcName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
}

bool CalcVecLengthToGameData::init_(sead::Heap* heap) { return true; }

bool CalcVecLengthToGameData::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b10u, 0x10487b14u, 0x10028b08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10028af8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10028ae8u>>(type);
}

BOTW_EXPORT(0x02130850, &CalcVecLengthToGameData::loadParams_);

BOTW_EXPORT(0x02130710, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02130764, &CalcVecLengthToGameData::oneShot_);
BOTW_EXPORT(0x02130848, &CalcVecLengthToGameData::init_);
BOTW_EXPORT(0x0213103c, &CalcVecLengthToGameData::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
