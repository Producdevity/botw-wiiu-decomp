// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBoomerangMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct BoomerangCompView {
    BOTW_PAD(0x00, 0x114);
    be<f32> mParam{};
};
BOTW_CHECK_OFFSET(BoomerangCompView, mParam, 0x114);

struct BoomerangProcLink {
    be<u8> flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    be<u8> flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(BoomerangProcLink, 0x0c);

struct BoomerangAabb {
    sead::Vector3f min{};
    sead::Vector3f max{};
};
BOTW_CHECK_SIZE(BoomerangAabb, 0x18);

} // namespace

BoomerangMove* BoomerangMove::construct(BoomerangMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BoomerangMove*>(detail::allocObject(0xacu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10027068u);

    for (s32 off = 0x10; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u32>(self, 0x44, 0u);

    const u32 f_3c = detail::readGlobal<u32>(0x10026f3cu);
    const u32 f_40 = detail::readGlobal<u32>(0x10026f40u);
    detail::writeField<u32>(self, 0x48, f_3c);
    detail::writeField<u32>(self, 0x4c, f_40);
    for (s32 off = 0x50; off < 0x8c; off += 4)
        detail::writeField<u32>(self, off, f_40);

    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x8c));
    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x98 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    detail::writeField<u32>(self, 0xa4, f_40);
    detail::writeField<u32>(self, 0xa8, f_3c);
    return self;
}

void BoomerangMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x0b, detail::readField<u8>(this, 0x0b) | 4u);
    void* actor = detail::ptrOf(mActor);
    const sead::Vector3f* offset = detail::ptrOf(mTargetOffset_s);
    detail::writeField<f32>(this, 0x5c, static_cast<f32>(offset->x));
    detail::writeField<f32>(this, 0x60, static_cast<f32>(offset->y));
    detail::writeField<f32>(this, 0x64, static_cast<f32>(offset->z));
    detail::writeField<f32>(this, 0x58, 0.0f);
    detail::writeField<f32>(this, 0x98, 0.0f);
    detail::writeField<f32>(this, 0xa0, 0.0f);
    detail::writeField<f32>(this, 0x48, 1.0f);
    detail::writeField<f32>(this, 0x50, 0.0f);
    detail::writeField<f32>(this, 0xa4, 0.0f);
    detail::writeField<f32>(this, 0x9c, 0.0f);
    detail::writeField<f32>(this, 0x4c, 0.0f);
    detail::writeField<f32>(this, 0x54, 0.0f);

    botw::abi::call<void>(0x0339bd70u, actor);
    if (auto* comp = detail::vcallAt<BoomerangCompView*>(actor, 0xe8, 0x30c); comp != nullptr) {
        mSavedParam = comp->mParam;
        comp->mParam = 0.0f;
    }

    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x10026f2cu);
    }
    if (detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) != 0u &&
        actor != nullptr) {
        botw::GuestLocal<BoomerangProcLink> link;
        link->ptr4 = 0u;
        link->flag0 = 0u;
        link->flag8 = 0u;
        if (detail::readField<s32>(actor, 0xb00) == -1) {
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
            detail::writeField<f32>(this, 0x60, 0.0f);
            detail::writeField<f32>(this, 0x64, 0.0f);
            detail::writeField<f32>(this, 0x5c, 0.0f);
        } else {
            void* lock_obj = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(actor, 0xafc));
            void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(actor, 0xafc),
                                                detail::readField<u32>(actor, 0xb00),
                                                detail::readField<u8>(actor, 0xb04));
            bool has_owner = false;
            if (proc != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x10026efcu);
                }
                void* cast_proc =
                    detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u
                        ? proc
                        : nullptr;
                has_owner = botw::abi::call<u32>(0x031f9dc0u, link.ptr(), cast_proc) != 0u;
            }
            if (lock_obj != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock_obj);
            if (has_owner) {
                void* owner_mtx = botw::abi::call<void*>(0x030e3a9cu, link.ptr());
                botw::abi::call<void>(0x03c6fe08u, owner_mtx, detail::fieldPtr(this, 0x5c),
                                      detail::fieldPtr(this, 0x5c));
            } else {
                detail::writeField<f32>(this, 0x60, 0.0f);
                detail::writeField<f32>(this, 0x5c, 0.0f);
                detail::writeField<f32>(this, 0x64, 0.0f);
            }
        }
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    }

    f32 pre_curve = static_cast<f32>(*detail::ptrOf(mPreCurveTimer_s));
    detail::writeField<f32>(this, 0x6c, pre_curve);
    detail::writeField<f32>(this, 0x68, pre_curve);
    detail::writeField<f32>(this, 0x70, -1.0f);

    f32 fly_lim = static_cast<f32>(*detail::ptrOf(mFlyLimitTime_s));
    detail::writeField<f32>(this, 0x88, -1.0f);
    detail::writeField<f32>(this, 0x84, fly_lim);
    detail::writeField<f32>(this, 0x80, fly_lim);

    detail::writeField<f32>(this, 0x8c, static_cast<f32>(*detail::ptrOf(mRadSpeed_s)));
    detail::writeField<f32>(this, 0x90, static_cast<f32>(*detail::ptrOf(mRadSpeed_s)));

    if (void* rb = botw::abi::call<void*>(0x0211e0b8u, this); rb != nullptr) {
        botw::abi::call<void>(0x0348cfa4u, rb, 0.0f);
        botw::abi::call<void>(0x03488aecu, rb, detail::fieldPtr(this, 0x50));
        detail::writeField<f32>(this, 0x48,
                                botw::abi::call<f32>(0x03c6fcf0u, detail::fieldPtr(this, 0x50)));
        for (u32 flag_val : {3u, 4u, 13u, 11u}) {
            botw::GuestLocal<be<u32>> flag(flag_val);
            botw::abi::call<void>(0x034878b0u, rb, flag.ptr());
        }
        botw::GuestLocal<sead::Vector3f> ang_vel;
        botw::abi::call<void>(0x03488be0u, ang_vel.ptr(), rb);
        detail::writeField<f32>(this, 0x4c, botw::abi::call<f32>(0x03c6fcf0u, ang_vel.ptr()));

        botw::GuestLocal<BoomerangAabb> aabb;
        f32 flt_max = detail::readGlobal<f32>(0x10026f4cu);
        f32 flt_min = detail::readGlobal<f32>(0x10026f50u);
        aabb->min.x = flt_max;
        aabb->min.y = flt_max;
        aabb->min.z = flt_max;
        aabb->max.x = flt_min;
        aabb->max.y = flt_min;
        aabb->max.z = flt_min;
        botw::abi::call<void>(0x0348c6c4u, rb, aabb.ptr());

        detail::writeField<f32>(
            this, 0x98, (static_cast<f32>(aabb->max.x) - static_cast<f32>(aabb->min.x)) * 0.5f);
        detail::writeField<f32>(
            this, 0x9c, (static_cast<f32>(aabb->max.y) - static_cast<f32>(aabb->min.y)) * 0.5f);
        detail::writeField<f32>(
            this, 0xa0, (static_cast<f32>(aabb->max.z) - static_cast<f32>(aabb->min.z)) * 0.5f);
    }

    detail::writeField<u32>(this, 0x44, 0u);
}

