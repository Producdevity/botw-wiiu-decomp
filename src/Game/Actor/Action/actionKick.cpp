// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKick.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct KickActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
};
BOTW_CHECK_OFFSET(KickActorView, mSub394, 0x394);

} // namespace

bool Kick::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489818u, 0x10489814u, 0x10074f04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10074ef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10074ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10074ed4u>>(type);
}

bool Kick::init_(sead::Heap* heap) { return true; }

void Kick::calc_() {
    botw::abi::call<void>(0x022c319cu, this);
    const u32 state = static_cast<u32>(mState);
    if (state == 0u) {
        botw::abi::call<void>(0x022c3254u, this);
        auto* actor = reinterpret_cast<KickActorView*>(detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> key;
        *key.ptr() = *detail::globalPtr<sead::SafeString>(0x10074eccu);
        if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(actor->mSub394), 71, 0, 0, 0, key.ptr(),
                                 1) != 0u) {
            if (botw::abi::call<u32>(0x022c3654u, this) != 0u) {
                botw::abi::call<void>(0x022c36d0u, this);
                mHitSuccess = 1;
                mState = 1u;
            } else {
                mHitSuccess = 0;
                mState = 1u;
            }
        }
    } else if (state == 1u) {
        botw::abi::call<void>(0x022c3974u, this);
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0, 0) != 0u) {
        if (static_cast<u8>(mHitSuccess) != 0u) {
            detail::setFinished(this);
        } else {
            detail::setFailed(this);
        }
    }
}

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
BOTW_EXPORT(0x022c39cc, &Kick::calc_);
BOTW_EXPORT(0x022c3b20, &Kick::loadParams_);

} // namespace uking::action
