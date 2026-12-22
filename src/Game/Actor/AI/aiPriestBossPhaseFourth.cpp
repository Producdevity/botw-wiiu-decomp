// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseFourth.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossPhaseFourth::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mSimAtkMax_s, "SimAtkMax");
    getStaticParam(&mBowEquipMax_s, "BowEquipMax");
    getStaticParam(&mRespawnSpan_s, "RespawnSpan");
}

bool PriestBossPhaseFourth::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02834c04u, this, heap);
}

void PriestBossPhaseFourth::calc_() {
    botw::abi::call<void>(0x028351a8u, this);
    auto* phase_mgr = botw::abi::call<const u8*>(0x0282feb4u, this);
    const u32 phase_idx = virtualCall<u32>(this, 0x0cu, 37u);
    const u8* state_ptr = phase_mgr + 0x1a8u;
    if (phase_idx < 5u)
        state_ptr += phase_idx * 3u;
    if (*state_ptr == 0u) {
        const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        fieldAt<be<f32>>(this, 0x60u) = static_cast<f32>(player_pos->x);
        fieldAt<be<f32>>(this, 0x64u) = static_cast<f32>(player_pos->y);
        fieldAt<be<f32>>(this, 0x68u) = static_cast<f32>(player_pos->z);
        fieldAt<be<u32>>(this, 0x2f0u) = static_cast<u32>(fieldAt<be<u32>>(this, 0x2f0u)) | 1u;
        botw::abi::call<void>(0x02b50928u, reinterpret_cast<u8*>(this) + 0x5cu);
        botw::abi::call<void>(0x02b4e4b0u, reinterpret_cast<u8*>(this) + 0x2f8u);
        botw::abi::call<void>(0x028383a4u, this);
    }
}

BOTW_EXPORT(0x02838860, &PriestBossPhaseFourth::loadParams_);

BOTW_EXPORT(0x02838604, &PriestBossPhaseFourth::init_);
BOTW_EXPORT(0x02838748, &PriestBossPhaseFourth::calc_);
BOTW_EXPORT(0x028389bc, &aiHandlePendingChildChange);

} // namespace uking::ai
