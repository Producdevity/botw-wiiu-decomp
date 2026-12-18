// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseEatAction.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[12]{};
};

struct HorseEatActorView {
    BOTW_PAD(0x00, 0x1f8);
    Matrix34Buf mMtx;
    BOTW_PAD(0x228, 0x16c);
    gptr<void> mModel;
};
BOTW_CHECK_OFFSET(HorseEatActorView, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(HorseEatActorView, mModel, 0x394);

struct BaseProcLinkView {
    gptr<void> mBaseProcUnit;
    be<s32> mId;
    u8 mFlag8;
};
BOTW_CHECK_OFFSET(BaseProcLinkView, mId, 0x04);
BOTW_CHECK_OFFSET(BaseProcLinkView, mFlag8, 0x08);

struct ScopedActorLink {
    u8 flag0{};
    BOTW_PAD(0x01, 3);
    be<u32> field4{};
    u8 flag8{};
    BOTW_PAD(0x09, 3);
};

struct PairU32 {
    be<u32> first{};
    be<u32> second{};
};

[[maybe_unused]] f32 rsqrtFast(f32 x) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 half_est = est * 0.5f;
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, 3.0f);
    return nr * half_est;
}

[[maybe_unused]] bool checkASEvent(void* as_list, u32 event_id, void* out_arg, u32 pred_addr) {
    botw::GuestLocal<PairU32> pred{};
    pred->first = detail::readGlobal<u32>(pred_addr);
    pred->second = detail::readGlobal<u32>(pred_addr + 4u);
    return botw::abi::call<u32>(0x0370f324u, as_list, event_id, out_arg, 0u, 0u, pred.ptr(), 1u) !=
           0;
}

} // namespace

bool HorseEatAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488110u, 0x10488114u, 0x102a7a2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a7a1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7a0cu>>(type);
}

bool HorseEatAction::init_([[maybe_unused]] sead::Heap* heap) { return true; }

