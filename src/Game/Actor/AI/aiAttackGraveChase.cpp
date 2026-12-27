// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAttackGraveChase.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct AttackGraveChaseParamPackBuf {
    u8 mEntries[52 * 32]{};
    be<s32> mCount{};
};
BOTW_CHECK_SIZE(AttackGraveChaseParamPackBuf, 0x684);

} // namespace

bool AttackGraveChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b53cu, 0x1048b538u, 0x100d1f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d1f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d1f20u>>(type);
}

bool AttackGraveChase::init_(sead::Heap* heap) { return true; }

void AttackGraveChase::calc_() {
    botw::abi::call<void>(0x0379241cu, &mTimer, detail::readGlobal<f32>(0x100d1f78u));
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) != 0u) {
        botw::GuestLocal<sead::SafeString> child_name(
            botw::global_ptr_at<const char, 0x100d1f90u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, child_name.ptr()) != 0u) {
            const u32 action_time = static_cast<u32>(static_cast<s32>(*mActionTime_s));
            const u32 near_time = static_cast<u32>(static_cast<s32>(*mNearTime_s));
            mTimer = static_cast<f32>(static_cast<s32>(action_time - near_time));

            botw::GuestLocal<AttackGraveChaseParamPackBuf> pack;
            botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x025066b4u);
            pack->mCount = 0;

            botw::GuestLocal<sead::Vector3f> target_pos;
            botw::abi::call<void>(0x02505cc0u, this, target_pos.ptr());

            botw::GuestLocal<sead::SafeString> param_key(
                botw::global_ptr_at<const char, 0x100d1f98u>());
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), target_pos.ptr(), param_key.ptr(),
                                  0xffffffffu);
            botw::abi::call<void>(0x037b8284u, this, botw::global_ptr_at<const char, 0x100d1fa4u>(),
                                  pack.ptr());
            botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x02506750u, 0u, 0u);
            return;
        }
        setFinished();
        return;
    }

    if (child->callVirtual<u32>(0x24u) != 0u) {
        setFailed();
        return;
    }

    if (child->callVirtual<u32>(0x34u) != 0u) {
        const s32 action_time = static_cast<s32>(*mActionTime_s);
        if (action_time > 0 && toS32(static_cast<f32>(mTimer)) > action_time) {
            setFinished();
            return;
        }
    }

    void* actor = detail::ptrOf(mActor);
    const f32 self_x = detail::readField<f32>(actor, 0x204);
    const f32 self_y = detail::readField<f32>(actor, 0x214);
    const f32 self_z = detail::readField<f32>(actor, 0x224);

    botw::GuestLocal<detail::LocalStorage<0x0cu>> actor_ref;
    detail::writeField<u8>(actor_ref.ptr(), 0x0, static_cast<u8>(0u));
    detail::writeField<u32>(actor_ref.ptr(), 0x4, 0u);
    detail::writeField<u8>(actor_ref.ptr(), 0x8, static_cast<u8>(0u));

    void* target_link = detail::ptrOf(mTargetActor_d);
    if (detail::readField<s32>(target_link, 0x4) == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), nullptr);
    } else {
        const u32 link_id = detail::readField<u32>(target_link, 0x0);
        void* lock = botw::abi::call<void*>(0x0378d87cu, link_id);
        void* proc =
            botw::abi::call<void*>(0x0378d8dcu, link_id, detail::readField<u32>(target_link, 0x4),
                                   detail::readField<u8>(target_link, 0x8));
        if (proc != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x100d1f50u);
            }
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                proc = nullptr;
            botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), proc);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    void* sub_pos = botw::abi::call<void*>(0x030e3a9cu, actor_ref.ptr());
    const f32 target_y = detail::readField<f32>(sub_pos, 0x1c);
    const f32 target_x = detail::readField<f32>(sub_pos, 0x0c);
    const f32 target_z = detail::readField<f32>(sub_pos, 0x2c);

    const f32 dx = target_x - self_x;
    const f32 dz = target_z - self_z;
    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
    f32 inv_dist = detail::readGlobal<f32>(0x100d1f60u);
    if (dist_sq > inv_dist)
        inv_dist = detail::invSqrt(dist_sq);
    if (inv_dist * dist_sq < static_cast<f32>(*mEndNear_s))
        mIsNear = 1u;

    if (botw::abi::call<u32>(0x02af740cu, actor_ref.ptr()) != 0u) {
        mIsNear = 0u;
    } else if (mIsNear != 0u && (target_y - self_y) > static_cast<f32>(*mEndHeight_s)) {
        setFailed();
        botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
        return;
    }

    botw::GuestLocal<sead::Vector3f> dest_pos;
    botw::abi::call<void>(0x02505cc0u, this, dest_pos.ptr());
    ksys::act::ai::ActionBase* cur_child = vcallGetCurrentChild();

    botw::GuestLocal<sead::SafeString> param_key(botw::global_ptr_at<const char, 0x100d1f98u>());
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf;
    setter_pmf->delta = 0;
    setter_pmf->index = -1;
    setter_pmf->fn_or_vptr_off = 0x0250664cu;
    cur_child->setDynamicParamImpl<0x0250699cu>(dest_pos.ptr(), param_key.ptr(), setter_pmf.ptr());

    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

void AttackGraveChase::leave_() {}

void AttackGraveChase::loadParams_() {
    getStaticParam(&mActionTime_s, "ActionTime");
    getStaticParam(&mNearTime_s, "NearTime");
    getStaticParam(&mEndHeight_s, "EndHeight");
    getStaticParam(&mEndNear_s, "EndNear");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02506b30, &AttackGraveChase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02505c64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02505cb8, &AttackGraveChase::init_);
BOTW_EXPORT(0x02505ed8, &AttackGraveChase::calc_);
BOTW_EXPORT(0x025063e0, &AttackGraveChase::leave_);
BOTW_EXPORT(0x025063e4, &AttackGraveChase::loadParams_);

} // namespace uking::ai
