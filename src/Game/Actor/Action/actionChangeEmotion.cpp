// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeEmotion.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ChangeEmotion::loadParams_() {
    getDynamicParam(&mIsOnlyFace_d, "IsOnlyFace");
    getDynamicParam(&mEmotionType_d, "EmotionType");
}

bool ChangeEmotion::init_(sead::Heap* heap) { return true; }

bool ChangeEmotion::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b90u, 0x10487b94u, 0x10029bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029be8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029bd8u>>(type);
}

bool ChangeEmotion::oneShot_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsOnlyFace_d), 0x0);
    if (val_1 != 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
        botw::abi::call<void>(0x0370ee34u, val_2, 0x38u, &mEmotionType_d, 0x0u);
        return true;
    }
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::call<void>(0x0370ee34u, val_3, 0x37u, &mEmotionType_d, 0x0u);
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::call<void>(0x0370ee34u, val_4, 0x38u, &mEmotionType_d, 0x0u);
    return true;
}

BOTW_EXPORT(0x02135af0, &ChangeEmotion::oneShot_);
BOTW_EXPORT(0x02135b64, &ChangeEmotion::loadParams_);

BOTW_EXPORT(0x02135a9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02135b5c, &ChangeEmotion::init_);
BOTW_EXPORT(0x02136258, &ChangeEmotion::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
