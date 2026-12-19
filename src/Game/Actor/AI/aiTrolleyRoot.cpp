// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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

TrolleyRoot* TrolleyRoot::construct(TrolleyRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<TrolleyRoot*>(detail::allocObject(0x9cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1016c454u);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);

    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x2c + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10463458u));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x3c));

    detail::writeGuestPtr(self, 0x68, 0x1016c310u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x48));
    detail::writeField<u32>(self, 0x54, 0xffffffffu);
    detail::writeField<u32>(self, 0x58, 0xffffffffu);
    detail::writeField<u32>(self, 0x5c, 0u);
    detail::writeField<u32>(self, 0x60, 0u);
    detail::writeField<u8>(self, 0x64, 0u);
    detail::writeGuestPtr(self, 0x68, 0x101acf38u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x6c));
    detail::writeField<u32>(self, 0x78, 0u);

    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x7c + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    detail::writeField<u32>(self, 0x88, 0u);

    detail::writeGuestPtr(self, 0x8c, 0x1016c340u);
    detail::writeField<u32>(self, 0x90, detail::guestAddrOf(self));
    detail::writeField<u32>(self, 0x94, 0x0000ffffu);
    detail::writeField<u32>(self, 0x98, 0x029436e8u);
    detail::writeGuestPtr(self, 0x8c, 0x1016c358u);
    return self;
}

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

BOTW_EXPORT(0x02941c70, &TrolleyRoot::construct);
BOTW_EXPORT(0x02941f78, &TrolleyRoot::init_);
BOTW_EXPORT(0x029444a8, &TrolleyRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0294361c, &TrolleyRoot::leave_);
BOTW_EXPORT(0x02943620, &TrolleyRoot::loadParams_);

} // namespace uking::ai
