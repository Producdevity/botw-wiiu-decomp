// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseEatCarriedItem.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[12]{};
};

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

f32 rsqrtFast(f32 x) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 half_est = static_cast<f32>(est) * detail::readGlobal<f32>(0x1006bd04u);
    const f32 sq = static_cast<f32>(est * est);
    const f32 nr = -std::fmaf(sq, x, -detail::readGlobal<f32>(0x1006bd08u));
    return nr * half_est;
}

} // namespace

void HorseEatCarriedItem::loadParams_() {
    getStaticParam(&mThresholdForEat_s, "ThresholdForEat");
    getStaticParam(&mCarriedItemPosRTYOffset_s, "CarriedItemPosRTYOffset");
    getStaticParam(&mCarriedItemPosRTYWidth_s, "CarriedItemPosRTYWidth");
    getStaticParam(&mDelayFrames_s, "DelayFrames");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool HorseEatCarriedItem::init_(sead::Heap* heap) { return true; }

bool HorseEatCarriedItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048942cu, 0x10489428u, 0x1006bce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006bcd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006bcc0u>>(type);
}

void HorseEatCarriedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x424, params);
    if (res_1 != 0) {
        botw::abi::call<void>(0x032fe034u, (res_1 + 8u), detail::globalPtr(0x1054d6d0u), 0u);
        detail::writeField<u8>(this, 0x24, static_cast<u8>(1u));
        botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(this, 0x2c),
                              detail::globalPtr(0x10549fecu));
        return;
    }
    detail::setFailed(this);
}

