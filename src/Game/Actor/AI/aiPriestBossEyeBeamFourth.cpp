// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPriestBossEyeBeamFourth.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cstring>

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kPriestBossGetTargetInfo = 0x037966a8u;
constexpr u32 kPriestBossClearBeam = 0x02817770u;
constexpr u32 kPriestBossMarkMetaFinished = 0x0281780cu;
constexpr u32 kPriestBossRequestBeam = 0x02817898u;
constexpr u32 kPriestBossHasBeamAS = 0x0281797cu;
constexpr u32 kPriestBossUpdateBeamFlags = 0x02817b40u;
constexpr u32 kPriestBossSetDynamicParamVec3 = 0x02818a1cu;
constexpr u32 kPriestBossSetAITreeVarVec3 = 0x0281885cu;
constexpr u32 kPriestBossGetAimWorldPos = 0x02b62a40u;

// The whole source is read before the destination is written, because they can overlap.
void copyVec3Bits(void* dst, const void* src_x, const void* src_y, const void* src_z) {
    u32 bits[3];
    std::memcpy(&bits[0], src_x, sizeof(u32));
    std::memcpy(&bits[1], src_y, sizeof(u32));
    std::memcpy(&bits[2], src_z, sizeof(u32));
    std::memcpy(dst, bits, sizeof(bits));
}

void setTargetPosParam(ksys::act::ai::ActionBase* child, void* value, const char* key_name) {
    botw::GuestLocal<sead::SafeString> key(key_name);
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = kPriestBossSetAITreeVarVec3;
    child->setDynamicParamImpl<kPriestBossSetDynamicParamVec3>(value, key.ptr(), setter.ptr());
}
#endif

} // namespace

void PriestBossEyeBeamFourth::loadParams_() {
    botw::abi::call<void>(0x028162a4u, this); // uking::ai::PriestBossEyeBeam::loadParams_
    getStaticParam(&mAtDirType_s, "AtDirType");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtType_s, "AtType");
    getStaticParam(&mAtShieldBreakPower_s, "AtShieldBreakPower");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mAtPowerReduce_s, "AtPowerReduce");
    getStaticParam(&mAtPower_s, "AtPower");
    getStaticParam(&mAtDamage_s, "AtDamage");
    getStaticParam(&mSearchEndAngle_s, "SearchEndAngle");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mFacePos_a, "FacePos");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossEyeBeamFourth::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02815934u, this, heap);
}

