#include "Game/Actor/AI/aiPlayerClimb.h"

#include "Game/Actor/AI/aiChildHelpers.h"
#include "Game/Actor/AI/aiPlayerTraversal.h"

namespace uking::ai {

bool PlayerClimb::tryContextAction() {
    botw::abi::call<void>(0x02d6b990u, rawPtr(mActor));
    return traversal::tryContextAction<0x101deb28u, false>(*this);
}

bool PlayerClimb::tryGrabLadder() {
    void* player = rawPtr(mActor);
    const auto front = traversal::forward(player);
    sead::Vector3f movement{fieldAt<be<f32>>(player, 0x25cu), 0.0f,
                            fieldAt<be<f32>>(player, 0x264u)};
    normalize(movement);
    const auto start = traversal::offset(traversal::position(player, 0.5f), movement, 0.5f);
    const f32 reach =
        botw::global_at<be<f32>, 0x101e5f94u>() + botw::global_at<be<f32>, 0x101deba0u>();
    const auto end = traversal::offset(start, front, reach);
    traversal::Ray ray(11u);
    if (!traversal::findLadder(*this, ray, start, end))
        return false;
    botw::abi::call<void>(0x02d01e74u, this, botw::global_ptr_at<const char, 0x101deba4u>(),
                          nullptr);
    return true;
}

void PlayerClimb::calc_() {
    botw::abi::call<void>(0x02d02148u, this);
    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;

    tryContextAction();
    if (isCurrentChild(*this, 0x101debb0u)) {
        if (tryGrabLadder())
            return;
        if (botw::abi::call<u32>(0x02de42bcu, traversal::input(rawPtr(mActor)), 32u) != 0u)
            botw::abi::call<void>(0x02da2328u, rawPtr(mActor));
    }
    auto* child = vcallGetCurrentChild();
    if ((child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) &&
        isCurrentChild(*this, 0x101debbcu)) {
        botw::abi::call<void>(0x02d01e78u, this);
        return;
    }

    bool reverse = false;
    if (botw::abi::call<u32>(0x02de4280u, traversal::input(rawPtr(mActor)), 2u) != 0u) {
        void* player = rawPtr(mActor);
        if (fieldAt<be<f32>>(player, 0x1ac4u) > botw::global_at<be<f32>, 0x101debacu>()) {
            botw::GuestLocal<be<u32>> yaw;
            botw::abi::call<void>(0x02d5a5d8u, player, yaw.ptr());
            const u32 mask = botw::global_at<be<u32>, 0x1031c9f4u>();
            botw::GuestLocal<be<u32>> delta((fieldAt<be<u32>>(player, 0x16a0u) - *yaw) & mask);
            botw::GuestLocal<be<u32>> limit(0x20000000u & mask);
            reverse = botw::abi::call<u32>(0x02d69d4cu, player, delta.ptr(), limit.ptr()) == 1u;
        }
    }
    auto& flags = fieldAt<be<u32>>(rawPtr(mActor), 0x840u);
    constexpr u32 reverseMask = 0x02000000u;
    flags = reverse ? flags | reverseMask : flags & ~reverseMask;
}

bool PlayerClimb::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool PlayerClimb::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901f4u, 0x1049119cu, 0x101deb18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101deb08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101deaf8u>>(type);
}

BOTW_EXPORT(0x02d01c9c, (&constructAiZero<PlayerClimb, kAiCtor, 0x101debf0u>));
BOTW_EXPORT(0x02d01e38, &PlayerClimb::isChangeable);
BOTW_EXPORT(0x02d022d4, &PlayerClimb::tryContextAction);
BOTW_EXPORT(0x02d024a4, &PlayerClimb::tryGrabLadder);
BOTW_EXPORT(0x02d0296c, &PlayerClimb::calc_);
BOTW_EXPORT(0x02d02fcc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d03008, &aiPostLeave);
BOTW_EXPORT(0x02d03014, &PlayerClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d030d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
