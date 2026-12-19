// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildReflectBullet.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include <bit>
#include <cmath>

namespace uking::action {

BowChildReflectBullet* BowChildReflectBullet::construct(BowChildReflectBullet* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<BowChildReflectBullet*>(detail::allocObject(0xccu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100283a8u);

    for (s32 off = 0x10; off < 0x48; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x10028268u);
    detail::writeField<u32>(self, 0x48, f_val);
    detail::writeField<u32>(self, 0x4c, f_val);
    detail::writeField<u32>(self, 0x50, f_val);
    detail::writeField<u32>(self, 0x54, f_val);
    detail::writeField<u32>(self, 0x58, 0u);
    detail::writeField<u8>(self, 0x5c, 0u);
    detail::writeField<u32>(self, 0x60, f_val);
    detail::writeField<u32>(self, 0x64, f_val);
    detail::writeField<u32>(self, 0x68, f_val);

    botw::abi::call<void>(0x02022554u, detail::addOffset(self, 0x90), 0x28u);

    for (u32 i = 0; i < 4u; ++i) {
        detail::writeField<u8>(self, 0xc4 + static_cast<s32>(i * 2u + 1u), 0u);
        detail::writeField<u8>(self, 0xc4 + static_cast<s32>(i * 2u), 0u);
    }
    return self;
}

bool BowChildReflectBullet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487aa8u, 0x10487adcu, 0x10028258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100281f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100281e8u>>(type);
}

bool BowChildReflectBullet::init_(sead::Heap* heap) { return true; }

void BowChildReflectBullet::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    for (u32 i = 0; i < 4u; ++i) {
        mBytePairsC4[i * 2u + 1u] = 0;
        mBytePairsC4[i * 2u] = 0;
    }

    const f32 f31 = detail::readGlobal<f32>(0x10028268u);
    mField48 = f31;

    const f32 range = static_cast<f32>(*detail::ptrOf(mTargetMoveOffsetRandRange_s));
    const f32 neg_range = -range;
    const f32 span = range - neg_range;
    const u32 r = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
    const f32 rf =
        std::bit_cast<f32>((r >> 9) | 0x3f800000u) - detail::readGlobal<f32>(0x1002826cu);

    const f32 f12 = detail::readGlobal<f32>(0x10028274u);
    const f32 f1 = detail::readGlobal<f32>(0x10028278u);
    const f32 f0 = detail::readGlobal<f32>(0x10028270u);

    mField58 = 0u;
    mField64 = f12;
    mField68 = f1;
    mField60 = f12;
    mField50 = f0;
    mRandOffset4c = std::fmaf(rf, span, neg_range);

    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr<const char>(0x1002827cu), 0, 0, 0,
                          f1);
    mField54 = f31;
    mFlag5c = 0;
}

void BowChildReflectBullet::leave_() {}

void BowChildReflectBullet::loadParams_() {
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mOffsetLength_s, "OffsetLength");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mTargetMoveOffset_s, "TargetMoveOffset");
    getStaticParam(&mTargetMoveOffsetRandRange_s, "TargetMoveOffsetRandRange");
    getStaticParam(&mMoveRotateRate_s, "MoveRotateRate");
    getStaticParam(&mMoveRotateMax_s, "MoveRotateMax");
    getStaticParam(&mMoveRotateMin_s, "MoveRotateMin");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mIsReflectAmongChild_d, "IsReflectAmongChild");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

BOTW_EXPORT(0x0212bac4, &BowChildReflectBullet::construct);
BOTW_EXPORT(0x0212e378, &BowChildReflectBullet::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0212bcac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212bd00, &BowChildReflectBullet::init_);
BOTW_EXPORT(0x0212bd08, &BowChildReflectBullet::enter_);
BOTW_EXPORT(0x0212cf98, &BowChildReflectBullet::leave_);
BOTW_EXPORT(0x0212cf9c, &BowChildReflectBullet::loadParams_);

} // namespace uking::action
