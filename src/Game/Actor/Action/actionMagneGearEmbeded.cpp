// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMagneGearEmbeded.h"

#include <array>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct Matrix34Words {
    be<u32> m[12]{};
};
BOTW_CHECK_SIZE(Matrix34Words, 0x30);

struct Vec3Words {
    be<u32> v[3]{};
};
BOTW_CHECK_SIZE(Vec3Words, 0x0c);

struct HingeInitArg {
    gptr<void> mBodyA{};
    gptr<void> mBodyB{};
    gptr<void> mUserData{};
    be<u8> mFlag0C{};
    be<u8> mFlag0D{};
    u8 mPad0E[2]{};
    be<f32> mLimit{};
    be<u8> mFlag14{};
    u8 mPad15[3]{};
    Vec3Words mPivotA{};
    Vec3Words mPivotB{};
    Vec3Words mAxisA{};
    Vec3Words mAxisB{};
};
BOTW_CHECK_SIZE(HingeInitArg, 0x48);

struct SliderInitArg {
    gptr<void> mBodyA{};
    gptr<void> mBodyB{};
    gptr<void> mUserData{};
    be<u8> mFlag0C{};
    be<u8> mFlag0D{};
    u8 mPad0E[2]{};
    be<f32> mLimit{};
    be<u8> mFlag14{};
    u8 mPad15[3]{};
    Matrix34Words mMtxA{};
    Matrix34Words mMtxB{};
    Vec3Words mPivotA{};
    Vec3Words mPivotB{};
    Vec3Words mAxisA{};
    Vec3Words mAxisB{};
    be<f32> mMinLimit{};
    be<f32> mMaxLimit{};
};
BOTW_CHECK_SIZE(SliderInitArg, 0xb0);

struct PairData {
    be<u32> mFirst{};
    be<u32> mSecond{};
};
BOTW_CHECK_SIZE(PairData, 0x08);

