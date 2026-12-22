// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniViewWait.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

GuardianMiniViewWait* GuardianMiniViewWait::construct(GuardianMiniViewWait* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<GuardianMiniViewWait*>(detail::allocObject(0x6cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0295f56cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1010c5b8u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u32>(self, 0x44, 0u);
    for (s32 off = 0x48; off <= 0x60; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x68, 0u);
    return self;
}

void GuardianMiniViewWait::loadParams_() {
    botw::abi::call<void>(0x0295f99cu, this); // base::loadParams_
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mArm1NodeName_s, "Arm1NodeName");
    getStaticParam(&mArm2NodeName_s, "Arm2NodeName");
    getStaticParam(&mArm3NodeName_s, "Arm3NodeName");
    getStaticParam(&mIsPartialBind_s, "IsPartialBind");
}

void GuardianMiniViewWait::leave_() {}

bool GuardianMiniViewWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c504u, 0x1048c508u, 0x1010c4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x1010c4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010c4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010c4a0u>>(type);
}

BOTW_EXPORT(0x0269fb18, &GuardianMiniViewWait::construct);
BOTW_EXPORT(0x0269fc90, &GuardianMiniViewWait::loadParams_);

BOTW_EXPORT(0x0269fc30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0269fc8c, &GuardianMiniViewWait::leave_);
BOTW_EXPORT(0x026a066c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a07a4, &GuardianMiniViewWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
