// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoveToCameraFrontXZ.h"

#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool MoveToCameraFrontXZ::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cd04u, 0x1048cd00u, 0x1012ac90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ac80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012ac70u>>(type);
}

bool MoveToCameraFrontXZ::init_(sead::Heap* heap) { return true; }

void MoveToCameraFrontXZ::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    detail::writeField<u32>(this, 0x48, 0u);
    detail::writeField<u32>(this, 0x44, detail::readGlobal<u32>(0x1012aca0u));

    void* actor = detail::ptrOf(mActor);
    const u32 pos_x = detail::readField<u32>(actor, 0x204);
    const u32 pos_y = detail::readField<u32>(actor, 0x214);
    const u32 pos_z = detail::readField<u32>(actor, 0x224);

    botw::GuestLocal<sead::Vector3f> pos;
    detail::writeField<u32>(pos.ptr(), 0x00, pos_x);
    detail::writeField<u32>(pos.ptr(), 0x04, pos_y);
    detail::writeField<u32>(pos.ptr(), 0x08, pos_z);
    detail::writeField<u32>(this, 0x4c, pos_x);
    detail::writeField<u32>(this, 0x50, pos_y);
    detail::writeField<u32>(this, 0x54, pos_z);

    botw::abi::call<void>(0x0277a210u, this, detail::addOffset(this, 0x4c), pos.ptr());
    const f32 dist =
        botw::abi::call<f32>(0x0277a888u, this, pos.ptr(), detail::addOffset(this, 0x4c));
    const f32 avoid_dist = static_cast<f32>(*detail::ptrOf(mAvoidPlayerDist_s));
    const f32 margin = detail::readGlobal<f32>(0x1012acf4u);
    const f32 threshold = avoid_dist + margin;

    if (!(dist > threshold) &&
        botw::abi::call<u32>(0x0277a9a8u, this, pos.ptr(), detail::addOffset(this, 0x4c)) == 0u) {
        botw::abi::call<void>(0x0277ad18u, this, pos.ptr(), detail::addOffset(this, 0x4c));
        return;
    }
    botw::abi::call<void>(0x0277aa64u, this);
}

