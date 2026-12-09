// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNpcTebaRoot.h"

namespace uking::ai {

bool NpcTebaRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ced8u, 0x1048cedcu, 0x10132540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10132530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132520u>>(type);
}

bool NpcTebaRoot::init_(sead::Heap* heap) { return true; }

void NpcTebaRoot::loadParams_() {
    getStaticParam(&mShowMessageLockonMinInterval_s, "ShowMessageLockonMinInterval");
    getStaticParam(&mApproachPlayerHeight_s, "ApproachPlayerHeight");
    getStaticParam(&mShowMessageDoDist_s, "ShowMessageDoDist");
}

BOTW_EXPORT(0x027cbad4, &NpcTebaRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027cafa8, &NpcTebaRoot::init_);
BOTW_EXPORT(0x027cb718, &NpcTebaRoot::loadParams_);

} // namespace uking::ai