void HorseEatAction::calc_() {
    auto* actor = reinterpret_cast<HorseEatActorView*>(detail::ptrOf(mActor));
    void* model = detail::ptrOf(actor->mModel);
    void* horse_unit = detail::vcallAt<void*>(actor, 0xe8, 0x424);

    if ((mEatFlags & 1u) == 0u && botw::abi::call<u32>(0x0370e3bcu, model, 0u, 0u) != 0) {
        botw::abi::call<void>(0x030ea2ccu, this);
        botw::abi::call<void>(0x03713060u, model, 1u, 0u, 0.0f);
        botw::abi::call<void>(0x03713060u, model, 2u, 0u, 0.0f);
        void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (motion_ctrl) {
            botw::abi::call<void>(0x03309c1cu, horse_unit, model, motion_ctrl);
        }
        return;
    }

    botw::GuestLocal<ScopedActorLink> actor_link{};
    actor_link->flag0 = 0u;
    actor_link->field4 = 0u;
    actor_link->flag8 = 0u;

    auto* link = reinterpret_cast<BaseProcLinkView*>(detail::ptrOf(mTargetActor_d));
    void* acquired = nullptr;
    if (static_cast<s32>(link->mId) == -1) {
        botw::abi::call<void*>(0x031f9dc0u, actor_link.ptr(), nullptr);
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mBaseProcUnit));
        void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mBaseProcUnit),
                                            static_cast<u32>(static_cast<s32>(link->mId)),
                                            static_cast<u32>(link->mFlag8));
        if (proc) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x102a7a3cu);
            }
            void* cast_actor = proc;
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
                cast_actor = nullptr;
            }
            acquired = botw::abi::call<void*>(0x031f9dc0u, actor_link.ptr(), cast_actor);
        }
        if (lock) {
            botw::abi::call<void>(0x030bb69cu, lock);
        }
    }

    if (acquired) {
        const auto* target_mtx = botw::abi::call<const Matrix34Buf*>(0x030e3a9cu, actor_link.ptr());
        botw::GuestLocal<sead::Vector3f> target_pos{};
        target_pos->x = target_mtx->m[3];
        target_pos->y = target_mtx->m[7];
        target_pos->z = target_mtx->m[11];

        auto* cur_actor = reinterpret_cast<HorseEatActorView*>(detail::ptrOf(mActor));
        botw::GuestLocal<Matrix34Buf> inv_mtx{};
        for (s32 i = 0; i < 12; ++i) {
            inv_mtx->m[i] = cur_actor->mMtx.m[i];
        }

        botw::GuestLocal<sead::Vector3f> trans{};
        trans->x = inv_mtx->m[3];
        trans->y = inv_mtx->m[7];
        trans->z = inv_mtx->m[11];

        botw::abi::call<void>(0x020737ecu, inv_mtx.ptr());
        botw::abi::call<void>(0x03c6fe08u, inv_mtx.ptr(), trans.ptr(), trans.ptr());

        const f32 neg_x = -static_cast<f32>(trans->x);
        const f32 neg_y = -static_cast<f32>(trans->y);
        const f32 neg_z = -static_cast<f32>(trans->z);
        inv_mtx->m[3] = neg_x;
        inv_mtx->m[7] = neg_y;
        inv_mtx->m[11] = neg_z;
        trans->x = neg_x;
        trans->y = neg_y;
        trans->z = neg_z;

        botw::abi::call<void>(0x03c6fdb4u, inv_mtx.ptr(), target_pos.ptr(), target_pos.ptr());

        const f32 tx = static_cast<f32>(target_pos->x);
        const f32 tz = static_cast<f32>(target_pos->z);
        const f32 dist_sq = std::fmaf(tx, tx, tz * tz);
        const f32 dist_scale = (dist_sq > 0.0f) ? rsqrtFast(dist_sq) : 0.0f;

        const f32 angle = botw::abi::call<f32>(0x04210e90u, -tx, tz);
        const f32 stick_x_raw = angle * static_cast<f32>(*mTargetDirToStickX_s);
        const f32 dist_off =
            std::fmaf(dist_scale, dist_sq, -static_cast<f32>(*mTargetDistOffset_s));
        const f32 stick_y_raw = dist_off * static_cast<f32>(*mTargetDistToStickY_s);

        f32 sx = stick_x_raw;
        if (sx < -1.0f)
            sx = -1.0f;
        else if (sx > 1.0f)
            sx = 1.0f;

        f32 sy = stick_y_raw;
        if (sy < -1.0f)
            sy = -1.0f;
        else if (sy > 1.0f)
            sy = 1.0f;

        const f32 abs_sx = std::fabs(sx);
        const f32 abs_sy = std::fabs(sy);
        if (abs_sx + abs_sy < 1.0f) {
            botw::abi::call<void>(0x03713060u, model, 1u, 0u, sx);
            botw::abi::call<void>(0x03713060u, model, 2u, 0u, sy / (1.0f - abs_sx));
        } else {
            botw::abi::call<void>(0x03713060u, model, 1u, 0u, sx / (abs_sx + abs_sy));
            botw::abi::call<void>(0x03713060u, model, 2u, 0u, (sy >= 0.0f) ? 1.0f : -1.0f);
        }

        if (checkASEvent(model, 56u, nullptr, 0x102a7a04u)) {
            if (std::fabs(stick_x_raw) < static_cast<f32>(*mMaxStickXForEat_s) &&
                std::fabs(stick_y_raw) < static_cast<f32>(*mMaxStickYForEat_s)) {
                botw::abi::call<void>(0x030e1d1cu, actor_link.ptr(), &mTargetName);
                botw::GuestLocal<be<u32>> msg{11u};
                botw::abi::call<void>(0x030e0af4u, actor_link.ptr(), msg.ptr());
                botw::abi::call<void>(0x0330bcf4u, detail::ptrOf(mActor), &mTargetName);
                mDelayCounter = 0.0f;
            }
        }
    }

    if (static_cast<u8>(mTargetName.cstr()[0]) != detail::readGlobal<u8>(0x10263a00u)) {
        if (!(static_cast<f32>(mDelayCounter) < static_cast<f32>(*mDelayFrames_s))) {
            botw::abi::call<void>(0x0330be60u, detail::ptrOf(mActor), &mTargetName);
            botw::abi::call<void>(0x030b0cb8u, &mTargetName, detail::globalPtr(0x10549fecu));
            mEatFlags |= 2u;
        }
        botw::abi::call<void>(0x0379241cu, &mDelayCounter, 1.0f);
    }

    void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (motion_ctrl) {
        botw::abi::call<void>(0x03309c1cu, horse_unit, model, motion_ctrl);
    }

    mEatFlags &= static_cast<u8>(~1u);
    botw::abi::call<void>(0x031f9d70u, actor_link.ptr(), 2u);
}

void HorseEatAction::leave_() {}

void HorseEatAction::loadParams_() {
    getStaticParam(&mTargetDirToStickX_s, "TargetDirToStickX");
    getStaticParam(&mTargetDistOffset_s, "TargetDistOffset");
    getStaticParam(&mTargetDistToStickY_s, "TargetDistToStickY");
    getStaticParam(&mMaxStickXForEat_s, "MaxStickXForEat");
    getStaticParam(&mMaxStickYForEat_s, "MaxStickYForEat");
    getStaticParam(&mDelayFrames_s, "DelayFrames");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x032c7440, &HorseEatAction::calc_);
BOTW_EXPORT(0x032c7fa0, &HorseEatAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c72e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032c7334, &HorseEatAction::init_);
BOTW_EXPORT(0x032c7ac4, &HorseEatAction::leave_);
BOTW_EXPORT(0x032c7ac8, &HorseEatAction::loadParams_);

} // namespace uking::action