struct ActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBody{};
    BOTW_PAD(0xf8, 0x108);
    be<f32> mFrontX{};
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x08);
    be<f32> mFrontY{};
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x08);
    be<f32> mFrontZ{};
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x190);
    gptr<void> mUserData{};
};
BOTW_CHECK_OFFSET(ActorView, mBody, 0xf4);
BOTW_CHECK_OFFSET(ActorView, mFrontX, 0x200);
BOTW_CHECK_OFFSET(ActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorView, mFrontY, 0x210);
BOTW_CHECK_OFFSET(ActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorView, mFrontZ, 0x220);
BOTW_CHECK_OFFSET(ActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(ActorView, mUserData, 0x3b8);

struct MagneEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(MagneEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(MagneEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(MagneEffectNode, mIndexPtr, 0x14);

struct MagneExtraView {
    gptr<void> mEffectHandle{};
    be<u32> mEffectGen{};
};
BOTW_CHECK_SIZE(MagneExtraView, 0x08);

struct MagneActorLink {
    u8 mFlag00{};
    u8 mPad01[3]{};
    gptr<void> mPtr04{};
    u8 mFlag08{};
    u8 mPad09[3]{};
};
BOTW_CHECK_SIZE(MagneActorLink, 0x0c);

struct MagneBodyIter {
    gptr<gptr<u8>> mCurrent{};
    be<u32> mUnk04{};
    gptr<gptr<u8>> mEnd{};
    be<u32> mUnk0C{};
    gptr<const void> mVtable{};
};
BOTW_CHECK_SIZE(MagneBodyIter, 0x14);

void readMatrixCol2(const void* mtx, Vec3Words& out) {
    out.v[0] = detail::readField<u32>(mtx, 0x08);
    out.v[1] = detail::readField<u32>(mtx, 0x18);
    out.v[2] = detail::readField<u32>(mtx, 0x28);
}

} // namespace

void MagneGearEmbeded::destroy(MagneGearEmbeded* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1007ba10u);
#endif

    if (void* hinge = detail::ptrOf(self->mHingeConstraint); hinge != nullptr) {
        botw::abi::call<void>(0x03458948u, hinge);
        self->mHingeConstraint = nullptr;
    }

    for (u32 i = 0; i < 4u; ++i) {
        if (void* slider = detail::ptrOf(self->mSliderConstraints[i]); slider != nullptr) {
            botw::abi::call<void>(0x03458948u, slider);
            self->mSliderConstraints[i] = nullptr;
        }
    }

    if (void* extra = detail::ptrOf(self->mExtraData); extra != nullptr) {
        botw::abi::call<void>(0x0308e6d0u, extra);
        self->mExtraData = nullptr;
    }

    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool MagneGearEmbeded::init_(sead::Heap* heap) {
    auto* actor = reinterpret_cast<ActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr || actor->mBody == nullptr) {
        return false;
    }

    const auto& vec_zero = *reinterpret_cast<const Vec3Words*>(detail::globalPtr(0x10549dd0u));
    const auto& vec_ez = *reinterpret_cast<const Vec3Words*>(detail::globalPtr(0x10549df4u));
    const auto& mtx_ident = *reinterpret_cast<const Matrix34Words*>(detail::globalPtr(0x10549864u));

    botw::GuestLocal<HingeInitArg> hinge_arg;
    hinge_arg.ptr()->mBodyA = actor->mBody;
    hinge_arg.ptr()->mBodyB = nullptr;
    hinge_arg.ptr()->mUserData = actor->mUserData;
    hinge_arg.ptr()->mFlag0C = 1;
    hinge_arg.ptr()->mFlag0D = 0;
    hinge_arg.ptr()->mLimit = 10.0f;
    hinge_arg.ptr()->mFlag14 = 1;
    hinge_arg.ptr()->mPivotA = vec_zero;
    hinge_arg.ptr()->mPivotB = vec_zero;
    hinge_arg.ptr()->mAxisA = vec_ez;
    hinge_arg.ptr()->mAxisB = vec_ez;
    mHingeConstraint = botw::abi::call<void*>(0x0345cde4u, hinge_arg.ptr(), heap);

    botw::GuestLocal<SliderInitArg> slider_arg;
    slider_arg.ptr()->mBodyA = actor->mBody;
    slider_arg.ptr()->mBodyB = nullptr;
    slider_arg.ptr()->mUserData = actor->mUserData;
    slider_arg.ptr()->mFlag0C = 1;
    slider_arg.ptr()->mFlag0D = 0;
    slider_arg.ptr()->mLimit = 10.0f;
    slider_arg.ptr()->mFlag14 = 1;
    slider_arg.ptr()->mMtxA = mtx_ident;
    slider_arg.ptr()->mMtxB = mtx_ident;
    slider_arg.ptr()->mPivotA = vec_zero;
    slider_arg.ptr()->mPivotB = vec_zero;
    slider_arg.ptr()->mAxisA = vec_ez;
    slider_arg.ptr()->mAxisB = vec_ez;
    slider_arg.ptr()->mMinLimit = 1.0f;
    slider_arg.ptr()->mMaxLimit = 1.0f;
    for (s32 i = 0; i < 4; ++i) {
        mSliderConstraints[i] = botw::abi::call<void*>(0x0345bec8u, slider_arg.ptr(), heap);
    }

    auto* extra = botw::abi::call<PairData*>(0x0308e5a0u, 8, heap, 4);
    if (extra != nullptr) {
        extra->mSecond = 0;
        extra->mFirst = 0;
    }
    mExtraData = extra;
    return true;
}

void MagneGearEmbeded::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
    auto* actor = reinterpret_cast<ActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr)
        return;

    botw::GuestLocal<Vec3Words> actor_pos;
    std::memcpy(&actor_pos->v[0], &actor->mPosX, sizeof(u32));
    std::memcpy(&actor_pos->v[1], &actor->mPosY, sizeof(u32));
    std::memcpy(&actor_pos->v[2], &actor->mPosZ, sizeof(u32));

    f32 min_dist = botw::global_at<be<f32>, 0x1007b9dcu>();
    botw::GuestLocal<be<s32>> res_idx(0);
    botw::GuestLocal<MagneActorLink> best_link;
    best_link->mFlag00 = 0;
    best_link->mPtr04 = nullptr;
    best_link->mFlag08 = 0;

    while (true) {
        botw::GuestLocal<sead::SafeString> key_a(sead::SafeString::fromGuestAddr(0x1007b9f0u));
        botw::GuestLocal<sead::SafeString> key_b(sead::SafeString::fromGuestAddr(0x1007b9ecu));
        void* res =
            botw::abi::call<void*>(0x0339a630u, actor, key_a.ptr(), key_b.ptr(), res_idx.ptr());
        if (res == nullptr)
            break;

        botw::GuestLocal<MagneActorLink> cur_link;
        cur_link->mFlag00 = 0;
        cur_link->mPtr04 = nullptr;
        cur_link->mFlag08 = 0;
        botw::abi::call<void>(0x03138570u, res, cur_link.ptr());
        const void* sub_a = botw::abi::call<const void*>(0x030e3a9cu, cur_link.ptr());

        botw::GuestLocal<Vec3Words> candidate_pos;
        candidate_pos->v[0] = detail::readField<u32>(sub_a, 0x0c);
        candidate_pos->v[1] = detail::readField<u32>(sub_a, 0x1c);
        candidate_pos->v[2] = detail::readField<u32>(sub_a, 0x2c);

        const f32 dist = botw::abi::call<f32>(0x03c6fcc8u, candidate_pos.ptr(), actor_pos.ptr());
        if (dist < min_dist) {
            botw::abi::call<void>(0x030dffc0u, best_link.ptr(), cur_link.ptr());
            min_dist = dist;
        }
        *res_idx = static_cast<s32>(*res_idx) + 1;
        botw::abi::call<void>(0x031f9d70u, cur_link.ptr(), 2u);
    }

    if (best_link->mPtr04 != nullptr) {
        if (void* body0 = detail::ptrOf(actor->mBody);
            body0 != nullptr && botw::abi::call<u32>(0x03485c18u, body0) != 0u) {
            void* hinge = detail::ptrOf(mHingeConstraint);
            if (detail::readGlobal<u32>(0x10486cacu) == 0u) {
                detail::writeGlobal<u32>(0x10486fc8u, 0x1007b99cu);
                detail::writeGlobal<u32>(0x10486cacu, 1u);
            }
            if (hinge != nullptr &&
                detail::vcallAt<u32>(hinge, 0x78, 0x0c, detail::globalPtr(0x10486fc8u)) != 0u) {
                botw::GuestLocal<Matrix34Words> mtx_a;
                botw::abi::call<void>(0x030e30f8u, best_link.ptr(), mtx_a.ptr());

                const f32 col2_x = detail::readField<f32>(mtx_a.ptr(), 0x08);
                const f32 col2_y = detail::readField<f32>(mtx_a.ptr(), 0x18);
                const f32 col2_z = detail::readField<f32>(mtx_a.ptr(), 0x28);
                const f32 front_x = static_cast<f32>(actor->mFrontX);
                const f32 front_y = static_cast<f32>(actor->mFrontY);
                const f32 front_z = static_cast<f32>(actor->mFrontZ);
                const f32 dot = std::fmaf(col2_z, front_z, col2_x * front_x + col2_y * front_y);
                const bool flip = !(dot > botw::global_at<be<f32>, 0x1007b9e0u>());

                botw::GuestLocal<Matrix34Words> mtx_b;
                botw::abi::call<void>(0x030e31e4u, best_link.ptr(), mtx_b.ptr());

                botw::GuestLocal<Vec3Words> pivot_b;
                pivot_b->v[0] = detail::readField<u32>(mtx_b.ptr(), 0x0c);
                pivot_b->v[1] = detail::readField<u32>(mtx_b.ptr(), 0x1c);
                pivot_b->v[2] = detail::readField<u32>(mtx_b.ptr(), 0x2c);

                const auto& vec_ez =
                    *reinterpret_cast<const Vec3Words*>(detail::globalPtr(0x10549df4u));
                botw::GuestLocal<Vec3Words> axis_a;
                botw::GuestLocal<Vec3Words> axis_b;
                readMatrixCol2(mtx_b.ptr(), *axis_b);

                if (flip) {
                    const f32 ez0 = detail::readField<f32>(&vec_ez, 0x00);
                    const f32 ez1 = detail::readField<f32>(&vec_ez, 0x04);
                    const f32 ez2 = detail::readField<f32>(&vec_ez, 0x08);
                    detail::writeField<f32>(axis_a.ptr(), 0x00, -ez0);
                    detail::writeField<f32>(axis_a.ptr(), 0x04, -ez1);
                    detail::writeField<f32>(axis_a.ptr(), 0x08, -ez2);
                } else {
                    *axis_a = vec_ez;
                }

                botw::abi::call<void>(0x0345d6a4u, hinge, detail::globalPtr(0x10549dd0u),
                                      pivot_b.ptr(), axis_a.ptr(), axis_b.ptr());
                const void* sub_b = botw::abi::call<const void*>(0x030e32d0u, best_link.ptr());
                botw::GuestLocal<be<u32>> link_val(detail::readField<u32>(sub_b, 0x00));
                botw::abi::call<void>(0x03458aa0u, hinge, link_val.ptr());
                botw::abi::call<void>(0x034583fcu, detail::ptrOf(mHingeConstraint));
            }
        }

        void* body = detail::ptrOf(actor->mBody);
        if (body != nullptr && botw::abi::call<u32>(0x03485c18u, body) != 0u) {
            botw::GuestLocal<detail::LocalStorage<0x50u>> query;
            botw::GuestLocal<be<u32>> query_layer(2u);
            botw::GuestLocal<be<u32>> query_mask(15u);
            const f32 radius = botw::global_at<be<f32>, 0x1007b9e4u>();
            botw::abi::call<void>(0x034b4a60u, query.ptr(), actor_pos.ptr(), query_layer.ptr(),
                                  query_mask.ptr(), 0u, 0x80u,
                                  botw::global_ptr_at<u8, 0x10549fecu>(), 0u, 0u, radius);

            void* qsub = detail::readPtr(query.ptr(), 0x04);
            detail::writeField<u32>(qsub, 0x0c, 0xffffffffu);
            detail::writeField<u32>(qsub, 0x10, 0xffffffffu);

            botw::GuestLocal<be<u32>> layer_a(8u);
            const u32 word_idx = botw::abi::call<u32>(0x0332ebe4u, layer_a.ptr());
            const s32 target_off = 0x0c + (word_idx < 2u ? static_cast<s32>(word_idx * 4u) : 0);

            botw::GuestLocal<be<u32>> layer_b(8u);
            const u32 bit_idx = botw::abi::call<u32>(0x0332ec60u, layer_b.ptr());
            const u32 mask = ((bit_idx & 0x3fu) < 32u) ? (1u << (bit_idx & 0x1fu)) : 0u;
            detail::writeField<u32>(qsub, target_off,
                                    detail::readField<u32>(qsub, target_off) & ~mask);

            detail::writeField<u32>(qsub, 0x14, 0xffffffffu);
            detail::writeField<u32>(qsub, 0x18, 0xffffffffu);

            u32 seen_count = 0u;
            std::array<void*, 4> seen_bodies{};
            if (botw::abi::call<u32>(0x034b475cu, query.ptr(), 0u) != 0u) {
                botw::GuestLocal<MagneBodyIter> iter_beg;
                botw::abi::call<void>(0x034cefacu, iter_beg.ptr(), detail::fieldPtr(qsub, 0x34),
                                      detail::readField<u32>(qsub, 0x08));
                detail::writeGuestPtr(iter_beg.ptr(), 0, 0x102ccd20u);

                botw::GuestLocal<MagneBodyIter> iter_end;
                botw::abi::call<void>(0x034cf0b4u, iter_end.ptr(), detail::fieldPtr(qsub, 0x34),
                                      detail::readField<u32>(qsub, 0x08), 1u);
                detail::writeGuestPtr(iter_end.ptr(), 0, 0x102ccd20u);

                if (iter_beg->mCurrent != iter_end->mCurrent) {
                    const f32 slider_limit = botw::global_at<be<f32>, 0x1007b9e8u>();
                    gptr<u8>* cur = iter_beg->mCurrent;
                    gptr<u8>* sentinel = iter_beg->mEnd;
                    gptr<u8>* end = iter_end->mCurrent;

                    do {
                        void* other_body = detail::readPtr(detail::ptrOf(*cur), 0x04);
                        if (other_body != nullptr && other_body != body &&
                            botw::abi::call<u32>(0x03485c18u, other_body) != 0u) {
                            void* user_obj = detail::readPtr(other_body, 0x60);
                            if (detail::readGlobal<u32>(0x10485e9cu) == 0u) {
                                detail::writeGlobal<u32>(0x10485e9cu, 1u);
                                detail::writeGlobal<u32>(0x10486518u, 0x1007b9acu);
                            }
                            if (user_obj != nullptr &&
                                detail::vcallAt<u32>(user_obj, 0x00, 0x0c,
                                                     detail::globalPtr(0x10486518u)) != 0u) {
                                botw::GuestLocal<MagneActorLink> other_link;
                                other_link->mFlag00 = 0;
                                other_link->mPtr04 = nullptr;
                                other_link->mFlag08 = 0;
                                botw::abi::call<void>(0x0312a6e4u, user_obj, other_link.ptr());
                                if (botw::abi::call<u32>(0x030e0790u, other_link.ptr(),
                                                         0xbeabf785u) != 0u) {
                                    bool already_seen = false;
                                    for (u32 i = 0; i < seen_count && i < seen_bodies.size(); ++i) {
                                        if (seen_bodies[i] == other_body)
                                            already_seen = true;
                                    }
                                    if (!already_seen) {
                                        void* slider = detail::ptrOf(
                                            seen_count < 4u ? mSliderConstraints[seen_count]
                                                            : mSliderConstraints[0]);
                                        if (detail::readGlobal<u32>(0x104881e8u) == 0u) {
                                            detail::writeGlobal<u32>(0x104881e4u, 0x1007b99cu);
                                            detail::writeGlobal<u32>(0x104881e8u, 1u);
                                        }
                                        if (slider != nullptr &&
                                            detail::vcallAt<u32>(slider, 0x78, 0x0c,
                                                                 detail::globalPtr(0x104881e4u)) !=
                                                0u) {
                                            botw::abi::call<void>(0x03458a3cu, slider, other_body);

                                            botw::GuestLocal<Matrix34Words> mtx1;
                                            botw::abi::call<void>(0x03488a84u, mtx1.ptr(), body);

                                            botw::GuestLocal<Matrix34Words> mtx2;
                                            botw::abi::call<void>(0x03488a84u, mtx2.ptr(),
                                                                  other_body);

                                            botw::GuestLocal<Matrix34Words> mtx3;
                                            botw::abi::call<void>(0x03488a84u, mtx3.ptr(), body);
                                            botw::GuestLocal<Vec3Words> vec_a;
                                            readMatrixCol2(mtx3.ptr(), *vec_a);

                                            botw::GuestLocal<Vec3Words> vec_b;
                                            botw::abi::call<void>(0x03489980u, vec_b.ptr(),
                                                                  other_body);

                                            botw::GuestLocal<Matrix34Words> mtx4;
                                            botw::abi::call<void>(0x03488a84u, mtx4.ptr(),
                                                                  other_body);
                                            botw::GuestLocal<Vec3Words> vec_c;
                                            readMatrixCol2(mtx4.ptr(), *vec_c);

                                            botw::abi::call<void>(
                                                0x0345c0bcu, slider, mtx1.ptr(), mtx2.ptr(),
                                                actor_pos.ptr(), vec_a.ptr(), vec_b.ptr(),
                                                vec_c.ptr(), slider_limit, slider_limit);
                                            botw::abi::call<void>(0x034583fcu, slider);
                                            if (seen_count < seen_bodies.size())
                                                seen_bodies[seen_count] = other_body;
                                            ++seen_count;
                                        }
                                    }
                                }
                                botw::abi::call<void>(0x031f9d70u, other_link.ptr(), 2u);
                            }
                        }
                        do {
                            ++cur;
                            if (cur == sentinel)
                                break;
                        } while ((detail::readField<u8>(detail::ptrOf(*cur), 0x44) & 1u) != 0u);
                    } while (cur != end);
                }
            }

            botw::abi::call<void>(0x034b5280u, query.ptr(), 2u);
            if (void* mgr = detail::readGlobalPtr(0x10467be0u); mgr != nullptr)
                botw::abi::call<void>(0x02e2a178u, mgr);
        }
    }

    botw::abi::call<void>(0x031f9d70u, best_link.ptr(), 2u);
}

