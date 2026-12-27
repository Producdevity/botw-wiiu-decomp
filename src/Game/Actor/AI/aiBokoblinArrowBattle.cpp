// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBokoblinArrowBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"
#include <cstring>

namespace uking::ai {

namespace {

struct BokoblinArrowActorView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags364{};
};
BOTW_CHECK_OFFSET(BokoblinArrowActorView, mFlags364, 0x364);

u8 rawBoolByte(gptr<const be<bool>> ptr) {
    u8 v = 0u;
    std::memcpy(&v, rawPtr(ptr), 1);
    return v;
}

void setTargetPosAITreeVar(ksys::act::ai::ActionBase* root, const void* vec_ptr) {
    botw::GuestLocal<sead::SafeString> tree_key(botw::global_ptr_at<const char, 0x100d564cu>());
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = 0x0251a35cu;
    ksys::act::ai::ActionBase* node = root;
    do {
        if (node->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = node->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = node->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*pmf);
                botw::abi::call<bool>(0x0251a6b4u, sub, vec_ptr, tree_key.ptr(), pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<bool>(0x0251a35cu, &node->mParams, vec_ptr, tree_key.ptr());
        if (node->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild)) {
            break;
        }
        node = node->vcallGetCurrentChild();
    } while (node != nullptr);
}

} // namespace

void BokoblinArrowBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (rawBoolByte(mIsUpdateNoticeState_s) != 0u) {
        auto* actor = reinterpret_cast<BokoblinArrowActorView*>(rawPtr(mActor));
        actor->mFlags364 = (static_cast<u32>(actor->mFlags364) | 0x02000000u) & ~0x01000000u;
    }

    mBlindlyAttackCountA4 = 0;
    const u32 minNum = static_cast<u32>(static_cast<s32>(*mBlindlyAttackMinNum_s));
    const u32 maxNumPlus1 = static_cast<u32>(static_cast<s32>(*mBlindlyAttackMaxNum_s) + 1);
    const u32 randVal =
        botw::abi::call<u32>(0x030c499cu, rawPtr(botw::global_at<gptr<void>, 0x1046c948u>()));
    mBlindlyAttackMaxA8 = static_cast<s32>(
        static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(maxNumPlus1 - minNum)) >>
                         32) +
        minNum);

    const auto* pos = rawPtr(mTargetPos_d);
    mTargetPosX = static_cast<f32>(static_cast<f64>(static_cast<f32>(pos->x)));
    mTargetPosY = static_cast<f32>(static_cast<f64>(static_cast<f32>(pos->y)));
    mTargetPosZ = static_cast<f32>(static_cast<f64>(static_cast<f32>(pos->z)));

    const f32 yOffset = botw::abi::call<f32>(0x02519060u, this);
    mTargetPosY = static_cast<f32>(mTargetPosY) + yOffset;
    botw::abi::call<void>(0x025190c8u, this);
}

