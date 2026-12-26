// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonThrowFireBall.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initEmptySafeString(void* base, s32 offset) {
    detail::writeGuestPtr(base, offset, 0x10263a00u);
    detail::writeGuestPtr(base, offset + 4, 0x10263910u);
}

} // namespace

GanonThrowFireBall* GanonThrowFireBall::construct(GanonThrowFireBall* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GanonThrowFireBall*>(detail::allocObject(0x88u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10060724u);

    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0u);
    initEmptySafeString(self, 0x1c);
    initEmptySafeString(self, 0x24);
    detail::writeField<u32>(self, 0x2c, 0u);
    detail::writeField<u32>(self, 0x30, 0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x4c));
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x1006069cu));

    void* str5c = detail::addOffset(self, 0x5c);
    detail::writeField<u32>(str5c, 0x0, detail::guestAddrOf(detail::addOffset(str5c, 0x0c)));
    detail::writeField<s32>(str5c, 0x8, 32);
    detail::writeGuestPtr(str5c, 0x4, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, str5c);
    detail::writeGuestPtr(str5c, 0x4, 0x100605e4u);
    detail::writeField<u8>(str5c, 0x0c, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(str5c, 0x4, 0x10060614u);
    return self;
}

void GanonThrowFireBall::loadParams_() {
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mFireBallScale_s, "FireBallScale");
    getStaticParam(&mBallAppearOffset_s, "BallAppearOffset");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mThrowPartsName_d, "ThrowPartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool GanonThrowFireBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fc0u, 0x10488fc4u, 0x1006064cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100605d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100605c4u>>(type);
}

void GanonThrowFireBall::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x022471b0u, this, 0u);
}

void GanonThrowFireBall::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x47u, 0u, 0u, 0u);
    if (res_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_2 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        botw::abi::call<void>(0x02247570u, this, 0u);
        u32 res_3 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_3 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

bool GanonThrowFireBall::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x02246f5c, &GanonThrowFireBall::construct);
BOTW_EXPORT(0x02247508, &GanonThrowFireBall::enter_);
BOTW_EXPORT(0x022477a8, &GanonThrowFireBall::calc_);
BOTW_EXPORT(0x0224870c, &GanonThrowFireBall::isFinished);
BOTW_EXPORT(0x02247820, &GanonThrowFireBall::loadParams_);
BOTW_EXPORT(0x02248650, &GanonThrowFireBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
