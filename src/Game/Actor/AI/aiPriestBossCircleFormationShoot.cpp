#include "Game/Actor/AI/aiPriestBossCircleFormationShoot.h"
#include "Game/Actor/Action/actionCommon.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void setChildTargetPos(ksys::act::ai::ActionBase* child, void* target_pos) {
    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x1013c910u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x02812050u;
    child->setDynamicParamImpl<0x02812210u>(target_pos, target_key.ptr(), setter.ptr());
}

} // namespace

bool PriestBossCircleFormationShoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0281b804u, this, heap);
}

void PriestBossCircleFormationShoot::calc_() {
    botw::abi::call<void>(0x0281b8f0u, this);
    ksys::act::ai::ActionBase* const child = vcallGetCurrentChild();
    if (child == nullptr)
        return;

    botw::GuestLocal<sead::SafeString> shoot_key(sead::SafeString::fromGuestAddr(0x1013c908u));
    const u32 is_shoot = botw::abi::call<u32>(0x037b82e8u, this, shoot_key.ptr());
    const f32 timer_end = detail::readGlobal<f32>(0x1013c904u);
    if (is_shoot != 0u) {
        const f32 homing_time = detail::readField<f32>(detail::readPtr(this, 0x50), 0x0);
        if (homing_time < detail::readGlobal<f32>(0x1013c900u)) {
            void* const partner_pos = botw::abi::call<void*>(0x0294e9e0u, detail::ptrOf(mActor));
            setChildTargetPos(child, partner_pos);
        } else if (detail::readField<f32>(this, 0x54) > timer_end) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x54));
            void* const partner_pos = botw::abi::call<void*>(0x0294e9e0u, detail::ptrOf(mActor));
            setChildTargetPos(child, partner_pos);
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> move_key(sead::SafeString::fromGuestAddr(0x1013c91cu));
    if (botw::abi::call<u32>(0x037b82e8u, this, move_key.ptr()) == 0u)
        return;

    void* unit = detail::readPtr(detail::readPtr(this, 0x20), 0x0);
    if (detail::readGlobal<u32>(0x10486fbcu) == 0u) {
        detail::writeGlobal<u32>(0x10486fbcu, 1u);
        detail::writeGlobal<u32>(0x1048712cu, 0x1013c8e0u);
    }
    if (unit != nullptr &&
        detail::vcallAt<u32>(unit, 0x0, 0x0c, detail::globalPtr(0x1048712cu)) == 0u)
        unit = nullptr;

    botw::GuestLocal<sead::Vector3f> target_pos;
    detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readGlobal<u32>(0x10549dd8u));
    if (unit == nullptr)
        return;

    const u32 slot_idx = botw::abi::call<u32>(0x02b482e0u, unit, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02b48f70u, unit, target_pos.ptr(), slot_idx) == 0u)
        return;

    setChildTargetPos(child, target_pos.ptr());

    if (child->callVirtual<u32>(0x2cu) == 0u && child->callVirtual<u32>(0x24u) == 0u)
        return;

    if (void* const body = botw::abi::call<void*>(0x03798e3cu, detail::ptrOf(mActor))) {
        void* const zero_vec = detail::globalPtr(0x10549dd0u);
        botw::abi::call<void>(0x03489708u, body, zero_vec, timer_end);
        botw::abi::call<void>(0x03489868u, body, zero_vec, timer_end);
    }

    botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x028120b8u);
    detail::writeField<u32>(pack.ptr(), 0x680, 0u);
    {
        botw::GuestLocal<sead::SafeString> param_key(sead::SafeString::fromGuestAddr(0x1013c910u));
        pack->addVec3(*target_pos, *param_key, -1);
    }
    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr<const char>(0x1013c91cu),
                          pack.ptr());
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x02812154u, 0u, 0u);
}

void PriestBossCircleFormationShoot::leave_() { botw::abi::call<void>(0x0281bdccu, this); }

bool PriestBossCircleFormationShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d308u, 0x1048d30cu, 0x1013c8f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d2f8u, 0x1048d2fcu, 0x1013c8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013c8c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013c8b0u>>(type);
}

BOTW_EXPORT(0x02811584, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0281b7a8u>);
BOTW_EXPORT(0x028115d8, &PriestBossCircleFormationShoot::init_);
BOTW_EXPORT(0x0281161c, &PriestBossCircleFormationShoot::calc_);
BOTW_EXPORT(0x02811b9c, &PriestBossCircleFormationShoot::leave_);
BOTW_EXPORT(0x0281235c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02812398, &aiPostLeave);
BOTW_EXPORT(0x028123b0, &PriestBossCircleFormationShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
