// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossLineFormationFall.h"

#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "random/seadRandom.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void PriestBossLineFormationFall::calc_() {
    botw::abi::call<void>(0x0281b8f0u, this);

    botw::GuestLocal<sead::SafeString> key_0294(sead::SafeString::fromGuestAddr(0x10140294u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_0294.ptr()) == 0u)
        return;

    if (botw::abi::call<u32>(0x02b62630u) != 0u || botw::abi::call<u32>(0x02b624ecu) != 0u) {
        void* actor_holder = detail::readPtr(this, 0x20);
        if (detail::readGlobal<u32>(0x10486fbcu) == 0u) {
            detail::writeGlobal<u32>(0x10486fbcu, 1u);
            detail::writeGlobal<u32>(0x1048712cu, 0x10140258u);
        }
        void* link_actor = detail::readPtr(actor_holder, 0x0);
        if (link_actor != nullptr &&
            detail::vcallAt<u32>(link_actor, 0x0, 0x0c, detail::globalPtr(0x1048712cu)) == 0u) {
            link_actor = nullptr;
        }
        const s32 count = botw::abi::call<s32>(0x02b482e0u, link_actor, detail::ptrOf(mActor));
        const f32 angle = detail::readGlobal<f32>(0x10140278u) * static_cast<f32>(count);

        sead::Random* rng = detail::readGlobalPtr<sead::Random>(0x1046c948u);
        const f32 u = std::bit_cast<f32>((rng->getU32() >> 9u) | 0x3f800000u) -
                      detail::readGlobal<f32>(0x1014028cu);
        const f32 base_r = detail::readGlobal<f32>(0x10140288u);
        const f32 radius = std::fmaf(u, base_r, base_r);
        const f32 cos_a =
            static_cast<f32>(botw::abi::call<f64>(0x04210d48u, static_cast<f64>(angle)));
        const f32 sin_a =
            static_cast<f32>(botw::abi::call<f64>(0x04210514u, static_cast<f64>(angle)));

        mOffset.x = radius * cos_a;
        detail::writeField<u32>(&mOffset, 0x4, detail::readGlobal<u32>(0x10140290u));
        mOffset.z = radius * sin_a;
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    botw::GuestLocal<sead::Vector3f> base_pos;
    botw::abi::call<void>(0x0282bedcu, base_pos.ptr(), this);

    botw::GuestLocal<sead::Vector3f> pos_a;
    botw::GuestLocal<sead::Vector3f> pos_b;
    std::memcpy(pos_b.ptr(), base_pos.ptr(), sizeof(sead::Vector3f));

    const f32 height_off = detail::readField<f32>(detail::ptrOf(mWarpHightOffset_s), 0x0);
    pos_a->x = static_cast<f32>(base_pos->x) + static_cast<f32>(mOffset.x);
    pos_a->y = (static_cast<f32>(base_pos->y) + height_off) + static_cast<f32>(mOffset.y);
    pos_a->z = static_cast<f32>(base_pos->z) + static_cast<f32>(mOffset.z);

    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0282cb50u;

    botw::GuestLocal<sead::SafeString> key_a(sead::SafeString::fromGuestAddr(0x101402a8u));
    child->setDynamicParamImpl<0x0282cd10u>(pos_a.ptr(), key_a.ptr(), setter.ptr());

    botw::GuestLocal<sead::SafeString> key_b(sead::SafeString::fromGuestAddr(0x1014029cu));
    child->setDynamicParamImpl<0x0282cd10u>(pos_b.ptr(), key_b.ptr(), setter.ptr());
}

void PriestBossLineFormationFall::loadParams_() {
    botw::abi::call<void>(0x0281bfc0u, this); // base::loadParams_
    getStaticParam(&mWarpHightOffset_s, "WarpHightOffset");
}

bool PriestBossLineFormationFall::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0281b804u, this, heap);
}

void PriestBossLineFormationFall::leave_() { botw::abi::call<void>(0x0281bdccu, this); }

bool PriestBossLineFormationFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d420u, 0x1048d424u, 0x10140268u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d2f8u, 0x1048d2fcu, 0x101401e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101401d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101401c0u>>(type);
}

BOTW_EXPORT(0x0282c074, &PriestBossLineFormationFall::calc_);
BOTW_EXPORT(0x0282c464, &PriestBossLineFormationFall::loadParams_);

BOTW_EXPORT(0x0282be3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0281b7a8u>);
BOTW_EXPORT(0x0282be90, &PriestBossLineFormationFall::init_);
BOTW_EXPORT(0x0282c460, &PriestBossLineFormationFall::leave_);
BOTW_EXPORT(0x0282ce5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282ceac, &PriestBossLineFormationFall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
