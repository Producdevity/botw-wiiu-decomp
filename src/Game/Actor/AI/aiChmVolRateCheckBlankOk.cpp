#include "Game/Actor/AI/aiChmVolRateCheckBlankOk.h"

#include <array>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ChmActorLink {
    u8 mFlag00{};
    u8 mPad01[3]{};
    gptr<void> mPtr04{};
    u8 mFlag08{};
    u8 mPad09[3]{};
};
BOTW_CHECK_SIZE(ChmActorLink, 0x0c);

struct ChmMatrix34Words {
    std::array<be<u32>, 12> m{};
};
BOTW_CHECK_SIZE(ChmMatrix34Words, 0x30);

} // namespace

void ChmVolRateCheckBlankOk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* zero_vec = botw::global_ptr_at<be<u32>, 0x10549dd0u>();
    for (u32 i = 0; i < 8u; ++i) {
        std::memcpy(&mVertices[i].x, &zero_vec[0], sizeof(u32));
        std::memcpy(&mVertices[i].y, &zero_vec[1], sizeof(u32));
        std::memcpy(&mVertices[i].z, &zero_vec[2], sizeof(u32));
    }

    auto* actor = rawPtr(mActor);
    mEnabledD4 = (static_cast<s32>(*rawPtr(mFreezeTarget_m)) == 2) ? 1u : 0u;

    mBoxB4.min.x = fieldAt<be<f32>>(actor, 0x34cu);
    mBoxB4.min.y = fieldAt<be<f32>>(actor, 0x350u);
    mBoxB4.min.z = fieldAt<be<f32>>(actor, 0x354u);
    mBoxB4.max.x = fieldAt<be<f32>>(actor, 0x358u);
    mBoxB4.max.y = fieldAt<be<f32>>(actor, 0x35cu);
    mBoxB4.max.z = fieldAt<be<f32>>(actor, 0x360u);
    mVolD0 = (static_cast<f32>(mBoxB4.max.x) - static_cast<f32>(mBoxB4.min.x)) *
             (static_cast<f32>(mBoxB4.max.y) - static_cast<f32>(mBoxB4.min.y)) *
             (static_cast<f32>(mBoxB4.max.z) - static_cast<f32>(mBoxB4.min.z));

    void* sub4fc = rawPtr(fieldAt<gptr<void>>(actor, 0x4fcu));
    if (sub4fc != nullptr) {
        void* sub28 = rawPtr(fieldAt<gptr<void>>(sub4fc, 0x28u));
        if (sub28 != nullptr && static_cast<s32>(fieldAt<be<s32>>(sub28, 0x8u)) > 0) {
            botw::GuestLocal<ChmActorLink> link;
            link->mFlag00 = 0u;
            link->mPtr04 = nullptr;
            link->mFlag08 = 0u;

            void* arr = rawPtr(fieldAt<gptr<void>>(sub28, 0xcu));
            void* elem0 = rawPtr(fieldAt<gptr<void>>(arr, 0x0u));
            if (elem0 != nullptr) {
                botw::abi::call<void>(0x03138570u, elem0, link.ptr());
                if (link->mPtr04 != nullptr) {
                    botw::GuestLocal<sead::Vector3f> min_v;
                    botw::GuestLocal<sead::Vector3f> max_v;
                    if (botw::abi::call<u32>(0x030e1e64u, link.ptr(), min_v.ptr(), max_v.ptr()) !=
                        0u) {
                        mEnabledD4 = 1u;
                        const auto* sub_a = botw::abi::call<const u8*>(0x030e3a9cu, link.ptr());
                        const f32 tx = static_cast<f32>(fieldAt<be<f32>>(sub_a, 0x0cu));
                        const f32 ty = static_cast<f32>(fieldAt<be<f32>>(sub_a, 0x1cu));
                        const f32 tz = static_cast<f32>(fieldAt<be<f32>>(sub_a, 0x2cu));

                        const f32 min_x = static_cast<f32>(min_v->x);
                        const f32 min_y = static_cast<f32>(min_v->y);
                        const f32 min_z = static_cast<f32>(min_v->z);
                        const f32 max_x = static_cast<f32>(max_v->x);
                        const f32 max_y = static_cast<f32>(max_v->y);
                        const f32 max_z = static_cast<f32>(max_v->z);

                        mBox38.min = *min_v;
                        mBox38.max = *max_v;
                        mVolCC = (max_x - min_x) * (max_y - min_y) * (max_z - min_z);

                        mVertices[0].x = min_v->x;
                        mVertices[0].y = min_v->y;
                        mVertices[0].z = min_v->z;
                        mVertices[1].x = max_v->x;
                        mVertices[1].y = min_v->y;
                        mVertices[1].z = min_v->z;
                        mVertices[2].x = max_v->x;
                        mVertices[2].y = min_v->y;
                        mVertices[2].z = max_v->z;
                        mVertices[3].x = min_v->x;
                        mVertices[3].y = min_v->y;
                        mVertices[3].z = max_v->z;
                        mVertices[4].x = min_v->x;
                        mVertices[4].y = max_v->y;
                        mVertices[4].z = min_v->z;
                        mVertices[5].x = max_v->x;
                        mVertices[5].y = max_v->y;
                        mVertices[5].z = min_v->z;
                        mVertices[6].x = max_v->x;
                        mVertices[6].y = max_v->y;
                        mVertices[6].z = max_v->z;
                        mVertices[7].x = min_v->x;
                        mVertices[7].y = max_v->y;
                        mVertices[7].z = max_v->z;

                        const auto* mtx_src =
                            botw::abi::call<const be<u32>*>(0x030e3a9cu, link.ptr());
                        botw::GuestLocal<ChmMatrix34Words> mtx_a;
                        for (u32 i = 0; i < 12u; ++i)
                            mtx_a->m[i] = mtx_src[i];

                        botw::GuestLocal<ChmMatrix34Words> mtx_b;
                        botw::abi::call<void>(
                            0x03c6ff74u, reinterpret_cast<const u8*>(actor) + 0x1f8u, mtx_b.ptr());

                        for (u32 i = 0; i < 8u; ++i) {
                            botw::abi::call<void>(0x03c6fdb4u, mtx_a.ptr(), &mVertices[i],
                                                  &mVertices[i]);
                            botw::abi::call<void>(0x03c6fdb4u, mtx_b.ptr(), &mVertices[i],
                                                  &mVertices[i]);
                        }

                        mField50 = 1u;
                        mBox38.min.x = min_x + tx;
                        mBox38.min.y = min_y + ty;
                        mBox38.min.z = min_z + tz;
                        mBox38.max.x = max_x + tx;
                        mBox38.max.y = max_y + ty;
                        mBox38.max.z = max_z + tz;
                    }
                }
            }

            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        }
    }

    botw::abi::call<void>(0x025425f8u, this);
    mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
}

