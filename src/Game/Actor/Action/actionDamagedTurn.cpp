// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDamagedTurn.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

DamagedTurn* DamagedTurn::construct(DamagedTurn* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<DamagedTurn*>(detail::allocObject(0x54u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1002e5acu);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0u);
    detail::writeField<u32>(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x10263910u);

    const f32 xy_val = detail::readGlobal<f32>(0x1002e558u);
    const f32 z_val = detail::readGlobal<f32>(0x1002e55cu);
    detail::writeField<f32>(self, 0x24, xy_val);
    detail::writeField<f32>(self, 0x28, xy_val);
    detail::writeField<f32>(self, 0x2c, z_val);
    return self;
}

void DamagedTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* sub = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (detail::readGlobal<u32>(0x10486254u) == 0) {
        detail::writeGlobal<u32>(0x10486254u, 1u);
        detail::writeGlobal<u32>(0x10486510u, 0x1002e548u);
    }
    if (sub == nullptr ||
        detail::vcallAt<u32>(sub, 0x1c, 0x0c, detail::globalPtr(0x10486510u)) == 0) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    if (static_cast<u8>(mASName_s.cstr()[0]) != detail::readGlobal<u8>(0x10263a00u)) {
        detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 0u, 0u, 0u,
                              detail::readGlobal<f32>(0x1002e560u));
    }

    detail::vcallAt<void>(sub, 0x1c, 0xec, &mTurnDir);
    mTurnDir.x = -static_cast<f32>(mTurnDir.x);
    mTurnDir.y = -static_cast<f32>(mTurnDir.y);
    mTurnDir.z = -static_cast<f32>(mTurnDir.z);
    botw::abi::call<void>(0x02b7f998u, mSub30, detail::ptrOf(mActor));
}

void DamagedTurn::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool DamagedTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d7cu, 0x10487d78u, 0x1002e528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e508u>>(type);
}

BOTW_EXPORT(0x0214ec00, &DamagedTurn::construct);
BOTW_EXPORT(0x0214ed18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214ed74, &DamagedTurn::enter_);
BOTW_EXPORT(0x0214f0c4, &DamagedTurn::loadParams_);
BOTW_EXPORT(0x0214f26c, &DamagedTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
