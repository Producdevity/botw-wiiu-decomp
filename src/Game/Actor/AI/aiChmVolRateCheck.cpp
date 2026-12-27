#include "Game/Actor/AI/aiChmVolRateCheck.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void ChmVolRateCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto zero = sead::Vector3f::zero();
    for (s32 i = 0; i < 8; ++i)
        mCorners[i] = zero;

    void* const actor = detail::ptrOf(mActor);
    mHasTarget = 0u;

    const auto* actor_min = detail::fieldPtr<const sead::Vector3f>(actor, 0x34c);
    const auto* actor_max = detail::fieldPtr<const sead::Vector3f>(actor, 0x358);
    mActorMin = *actor_min;
    mActorMax = *actor_max;
    mActorVolume = (static_cast<f32>(mActorMax.x) - static_cast<f32>(mActorMin.x)) *
                   (static_cast<f32>(mActorMax.y) - static_cast<f32>(mActorMin.y)) *
                   (static_cast<f32>(mActorMax.z) - static_cast<f32>(mActorMin.z));

    void* const p4fc = detail::readPtr(actor, 0x4fc);
    if (p4fc != nullptr) {
        void* const p28 = detail::readPtr(p4fc, 0x28);
        if (p28 != nullptr && detail::readField<s32>(p28, 0x8) > 0) {
            void* const p0c = detail::readPtr(p28, 0xc);
            botw::GuestLocal<detail::LocalStorage<0xc>> link_buf;
            detail::writeField<u8>(link_buf.ptr(), 0x0, 0u);
            detail::writeField<u32>(link_buf.ptr(), 0x4, 0u);
            detail::writeField<u8>(link_buf.ptr(), 0x8, 0u);
            if (void* const target_ref = detail::readPtr(p0c, 0x0)) {
                botw::abi::call<void>(0x03138570u, target_ref, link_buf.ptr());
                if (detail::readPtr(link_buf.ptr(), 0x4) != nullptr) {
                    botw::GuestLocal<sead::Vector3f> bounds_min;
                    botw::GuestLocal<sead::Vector3f> bounds_max;
                    if (botw::abi::call<u32>(0x030e1e64u, link_buf.ptr(), bounds_min.ptr(),
                                             bounds_max.ptr()) != 0u) {
                        mHasTarget = 1u;
                        void* const target_mtx =
                            botw::abi::call<void*>(0x030e3a9cu, link_buf.ptr());
                        sead::Vector3f target_pos;
                        target_pos.x = *detail::fieldPtr<const be<f32>>(target_mtx, 0x0c);
                        target_pos.y = *detail::fieldPtr<const be<f32>>(target_mtx, 0x1c);
                        target_pos.z = *detail::fieldPtr<const be<f32>>(target_mtx, 0x2c);

                        mTargetMin = *bounds_min;
                        mTargetMax = *bounds_max;
                        mTargetVolume =
                            (static_cast<f32>(bounds_max->x) - static_cast<f32>(bounds_min->x)) *
                            (static_cast<f32>(bounds_max->y) - static_cast<f32>(bounds_min->y)) *
                            (static_cast<f32>(bounds_max->z) - static_cast<f32>(bounds_min->z));

                        mCorners[0] = {bounds_min->x, bounds_min->y, bounds_min->z};
                        mCorners[1] = {bounds_max->x, bounds_min->y, bounds_min->z};
                        mCorners[2] = {bounds_max->x, bounds_min->y, bounds_max->z};
                        mCorners[3] = {bounds_min->x, bounds_min->y, bounds_max->z};
                        mCorners[4] = {bounds_min->x, bounds_max->y, bounds_min->z};
                        mCorners[5] = {bounds_max->x, bounds_max->y, bounds_min->z};
                        mCorners[6] = {bounds_max->x, bounds_max->y, bounds_max->z};
                        mCorners[7] = {bounds_min->x, bounds_max->y, bounds_max->z};

                        void* const target_mtx2 =
                            botw::abi::call<void*>(0x030e3a9cu, link_buf.ptr());
                        botw::GuestLocal<detail::LocalStorage<0x30>> mtx_a;
                        botw::GuestLocal<detail::LocalStorage<0x30>> mtx_b;
                        detail::copyWords(mtx_a.ptr(), target_mtx2, 12u);
                        botw::abi::call<void>(0x03c6ff74u, detail::fieldPtr(actor, 0x1f8),
                                              mtx_b.ptr());
                        for (s32 i = 0; i < 8; ++i) {
                            botw::abi::call<void>(0x03c6fdb4u, mtx_a.ptr(), &mCorners[i],
                                                  &mCorners[i]);
                            botw::abi::call<void>(0x03c6fdb4u, mtx_b.ptr(), &mCorners[i],
                                                  &mCorners[i]);
                        }
                        mMode = 1u;
                        mTargetMin.x =
                            static_cast<f32>(bounds_min->x) + static_cast<f32>(target_pos.x);
                        mTargetMin.y =
                            static_cast<f32>(bounds_min->y) + static_cast<f32>(target_pos.y);
                        mTargetMin.z =
                            static_cast<f32>(bounds_min->z) + static_cast<f32>(target_pos.z);
                        mTargetMax.x =
                            static_cast<f32>(bounds_max->x) + static_cast<f32>(target_pos.x);
                        mTargetMax.y =
                            static_cast<f32>(bounds_max->y) + static_cast<f32>(target_pos.y);
                        mTargetMax.z =
                            static_cast<f32>(bounds_max->z) + static_cast<f32>(target_pos.z);
                    }
                }
            }
            botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
        }
    }

    botw::abi::call<void>(0x025419fcu, this);
    mFlags.set(Flag_Changeable);
}