void BoomerangMove::leave_() {
    if (void* rb = botw::abi::call<void*>(0x0211e0b8u, this); rb != nullptr) {
        botw::abi::call<void>(0x0348799cu, rb);
        botw::abi::call<void>(0x0348cfa4u, rb, detail::readGlobal<f32>(0x10026f3cu));
    }
    void* actor = detail::ptrOf(mActor);
    if (auto* comp = detail::vcallAt<BoomerangCompView*>(actor, 0xe8, 0x30c); comp != nullptr)
        comp->mParam = mSavedParam;
    botw::abi::call<void>(0x0339bd38u, actor, &mCatchAttentionName_s);
}

void BoomerangMove::loadParams_() {
    getStaticParam(&mPreCurveTimer_s, "PreCurveTimer");
    getStaticParam(&mRadSpeed_s, "RadSpeed");
    getStaticParam(&mCurveSpeedRate_s, "CurveSpeedRate");
    getStaticParam(&mStraightSpeedRate_s, "StraightSpeedRate");
    getStaticParam(&mCurvePredictFrame_s, "CurvePredictFrame");
    getStaticParam(&mCurveCheckYDist_s, "CurveCheckYDist");
    getStaticParam(&mStraightPredictFrame_s, "StraightPredictFrame");
    getStaticParam(&mStraightCheckYDist_s, "StraightCheckYDist");
    getStaticParam(&mFlyLimitTime_s, "FlyLimitTime");
    getStaticParam(&mCatchAttentionName_s, "CatchAttentionName");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool BoomerangMove::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

bool BoomerangMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a7cu, 0x10487a78u, 0x10026eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026edcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026eccu>>(type);
}

BOTW_EXPORT(0x0211de20, &BoomerangMove::construct);
BOTW_EXPORT(0x021208c4, &BoomerangMove::leave_);
BOTW_EXPORT(0x0212094c, &BoomerangMove::loadParams_);

BOTW_EXPORT(0x0211e05c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0211e0b0, &BoomerangMove::init_);
BOTW_EXPORT(0x0211e184, &BoomerangMove::enter_);
BOTW_EXPORT(0x021213c0, &BoomerangMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
