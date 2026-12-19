// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWillBallOperated.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct WillBallActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> flags364;
};
BOTW_CHECK_OFFSET(WillBallActorView, flags364, 0x364);

} // namespace

bool WillBallOperated::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2b8u, 0x1048e2b4u, 0x101727a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172780u>>(type);
}

bool WillBallOperated::init_(sead::Heap* heap) { return true; }

void WillBallOperated::loadParams_() {
    getDynamicParam(&mWaitTime_d, "WaitTime");
    getDynamicParam(&mCommand_d, "Command");
    getDynamicParam(&mBasePos_d, "BasePos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mWarpDist_s, "WarpDist");
    getStaticParam(&mAttakedChangeDist_s, "AttakedChangeDist");
    getStaticParam(&mIsAttackedTimeAffect_s, "IsAttackedTimeAffect");
}

bool WillBallOperated::handleMessage_(const ksys::Message& message) {
    if (mFlag5c != 0u)
        return false;
    if (!botw::abi::call<bool>(0x02b38338u, mReceiver40, &message))
        return false;
    auto* actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
    actor->flags364 = static_cast<u32>(actor->flags364) & ~0x01000000u;
    mTimer3c = static_cast<f32>(static_cast<s32>(mIntA0));
    return true;
}

WillBallOperated* WillBallOperated::construct(WillBallOperated* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<WillBallOperated*>(detail::allocObject(0xb0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101729d0u);

    for (s32 off = 0x20; off <= 0x38; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10172800u));

    detail::writeGuestPtr(self, 0x60, 0x101727c0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x40));
    detail::writeField<u32>(self, 0x4c, 0xffffffffu);
    detail::writeField<u32>(self, 0x50, 0xffffffffu);
    detail::writeField<u32>(self, 0x54, 0u);
    detail::writeField<u32>(self, 0x58, 0u);
    detail::writeField<u8>(self, 0x5c, 0u);
    detail::writeGuestPtr(self, 0x60, 0x101ad830u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x64));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x70));
    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x7c + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    for (s32 off = 0xa0; off <= 0xac; off += 4)
        detail::writeField<u32>(self, off, 0u);
    return self;
}

BOTW_EXPORT(0x02976f50, &WillBallOperated::construct);
BOTW_EXPORT(0x02979a08, &WillBallOperated::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029771f4, &WillBallOperated::init_);
BOTW_EXPORT(0x02978b64, &WillBallOperated::loadParams_);
BOTW_EXPORT(0x02979060, &WillBallOperated::handleMessage_);

} // namespace uking::ai