void PriestBossEyeBeamFourth::calc_() {
#if BOTW_GUEST_LAYOUT
    if (virtualCall<bool>(this, 0x0cu, 34u))
        return;

    const auto* const actor_bytes = reinterpret_cast<const u8*>(rawPtr(mActor));
    copyVec3Bits(rawPtr(mDestinationPos_a), actor_bytes + 0x204u, actor_bytes + 0x214u,
                 actor_bytes + 0x224u);

    botw::GuestLocal<sead::Vector3f> target_pos;
    virtualCall<void>(this, 0x0cu, 35u, target_pos.ptr());

    if (!botw::abi::call<bool>(kPriestBossGetTargetInfo, rawPtr(mActor))) {
        aiSetFailed(this);
        return;
    }

    auto* const search_name = rodataStr<0x1013d6c8u>("\xe7\xb4\xa2\xe6\x95\xb5");
    auto* const aim_name = rodataStr<0x1013d6d0u>("\xe7\x85\xa7\xe6\xba\x96");
    auto* const fast_aim_name =
        rodataStr<0x1013d6f4u>("\xe9\x80\x9f\xe6\x94\xbb\xe7\x85\xa7\xe6\xba\x96");
    auto* const charge_name =
        rodataStr<0x1013d704u>("\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8");
    auto* const fire_name = rodataStr<0x1013d6d8u>("\xe7\x99\xba\xe5\xb0\x84");
    auto* const wait_name = rodataStr<0x1013d6e0u>("\xe5\xbe\x85\xe6\xa9\x9f");
    auto* const target_pos_key = rodataStr<0x1013d6e8u>("TargetPos");
    auto* const aim_target_pos_key = rodataStr<0x1013d714u>("AimTargetPos");

    auto* const child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, search_name)) {
            botw::abi::call<void>(kPriestBossClearBeam, this);
            if (mFlagA0 == 0u) {
                if (botw::abi::call<bool>(kPriestBossRequestBeam, this)) {
                    virtualCall<void>(this, 0x0cu, 41u, target_pos.ptr());
                    return;
                }
                aiSetFinished(this);
                return;
            }
            if (mFlagA1 == 0u)
                botw::abi::call<void>(kPriestBossMarkMetaFinished, this);
            aiSetFinished(this);
            return;
        }
        if (aiIsCurrentChildRaw(this, aim_name)) {
            if (mFlagA0 != 0u) {
                if (mFlagA1 == 0u)
                    botw::abi::call<void>(kPriestBossMarkMetaFinished, this);
                aiSetFinished(this);
                return;
            }
            virtualCall<void>(this, 0x0cu, 42u);
            return;
        }
        if (aiIsCurrentChildRaw(this, fast_aim_name)) {
            virtualCall<void>(this, 0x0cu, 43u, target_pos.ptr());
            return;
        }
        if (aiIsCurrentChildRaw(this, charge_name)) {
            virtualCall<void>(this, 0x0cu, 43u, target_pos.ptr());
            return;
        }
        if (aiIsCurrentChildRaw(this, fire_name)) {
            virtualCall<void>(this, 0x0cu, 37u, target_pos.ptr());
            virtualCall<void>(this, 0x0cu, 44u);
            return;
        }
        if (aiIsCurrentChildRaw(this, wait_name)) {
            virtualCall<void>(this, 0x0cu, 40u);
            aiSetFinished(this);
        }
        return;
    }

    if (aiIsCurrentChildRaw(this, search_name)) {
        botw::abi::call<void>(kPriestBossUpdateBeamFlags, this);
        if (botw::abi::call<bool>(kPriestBossRequestBeam, this) &&
            !botw::abi::call<bool>(kPriestBossHasBeamAS, this)) {
            botw::abi::call<void>(kPriestBossClearBeam, this);
            virtualCall<void>(this, 0x0cu, 41u, target_pos.ptr());
        }
    } else if (aiIsCurrentChildRaw(this, aim_name)) {
        botw::abi::call<void>(kPriestBossUpdateBeamFlags, this);
    }

    const bool is_search = aiIsCurrentChildRaw(this, search_name);
    if (is_search || aiIsCurrentChildRaw(this, aim_name)) {
        auto* const cur_child = vcallGetCurrentChild();
        setTargetPosParam(cur_child, target_pos.ptr(), aim_target_pos_key);
        auto* const cur_child_after = vcallGetCurrentChild();
        void* const aim_world_pos = botw::abi::call<void*>(kPriestBossGetAimWorldPos);
        setTargetPosParam(cur_child_after, aim_world_pos, target_pos_key);
    } else {
        auto* const cur_child = vcallGetCurrentChild();
        setTargetPosParam(cur_child, target_pos.ptr(), target_pos_key);
    }
#endif
}

void PriestBossEyeBeamFourth::leave_() { botw::abi::call<void>(0x028160d4u, this); }

bool PriestBossEyeBeamFourth::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d338u, 0x1048d33cu, 0x1013d670u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d334u, 0x1048d330u, 0x1013d660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013d650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013d640u>>(type);
}

BOTW_EXPORT(0x02818328, &PriestBossEyeBeamFourth::loadParams_);

BOTW_EXPORT(0x02817718, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028154e0u>);
BOTW_EXPORT(0x0281776c, &PriestBossEyeBeamFourth::init_);
BOTW_EXPORT(0x02817bb8, &PriestBossEyeBeamFourth::calc_);
BOTW_EXPORT(0x02818324, &PriestBossEyeBeamFourth::leave_);
BOTW_EXPORT(0x02818b68, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02818bd8, &PriestBossEyeBeamFourth::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
