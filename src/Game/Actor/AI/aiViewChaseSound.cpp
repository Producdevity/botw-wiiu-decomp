#include "Game/Actor/AI/aiViewChaseSound.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void ViewChaseSound::calc_() {
#if BOTW_GUEST_LAYOUT
    auto isChild = [this](const char* name) -> u32 {
        botw::GuestLocal<sead::SafeString> key(name);
        return botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr());
    };

    if (isChild(rodataStr<0x1016de94u>("")) == 1u) {
        botw::abi::call<void>(0x02950880u, rawPtr(mActor));
    } else {
        const void* const target_pos = rawPtr(mTargetPos_d);
        botw::GuestLocal<sead::Vector3f> pos;
        fieldAt<be<u32>>(pos.ptr(), 0x0u) = fieldAt<be<u32>>(target_pos, 0x0u);
        fieldAt<be<u32>>(pos.ptr(), 0x4u) = fieldAt<be<u32>>(target_pos, 0x4u);
        fieldAt<be<u32>>(pos.ptr(), 0x8u) = fieldAt<be<u32>>(target_pos, 0x8u);
        botw::abi::call<void>(0x02950718u, rawPtr(mActor), pos.ptr());
    }

    auto* child = vcallGetCurrentChild();
    const bool is_ended = aiIsChildFinished(child) || aiIsChildFailed(child);
    if (is_ended) {
        const bool is_either =
            isChild(rodataStr<0x1016de78u>("")) != 0u || isChild(rodataStr<0x1016dea4u>("")) != 0u;
        if (is_either) {
            botw::abi::call<void>(0x0295c744u, this);
            return;
        }
        if (isChild(rodataStr<0x1016de80u>("")) == 0u) {
            aiSetFinished(this);
            return;
        }
        if (botw::abi::call<u32>(0x0295c5c4u, this) != 0u) {
            botw::abi::call<void>(0x0295c744u, this);
        } else {
            botw::abi::call<u32>(0x0295cc1cu, this, 0u);
        }
        return;
    }

    if (aiIsChildChangeable(child)) {
        const bool is_either =
            isChild(rodataStr<0x1016de78u>("")) != 0u || isChild(rodataStr<0x1016dea4u>("")) != 0u;
        if (is_either) {
            if (botw::abi::call<u32>(0x0295c5c4u, this) != 0u) {
                botw::abi::call<void>(0x0295c744u, this);
                return;
            }
            if (botw::abi::call<u32>(0x0295cc1cu, this, 0u) != 0u)
                return;
        } else if (isChild(rodataStr<0x1016de80u>("")) != 0u &&
                   botw::abi::call<u32>(0x0295c5c4u, this) != 0u) {
            botw::abi::call<void>(0x0295c744u, this);
        }
    }

    const void* const target_pos = rawPtr(mTargetPos_d);
    botw::GuestLocal<sead::Vector3f> pos;
    fieldAt<be<u32>>(pos.ptr(), 0x0u) = fieldAt<be<u32>>(target_pos, 0x0u);
    fieldAt<be<u32>>(pos.ptr(), 0x4u) = fieldAt<be<u32>>(target_pos, 0x4u);
    fieldAt<be<u32>>(pos.ptr(), 0x8u) = fieldAt<be<u32>>(target_pos, 0x8u);

    botw::GuestLocal<sead::Vector3f> neg_up;
    neg_up->x = -botw::global_at<be<f32>, 0x10549de8u>();
    neg_up->y = -botw::global_at<be<f32>, 0x10549decu>();
    neg_up->z = -botw::global_at<be<f32>, 0x10549df0u>();

    const f32 dist_offset = botw::global_at<be<f32>, 0x1016de18u>();
    botw::abi::call<void>(0x02b67150u, pos.ptr(), pos.ptr(), neg_up.ptr(), dist_offset);

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1016de88u>("TargetPos"));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0295d49cu;

    child->setDynamicParamImpl<0x0295d7ecu>(pos.ptr(), key.ptr(), setter.ptr());
#endif
}

bool ViewChaseSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e14cu, 0x1048e148u, 0x1016ddb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016dda0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016dd90u>>(type);
}

void ViewChaseSound::loadParams_() {
    getStaticParam(&mTurnDir_s, "TurnDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0295ce30, &ViewChaseSound::calc_);
BOTW_EXPORT(0x0295d260, &ViewChaseSound::loadParams_);
BOTW_EXPORT(0x0295c4f8, (&constructAiZero<ViewChaseSound, kAiCtor, 0x1016ded0u>));
BOTW_EXPORT(0x0295c568, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0295d938, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0295d974, &aiPostLeave);
BOTW_EXPORT(0x0295d9f8, &ViewChaseSound::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