void MagneGearEmbeded::calc_() {
    mFlags.set(Flag_Changeable);

    auto* actor = reinterpret_cast<ActorView*>(detail::ptrOf(mActor));
    void* body = detail::ptrOf(actor->mBody);
    if (body == nullptr)
        return;

    botw::GuestLocal<Vec3Words> vel;
    botw::abi::call<void>(0x03488b8cu, body, vel.ptr());
    const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel.ptr());

    auto* extra = reinterpret_cast<MagneExtraView*>(detail::ptrOf(mExtraData));
    if (extra == nullptr)
        return;

    auto* eff = reinterpret_cast<MagneEffectNode*>(detail::ptrOf(extra->mEffectHandle));
    if (speed > 0.0f) {
        if (eff == nullptr || static_cast<u32>(eff->mGen) != static_cast<u32>(extra->mEffectGen)) {
            botw::abi::call<void>(0x0359bb54u, actor, detail::globalPtr(0x1007ba04u),
                                  detail::ptrOf(mExtraData));
        }
        return;
    }

    if (eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(extra->mEffectGen)) {
        void* emitter = detail::ptrOf(eff->mEmitter);
        const void* fmt = detail::globalPtr(0x1007b9bcu);
        botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                              static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
        auto* eff2 = reinterpret_cast<MagneEffectNode*>(detail::ptrOf(extra->mEffectHandle));
        botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                              static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
        botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(extra->mEffectHandle), -1);
    }
}

