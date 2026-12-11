// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSandwormTeraPach.h"
#include "math/seadVector.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ModelBoneObjView {
    BOTW_PAD(0x00, 0x74);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ModelBoneObjView, mVtable, 0x74);

struct ModelUnitView {
    BOTW_PAD(0x00, 0x1c);
    be<u32> mCount;
    BOTW_PAD(0x20, 0x04);
    gptr<gptr<gptr<ModelBoneObjView>>> mUnits;
};
BOTW_CHECK_OFFSET(ModelUnitView, mCount, 0x1c);
BOTW_CHECK_OFFSET(ModelUnitView, mUnits, 0x24);

struct SandwormActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x118);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ;
    BOTW_PAD(0x228, 0x108);
    gptr<ModelUnitView> mModelUnit;
};
BOTW_CHECK_OFFSET(SandwormActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(SandwormActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(SandwormActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(SandwormActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(SandwormActorView, mModelUnit, 0x330);

struct BoneMtx34 {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(BoneMtx34, 0x30);
#endif
} // namespace

SandwormTeraPach* SandwormTeraPach::construct(SandwormTeraPach* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SandwormTeraPach*>(kOperatorNew,
                                                  static_cast<u32>(sizeof(SandwormTeraPach)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017fe10u);
        auto* bone = &self->mBoneName;
        if (!bone)
            bone = botw::abi::call<sead::SafeString*>(kOperatorNew, 8u);
        if (bone) {
            bone->mStringTop = gptr<const char>::from_raw(0x10263a00u);
            bone->mVtable = gptr<const void>::from_raw(0x10263910u);
        }
        botw::abi::call<void>(0x039886b4u, &self->mState);
        self->mRate = 1.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void SandwormTeraPach::destroy(SandwormTeraPach* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mState, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SandwormTeraPach::enter() {
#if BOTW_GUEST_LAYOUT
    const f32 init_rate = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017fdf0u));
    mRate = init_rate;
    auto* actor = reinterpret_cast<SandwormActorView*>(static_cast<void*>(mActor));
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = actor->mPosX;
    pos->y = actor->mPosY;
    pos->z = actor->mPosZ;

    if (ModelUnitView* model = actor->mModelUnit) {
        botw::abi::call<void>(0x0398863cu, &mState[4], model, &mBoneName);
        const s16 idx0 = static_cast<s16>(*reinterpret_cast<const be<s16>*>(&mState[0]));
        const s16 idx1 = static_cast<s16>(*reinterpret_cast<const be<s16>*>(&mState[2]));
        if (idx0 != -1 && idx1 != -1) {
            gptr<ModelBoneObjView>* slot =
                static_cast<u32>(static_cast<s32>(idx0)) < static_cast<u32>(model->mCount)
                    ? static_cast<gptr<ModelBoneObjView>*>(model->mUnits[idx0])
                    : nullptr;
            ModelBoneObjView* obj = *slot;
            botw::GuestLocal<BoneMtx34> mtx;
            const u32 get_mtx_fn = static_cast<u32>(obj->mVtable[0x74 / 4]);
            botw::abi::call<void>(get_mtx_fn, obj, mtx.ptr(), static_cast<s32>(idx1));
            pos->x = mtx->m[0][3];
            pos->y = mtx->m[1][3];
            pos->z = mtx->m[2][3];
        }
    } else {
        *reinterpret_cast<be<s16>*>(&mState[0]) = -1;
        *reinterpret_cast<be<s16>*>(&mState[2]) = -1;
    }

    auto* guard = botw::guest_to_host<be<u32>>(0x10488d50u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048a3b0u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017fde0u;
    }
    auto* target = reinterpret_cast<SandwormActorView*>(static_cast<void*>(mActor));
    if (!target)
        return;
    const u32 check_fn = static_cast<u32>(target->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, target, rtti) != 0)
        botw::abi::call<void>(0x02480d60u, target, pos.ptr());
#endif
}

BOTW_EXPORT(0x029d1610, &SandwormTeraPach::construct);
BOTW_EXPORT(0x029d16b8, &SandwormTeraPach::destroy);
BOTW_EXPORT(0x029d1714, &SandwormTeraPach::enter);

} // namespace uking::behavior
