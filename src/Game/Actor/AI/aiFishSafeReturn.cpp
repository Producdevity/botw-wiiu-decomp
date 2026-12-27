// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFishSafeReturn.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void FishSafeReturn::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mDivePercent_s, "DivePercent");
    getStaticParam(&mAllowReturnThreatDist_s, "AllowReturnThreatDist");
    getDynamicParam(&mIsEscape_d, "IsEscape");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool FishSafeReturn::init_(sead::Heap* heap) { return true; }

void FishSafeReturn::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u) {
        return;
    }
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    ActionBase* child = detail::vcallAt<ActionBase*>(this, 0x0c, 0xd4);
    if (child == nullptr) {
        setFailed();
        return;
    }

    auto isCurrentChild = [this](u32 guest_name_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_name_addr));
        return botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 0u;
    };

    if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
        if (isCurrentChild(0x100f6dd4u)) {
            setFinished();
            return;
        }
        if (isCurrentChild(0x100f6ddcu)) {
            void* target_pos = botw::abi::call<void*>(0x02b62a40u);
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100f6decu));
            botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x026144f0u});
            child->setDynamicParamImpl<0x026149d0u>(target_pos, key.ptr(), pmf.ptr());

            if (detail::readField<u8>(detail::ptrOf(mIsEscape_d), 0x0) == 0u) {
                botw::abi::call<void>(0x02613b88u, this);
                return;
            }
            void* actor = detail::ptrOf(mActor);
            botw::GuestLocal<sead::Vector3f> pos{};
            detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
            detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
            detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
            if (botw::abi::call<u32>(0x02613554u, this, pos.ptr()) == 0u) {
                botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100f6dfcu), 0u);
                return;
            }
            botw::abi::call<void>(0x02613654u, this);
            return;
        }
        if (isCurrentChild(0x100f6de4u)) {
            if (detail::readField<u8>(detail::ptrOf(mIsEscape_d), 0x0) == 0u) {
                if (botw::abi::call<u32>(0x02613b98u, this) == 0u) {
                    botw::abi::call<void>(0x02613460u, this);
                    return;
                }
                botw::abi::call<void>(0x02613b88u, this);
                return;
            }
            botw::abi::call<void>(0x02613654u, this);
            return;
        }
        if (isCurrentChild(0x100f6dfcu)) {
            botw::GuestLocal<detail::LocalStorage<0x684u>> param_pack{};
            botw::abi::call<void>(0x0420cbd8u, param_pack.ptr(), 0x20u, 0x34u, 0x02614558u);
            detail::writeField<u32>(param_pack.ptr(), 0x680, 0u);

            botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x100f6e14u));
            botw::abi::call<void>(0x030ec7dcu, param_pack.ptr(), &mReturnPos, key1.ptr(),
                                  0xffffffffu);

            botw::GuestLocal<sead::SafeString> key2(sead::SafeString::fromGuestAddr(0x100f6e2cu));
            botw::abi::call<void>(0x030ec7dcu, param_pack.ptr(), detail::globalPtr(0x10549df4u),
                                  key2.ptr(), 0xffffffffu);

            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100f6e20u),
                                  param_pack.ptr());
            botw::abi::call<void>(0x0420cd64u, param_pack.ptr(), 0x20u, 0x34u, 0x026145f4u, 0u, 0u);
            return;
        }
        if (isCurrentChild(0x100f6e20u)) {
            void* pos_ptr = botw::abi::call<void*>(0x02b62a40u);
            botw::abi::call<void>(0x03c6fcc8u, &mReturnPos, pos_ptr);
            if (detail::readField<u8>(detail::ptrOf(mIsEscape_d), 0x0) == 0u &&
                botw::abi::call<u32>(0x02613b98u, this) != 0u) {
                botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100f6e3cu), 0u);
                return;
            }
            void* actor = detail::ptrOf(mActor);
            botw::abi::call<void>(0x0339bd70u, actor);
            botw::GuestLocal<sead::SafeString> act_name(
                sead::SafeString::fromGuestAddr(0x100f6e50u));
            botw::abi::call<void>(0x0339bd38u, actor, act_name.ptr());
            return;
        }
        if (isCurrentChild(0x100f6e3cu)) {
            setFinished();
            return;
        }
    }

    if (!isCurrentChild(0x100f6dd4u) && !isCurrentChild(0x100f6de4u)) {
        if (!isCurrentChild(0x100f6ddcu)) {
            botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
        }
        return;
    }

    if (detail::readField<u8>(detail::ptrOf(mIsEscape_d), 0x0) != 0u) {
        botw::abi::call<void>(0x02613654u, this);
    }
}

void FishSafeReturn::leave_() {}

bool FishSafeReturn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf88u, 0x1048bf84u, 0x100f6d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f6d34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f6d24u>>(type);
}

BOTW_EXPORT(0x0261414c, &FishSafeReturn::loadParams_);

BOTW_EXPORT(0x0261336c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02613458, &FishSafeReturn::init_);
BOTW_EXPORT(0x02613bec, &FishSafeReturn::calc_);
BOTW_EXPORT(0x02614148, &FishSafeReturn::leave_);
BOTW_EXPORT(0x02614b64, &FishSafeReturn::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
