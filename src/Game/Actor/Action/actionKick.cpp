// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKick.h"

namespace uking::action {

bool Kick::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489818u, 0x10489814u, 0x10074f04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10074ef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10074ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10074ed4u>>(type);
}

bool Kick::init_(sead::Heap* heap) { return true; }

void Kick::loadParams_() {
    getStaticParam(&mPower_s, "Power");
    getStaticParam(&mUpRate_s, "UpRate");
    getStaticParam(&mDirAngle_s, "DirAngle");
    getStaticParam(&mCanKickArea_s, "CanKickArea");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x022c3ff0, &Kick::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022c30cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c3120, &Kick::init_);
BOTW_EXPORT(0x022c3b20, &Kick::loadParams_);

} // namespace uking::action