void ChmVolRateCheck::calc_() {
    void* const actor = detail::ptrOf(mActor);
#if BOTW_GUEST_LAYOUT
    (void)*detail::fieldPtr<const volatile u32>(actor, 0x204);
    (void)*detail::fieldPtr<const volatile u32>(actor, 0x214);
    (void)*detail::fieldPtr<const volatile u32>(actor, 0x224);
#endif
    if (mHasTarget == 0u)
        return;

    const f32 scale = detail::readField<f32>(actor, 0x274);
    const f32 min_x = static_cast<f32>(mActorMin.x) * scale;
    const f32 min_y = static_cast<f32>(mActorMin.y);
    const f32 min_z = static_cast<f32>(mActorMin.z) * scale;
    const f32 max_x = static_cast<f32>(mActorMax.x) * scale;
    const f32 max_y = static_cast<f32>(mActorMax.y) * scale;
    const f32 max_z = static_cast<f32>(mActorMax.z) * scale;

    if (detail::readField<u8>(detail::ptrOf(mIsInvalidBreakJudge_s), 0x0) != 0u) {
        if (static_cast<s32>(*detail::ptrOf(mFreezeTarget_m)) == 2) {
            const u32 dbg_bits = detail::readField<u32>(detail::ptrOf(mDebugScale_s), 0x0);
            detail::writeField<u32>(actor, 0x27c, dbg_bits);
            detail::writeField<u32>(actor, 0x274, dbg_bits);
            detail::writeField<u32>(actor, 0x278, dbg_bits);
        }
#if BOTW_GUEST_LAYOUT
        (void)*detail::fieldPtr<const volatile u8>(detail::ptrOf(mDebugDraw_s), 0x0);
#endif
        return;
    }

    botw::GuestLocal<sead::SafeString> child_key(botw::global_ptr_at<const char, 0x100da778u>());
    if (botw::abi::call<u32>(0x037b82e8u, this, child_key.ptr()) == 1u) {
#if BOTW_GUEST_LAYOUT
        (void)*detail::fieldPtr<const volatile u8>(detail::ptrOf(mDebugDraw_s), 0x0);
#endif
        return;
    }

    bool should_break = false;
    const u32 mode = static_cast<u32>(*detail::ptrOf(mFreezeTarget_m));
    if (mode < 1u) {
        for (s32 i = 0; i < 8; ++i) {
            const f32 cx = static_cast<f32>(mCorners[i].x);
            const f32 cy = static_cast<f32>(mCorners[i].y);
            const f32 cz = static_cast<f32>(mCorners[i].z);
            if (min_x > cx || cx > max_x || min_y > cy || cy > max_y || min_z > cz || cz > max_z) {
                should_break = true;
                break;
            }
        }
    } else if (mode == 1u) {
        if (detail::vcallAt<u32>(actor, 0xe8, 0x30c) != 0u) {
            const f32 actor_scale = detail::readField<f32>(actor, 0x274);
            const f32 exp = static_cast<f32>(botw::global_at<be<f32>, 0x100da774u>());
            const f32 pow_scale = botw::abi::call<f32>(0x0421067cu, actor_scale, exp);
            const f32 target_vol = static_cast<f32>(mTargetVolume);
            const f32 zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x100da760u>());
            const f32 scaled_vol = static_cast<f32>(mActorVolume) * pow_scale;
            if (target_vol > zero_f) {
                const f32 rate = scaled_vol / target_vol;
                if (!(rate > static_cast<f32>(*detail::ptrOf(mVolTh_s))))
                    should_break = true;
            }
        }
    } else if (mode == 2u) {
        if (!(scale > static_cast<f32>(*detail::ptrOf(mIceBreakScale_m))))
            should_break = true;
    }

    if (should_break) {
        mMode = 300u;
        botw::abi::call<void>(0x02541e8cu, this);
    }
#if BOTW_GUEST_LAYOUT
    (void)*detail::fieldPtr<const volatile u8>(detail::ptrOf(mDebugDraw_s), 0x0);
#endif
}

bool ChmVolRateCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7f4u, 0x1048b7f8u, 0x100da748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100da738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100da728u>>(type);
}

BOTW_EXPORT(0x025419a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02541a0c, &ChmVolRateCheck::enter_);
BOTW_EXPORT(0x02541e9c, &ChmVolRateCheck::calc_);
BOTW_EXPORT(0x02542368, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025423a4, &aiPostLeave);
BOTW_EXPORT(0x025423b0, &ChmVolRateCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
