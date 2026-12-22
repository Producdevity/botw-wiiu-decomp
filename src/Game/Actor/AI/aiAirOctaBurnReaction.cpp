// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAirOctaBurnReaction.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cmath>

namespace uking::ai {

bool AirOctaBurnReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1c4u, 0x1048b1c8u, 0x100c7e24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7e04u>>(type);
}

bool AirOctaBurnReaction::init_(sead::Heap* heap) { return true; }

void AirOctaBurnReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const bool ready =
        botw::abi::call<bool>(0x024c3d74u, this) && botw::abi::call<bool>(0x024c3ef0u, this);
    mState = ready ? 1 : 0;
    botw::abi::call<void>(0x024c4084u, this);
    const f32 change_rand = static_cast<f32>(*mChangeRandTime_s);
    mChangeTimer = randomF32(globalRandom()) * change_rand;
    const f32 disc_rand = static_cast<f32>(*mDisconnectRandTime_s);
    const f32 r2 = randomF32(globalRandom());
    mDisconnectTimer = std::fmaf(r2, disc_rand, static_cast<f32>(*mDisconnectTime_s));
}

void AirOctaBurnReaction::leave_() {}

void AirOctaBurnReaction::calc_() {
    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    const auto* dt_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(world_mgr, 0xccu + idx * 4u));
    auto& timer = fieldAt<be<f32>>(this, 0x38u);
    timer = static_cast<f32>(timer) + static_cast<f32>(*dt_ptr);

    vcallGetCurrentChild();

    const u32 state = static_cast<u32>(static_cast<s32>(mState));
    if (state == 0u) {
        if (static_cast<f32>(timer) > static_cast<f32>(*mSingleBurnTime_s))
            aiSetFinished(this);
    } else if (state == 1u) {
        if (!botw::abi::call<bool>(0x024c3d74u, this) ||
            !botw::abi::call<bool>(0x024c3ef0u, this)) {
            mState = 2;
            botw::abi::call<void>(0x024c4084u, this);
            return;
        }
        const char* cur_name = rawPtr(botw::global_at<gptr<const char>, 0x10463180u>());
        if (aiIsCurrentChildRaw(this, cur_name) &&
            static_cast<f32>(timer) > static_cast<f32>(mChangeTimer)) {
            const char* next_name = rawPtr(botw::global_at<gptr<const char>, 0x10463184u>());
            aiChangeChildRaw(this, next_name, nullptr);
            timer = static_cast<f32>(botw::global_at<be<f32>, 0x100c7e6cu>());
        }
    } else if (state == 2u) {
        if (static_cast<f32>(timer) > static_cast<f32>(mDisconnectTimer))
            aiSetFinished(this);
    }
}

void AirOctaBurnReaction::loadParams_() {
    getStaticParam(&mDisconnectTime_s, "DisconnectTime");
    getStaticParam(&mDisconnectRandTime_s, "DisconnectRandTime");
    getStaticParam(&mSingleBurnTime_s, "SingleBurnTime");
    getStaticParam(&mChangeRandTime_s, "ChangeRandTime");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

BOTW_EXPORT(0x024c45b8, &AirOctaBurnReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c3c94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c3ce8, &AirOctaBurnReaction::init_);
BOTW_EXPORT(0x024c40cc, &AirOctaBurnReaction::enter_);
BOTW_EXPORT(0x024c4240, &AirOctaBurnReaction::calc_);
BOTW_EXPORT(0x024c43f8, &AirOctaBurnReaction::leave_);
BOTW_EXPORT(0x024c43fc, &AirOctaBurnReaction::loadParams_);

} // namespace uking::ai