void BokoblinArrowBattle::calc_() {
    auto* cur_child = vcallGetCurrentChild();
    if (aiIsChildFinished(cur_child) || aiIsChildFailed(cur_child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100d5630u>(""))) {
            if (aiIsChildFinished(vcallGetCurrentChild())) {
                botw::abi::call<void>(0x025190c8u, this);
            } else {
                botw::abi::call<void>(0x025193b0u, this);
            }
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x100d5640u>(""))) {
            if (rawBoolByte(mIsEndAfterAttack_s) != 0u) {
                if (aiIsChildFinished(vcallGetCurrentChild())) {
                    aiSetFinished(this);
                } else {
                    aiSetFailed(this);
                }
            }
            if (botw::abi::call<u32>(0x02519464u, this) != 0u) {
                mBlindlyAttackCountA4 = 0;
                botw::abi::call<void>(0x025190c8u, this);
                return;
            }
            const s32 count = static_cast<s32>(mBlindlyAttackCountA4) + 1;
            mBlindlyAttackCountA4 = count;
            if (count >= static_cast<s32>(mBlindlyAttackMaxA8)) {
                aiSetFailed(this);
            }
            botw::abi::call<void>(0x025190c8u, this);
            return;
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100d5638u>(""))) {
        if (botw::abi::call<u32>(0x025194c4u, this) != 0u) {
            aiSetFailed(this);
            botw::abi::call<void>(0x025190c8u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02519464u, this) != 0u) {
            const auto* pos = rawPtr(mTargetPos_d);
            mTargetPosX = pos->x;
            mTargetPosY = pos->y;
            mTargetPosZ = pos->z;
            mTargetPosY = static_cast<f32>(mTargetPosY) + botw::abi::call<f32>(0x02519060u, this);
        }
        setTargetPosAITreeVar(vcallGetCurrentChild(), &mTargetPosX);
        botw::abi::call<void>(0x02519718u, this);
        if (botw::abi::call<u32>(0x025197a8u, this) != 0u &&
            botw::abi::call<u32>(0x02519660u, this) == 0u) {
            botw::abi::call<void>(0x025193b0u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02519818u, this) != 0u) {
            botw::abi::call<void>(0x02519838u, this);
        }
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100d5630u>(""))) {
        setTargetPosAITreeVar(vcallGetCurrentChild(), rawPtr(mTargetPos_d));
        botw::abi::call<void>(0x037924b4u, &mStatePad68[0x24]);
        be<f32> timer_val{};
        std::memcpy(&timer_val, &mStatePad68[0x24], sizeof(timer_val));
        if (static_cast<f32>(timer_val) >
            static_cast<f32>(botw::global_at<be<f32>, 0x100d5618u>())) {
            if (botw::abi::call<u32>(0x0251994cu, this) == 0u) {
                return;
            }
        }
        botw::abi::call<void>(0x025190c8u, this);
        return;
    }

    if (!aiIsCurrentChildRaw(this, rodataStr<0x100d5640u>(""))) {
        return;
    }

    if (aiIsChildChangeable(vcallGetCurrentChild()) &&
        botw::abi::call<u32>(0x025194c4u, this) != 0u) {
        aiSetFailed(this);
        botw::abi::call<void>(0x025190c8u, this);
        return;
    }

    if (botw::abi::call<u32>(0x02519464u, this) != 0u) {
        const auto* pos = rawPtr(mTargetPos_d);
        mTargetPosX = pos->x;
        mTargetPosY = pos->y;
        mTargetPosZ = pos->z;
        mTargetPosY = static_cast<f32>(mTargetPosY) + botw::abi::call<f32>(0x02519060u, this);
    }
    setTargetPosAITreeVar(vcallGetCurrentChild(), &mTargetPosX);
}

bool BokoblinArrowBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b668u, 0x1048b664u, 0x100d54a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d5470u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d5460u>>(type);
}

void BokoblinArrowBattle::loadParams_() {
    getStaticParam(&mHoldInterval_s, "HoldInterval");
    getStaticParam(&mHoldIntervalLast_s, "HoldIntervalLast");
    getStaticParam(&mHoldIntervalRand_s, "HoldIntervalRand");
    getStaticParam(&mLeaveStartDist_s, "LeaveStartDist");
    getStaticParam(&mLeaveEndDist_s, "LeaveEndDist");
    getStaticParam(&mLeaveWaitTime_s, "LeaveWaitTime");
    getStaticParam(&mLeaveTime_s, "LeaveTime");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mOutDistVMin_s, "OutDistVMin");
    getStaticParam(&mOutDistVMax_s, "OutDistVMax");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLeaveTime_s, "LeaveTime");
    getStaticParam(&mBlindlyAttackMinNum_s, "BlindlyAttackMinNum");
    getStaticParam(&mBlindlyAttackMaxNum_s, "BlindlyAttackMaxNum");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mShootDistRatio_s, "ShootDistRatio");
    getStaticParam(&mIsEndAfterAttack_s, "IsEndAfterAttack");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
}

bool BokoblinArrowBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025192d8, &BokoblinArrowBattle::enter_);
BOTW_EXPORT(0x02519a24, &BokoblinArrowBattle::calc_);
BOTW_EXPORT(0x0251a848, &BokoblinArrowBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02518cd4, &BokoblinArrowBattle::loadParams_);

BOTW_EXPORT(0x02518c98, &BokoblinArrowBattle::isChangeable);

} // namespace uking::ai
