// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleAzitoNoMemberDemo.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

AssassinMiddleAzitoNoMemberDemo*
AssassinMiddleAzitoNoMemberDemo::construct(AssassinMiddleAzitoNoMemberDemo* self,
                                           const InitArg* arg) {
    if (!self) {
        self = static_cast<AssassinMiddleAzitoNoMemberDemo*>(detail::allocObject(0x94u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100cffe4u);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);

    detail::writeGuestPtr(self, 0x48, 0x100cff40u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x28));
    detail::writeField<u32>(self, 0x34, 0xffffffffu);
    detail::writeField<u32>(self, 0x38, 0xffffffffu);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u8>(self, 0x44, 0u);
    detail::writeGuestPtr(self, 0x48, 0x101acf10u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x4c));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x58));
    detail::writeField<u32>(self, 0x64, 0x7fffffffu);
    detail::writeField<u32>(self, 0x68, 0u);
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0x78, 0u);
    detail::writeField<u32>(self, 0x7c, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x100cff60u);
    detail::writeField<u32>(self, 0x80, f_val);
    detail::writeField<u32>(self, 0x84, 0u);
    detail::writeField<u32>(self, 0x88, 0u);
    detail::writeField<u8>(self, 0x8c, 0u);
    detail::writeField<u32>(self, 0x90, f_val);
    return self;
}

bool AssassinMiddleAzitoNoMemberDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4b8u, 0x1048b4bcu, 0x100cff20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cff10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cff00u>>(type);
}

bool AssassinMiddleAzitoNoMemberDemo::init_(sead::Heap* heap) { return true; }

void AssassinMiddleAzitoNoMemberDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mIsDemoBlocked = 0u;
    botw::abi::call<void>(0x0378da14u, mMessageHandler);
    virtualCallThis<void>(this, 0x48u, 2u, mMessageHandler);

    const s32 a = static_cast<s32>(*mDelayTimeMin_s);
    const s32 b = static_cast<s32>(*mDelayTimeMax_s);
    const s32 lo = a < b ? a : b;
    const s32 hi = b > a ? b : a;
    mDelayMin = lo;
    mDelayMax = hi;
    if (static_cast<u32>(lo) == static_cast<u32>(hi)) {
        mDelayFlag = 0u;
        mDelayTimer = static_cast<f32>(lo);
    } else {
        const u32 span = static_cast<u32>(hi) - static_cast<u32>(lo);
        const u32 val = randomU32(globalRandom(), span) + static_cast<u32>(lo);
        mDelayFlag = 0u;
        mDelayTimer = static_cast<f32>(static_cast<s32>(val));
    }
    botw::abi::call<void>(0x024fa3d0u, this);
}

void AssassinMiddleAzitoNoMemberDemo::leave_() {
    virtualCall<void>(rawPtr(mActor), 0x0e8u, 92u, 0u, 0.0f);
}

bool AssassinMiddleAzitoNoMemberDemo::handleMessage_(const ksys::Message& msg) {
    if (!aiIsCurrentChildRaw(this, rodataStr<0x100cffccu>("待機")) || mIsDemoBlocked != 0)
        return false;
    return botw::abi::call<bool>(0x02b33a1cu, mMessageHandler, &msg);
}

void AssassinMiddleAzitoNoMemberDemo::loadParams_() {
    getStaticParam(&mDelayTimeMin_s, "DelayTimeMin");
    getStaticParam(&mDelayTimeMax_s, "DelayTimeMax");
}

BOTW_EXPORT(0x024fa110, &AssassinMiddleAzitoNoMemberDemo::construct);
BOTW_EXPORT(0x024faea0, &AssassinMiddleAzitoNoMemberDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024fa3c8, &AssassinMiddleAzitoNoMemberDemo::init_);
BOTW_EXPORT(0x024fa3e0, &AssassinMiddleAzitoNoMemberDemo::enter_);
BOTW_EXPORT(0x024fa9b8, &AssassinMiddleAzitoNoMemberDemo::leave_);
BOTW_EXPORT(0x024fa9d8, &AssassinMiddleAzitoNoMemberDemo::loadParams_);
BOTW_EXPORT(0x024faa4c, &AssassinMiddleAzitoNoMemberDemo::handleMessage_);

} // namespace uking::ai
