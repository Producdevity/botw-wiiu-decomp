// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using TrolleyActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x1016c330u>;

struct TrolleyActorView {
    BOTW_PAD(0x0, 0xf4);
    gptr<void> bodyF4;
    BOTW_PAD(0xf8, 0x2a8);
    gptr<void> sub3a0;
    BOTW_PAD(0x3a4, 0x368);
    gptr<void> field70c;
};
BOTW_CHECK_OFFSET(TrolleyActorView, bodyF4, 0xf4);
BOTW_CHECK_OFFSET(TrolleyActorView, sub3a0, 0x3a0);
BOTW_CHECK_OFFSET(TrolleyActorView, field70c, 0x70c);

struct TrolleyConstraintArg {
    gptr<void> bodyA{};
    gptr<void> bodyB{};
    be<u32> field8{};
    be<u8> flagC{};
    be<u8> flagD{};
    u8 padE[2]{};
    be<f32> radius{};
    be<u8> flag14{};
    u8 pad15[3]{};
    std::array<be<u32>, 12> matA{};
    std::array<be<u32>, 12> matB{};
};
BOTW_CHECK_SIZE(TrolleyConstraintArg, 0x78);

} // namespace

bool TrolleyRoot::init_(sead::Heap* heap) {
    auto* actor = reinterpret_cast<TrolleyActorView*>(
        dynamicCast<TrolleyActorTypeNode>(rawPtr(mActor), 0xe8u));
    if (!actor)
        return false;

    void* sub3a0 = rawPtr(actor->sub3a0);
    actor->field70c = &mSub8c;
    if (!sub3a0)
        return false;

    void* body = rawPtr(actor->bodyF4);
    if (!body)
        return false;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1016c374u>("Rail"));
    void* rail_body = botw::abi::call<void*>(0x034c3984u, sub3a0, key.ptr());
    if (!rail_body)
        return false;

    botw::GuestLocal<TrolleyConstraintArg> arg{};
    arg.ptr()->bodyA = body;
    arg.ptr()->bodyB = rail_body;
    arg.ptr()->field8 = 0u;
    arg.ptr()->flagC = 1u;
    arg.ptr()->flagD = 0u;
    arg.ptr()->radius = 10.0f;
    arg.ptr()->flag14 = 1u;
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    arg.ptr()->matA = ident;
    arg.ptr()->matB = ident;
    mConstraint = botw::abi::call<void*>(0x0345c924u, arg.ptr(), heap);
    return true;
}

bool TrolleyRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0e4u, 0x1048e0e0u, 0x1016c2f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016c2e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016c2d0u>>(type);
}

void TrolleyRoot::leave_() {}

void TrolleyRoot::loadParams_() {
    getStaticParam(&mNearGoalDist_s, "NearGoalDist");
    getStaticParam(&mNearGoalLimitSpd_s, "NearGoalLimitSpd");
    getStaticParam(&mNearGoalReduceRate_s, "NearGoalReduceRate");
}

BOTW_EXPORT(0x02941f78, &TrolleyRoot::init_);
BOTW_EXPORT(0x029444a8, &TrolleyRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0294361c, &TrolleyRoot::leave_);
BOTW_EXPORT(0x02943620, &TrolleyRoot::loadParams_);

} // namespace uking::ai
