// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyLiftShootItem.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool EnemyLiftShootItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd40u, 0x1048bd3cu, 0x100ec6d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec6c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec6b8u>>(type);
}

bool EnemyLiftShootItem::init_(sead::Heap* heap) { return true; }

void EnemyLiftShootItem::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x025b8df0u, this, params);
}

void EnemyLiftShootItem::calc_() {
    ksys::act::ai::ActionBase* child = nullptr;
    bool child_finished = false;
    {
        botw::GuestLocal<sead::SafeString> key_c78c(sead::SafeString::fromGuestAddr(0x100ec78cu));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_c78c.ptr()) != 0u) {
            botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
            child = vcallGetCurrentChild();
            child_finished = child->callVirtual<u32>(0x2cu) != 0u;
        } else {
            botw::GuestLocal<sead::Vector3f> target_copy;
            const void* target_src = detail::ptrOf(mTargetPos_d);
            detail::writeField<u32>(target_copy.ptr(), 0x0,
                                    detail::readField<u32>(target_src, 0x0));
            detail::writeField<u32>(target_copy.ptr(), 0x4,
                                    detail::readField<u32>(target_src, 0x4));
            detail::writeField<u32>(target_copy.ptr(), 0x8,
                                    detail::readField<u32>(target_src, 0x8));
            botw::abi::call<void>(0x02950718u, detail::ptrOf(mActor), target_copy.ptr());
            child = vcallGetCurrentChild();
            child_finished = child->callVirtual<u32>(0x2cu) != 0u;
        }
    }

    if (child_finished || child->callVirtual<u32>(0x24u) != 0u) {
        bool is_throw_or_hold = true;
        {
            botw::GuestLocal<sead::SafeString> key_c770(
                sead::SafeString::fromGuestAddr(0x100ec770u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_c770.ptr()) == 0u) {
                botw::GuestLocal<sead::SafeString> key_c778(
                    sead::SafeString::fromGuestAddr(0x100ec778u));
                if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_c778.ptr()) == 0u) {
                    is_throw_or_hold = false;
                }
            }
        }
        if (is_throw_or_hold) {
            if (child->callVirtual<u32>(0x24u) != 0u) {
                void* actor = detail::ptrOf(mActor);
                const f32 c = detail::readGlobal<f32>(0x100ec744u);
                const f32 pos_x = detail::readField<f32>(actor, 0x204);
                const f32 pos_y = detail::readField<f32>(actor, 0x214);
                const f32 pos_z = detail::readField<f32>(actor, 0x224);
                const f32 dir_x = detail::readField<f32>(actor, 0x200);
                const f32 dir_y = detail::readField<f32>(actor, 0x210);
                const f32 dir_z = detail::readField<f32>(actor, 0x220);
                const f32 off_x = dir_x * c;
                const f32 off_y = dir_y * c;
                const f32 off_z = dir_z * c;
                botw::GuestLocal<sead::Vector3f> shoot_pos;
                shoot_pos->x = pos_x + off_x;
                shoot_pos->y = pos_y + off_y;
                shoot_pos->z = pos_z + off_z;
                botw::abi::call<void>(0x025b9014u, this, shoot_pos.ptr());
            } else {
                botw::abi::call<void>(0x025b94bcu, this);
            }
        } else {
            botw::GuestLocal<sead::SafeString> key_c78c_b(
                sead::SafeString::fromGuestAddr(0x100ec78cu));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_c78c_b.ptr()) == 0u) {
                setFinished();
            } else if (child->callVirtual<u32>(0x2cu) == 0u) {
                setFailed();
            } else {
                botw::abi::call<void>(0x025b94bcu, this);
            }
        }
    } else if (child->callVirtual<u32>(0x34u) != 0u) {
        botw::GuestLocal<sead::SafeString> key_c770_b(sead::SafeString::fromGuestAddr(0x100ec770u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_c770_b.ptr()) != 0u) {
            void* sub_a = botw::abi::call<void*>(0x0378af4cu, detail::ptrOf(mActor));
            if (sub_a == nullptr) {
                setFailed();
            } else {
                void* sub_b = botw::abi::call<void*>(0x0378af4cu, detail::ptrOf(mActor));
                if (sub_b != nullptr && detail::readField<u8>(sub_b, 0x54) != 1u) {
                    setFailed();
                }
            }
            botw::GuestLocal<sead::SafeString> key_c780(
                sead::SafeString::fromGuestAddr(0x100ec780u));
            botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x025b9e58u});
            child->setDynamicParamImpl<0x025ba338u>(detail::ptrOf(mTargetPos_d), key_c780.ptr(),
                                                    pmf.ptr());
        }
    }

    botw::GuestLocal<sead::SafeString> key_c79c(sead::SafeString::fromGuestAddr(0x100ec79cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_c79c.ptr()) != 0u) {
        botw::GuestLocal<sead::SafeString> key_c780_b(sead::SafeString::fromGuestAddr(0x100ec780u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_b(ksys::act::ai::GhsPmf{0, -1, 0x025b9e58u});
        child->setDynamicParamImpl<0x025ba338u>(detail::ptrOf(mTargetPos_d), key_c780_b.ptr(),
                                                pmf_b.ptr());
    }
}

void EnemyLiftShootItem::loadParams_() {
    getStaticParam(&mShootAngle_s, "ShootAngle");
    getStaticParam(&mShootDist_s, "ShootDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mShootItem_d, "ShootItem");
}

BOTW_EXPORT(0x025ba4cc, &EnemyLiftShootItem::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025ba588, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025b8c20, &EnemyLiftShootItem::init_);
BOTW_EXPORT(0x025b9010, &EnemyLiftShootItem::enter_);
BOTW_EXPORT(0x025b9554, &EnemyLiftShootItem::calc_);
BOTW_EXPORT(0x025b9ad4, &EnemyLiftShootItem::loadParams_);

} // namespace uking::ai
