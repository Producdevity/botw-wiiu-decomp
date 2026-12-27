// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorNormalMode.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

void setDynamicParamVec3(ksys::act::ai::ActionBase* child, const void* vec, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    ksys::act::ai::GhsPmf pmf{};
    pmf.delta = 0;
    pmf.index = -1;
    pmf.fn_or_vptr_off = 0x0280a608u;

    ksys::act::ai::ActionBase* node = child;
    while (true) {
        if (node->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = node->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = node->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(pmf);
                botw::abi::call<bool>(0x0280a958u, sub, vec, key.ptr(), pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<bool>(0x0280a608u, &node->mParams, vec, key.ptr());
        if (node->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            break;
        node = node->vcallGetCurrentChild();
        if (node == nullptr)
            break;
    }
}

} // namespace

void PriestBossActorNormalMode::calc_() {
    botw::abi::call<void>(0x027fea34u, this);
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (callVirtual<bool>(0x2cu) || callVirtual<bool>(0x24u) || child == nullptr)
        return;

    if (callVirtual<bool>(0x114u)) {
        if (static_cast<u32>(mState) == 1u)
            return;
        child->setFinished();
        botw::GuestLocal<be<u32>> next_mode(1u);
        botw::abi::call<void>(0x0280662cu, this, next_mode.ptr());
        return;
    }

    mPrevPos78[2] = mPos6c[2];
    mPrevPos78[0] = mPos6c[0];
    mPrevPos78[1] = mPos6c[1];

    const auto* pos = botw::abi::call<const be<u32>*>(0x0294e940u, rawPtr(mActor));
    mPos6c[0] = pos[0];
    mPos6c[1] = pos[1];
    mPos6c[2] = pos[2];

    if (botw::abi::call<u32>(0x028058c0u, this) != 0u)
        botw::abi::call<void>(0x037924b4u, mTimer60);

    u32 state = static_cast<u32>(mState);
    if (state != 3u && state != 11u) {
        if (state == 0u || (state > 2u && (state < 6u || (state > 8u && state != 10u)))) {
            if (state == 4u || state == 5u) {
                botw::GuestLocal<std::array<be<u32>, 3>> target_pos;
                botw::abi::call<void>(0x0280711cu, this, target_pos.ptr(), state == 5u ? 1u : 0u);
                setDynamicParamVec3(child, target_pos.ptr(), 0x1013afbcu);
                setDynamicParamVec3(child, target_pos.ptr(), 0x1013afc8u);
                state = static_cast<u32>(mState);
            }
        } else {
            setDynamicParamVec3(child, mPos6c.data(), 0x1013afbcu);
            state = static_cast<u32>(mState);
        }

        if (state == 7u)
            setDynamicParamVec3(child, mPrevPos78.data(), 0x1013afd8u);
    }

    if (void* owner = botw::abi::call<void*>(0x027fe888u, this); owner != nullptr) {
        owner = botw::abi::call<void*>(0x027fe888u, this);
        if ((static_cast<u32>(fieldAt<be<u32>>(owner, 0x64u)) & 0x800u) != 0u)
            child->setFinished();
    }

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        const u32 cur_state = static_cast<u32>(mState);
        if (cur_state == 2u) {
            if (botw::abi::call<u32>(0x02805864u, this) != 0u) {
                const u32 next = static_cast<u32>(mNextState);
                if (next == 1u || (next >= 4u && next <= 8u)) {
                    botw::GuestLocal<be<u32>> mode(next);
                    botw::abi::call<void>(0x0280662cu, this, mode.ptr());
                } else if (next > 8u) {
                    botw::abi::call<void>(0x02807a6cu, this);
                    if (static_cast<u32>(mState) == 10u) {
                        const u32 next10 = static_cast<u32>(mNextState);
                        if (next10 == 5u && botw::abi::call<u32>(0x0280623cu, this) != 0u) {
                            botw::GuestLocal<be<u32>> mode(5u);
                            botw::abi::call<void>(0x0280662cu, this, mode.ptr());
                        } else if (next10 == 4u && botw::abi::call<u32>(0x028060ccu, this) != 0u) {
                            botw::GuestLocal<be<u32>> mode(4u);
                            botw::abi::call<void>(0x0280662cu, this, mode.ptr());
                        }
                    }
                    return;
                }
            } else if (static_cast<u32>(mNextState) != 2u) {
                botw::GuestLocal<be<u32>> mode(static_cast<u32>(mNextState));
                botw::abi::call<void>(0x0280662cu, this, mode.ptr());
            }
        } else if (cur_state == 1u) {
            botw::GuestLocal<be<u32>> next(botw::abi::call<u32>(0x02806e78u, this));
            be<s32>* equip_idx = rawPtr(mEquipWeaponBufIndex_a);
            mNextState = *next;
            if (static_cast<u32>(static_cast<s32>(*equip_idx)) ==
                botw::abi::call<u32>(0x02806084u, this, next.ptr())) {
                botw::GuestLocal<be<u32>> mode(static_cast<u32>(mNextState));
                botw::abi::call<void>(0x0280662cu, this, mode.ptr());
            } else {
                botw::GuestLocal<be<u32>> mode(2u);
                botw::abi::call<void>(0x0280662cu, this, mode.ptr());
            }
        } else if (cur_state == 9u) {
            if (static_cast<s32>(mField90) == 2) {
                const u32 idx = botw::abi::call<u32>(0x0280740cu, this);
                be<s32>* equip_idx = rawPtr(mEquipWeaponBufIndex_a);
                if (idx != static_cast<u32>(static_cast<s32>(*equip_idx))) {
                    *equip_idx = static_cast<s32>(idx);
                    mNextState = botw::abi::call<u32>(0x02806e78u, this);
                    botw::GuestLocal<be<u32>> mode(2u);
                    botw::abi::call<void>(0x0280662cu, this, mode.ptr());
                    goto after_switch;
                }
            }
            {
                botw::GuestLocal<be<u32>> mode(static_cast<u32>(mNextState));
                botw::abi::call<void>(0x0280662cu, this, mode.ptr());
            }
        } else if (cur_state == 3u && aiIsChildFailed(child)) {
            botw::GuestLocal<be<u32>> mode(2u);
            botw::abi::call<void>(0x0280662cu, this, mode.ptr());
        } else {
            botw::abi::call<void>(0x02807050u, this);
            if (botw::abi::call<u32>(0x02807bf0u, this) == 0u) {
                botw::GuestLocal<be<u32>> mode(1u);
                botw::abi::call<void>(0x0280662cu, this, mode.ptr());
            } else {
                const u32 next = botw::abi::call<u32>(0x02806e78u, this);
                mNextState = next;
                botw::GuestLocal<be<u32>> mode(next);
                botw::abi::call<void>(0x0280662cu, this, mode.ptr());
            }
        }
    }

after_switch:
    botw::abi::call<void>(0x02807a6cu, this);
    if (static_cast<u32>(mState) == 10u) {
        const u32 next = static_cast<u32>(mNextState);
        if (next == 5u) {
            if (botw::abi::call<u32>(0x0280623cu, this) != 0u) {
                botw::GuestLocal<be<u32>> mode(5u);
                botw::abi::call<void>(0x0280662cu, this, mode.ptr());
            }
        } else if (next == 4u) {
            if (botw::abi::call<u32>(0x028060ccu, this) != 0u) {
                botw::GuestLocal<be<u32>> mode(4u);
                botw::abi::call<void>(0x0280662cu, this, mode.ptr());
            }
        }
    }
}

void PriestBossActorNormalMode::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mApproachWarpRate_s, "ApproachWarpRate");
    getStaticParam(&mApproachStartDistance_s, "ApproachStartDistance");
    getStaticParam(&mLeaveStartDistance_s, "LeaveStartDistance");
    getStaticParam(&mLeaveStartTime_s, "LeaveStartTime");
    getStaticParam(&mWaitMinTime_s, "WaitMinTime");
    getStaticParam(&mWaitMaxTime_s, "WaitMaxTime");
    getStaticParam(&mSecondHalfLifePercent_s, "SecondHalfLifePercent");
    getStaticParam(&mFramesRestrictEarthRelease_s, "FramesRestrictEarthRelease");
    getStaticParam(&mWarpPosDistFromPlayer_s, "WarpPosDistFromPlayer");
    getStaticParam(&mStageMarginRateForEarthRelease_s, "StageMarginRateForEarthRelease");
    getStaticParam(&mIsManagedBtlMgr_s, "IsManagedBtlMgr");
    getDynamicParam(&mFromSyncMode_d, "FromSyncMode");
    getAITreeVariable(&mEquipWeaponBufIndex_a, "EquipWeaponBufIndex");
    getAITreeVariable(&mReturnFromBananaMode_a, "ReturnFromBananaMode");
}

bool PriestBossActorNormalMode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d1d0u, 0x1048d1ccu, 0x1013ad54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013ad44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013ad34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013ad24u>>(type);
}

BOTW_EXPORT(0x02809660, &PriestBossActorNormalMode::calc_);
BOTW_EXPORT(0x02809e4c, &PriestBossActorNormalMode::loadParams_);

BOTW_EXPORT(0x0280aaa4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280aaec, &PriestBossActorNormalMode::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
