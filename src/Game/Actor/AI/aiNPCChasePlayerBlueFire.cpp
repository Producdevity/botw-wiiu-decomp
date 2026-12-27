#include "Game/Actor/AI/aiNPCChasePlayerBlueFire.h"

#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

u32 queryCurrentChild(const ksys::act::ai::Ai* self, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> key(guest_name);
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr());
}

} // namespace

void NPCChasePlayerBlueFire::calc_() {
    auto* cur_child = vcallGetCurrentChild();
    if (aiIsCurrentChildRaw(this, rodataStr<0x1012dbe8u>(""))) {
        if (botw::abi::call<u32>(0x027947e8u, this) != 0u)
            botw::abi::call<void>(0x02794b74u, this);
        return;
    }

    const sead::Vector3f actor_pos = actorPosition(rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> pos_a;
    botw::GuestLocal<sead::Vector3f> pos_b;
    botw::abi::call<void>(0x02794a68u, this, pos_a.ptr(), pos_b.ptr());

    if (botw::abi::call<u32>(0x02794664u, this) == 0u ||
        botw::abi::call<u32>(0x027946f4u, this, pos_b.ptr()) == 0u) {
        if (queryCurrentChild(this, rodataStr<0x1012dbf8u>("")) != 1u) {
            botw::abi::call<void>(0x02794d08u, this);
            return;
        }
        botw::abi::call<void>(0x03125264u, &mLostTimer);
        const f32 threshold = static_cast<f32>(botw::global_at<be<f32>, 0x1012dbe4u>());
        if (!(static_cast<f32>(mLostTimer.cur) > threshold)) {
            botw::abi::call<void>(0x027945bcu, this);
            return;
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012dc10u>(""))) {
        const f32 dist = animal::horizontalDistance(
            actor_pos.x, actor_pos.z, static_cast<f32>(pos_b->x), static_cast<f32>(pos_b->z));
        if (dist > static_cast<f32>(*rawPtr(mLeaveDist_s))) {
            botw::abi::call<void>(0x02794b74u, this);
            return;
        }
    } else {
        if (queryCurrentChild(this, rodataStr<0x1012dbf0u>("")) != 1u) {
            botw::abi::call<void>(0x02794b74u, this);
            return;
        }
        const f32 dist = animal::horizontalDistance(
            actor_pos.x, actor_pos.z, static_cast<f32>(pos_b->x), static_cast<f32>(pos_b->z));
        if (dist < static_cast<f32>(*rawPtr(mNearDist_s))) {
            botw::abi::call<void>(0x02794c28u, this);
            return;
        }
        bool switch_to_chase = false;
        if (aiIsCurrentChildRaw(this, rodataStr<0x1012dbf0u>(""))) {
            if (aiIsChildFinished(cur_child) || aiIsChildFailed(cur_child))
                switch_to_chase = true;
        }
        if (switch_to_chase) {
            botw::abi::call<void>(0x02794b74u, this);
            return;
        }
    }

    const sead::Vector3f* target_pos =
        aiIsCurrentChildRaw(this, rodataStr<0x1012dbf0u>("")) ? pos_b.ptr() : pos_a.ptr();
    boss::propagateVec3Param<0x1012dc04u, 0x02795724u, 0x027958e4u>(cur_child, "", target_pos);
}

bool NPCChasePlayerBlueFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce20u, 0x1048ce1cu, 0x1012db28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012db18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012db08u>>(type);
}

BOTW_EXPORT(0x02794560, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02794e28, &NPCChasePlayerBlueFire::calc_);
BOTW_EXPORT(0x02795a30, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02795a6c, &aiPostLeave);
BOTW_EXPORT(0x02795a78, &NPCChasePlayerBlueFire::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
