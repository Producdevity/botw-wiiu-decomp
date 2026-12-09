// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeEmotion.h"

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

BOTW_EXPORT(0x02135b64, &ChangeEmotion::loadParams_);

BOTW_EXPORT(0x02135a9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02135b5c, &ChangeEmotion::init_);
BOTW_EXPORT(0x02136258, &ChangeEmotion::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