void MoveToCameraFrontXZ::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    detail::writeField<u32>(pos.ptr(), 0x00, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(pos.ptr(), 0x04, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(pos.ptr(), 0x08, detail::readField<u32>(actor, 0x224));

    botw::abi::call<void>(0x0277a210u, this, detail::fieldPtr(this, 0x4c), pos.ptr());

    auto isCurrentChildAddr = [this](u32 addr) -> bool {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(addr));
        return botw::abi::call<bool>(0x037b82e8u, this, key.ptr());
    };

    auto* child = vcallGetCurrentChild();
    const bool child_failed = detail::vcallAt<bool>(child, 0x0c, 0x2c);
    if (child_failed || detail::vcallAt<bool>(child, 0x0c, 0x24)) {
        const bool is_cur = isCurrentChildAddr(0x1012ad10u);
        if (detail::vcallAt<bool>(child, 0x0c, 0x2c)) {
            if (is_cur) {
                setFinished();
                return;
            }
            botw::abi::call<void>(0x0277aa64u, this);
            return;
        }
        if (detail::readBool(*detail::ptrOf(mIsSuccessByLineReachable_s)) &&
            botw::abi::call<u32>(0x0277aeb8u, this, pos.ptr()) == 0u &&
            botw::abi::call<u32>(0x0277af30u, this, pos.ptr()) == 0u &&
            botw::abi::call<u32>(0x0277afbcu, this) != 0u) {
            setFinished();
            return;
        }
        setFailed();
        return;
    }

    if (detail::vcallAt<bool>(child, 0x0c, 0x34)) {
        const f32 radius_a = detail::readGlobal<f32>(0x1012acf8u);
        if (botw::abi::call<u32>(0x0277b034u, this, pos.ptr(), radius_a) == 0u) {
            if (isCurrentChildAddr(0x1012ad10u) &&
                detail::readField<s32>(this, 0x48) <
                    static_cast<s32>(*detail::ptrOf(mReverseCount_s))) {
                if (botw::abi::call<u32>(0x0277b280u, this) != 0u) {
                    detail::writeField<u32>(this, 0x44, detail::readGlobal<u32>(0x1012aca0u));
                } else {
                    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x44), radius_a);
                    const f32 max_timer =
                        static_cast<f32>(static_cast<s32>(*detail::ptrOf(mReverseTimer_s)));
                    if (detail::readField<f32>(this, 0x44) > max_timer) {
                        detail::writeField<u32>(this, 0x44, detail::readGlobal<u32>(0x1012aca0u));
                        detail::writeField<s32>(this, 0x48, detail::readField<s32>(this, 0x48) + 1);
                        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1012ad18u),
                                              nullptr);
                        return;
                    }
                }
            }
        } else {
            const f32 radius_b = detail::readGlobal<f32>(0x1012acfcu);
            if (botw::abi::call<u32>(0x0277b034u, this, pos.ptr(), radius_b) != 0u &&
                botw::abi::call<u32>(0x0277aeb8u, this, pos.ptr()) == 0u &&
                botw::abi::call<u32>(0x0277af30u, this, pos.ptr()) == 0u) {
                const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, actor);
                const f32 dx = static_cast<f32>(player_pos->x) - static_cast<f32>(pos->x);
                const f32 dz = static_cast<f32>(player_pos->z) - static_cast<f32>(pos->z);
                const f32 dist_sq = std::fma(dx, dx, dz * dz);
                const f32 scaled = static_cast<f32>(*detail::ptrOf(mDistFromPlayer_s)) *
                                   detail::readGlobal<f32>(0x1012ad00u);
                if (!(dist_sq < scaled * scaled)) {
                    if (!detail::readBool(*detail::ptrOf(mIsSuccessByLineReachable_s)) ||
                        botw::abi::call<u32>(0x0277afbcu, this) != 0u) {
                        setFinished();
                    }
                }
            }
        }

        if (isCurrentChildAddr(0x1012ad10u)) {
            const f32 dist =
                botw::abi::call<f32>(0x0277a888u, this, pos.ptr(), detail::fieldPtr(this, 0x4c));
            const f32 avoid_dist = static_cast<f32>(*detail::ptrOf(mAvoidPlayerDist_s));
            if (!(dist > avoid_dist) && botw::abi::call<u32>(0x0277a9a8u, this, pos.ptr(),
                                                             detail::fieldPtr(this, 0x4c)) == 0u) {
                botw::abi::call<void>(0x0277ad18u, this, pos.ptr(), detail::fieldPtr(this, 0x4c));
                return;
            }
        } else if (isCurrentChildAddr(0x1012ad20u)) {
            const f32 dist =
                botw::abi::call<f32>(0x0277a888u, this, pos.ptr(), detail::fieldPtr(this, 0x4c));
            const f32 avoid_dist = static_cast<f32>(*detail::ptrOf(mAvoidPlayerDist_s));
            const f32 margin = detail::readGlobal<f32>(0x1012acf4u);
            if (dist > avoid_dist + margin ||
                botw::abi::call<u32>(0x0277a9a8u, this, pos.ptr(), detail::fieldPtr(this, 0x4c)) !=
                    0u) {
                botw::abi::call<void>(0x0277aa64u, this);
                return;
            }
        }
    }

    auto setTargetDynamicParam = [this](void* vec_ptr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012ad3cu));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x0277bc60u});
        vcallGetCurrentChild()->setDynamicParamImpl<0x0277be20u>(vec_ptr, key.ptr(), pmf.ptr());
    };

    if (isCurrentChildAddr(0x1012ad10u)) {
        setTargetDynamicParam(detail::fieldPtr(this, 0x4c));
    } else if (isCurrentChildAddr(0x1012ad20u)) {
        botw::GuestLocal<sead::Vector3f> out_pos;
        botw::abi::call<void>(0x0277ab0cu, this, out_pos.ptr(), pos.ptr(),
                              detail::fieldPtr(this, 0x4c));
        setTargetDynamicParam(out_pos.ptr());
    }
}

void MoveToCameraFrontXZ::leave_() {}

void MoveToCameraFrontXZ::loadParams_() {
    getStaticParam(&mReverseTimer_s, "ReverseTimer");
    getStaticParam(&mReverseCount_s, "ReverseCount");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDistFromPlayer_s, "DistFromPlayer");
    getStaticParam(&mMinDistFromPlayer_s, "MinDistFromPlayer");
    getStaticParam(&mAvoidPlayerDist_s, "AvoidPlayerDist");
    getStaticParam(&mAddLineCheckNavRadius_s, "AddLineCheckNavRadius");
    getStaticParam(&mReachableRadius_s, "ReachableRadius");
    getStaticParam(&mIsSuccessByLineReachable_s, "IsSuccessByLineReachable");
}

BOTW_EXPORT(0x0277bfb4, &MoveToCameraFrontXZ::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0277a1b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0277a208, &MoveToCameraFrontXZ::init_);
BOTW_EXPORT(0x0277add0, &MoveToCameraFrontXZ::enter_);
BOTW_EXPORT(0x0277b324, &MoveToCameraFrontXZ::calc_);
BOTW_EXPORT(0x0277bab4, &MoveToCameraFrontXZ::leave_);
BOTW_EXPORT(0x0277bab8, &MoveToCameraFrontXZ::loadParams_);

} // namespace uking::ai