void ChmVolRateCheckBlankOk::calc_() {
    auto* actor = rawPtr(mActor);
#if BOTW_GUEST_LAYOUT
    const auto* actor_bytes = reinterpret_cast<const u8*>(actor);
    (void)*reinterpret_cast<const volatile u32*>(actor_bytes + 0x204u);
    (void)*reinterpret_cast<const volatile u32*>(actor_bytes + 0x214u);
    (void)*reinterpret_cast<const volatile u32*>(actor_bytes + 0x224u);
#endif
    if (mEnabledD4 == 0u)
        return;

    const f32 scale = static_cast<f32>(fieldAt<be<f32>>(actor, 0x274u));
    const f32 scaled_min_x = static_cast<f32>(mBoxB4.min.x) * scale;
    const f32 scaled_min_y = static_cast<f32>(mBoxB4.min.y);
    const f32 scaled_min_z = static_cast<f32>(mBoxB4.min.z) * scale;
    const f32 scaled_max_x = static_cast<f32>(mBoxB4.max.x) * scale;
    const f32 scaled_max_y = static_cast<f32>(mBoxB4.max.y) * scale;
    const f32 scaled_max_z = static_cast<f32>(mBoxB4.max.z) * scale;

    if (fieldAt<u8>(rawPtr(mIsInvalidBreakJudge_s), 0x0u) != 0u) {
        if (static_cast<s32>(*rawPtr(mFreezeTarget_m)) == 2) {
            const u32 debug_scale = fieldAt<be<u32>>(rawPtr(mDebugScale_s), 0x0u);
            fieldAt<be<u32>>(actor, 0x27cu) = debug_scale;
            fieldAt<be<u32>>(actor, 0x274u) = debug_scale;
            fieldAt<be<u32>>(actor, 0x278u) = debug_scale;
        }
#if BOTW_GUEST_LAYOUT
        (void)*reinterpret_cast<const volatile u8*>(rawPtr(mDebugDraw_s));
#endif
        return;
    }

    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100da938u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) == 1u) {
#if BOTW_GUEST_LAYOUT
        (void)*reinterpret_cast<const volatile u8*>(rawPtr(mDebugDraw_s));
#endif
        return;
    }

    const u32 target = static_cast<u32>(static_cast<s32>(*rawPtr(mFreezeTarget_m)));
    if (target == 0u) {
        bool outside = false;
        for (u32 i = 0; i < 8u; ++i) {
            const f32 vx = static_cast<f32>(mVertices[i].x);
            if (scaled_min_x > vx || vx > scaled_max_x) {
                outside = true;
                break;
            }
            const f32 vy = static_cast<f32>(mVertices[i].y);
            if (scaled_min_y > vy || vy > scaled_max_y) {
                outside = true;
                break;
            }
            const f32 vz = static_cast<f32>(mVertices[i].z);
            if (scaled_min_z > vz || vz > scaled_max_z) {
                outside = true;
                break;
            }
        }
        if (outside) {
            mField50 = 300u;
            botw::abi::call<void>(0x02542aa0u, this);
        }
    } else if (target == 1u) {
        if (virtualCall<u32>(actor, 0xe8u, 96u) != 0u) {
            const f32 exp = botw::global_at<be<f32>, 0x100da934u>();
            const f32 vol_scale = botw::abi::call<f32>(0x0421067cu, scale, exp);
            const f32 vol_cc = static_cast<f32>(mVolCC);
            const f32 cur_vol = static_cast<f32>(mVolD0) * vol_scale;
            if (vol_cc > botw::global_at<be<f32>, 0x100da920u>() &&
                !((cur_vol / vol_cc) > static_cast<f32>(*rawPtr(mVolTh_s)))) {
                mField50 = 300u;
                botw::abi::call<void>(0x02542aa0u, this);
            }
        }
    } else if (target == 2u) {
        if (!(scale > static_cast<f32>(*rawPtr(mIceBreakScale_m)))) {
            mField50 = 300u;
            botw::abi::call<void>(0x02542aa0u, this);
        }
    }
#if BOTW_GUEST_LAYOUT
    (void)*reinterpret_cast<const volatile u8*>(rawPtr(mDebugDraw_s));
#endif
}

bool ChmVolRateCheckBlankOk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7fcu, 0x1048b800u, 0x100da908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100da8f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100da8e8u>>(type);
}

BOTW_EXPORT(0x0254259c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02542608, &ChmVolRateCheckBlankOk::enter_);
BOTW_EXPORT(0x02542ab0, &ChmVolRateCheckBlankOk::calc_);
BOTW_EXPORT(0x02542f7c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02542fb8, &aiPostLeave);
BOTW_EXPORT(0x02542fc4, &ChmVolRateCheckBlankOk::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
