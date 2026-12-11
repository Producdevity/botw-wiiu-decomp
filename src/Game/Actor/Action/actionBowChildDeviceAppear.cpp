// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildDeviceAppear.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct BowChildActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBodyA{};
    gptr<void> mBodyB{};
};
BOTW_CHECK_OFFSET(BowChildActorView, mBodyA, 0xf4);
BOTW_CHECK_OFFSET(BowChildActorView, mBodyB, 0xf8);

} // namespace

void BowChildDeviceAppear::leave_() {
    auto* actor = reinterpret_cast<BowChildActorView*>(detail::ptrOf(mActor));
    if (void* body_a = detail::ptrOf(actor->mBodyA); body_a != nullptr)
        botw::abi::call<void>(0x0348799cu, body_a);
    actor = reinterpret_cast<BowChildActorView*>(detail::ptrOf(mActor));
    if (void* body_b = detail::ptrOf(actor->mBodyB); body_b != nullptr)
        botw::abi::call<void>(0x0348799cu, body_b);
    void* comp = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (comp != nullptr)
        botw::abi::call<void>(0x03198230u, comp, 0u);
}

void BowChildDeviceAppear::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mEndTime_s, "EndTime");
}

bool BowChildDeviceAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ac0u, 0x10487abcu, 0x10027ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10027b88u>>(type);
}

BOTW_EXPORT(0x02127460, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02127720, &BowChildDeviceAppear::leave_);
BOTW_EXPORT(0x02127798, &BowChildDeviceAppear::loadParams_);
BOTW_EXPORT(0x02127900, &BowChildDeviceAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
