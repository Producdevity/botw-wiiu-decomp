#include "Game/Actor/AI/aiMimicEnemyFindPlayer.h"

#include "Game/Actor/Action/actionCommon.h"
#include "random/seadRandom.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void MimicEnemyFindPlayer::calc_() {
    const void* actor_pos = botw::abi::call<const void*>(0x0294ecd8u, detail::ptrOf(mActor));
    botw::GuestLocal<sead::Vector3f> pos{};
    detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor_pos, 0x0));
    detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor_pos, 0x4));
    detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor_pos, 0x8));
    botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), pos.ptr());

    auto* child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
        botw::GuestLocal<sead::SafeString> end_key(botw::global_ptr_at<const char, 0x10127d18u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, end_key.ptr()) != 0u) {
            detail::setFinished(this);
            return;
        }
    }

    auto* cur_child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(cur_child, 0x0c, 0x34) != 0u) {
        botw::GuestLocal<sead::SafeString> wait_key(botw::global_ptr_at<const char, 0x10127d20u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, wait_key.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x0294e318u, detail::ptrOf(mActor)) == 0u) {
                detail::setFailed(this);
                return;
            }
            if (detail::vcallAt<u32>(this, 0x0c, 0x11c) != 0u) {
                detail::vcallAt<void>(this, 0x0c, 0x144);
                detail::writeField<u8>(detail::readPtr(this, 0xc4), 0x0, 1u);
                botw::abi::call<void>(0x02953114u, detail::ptrOf(mActor));
                botw::abi::call<void>(0x029530a0u, detail::ptrOf(mActor));

                if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
                    detail::writeGlobal<u32>(0x104867bcu, 1u);
                    detail::writeGlobal<u32>(0x104867b8u, 0x10127ce8u);
                }
                void* actor = detail::ptrOf(mActor);
                if (actor != nullptr &&
                    detail::vcallAt<u32>(actor, 0xe8, 0x0c,
                                         botw::global_ptr_at<u8, 0x104867b8u>()) != 0u &&
                    actor != nullptr) {
                    detail::writeField<u32>(actor, 0xa0c,
                                            detail::readField<u32>(actor, 0xa0c) & 0xfffeffffu);
                }
                botw::abi::call<void>(0x02764d94u, this);
                botw::abi::call<void>(0x02764dc4u, this);
                return;
            }
            if (detail::vcallAt<u32>(this, 0x0c, 0x15c) != 0u) {
                botw::abi::call<void>(0x031251acu, detail::fieldPtr(this, 0x90),
                                      detail::readGlobal<f32>(0x10127d08u));
                if (!(detail::readField<f32>(this, 0x94) > detail::readGlobal<f32>(0x10127d00u))) {
                    detail::setFailed(this);
                    return;
                }
            } else {
                const u32 t_min = detail::readField<u32>(this, 0x98);
                const u32 t_max = detail::readField<u32>(this, 0x9c);
                u32 picked = t_min;
                if (t_min != t_max) {
                    auto* rng = detail::readGlobalPtr<sead::Random>(0x1046c948u);
                    const u32 rand_u32 = rng->getU32();
                    picked += static_cast<u32>(
                        (static_cast<u64>(rand_u32) * static_cast<u64>(t_max - t_min)) >> 32u);
                }
                const f32 time = static_cast<f32>(static_cast<s32>(picked));
                detail::writeField<f32>(this, 0x94, time);
                if (!(time > detail::readGlobal<f32>(0x10127d00u))) {
                    detail::setFailed(this);
                    return;
                }
            }
        }
    }

    auto* target = vcallGetCurrentChild();
    void* vec_ptr = botw::abi::call<void*>(0x0294e940u, detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> key(botw::global_ptr_at<const char, 0x10127d2cu>());
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x027657fcu;
    target->setDynamicParamImpl<0x027658a4u>(vec_ptr, key.ptr(), setter.ptr());
}

bool MimicEnemyFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc64u, 0x1048cc60u, 0x10127cb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x10127c98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10127c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10127c78u>>(type);
}

bool MimicEnemyFindPlayer::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x02764cec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02764fb0, &MimicEnemyFindPlayer::calc_);
BOTW_EXPORT(0x027659f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02765a2c, &aiPostLeave);
BOTW_EXPORT(0x02765aa4, &MimicEnemyFindPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02765c48, &MimicEnemyFindPlayer::isChangeable);

} // namespace uking::ai
