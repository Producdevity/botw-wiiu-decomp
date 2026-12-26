// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWeaponTrueFormEftCtrl.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool WeaponTrueFormEftCtrl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aff0u, 0x1048aff4u, 0x100bc7b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc7a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc790u>>(type);
}

bool WeaponTrueFormEftCtrl::init_(sead::Heap* heap) { return true; }

void WeaponTrueFormEftCtrl::loadParams_() {
    getStaticParam(&mTransformKey_s, "TransformKey");
    getStaticParam(&mTrueFormKey_s, "TrueFormKey");
}

void WeaponTrueFormEftCtrl::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x024635c0u, this);
    if (res_1 != 0) {
        botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x1cu, 1u, 0u);
        mFlags.set(Flag_Changeable);
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x030ea2f4u, this);
    if (res_3 != 0) {
        detail::vcallAt<void>(&mTrueFormKey_s, 0x4, 0x1c);
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                              detail::readPtr(&mTrueFormKey_s, 0x0), 0x2u,
                              detail::fieldPtr(this, 0x20));
        botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x1cu, 1u, 0u);
        mFlags.set(Flag_Changeable);
        return;
    } else {
        detail::vcallAt<void>(&mTransformKey_s, 0x4, 0x1c);
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                              detail::readPtr(&mTransformKey_s, 0x0), 0x2u, 0x0u);
        detail::vcallAt<void>(&mTrueFormKey_s, 0x4, 0x1c);
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                              detail::readPtr(&mTrueFormKey_s, 0x0), 0x2u,
                              detail::fieldPtr(this, 0x20));
        botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x1cu, 1u, 0u);
        mFlags.set(Flag_Changeable);
        return;
    }
}

void WeaponTrueFormEftCtrl::calc_() {
    if (botw::abi::call<u32>(0x024635c0u, this) == 0u) {
        if (botw::abi::call<u32>(0x0383f634u, detail::fieldPtr(this, 0x20)) == 0u) {
            detail::vcallAt<void>(&mTrueFormKey_s, 0x4, 0x1c);
            botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), mTrueFormKey_s.cstr(), 2u,
                                  detail::fieldPtr(this, 0x20));
        }
        return;
    }

    if (botw::abi::call<u32>(0x0383f634u, detail::fieldPtr(this, 0x20)) == 0u)
        return;

    if (void* ev1 = detail::readPtr(this, 0x20)) {
        if (detail::readField<u32>(ev1, 0xc) == detail::readField<u32>(this, 0x24)) {
            void* user = detail::readPtr(ev1, 0x10);
            const u32 arg = detail::readField<u32>(detail::readPtr(ev1, 0x14), 0);
            const void* fmt = detail::globalPtr(0x100bc7f0u);
            botw::abi::call<void>(0x03b9f470u, user, fmt, arg);
            void* ev1_cur = detail::readPtr(this, 0x20);
            const u32 arg_cur = detail::readField<u32>(detail::readPtr(ev1_cur, 0x14), 0);
            botw::abi::call<void>(0x03ba12a8u, user, ev1_cur, fmt, arg_cur);
            botw::abi::call<void>(0x03b95524u, detail::readPtr(this, 0x20));
        }
    }

    if (void* ev2 = detail::readPtr(this, 0x28)) {
        if (detail::readField<u32>(ev2, 0xc) == detail::readField<u32>(this, 0x2c)) {
            void* user = detail::readPtr(ev2, 0x10);
            const u32 arg = detail::readField<u32>(detail::readPtr(ev2, 0x14), 0);
            const void* fmt = detail::globalPtr(0x100bc808u);
            botw::abi::call<void>(0x03b9f470u, user, fmt, arg);
            void* ev2_cur = detail::readPtr(this, 0x28);
            const u32 arg_cur = detail::readField<u32>(detail::readPtr(ev2_cur, 0x14), 0);
            botw::abi::call<void>(0x03ba12a8u, user, ev2_cur, fmt, arg_cur);
            botw::abi::call<void>(0x03b95ad8u, detail::readPtr(this, 0x28), -1);
        }
    }
}

BOTW_EXPORT(0x02463688, &WeaponTrueFormEftCtrl::enter_);
BOTW_EXPORT(0x0246373c, &WeaponTrueFormEftCtrl::calc_);
BOTW_EXPORT(0x02463c28, &WeaponTrueFormEftCtrl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02463564, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024635b8, &WeaponTrueFormEftCtrl::init_);
BOTW_EXPORT(0x024638e8, &WeaponTrueFormEftCtrl::loadParams_);

} // namespace uking::action
