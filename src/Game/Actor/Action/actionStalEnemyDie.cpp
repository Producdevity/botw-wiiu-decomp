// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyDie.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

StalEnemyDie* StalEnemyDie::construct(StalEnemyDie* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<StalEnemyDie*>(detail::allocObject(0x54u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100a85a8u);
    for (s32 off = 0x10; off < 0x20; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x20; off < 0x40; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    detail::writeField<u8>(self, 0x40, 0u);
    const u32 init_val = detail::readGlobal<u32>(0x100a84f8u);
    detail::writeField<u32>(self, 0x44, init_val);
    detail::writeField<u32>(self, 0x48, init_val);
    detail::writeField<u32>(self, 0x4c, init_val);
    detail::writeField<u8>(self, 0x50, 0u);
    return self;
}

bool StalEnemyDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a910u, 0x1048a914u, 0x100a8460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8440u>>(type);
}

bool StalEnemyDie::init_(sead::Heap* heap) { return true; }

void StalEnemyDie::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mForceDropWeapon_s, "ForceDropWeapon");
    getStaticParam(&mPreDieASName_s, "PreDieASName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mPosBaseRagdollName_s, "PosBaseRagdollName");
    getStaticParam(&mEnableConstraintName_s, "EnableConstraintName");
}

void StalEnemyDie::enter_(ksys::act::ai::InlineParamPack* params) {
    void* ptr_1 = detail::readPtr(this, 0x20);
    detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) != static_cast<u32>(gval_2)) {
        detail::vcallAt<void>(&mPreDieASName_s, 0x4, 0x1c, params, val_3);
        u32 val_4 = detail::readField<u32>(this, 0x20);
        botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
        u32 res_6 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x2bc);
        if (res_6 == 0) {
            botw::abi::call<void>(0x02b5ecd4u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
            return;
        }
        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, static_cast<u32>(0u));
        botw::abi::call<void>(0x02b5ecd4u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
        return;
    } else {
        botw::abi::call<void>(0x023f2b80u, this);
        u32 res_8 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x2bc);
        if (res_8 == 0) {
            botw::abi::call<void>(0x02b5ecd4u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
            return;
        }
        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, static_cast<u32>(0u));
        botw::abi::call<void>(0x02b5ecd4u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x023f29d8, &StalEnemyDie::construct);
BOTW_EXPORT(0x023f2e58, &StalEnemyDie::enter_);
BOTW_EXPORT(0x023f3a7c, &StalEnemyDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f2b24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f2b78, &StalEnemyDie::init_);
BOTW_EXPORT(0x023f3684, &StalEnemyDie::loadParams_);

} // namespace uking::action