void HorseEatCarriedItem::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    void* horse_unit = detail::vcallAt<void*>(actor, 0xe8, 0x424);

    if ((mEatFlags & 1u) == 0u && botw::abi::call<s32>(0x0370e3bcu, as_list, 0u, 0u) != 0) {
        detail::setFinished(this);
        void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (motion_ctrl != nullptr) {
            botw::abi::call<void>(0x03309c1cu, horse_unit, as_list, motion_ctrl);
        }
        return;
    }

    botw::GuestLocal<ScopedActorLink> actor_link{};
    actor_link->flag0 = 0u;
    actor_link->field4 = 0u;
    actor_link->flag8 = 0u;

    auto* link = reinterpret_cast<BaseProcLinkView*>(detail::ptrOf(mTargetActor_d));
    const f32 max_stick = detail::readGlobal<f32>(0x1006bd00u);
    void* acquired = nullptr;

    if (static_cast<s32>(link->mId) == -1) {
        botw::abi::call<void*>(0x031f9dc0u, actor_link.ptr(), nullptr);
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mBaseProcUnit));
        void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mBaseProcUnit),
                                            static_cast<u32>(static_cast<s32>(link->mId)),
                                            static_cast<u32>(link->mFlag8));
        if (proc != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x1006bcf0u);
            }
            void* cast_actor = proc;
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
                cast_actor = nullptr;
            }
            acquired = botw::abi::call<void*>(0x031f9dc0u, actor_link.ptr(), cast_actor);
        }
        if (lock != nullptr) {
            botw::abi::call<void>(0x030bb69cu, lock);
        }
    }

    if (acquired != nullptr && (mEatFlags & 2u) == 0u) {
        const auto* target_mtx = botw::abi::call<const Matrix34Buf*>(0x030e3a9cu, actor_link.ptr());
        botw::GuestLocal<sead::Vector3f> target_pos{};
        target_pos->x = target_mtx->m[3];
        target_pos->y = target_mtx->m[7];
        target_pos->z = target_mtx->m[11];

        void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<Matrix34Buf> inv_mtx{};
        for (s32 i = 0; i < 12; ++i) {
            detail::writeField<u32>(inv_mtx.ptr(), i * 4,
                                    detail::readField<u32>(cur_actor, 0x1f8 + i * 4));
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

        const f32 lx = static_cast<f32>(target_pos->x);
        const f32 ly = static_cast<f32>(target_pos->y);
        const f32 lz = static_cast<f32>(target_pos->z);
        const f32 dist_sq = std::fmaf(lx, lx, lz * lz);
        const f32 thresh = detail::readGlobal<f32>(0x1006bcb4u);

        f32 dist;
        if (dist_sq > thresh) {
            dist = rsqrtFast(dist_sq) * dist_sq;
        } else {
            dist = thresh * dist_sq;
        }

        const f32 angle = botw::abi::call<f32>(0x04210e90u, -lx, lz);
        const auto* width = detail::ptrOf(mCarriedItemPosRTYWidth_s);
        f32 stick_x = angle / static_cast<f32>(width->y);
        const f32 min_stick = detail::readGlobal<f32>(0x1006bd0cu);
        if (stick_x < min_stick) {
            stick_x = min_stick;
        } else if (stick_x > max_stick) {
            stick_x = max_stick;
        }

        botw::abi::call<void>(0x03713060u, as_list, 1u, 0u, stick_x);
        botw::GuestLocal<PairU32> pred{};
        pred->first = detail::readGlobal<u32>(0x1006bcb8u);
        pred->second = detail::readGlobal<u32>(0x1006bcbcu);
        const u32 eat_event =
            botw::abi::call<u32>(0x0370f324u, as_list, 0x38u, 0u, 0u, 0u, pred.ptr(), 1u);

        if (eat_event != 0u) {
            mEatFlags = static_cast<u8>(mEatFlags | 2u);
            void* route_mgr = detail::readGlobalPtr<void>(0x104636b0u);
            if (route_mgr != nullptr) {
                const auto* offset = detail::ptrOf(mCarriedItemPosRTYOffset_s);
                const auto* width_chk = detail::ptrOf(mCarriedItemPosRTYWidth_s);
                const f32 eat_thresh = static_cast<f32>(*detail::ptrOf(mThresholdForEat_s));
                if (std::fabs(dist - static_cast<f32>(offset->x)) <
                        static_cast<f32>(width_chk->x) * eat_thresh &&
                    std::fabs(angle - static_cast<f32>(offset->y)) <
                        static_cast<f32>(width_chk->y) * eat_thresh &&
                    std::fabs(ly - static_cast<f32>(offset->z)) <
                        static_cast<f32>(width_chk->z) * eat_thresh) {
                    botw::abi::call<void>(0x030e1d1cu, actor_link.ptr(), &mTargetName);
                    if (botw::abi::call<u32>(0x02a10074u, route_mgr,
                                             detail::ptrOf(mTargetActor_d)) != 0u) {
                        botw::abi::call<void>(0x0330bcf4u, detail::ptrOf(mActor), &mTargetName);
                        detail::writeField<u32>(this, 0x28, detail::readGlobal<u32>(0x1006bcb4u));
                    } else {
                        botw::abi::call<void>(0x030b0cb8u, &mTargetName,
                                              detail::globalPtr(0x10549fecu));
                    }
                }
            }
        }
    }

    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u8>(mTargetName.cstr()[0]) != null_ch) {
        if (!(static_cast<f32>(mDelayCounter) < static_cast<f32>(*detail::ptrOf(mDelayFrames_s)))) {
            botw::abi::call<void>(0x0330be60u, detail::ptrOf(mActor), &mTargetName);
            botw::abi::call<void>(0x030b0cb8u, &mTargetName, detail::globalPtr(0x10549fecu));
        }
        botw::abi::call<void>(0x0379241cu, &mDelayCounter, max_stick);
    }

    void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (motion_ctrl != nullptr) {
        botw::abi::call<void>(0x03309c1cu, horse_unit, as_list, motion_ctrl);
    }

    mEatFlags = static_cast<u8>(mEatFlags & ~1u);
    botw::abi::call<void>(0x031f9d70u, actor_link.ptr(), 2u);
}

void HorseEatCarriedItem::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x032fdfbcu, (res_1 + 8u), 0u);
}

BOTW_EXPORT(0x0227f8bc, &HorseEatCarriedItem::enter_);
BOTW_EXPORT(0x0227f954, &HorseEatCarriedItem::calc_);
BOTW_EXPORT(0x0227ff40, &HorseEatCarriedItem::leave_);
BOTW_EXPORT(0x0227ff84, &HorseEatCarriedItem::loadParams_);

BOTW_EXPORT(0x0227f860, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227f8b4, &HorseEatCarriedItem::init_);
BOTW_EXPORT(0x022805f0, &HorseEatCarriedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