void MagneGearEmbeded::leave_() {
    botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));
    if (void* hinge = detail::ptrOf(mHingeConstraint); hinge != nullptr)
        botw::abi::call<void>(0x03458474u, hinge);

    for (u32 i = 0; i < 4u; ++i) {
        if (void* slider = detail::ptrOf(mSliderConstraints[i]); slider != nullptr)
            botw::abi::call<void>(0x03458474u, slider);
    }

    if (auto* extra = reinterpret_cast<MagneExtraView*>(detail::ptrOf(mExtraData));
        extra != nullptr) {
        auto* eff = reinterpret_cast<MagneEffectNode*>(detail::ptrOf(extra->mEffectHandle));
        if (eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(extra->mEffectGen)) {
            void* emitter = detail::ptrOf(eff->mEmitter);
            const void* fmt = detail::globalPtr(0x1007b9bcu);
            botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                                  static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
            auto* eff2 = reinterpret_cast<MagneEffectNode*>(detail::ptrOf(extra->mEffectHandle));
            botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                                  static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
            botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(extra->mEffectHandle), -1);
        }
    }
}

bool MagneGearEmbeded::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a30u, 0x10489a34u, 0x1007b98cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b97cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b96cu>>(type);
}

BOTW_EXPORT(0x022f1f18, &MagneGearEmbeded::destroy);
BOTW_EXPORT(0x022f201c, &MagneGearEmbeded::init_);
BOTW_EXPORT(0x022f22a4, &MagneGearEmbeded::enter_);
BOTW_EXPORT(0x022f2a4c, &MagneGearEmbeded::calc_);
BOTW_EXPORT(0x022f2b7c, &MagneGearEmbeded::leave_);
BOTW_EXPORT(0x022f2d74, &MagneGearEmbeded::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
