// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyMoveToGround.h"

#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

u32 readOrInitNavNanBits() {
#if BOTW_GUEST_LAYOUT
    auto& initialized = botw::global_at<be<u32>, 0x10485d38u>();
    auto& nan_bits = botw::global_at<be<u32>, 0x10486b1cu>();
    if (static_cast<u32>(initialized) == 0u) {
        nan_bits = 0x7fc00000u;
        initialized = 1u;
    }
    return static_cast<u32>(nan_bits);
#else
    return 0x7fc00000u;
#endif
}

void resetNavMeshState(void* actor) {
    void* mgr = botw::abi::call<void*>(0x0295aac0u, actor);
    if (mgr == nullptr)
        return;
    void* nav = rawPtr(*static_cast<gptr<void>*>(mgr));
    if (nav == nullptr)
        return;

    void* lock = static_cast<u8*>(nav) + 0x198u;
    botw::abi::call<void>(0x030bb668u, lock);
    auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
    flags = (static_cast<u32>(flags) | 0x00010000u) & 0xffdfefffu;
    fieldAt<u8>(nav, 0x248u) = 0u;

    const u32 nan1 = readOrInitNavNanBits();
    fieldAt<be<u32>>(nav, 0x15cu) = nan1;
    fieldAt<be<u32>>(nav, 0x160u) = nan1;
    fieldAt<be<u32>>(nav, 0x164u) = nan1;

    const u32 nan2 = readOrInitNavNanBits();
    const u32 zero_bits = static_cast<u32>(botw::global_at<be<u32>, 0x100ecfb8u>());
    fieldAt<be<u32>>(nav, 0x280u) = zero_bits;
    fieldAt<be<u32>>(nav, 0x16cu) = nan2;
    fieldAt<be<u32>>(nav, 0x1f0u) = zero_bits;
    fieldAt<be<u32>>(nav, 0x170u) = nan2;
    fieldAt<be<u32>>(nav, 0x1f4u) = zero_bits;
    fieldAt<be<u32>>(nav, 0x1f8u) = zero_bits;
    fieldAt<be<u32>>(nav, 0x168u) = nan2;
    fieldAt<u8>(nav, 0x197u) = 0u;

    botw::abi::call<void>(0x030bb69cu, lock);
}

} // namespace

void EnemyMoveToGround::loadParams_() {
    getStaticParam(&mRetryTime_s, "RetryTime");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mSearchRadius_s, "SearchRadius");
}

bool EnemyMoveToGround::init_(sead::Heap* heap) { return true; }

void EnemyMoveToGround::leave_() {}

void EnemyMoveToGround::calc_() {
    auto* cur_child = vcallGetCurrentChild();
    if (aiIsChildFinished(cur_child) || aiIsChildFailed(cur_child)) {
        if (aiIsChildFailed(cur_child)) {
            resetNavMeshState(rawPtr(mActor));
            setFailed();
            return;
        }
        if (!aiIsCurrentChildRaw(this, rodataStr<0x100ecff8u>(""))) {
            botw::abi::call<void>(0x025be0bcu, this);
            return;
        }
        resetNavMeshState(rawPtr(mActor));
        setFinished();
        return;
    }

    if (aiIsChildChangeable(cur_child) && aiIsCurrentChildRaw(this, rodataStr<0x100ed000u>(""))) {
        if (void* mgr = botw::abi::call<void*>(0x0295aac0u, rawPtr(mActor))) {
            const u32 state = static_cast<u32>(mState);
            const f32 neg_one = static_cast<f32>(botw::global_at<be<f32>, 0x100ecff0u>());
            if (state == 1u) {
                const s32 nav_state = static_cast<s32>(fieldAt<be<s32>>(mgr, 0x4u));
                if (nav_state == 1 || nav_state == 3) {
                    botw::abi::call<void>(0x025be014u, this);
                } else if (nav_state != 0) {
                    mState = 0u;
                    const f32 retry = static_cast<f32>(static_cast<s32>(*rawPtr(mRetryTime_s)));
                    mRetryTimer.prev = retry;
                    mRetryTimer.cur = retry;
                    mRetryTimer.step = neg_one;
                }
            } else if (state == 3u) {
                const s32 nav_state = static_cast<s32>(fieldAt<be<s32>>(mgr, 0x4u));
                if (nav_state == 1 || nav_state == 3) {
                    botw::abi::call<void>(0x025be014u, this);
                } else if (nav_state != 0) {
                    mState = 2u;
                    const f32 retry = static_cast<f32>(static_cast<s32>(*rawPtr(mRetryTime_s)));
                    mRetryTimer.prev = retry;
                    mRetryTimer.cur = retry;
                    mRetryTimer.step = neg_one;
                }
            } else {
                const f32 zero_threshold =
                    static_cast<f32>(botw::global_at<be<f32>, 0x100ecff4u>());
                if (!(static_cast<f32>(mRetryTimer.cur) > zero_threshold) &&
                    botw::abi::call<u32>(0x025bde90u, this) != 0u) {
                    botw::abi::call<void>(0x025be014u, this);
                    return;
                }
            }
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100ed000u>(""))) {
        if (mState == 2u || mState == 0u)
            botw::abi::call<void>(0x03125264u, &mRetryTimer);
        auto* child = vcallGetCurrentChild();
        const auto* target_pos =
            botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
        boss::propagateVec3Param<0x100ed00cu, 0x025be8ecu, 0x025beaacu>(child, "", target_pos);
    }
}

bool EnemyMoveToGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd5cu, 0x1048bd60u, 0x100ecfa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ecf98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ecf88u>>(type);
}

BOTW_EXPORT(0x025be208, &EnemyMoveToGround::calc_);
BOTW_EXPORT(0x025be804, &EnemyMoveToGround::loadParams_);

BOTW_EXPORT(0x025bde34, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025bde88, &EnemyMoveToGround::init_);
BOTW_EXPORT(0x025be800, &EnemyMoveToGround::leave_);
BOTW_EXPORT(0x025bec40, &EnemyMoveToGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
