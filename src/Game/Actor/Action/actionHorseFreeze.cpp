// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseFreeze.h"

#include "Game/Actor/Action/actionCommon.h"
#include "botw/globals.h"
#include "prim/seadRuntimeTypeInfo.h"

namespace uking::action {

void HorseFreeze::calc_() {
    botw::abi::call<void>(0x023fe96cu, this);

    const f32 timer = detail::readField<f32>(this, 0x34);
    const f32 delay = static_cast<f32>(*detail::ptrOf(mPauseDelayFrames_s));
    if (timer >= delay) {
        if (void* sub_obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
            sub_obj != nullptr) {
            detail::writeField<u16>(sub_obj, 0x3e,
                                    static_cast<u16>(detail::readField<u16>(sub_obj, 0x3e) | 8u));
        }

        const f32 target_rate = detail::readGlobal<f32>(0x1006c5f8u);
        s32 idx = 0;
        while (true) {
            void* sub394 = detail::readPtr(detail::ptrOf(mActor), 0x394);
            const s32 count_94 = detail::readField<s32>(sub394, 0x94);
            if (count_94 < 1) {
                if (idx >= 0)
                    break;
            } else {
                void* sub98 = detail::readPtr(sub394, 0x98);
                if (idx >= detail::readField<s32>(sub98, 0x18))
                    break;
            }
            botw::GuestLocal<sead::SafeString> anm_name(
                botw::global_at<sead::SafeString, 0x1006c560u>());
            botw::abi::call<void>(0x0370e720u, sub394, 0, idx, anm_name.ptr(), target_rate);
            ++idx;
        }

        void* body = detail::readPtr(this, 0x38);
        if (body != nullptr && (botw::abi::call<bool>(0x03485c18u, body) ||
                                botw::abi::call<bool>(0x03486c10u, body))) {
            botw::abi::call<void>(0x03485f68u, body);
        }
    } else {
        void* body = detail::readPtr(this, 0x38);
        if (body != nullptr && !botw::abi::call<bool>(0x03485c18u, body) &&
            !botw::abi::call<bool>(0x03486c10u, body)) {
            botw::abi::call<void>(0x03485e4cu, body);
        }
    }

    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x34),
                          detail::readGlobal<f32>(0x1006c608u));

    using HorseTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487250u, 0x1048724cu, 0x1006c5d8u>;
    const auto* rtti = HorseTypeNode::get();
    void* actor = detail::ptrOf(mActor);
    if (actor != nullptr && detail::vcallAt<bool>(actor, 0xe8, 0xc, rtti)) {
        if ((detail::readField<u16>(actor, 0xb4c) & 8u) == 0u) {
            detail::setFinished(this);
        }
    }
}

bool HorseFreeze::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487488u, 0x1048748cu, 0x1006c5a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006c598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006c588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006c578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006c568u>>(type);
}

void HorseFreeze::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
    getStaticParam(&mCanRiddenWhenLeave_s, "CanRiddenWhenLeave");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mThrowOffAttackRigidBodyName_s, "ThrowOffAttackRigidBodyName");
    getDynamicParam(&mIsEnableThrowOffAttack_d, "IsEnableThrowOffAttack");
}

BOTW_EXPORT(0x02283d1c, &HorseFreeze::calc_);
BOTW_EXPORT(0x022840fc, &HorseFreeze::loadParams_);
BOTW_EXPORT(0x02283af0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0228459c, &HorseFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
