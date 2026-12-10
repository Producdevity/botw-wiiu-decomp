// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelJumpBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GelJumpBase::loadParams_() {
    getStaticParam(&mJumpNum_s, "JumpNum");
    getStaticParam(&mMoveBoneRotRatio_s, "MoveBoneRotRatio");
    getStaticParam(&mMoveBoneRotSpeedMin_s, "MoveBoneRotSpeedMin");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GelJumpBase::init_(sead::Heap* heap) { return true; }

bool GelJumpBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cacu, 0x10487ca8u, 0x10061b94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061b84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061b74u>>(type);
}

void GelJumpBase::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486b28u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>((val_3 & 0xfffffffeu)));
        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                              detail::fieldPtr(detail::ptrOf(mActor), 0xec4));
        botw::abi::call<void>(0x020339ccu, detail::ptrOf(mActor));
        botw::abi::call<void>(0x020339a0u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x10061be4u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_5 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>((val_5 & 0xfffffffeu)));
        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                              detail::fieldPtr(detail::ptrOf(mActor), 0xec4));
        botw::abi::call<void>(0x020339ccu, detail::ptrOf(mActor));
        botw::abi::call<void>(0x020339a0u, detail::ptrOf(mActor));
        return;
    }
}

bool GelJumpBase::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 val_2 = detail::readField<u32>(this, 0x34);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mJumpNum_s), 0x0);
    if (val_2 != val_3) {
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
        if (res_4 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        u32 res_5 = botw::abi::call<u32>(0x0225116cu, this);
        if (res_5 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x02250e7c, &GelJumpBase::leave_);
BOTW_EXPORT(0x02251174, &GelJumpBase::isFinished);
BOTW_EXPORT(0x02250f28, &GelJumpBase::loadParams_);

BOTW_EXPORT(0x02250254, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022502a8, &GelJumpBase::init_);
BOTW_EXPORT(0x02251684, &GelJumpBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
