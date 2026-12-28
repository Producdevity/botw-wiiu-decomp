// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormCircleMoveTarget.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void SandwormCircleMoveTarget::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mRadiusMargin_s, "RadiusMargin");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mFrontCheckLength_s, "FrontCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SandwormCircleMoveTarget::init_(sead::Heap* heap) { return true; }

void SandwormCircleMoveTarget::calc_() {
    botw::abi::call<void>(0x028810d8u, this);
    botw::abi::call<void>(0x02881114u, this);

    if (static_cast<f32>(mTimerValue) > static_cast<f32>(botw::global_at<be<f32>, 0x1014cd48u>())) {
        botw::abi::call<void>(0x03125264u, &mTimerActor);
    }

    auto* child = vcallGetCurrentChild();
    if (virtualCall<u32>(child, 0x0Cu, 4u) != 0u || virtualCall<u32>(child, 0x0Cu, 3u) != 0u) {
        if (virtualCall<u32>(child, 0x0Cu, 4u) != 0u) {
            botw::abi::call<void>(0x02881354u, this);
            botw::abi::call<void>(0x02880f38u, this);
        } else {
            setFailed();
        }
    } else if (virtualCall<u32>(child, 0x0Cu, 5u) != 0u) {
        botw::GuestLocal<sead::SafeString> key_68(sead::SafeString::fromGuestAddr(0x1014cd68u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_68.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x0287f72cu, this) != 2u) {
                botw::abi::call<void>(0x02880f38u, this);
                return;
            }
        } else {
            botw::GuestLocal<sead::SafeString> key_80(sead::SafeString::fromGuestAddr(0x1014cd80u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_80.ptr()) != 0u &&
                botw::abi::call<u32>(0x0287f72cu, this) != 0u) {
                botw::abi::call<void>(0x02880f38u, this);
                return;
            }
        }
    }

    botw::GuestLocal<sead::SafeString> key_60(sead::SafeString::fromGuestAddr(0x1014cd60u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_60.ptr()) != 0u) {
        botw::abi::call<void>(0x02881460u, this);
        botw::GuestLocal<sead::Vector3f> pos;
        botw::abi::call<void>(0x02880a80u, this, pos.ptr(), static_cast<f32>(mAngle),
                              static_cast<f32>(mTargetRadius));
        botw::abi::call<void>(0x0288175cu, this, pos.ptr());
        return;
    }

    botw::GuestLocal<sead::SafeString> key_68b(sead::SafeString::fromGuestAddr(0x1014cd68u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_68b.ptr()) != 0u) {
        botw::GuestLocal<sead::Vector3f> vec;
        if (botw::abi::call<u32>(0x0287f93cu, this, vec.ptr()) != 0u) {
            botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
            setter->delta = 0;
            setter->index = -1;
            setter->fn_or_vptr_off = 0x02882150u;
            botw::GuestLocal<sead::SafeString> key_74(sead::SafeString::fromGuestAddr(0x1014cd74u));
            child->setDynamicParamImpl<0x028824a0u>(vec.ptr(), key_74.ptr(), setter.ptr());
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> key_80b(sead::SafeString::fromGuestAddr(0x1014cd80u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_80b.ptr()) != 0u) {
        botw::GuestLocal<sead::Vector3f> vec;
        botw::abi::call<void>(0x0287fad4u, this, vec.ptr());
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
        setter->delta = 0;
        setter->index = -1;
        setter->fn_or_vptr_off = 0x02882150u;
        botw::GuestLocal<sead::SafeString> key_74(sead::SafeString::fromGuestAddr(0x1014cd74u));
        child->setDynamicParamImpl<0x028824a0u>(vec.ptr(), key_74.ptr(), setter.ptr());
    }
}

void SandwormCircleMoveTarget::leave_() {}

bool SandwormCircleMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d83cu, 0x1048d838u, 0x1014cc6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014cc5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014cc4cu>>(type);
}

BOTW_EXPORT(0x02881cc0, &SandwormCircleMoveTarget::loadParams_);

BOTW_EXPORT(0x0287f6d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0287f724, &SandwormCircleMoveTarget::init_);
BOTW_EXPORT(0x028818ac, &SandwormCircleMoveTarget::calc_);
BOTW_EXPORT(0x02881cbc, &SandwormCircleMoveTarget::leave_);
BOTW_EXPORT(0x02882634, &SandwormCircleMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
