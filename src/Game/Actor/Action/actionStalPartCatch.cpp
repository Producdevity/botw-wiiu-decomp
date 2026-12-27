// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalPartCatch.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

StalPartCatch* StalPartCatch::construct(StalPartCatch* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<StalPartCatch*>(detail::allocObject(0xa0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a8d5cu);

    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0u);
    for (s32 off = 0x1c; off < 0x54; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    for (s32 off = 0x54; off < 0x70; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 val_8bf4 = detail::readGlobal<u32>(0x100a8bf4u);
    detail::writeField<u32>(self, 0x70, val_8bf4);
    detail::writeField<u32>(self, 0x74, val_8bf4);
    detail::writeField<u32>(self, 0x78, val_8bf4);

    detail::writeField<u32>(self, 0x7c, 0u);
    detail::writeField<u32>(self, 0x80, 0u);
    for (s32 off = 0x84; off < 0x94; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x94, 0x100a8b8cu);
    detail::writeField<u8>(self, 0x98, 0u);
    detail::writeGuestPtr(self, 0x94, 0x101b21bcu);
    detail::writeField<u32>(self, 0x9c, 0u);
    return self;
}

bool StalPartCatch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a940u, 0x1048a944u, 0x100a8be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8af4u>>(type);
}

bool StalPartCatch::init_(sead::Heap* heap) { return true; }

void StalPartCatch::loadParams_() {
    getStaticParam(&mPartIndex_s, "PartIndex");
    getStaticParam(&mInputWeightTimer_s, "InputWeightTimer");
    getStaticParam(&mBlendWeightTimer_s, "BlendWeightTimer");
    getStaticParam(&mBaseRagdollRigidBodyName_s, "BaseRagdollRigidBodyName");
    getStaticParam(&mSecondRagdollRigidBodyName_s, "SecondRagdollRigidBodyName");
    getStaticParam(&mThirdRagdollRigidBodyName_s, "ThirdRagdollRigidBodyName");
    getStaticParam(&mConstraintNames_s, "ConstraintNames");
    getStaticParam(&mFreeMoveRagdollRigidBodyNames_s, "FreeMoveRagdollRigidBodyNames");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mUseRagConName_s, "UseRagConName");
    getStaticParam(&mUnitePosOffset_s, "UnitePosOffset");
    getStaticParam(&mUniteRotOffset_s, "UniteRotOffset");
    getStaticParam(&mSecondUnitePosOffset_s, "SecondUnitePosOffset");
    getStaticParam(&mSecondUniteRotOffset_s, "SecondUniteRotOffset");
    getStaticParam(&mThirdUnitePosOffset_s, "ThirdUnitePosOffset");
    getStaticParam(&mThirdUniteRotOffset_s, "ThirdUniteRotOffset");
}

void StalPartCatch::calcPartCatch_() {
    if (const s32 count = detail::readField<s32>(this, 0x9c); count > 0) {
        const s32 next = count - 1;
        detail::writeField<s32>(this, 0x9c, next);
        if (next == 0) {
            void* obj = botw::abi::call<void*>(0x02b5bb34u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b5dab8u, obj);
        }
    }

    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    const f32 zero = detail::readGlobal<f32>(0x100a8c00u);
    const f32 neg_one = detail::readGlobal<f32>(0x100a8c04u);
    const f32 clamp_min = detail::readGlobal<f32>(0x100a8bf4u);
    const f32 clamp_max = detail::readGlobal<f32>(0x100a8bf8u);

    const u32 state = detail::readField<u32>(this, 0x7c);
    u32 finished = 0u;
    if (state == 0u) {
        const f32 duration = static_cast<f32>(*detail::ptrOf(mInputWeightTimer_s));
        detail::writeField<u32>(this, 0x7c, 1u);
        detail::writeField<f32>(this, 0x78, neg_one);
        detail::writeField<f32>(this, 0x74, duration);
        detail::writeField<f32>(this, 0x70, duration);
        finished = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    } else if (state == 1u) {
        if (detail::readField<f32>(this, 0x70) > zero)
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x70));
        f32 ratio = detail::readField<f32>(this, 0x70) /
                    static_cast<f32>(*detail::ptrOf(mInputWeightTimer_s));
        if (ratio < clamp_min)
            ratio = clamp_min;
        else if (ratio > clamp_max)
            ratio = clamp_max;
        botw::abi::call<void>(0x023f5e60u, this, static_cast<f32>(clamp_max - ratio));
        if (!(detail::readField<f32>(this, 0x70) > zero)) {
            const f32 duration = static_cast<f32>(*detail::ptrOf(mBlendWeightTimer_s));
            detail::writeField<u32>(this, 0x7c, 2u);
            detail::writeField<f32>(this, 0x78, neg_one);
            detail::writeField<f32>(this, 0x74, duration);
            detail::writeField<f32>(this, 0x70, duration);
        }
        finished = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    } else if (state == 2u) {
        if (detail::readField<f32>(this, 0x70) > zero)
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x70));
        f32 ratio = detail::readField<f32>(this, 0x70) /
                    static_cast<f32>(*detail::ptrOf(mBlendWeightTimer_s));
        if (ratio < clamp_min)
            ratio = clamp_min;
        else if (ratio > clamp_max)
            ratio = clamp_max;
        botw::abi::call<void>(0x023f6340u, this, static_cast<f32>(clamp_max - ratio));
        if (!(detail::readField<f32>(this, 0x70) > zero)) {
            botw::abi::call<void>(0x023f56d4u, this, 1u, 0u, 1u);
            detail::writeField<u32>(this, 0x7c, 3u);
        }
        finished = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    } else {
        finished = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    }

    if (finished != 0u) {
        botw::abi::call<void>(0x023f5db4u, this, clamp_max);
        setFinished();
    }
}

void StalPartCatch::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0xd4);
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x2c);
    if (res_4 != 0) {
        detail::setFinished(this);
        return;
    }
    u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x24);
    if (res_5 == 0) {
        return;
    }
    detail::setFailed(this);
}

bool StalPartCatch::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0xd4);
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x2c);
    if (res_3 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

bool StalPartCatch::isFailed() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 2u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0xd4);
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x24);
    if (res_3 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x023f533c, &StalPartCatch::construct);
BOTW_EXPORT(0x023f7174, &StalPartCatch::calcPartCatch_);
BOTW_EXPORT(0x028fc34c, &StalPartCatch::calc_);
BOTW_EXPORT(0x028fc78c, &StalPartCatch::isFinished);
BOTW_EXPORT(0x028fc7f0, &StalPartCatch::isFailed);
BOTW_EXPORT(0x023f7d78, &StalPartCatch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f55e8, &StalPartCatch::init_);
BOTW_EXPORT(0x023f76ac, &StalPartCatch::loadParams_);

BOTW_EXPORT(0x028fbfb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
