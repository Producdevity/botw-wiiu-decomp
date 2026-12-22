// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossBeamExplode.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossBeamExplode::loadParams_() {
    botw::abi::call<void>(0x0250cc00u, this); // base::loadParams_
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mMaxDistanceChangeableBorder_s, "MaxDistanceChangeableBorder");
    getStaticParam(&mMaxDistanceChangeableRevise_s, "MaxDistanceChangeableRevise");
}

bool PriestBossBeamExplode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0250cbbcu, this, heap);
}

void PriestBossBeamExplode::calc_() {
    botw::abi::call<void>(0x0250cbf8u, this);
    if (!aiIsCurrentChildRaw(this, rodataStr<0x1013bf08u>(""))) {
        return;
    }

    auto& rtti_init = botw::global_at<be<u32>, 0x10486468u>();
    auto& rtti_ptr = botw::global_at<be<u32>, 0x1048646cu>();
    if (rtti_init == 0u) {
        rtti_init = 1u;
        rtti_ptr = 0x1013bef0u;
    }

    ksys::act::Actor* actor = rawPtr(mActor);
    if (actor == nullptr ||
        virtualCall<u32>(actor, 0xe8u, 0u, botw::global_ptr_at<u8, 0x1048646cu>()) == 0u ||
        actor == nullptr) {
        return;
    }

    botw::GuestLocal<sead::Vector3f> pos1;
    pos1->x = fieldAt<be<f32>>(actor, 0x86cu);
    pos1->y = fieldAt<be<f32>>(actor, 0x870u);
    pos1->z = fieldAt<be<f32>>(actor, 0x874u);

    const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
    botw::GuestLocal<sead::Vector3f> pos2(*player_pos);
    const f32 dist1 = botw::abi::call<f32>(0x03c6fd44u, pos1.ptr(), pos2.ptr());

    const s32 border = static_cast<s32>(*rawPtr(mMaxDistanceChangeableBorder_s));
    const s32 revise = static_cast<s32>(*rawPtr(mMaxDistanceChangeableRevise_s));
    const f32 border_f = static_cast<f32>(static_cast<f64>(border));
    f32 max_dist = 0.0f;
    if (dist1 > border_f) {
        max_dist = dist1 + static_cast<f32>(static_cast<f64>(revise));
    } else {
        max_dist = static_cast<f32>(static_cast<f64>(border + revise));
    }

    ksys::act::Actor* cur_actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos;
    actor_pos->x = fieldAt<be<f32>>(cur_actor, 0x204u);
    actor_pos->y = fieldAt<be<f32>>(cur_actor, 0x214u);
    actor_pos->z = fieldAt<be<f32>>(cur_actor, 0x224u);

    const f32 dist2 = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), pos1.ptr());
    if (!(dist2 < max_dist)) {
        vcallSelf<void, 0x114u>(this);
    }
}

void PriestBossBeamExplode::leave_() { botw::abi::call<void>(0x0250cbfcu, this); }

bool PriestBossBeamExplode::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x08000039u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1013bf58u>("")))
            vcallSelf<void, 0x114u>(this);
    }
    return true;
}

BOTW_EXPORT(0x0280eab8, &PriestBossBeamExplode::loadParams_);

BOTW_EXPORT(0x0280e858, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0250cb68u>);
BOTW_EXPORT(0x0280e8ac, &PriestBossBeamExplode::init_);
BOTW_EXPORT(0x0280e8b4, &PriestBossBeamExplode::calc_);
BOTW_EXPORT(0x0280eab4, &PriestBossBeamExplode::leave_);
BOTW_EXPORT(0x0280eb54, &PriestBossBeamExplode::handleMessage_);
BOTW_EXPORT(0x0280ec80, &aiHandlePendingChildChange);

BOTW_EXPORT(0x0280e7cc, (&constructAiZero<PriestBossBeamExplode, 0x0250cafcu, 0x1013bf6cu, 0xcu>));

} // namespace uking::ai
