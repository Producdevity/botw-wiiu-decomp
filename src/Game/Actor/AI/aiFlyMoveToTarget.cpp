// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFlyMoveToTarget.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isCurrentChildGuest(ksys::act::ai::Ai* self, u32 guest_str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

} // namespace

void FlyMoveToTarget::loadParams_() {
    getStaticParam(&mMoveFailCount_s, "MoveFailCount");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool FlyMoveToTarget::init_(sead::Heap* heap) { return true; }

void FlyMoveToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mMoveState = 0;
    const f32 y = static_cast<f32>(mTargetPos_d->y) + static_cast<f32>(*mOffsetHeight_s);
    const f32 z = static_cast<f32>(static_cast<f64>(static_cast<f32>(mTargetPos_d->z)));
    const f32 x = static_cast<f32>(static_cast<f64>(static_cast<f32>(mTargetPos_d->x)));
    mGoalPos.z = z;
    mGoalPos.x = x;
    mSpeedScale = 1.0f;
    mMoveTimer = 0.0f;
    mGoalPos.y = y;
    mHasArrived = false;
    mFailCounter = 0;
    mRetryCounter = 0;
    mStuckTimer = 0.0f;
    botw::abi::call<void>(0x0261b638u, this, params);
}

void FlyMoveToTarget::leave_() {}

void FlyMoveToTarget::calc_() {
    auto* child = vcallGetCurrentChild();

    if (!isCurrentChildGuest(this, 0x100f82dcu) &&
        !(static_cast<f32>(mMoveTimer) < detail::readGlobal<f32>(0x100f82c0u))) {
        botw::abi::call<void>(0x0261ba98u, this);
        const u32 init_timer_bits = detail::readGlobal<u32>(0x100f81d8u);
        const u32 init_scale_bits = detail::readGlobal<u32>(0x100f8274u);
        detail::writeField<u32>(this, 0x78, init_timer_bits);
        detail::writeField<u32>(this, 0x80, init_scale_bits);
        detail::writeField<u32>(this, 0x7c, init_timer_bits);
    } else {
        botw::abi::call<void>(0x037924b4u, &mMoveTimer);
    }

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (isCurrentChildGuest(this, 0x100f8314u)) {
            if (aiIsChildFinished(child)) {
                mMoveState = 0;
                setFinished();
                return;
            }
            mFailCounter = 0;
            mMoveState = static_cast<s32>(mMoveState) + 1;
            mRetryCounter = 0;
            detail::writeField<u8>(this, 0x74, 0u);
            const s32 max_fail = detail::readField<s32>(rawPtr(mMoveFailCount_s), 0x0);
            if (max_fail > 0 && static_cast<s32>(mMoveState) >= max_fail) {
                setFailed();
                return;
            }
            botw::abi::call<void>(0x0261bce4u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x100f82ecu)) {
            const s32 retry = static_cast<s32>(mRetryCounter);
            if (retry > 0) {
                const s32 next = static_cast<s32>(mFailCounter) + 1;
                mFailCounter = next;
                if (next >= detail::readField<s32>(this, 0x38))
                    mFailCounter = 0;
                mRetryCounter = retry - 1;
            }
            if (aiIsChildFailed(child)) {
                mFailCounter = 0;
                mRetryCounter = 0;
            }
            const u32 arrived = botw::abi::call<u32>(0x0261b124u, this);
            detail::writeField<u8>(this, 0x74, static_cast<u8>(arrived));
            if (arrived != 0u) {
                botw::abi::call<void>(0x0261b1b4u, this);
                return;
            }
            if (static_cast<s32>(mRetryCounter) != 0)
                botw::abi::call<void>(0x0261b2e8u, this);
            else
                botw::abi::call<void>(0x0261bce4u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x100f82c4u)) {
            if (botw::abi::call<u32>(0x0261bcf4u, this) != 0u)
                botw::abi::call<void>(0x0261bd84u, this);
            else
                botw::abi::call<void>(0x0261bce4u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x100f82ccu)) {
            if (botw::abi::call<u32>(0x0261be58u, this) != 0u)
                botw::abi::call<void>(0x0261b544u, this);
            else
                botw::abi::call<void>(0x0261bce4u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x100f82dcu)) {
            if (aiIsChildFinished(child))
                botw::abi::call<void>(0x0261b638u, this);
            else
                botw::abi::call<void>(0x0261b618u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x100f82fcu)) {
            botw::abi::call<void>(0x0261b628u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x100f8328u)) {
            if (aiIsChildFinished(child))
                setFinished();
            else
                botw::abi::call<void>(0x0261b618u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x100f82d4u))
            setFailed();
        return;
    }

    if (aiIsChildChangeable(child)) {
        const u8 arrived = detail::readField<u8>(this, 0x74);
        if (isCurrentChildGuest(this, 0x100f8314u)) {
            if (arrived == 0u) {
                if (static_cast<s32>(mRetryCounter) != 0)
                    botw::abi::call<void>(0x0261b2e8u, this);
                else
                    botw::abi::call<void>(0x0261bce4u, this);
                return;
            }
        } else if (arrived != 0u) {
            botw::abi::call<void>(0x0261b1b4u, this);
            return;
        }

        if (isCurrentChildGuest(this, 0x100f82dcu)) {
            if (botw::abi::call<u32>(0x0261beb8u, this) != 0u)
                setFailed();
        } else if (!isCurrentChildGuest(this, 0x100f82c4u) &&
                   !isCurrentChildGuest(this, 0x100f82ccu) &&
                   !isCurrentChildGuest(this, 0x100f8328u)) {
            if (botw::abi::call<u32>(0x0261bcf4u, this) != 0u)
                botw::abi::call<void>(0x0261bd84u, this);
        }
    }

    if (!isCurrentChildGuest(this, 0x100f8314u))
        return;

    botw::GuestLocal<sead::Vector3f> target{};
    const auto* const target_src = rawPtr(mTargetPos_d);
    detail::writeField<u32>(target.ptr(), 0x0, detail::readField<u32>(target_src, 0x0));
    const f32 target_y = detail::readField<f32>(target_src, 0x4);
    detail::writeField<u32>(target.ptr(), 0x8, detail::readField<u32>(target_src, 0x8));
    target->y = target_y + detail::readField<f32>(rawPtr(mOffsetHeight_s), 0x0);

    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100f8308u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x0261c8bcu});
    child->setDynamicParamImpl<0x0261cc0cu>(target.ptr(), key.ptr(), pmf.ptr());
}

bool FlyMoveToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfdcu, 0x1048bfe0u, 0x100f81c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f81b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f81a8u>>(type);
}

BOTW_EXPORT(0x0261c640, &FlyMoveToTarget::loadParams_);

BOTW_EXPORT(0x0261b0c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261b11c, &FlyMoveToTarget::init_);
BOTW_EXPORT(0x0261b9f0, &FlyMoveToTarget::enter_);
BOTW_EXPORT(0x0261bf48, &FlyMoveToTarget::calc_);
BOTW_EXPORT(0x0261c63c, &FlyMoveToTarget::leave_);
BOTW_EXPORT(0x0261cda0, &FlyMoveToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
