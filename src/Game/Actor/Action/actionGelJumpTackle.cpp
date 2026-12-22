// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelJumpTackle.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void GelJumpTackle::destroy(GelJumpTackle* self, u32 flags) {
    if (!self)
        return;
    if (void* sub = detail::addOffset(self, 0x28)) {
        void* owner = detail::readPtr(self, 0x30);
        detail::writeField<u32>(self, 0x38, 0x10061dc4u);
        if (owner)
            detail::vcallAt<void>(owner, 0x1c, 0x64, sub);
    }
    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void GelJumpTackle::loadParams_() {
    botw::abi::call<void>(0x022bf6d8u, this); // uking::action::JumpTackle::loadParams_
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mBodyRotSpeed_s, "BodyRotSpeed");
    getStaticParam(&mIsEnableCloth_s, "IsEnableCloth");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
}

bool GelJumpTackle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048902cu, 0x10489030u, 0x10061dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489024u, 0x10489028u, 0x10061decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061db4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061da4u>>(type);
}

bool GelJumpTackle::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022bf118u, this, heap);
}

void GelJumpTackle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022bf120u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486b28u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            void* ptr_2 = detail::readPtr(this, 0x68);
            const u8 gval_3 = detail::readGlobal<u8>(0x10263a00u);
            u8 val_4 = detail::readField<u8>(ptr_2, 0x0);
            if (static_cast<u32>(val_4) == static_cast<u32>(gval_3)) {
                return;
            }
            detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c, detail::globalPtr(0x10486b24u));
            u32 val_5 = detail::readField<u32>(this, 0x68);
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
            botw::abi::call<void>(0x037946f0u, this, val_5, 0u, 0u, val_6, -1.0f);
            return;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486b24u));
            if (res_7 == 0) {
                void* ptr_8 = detail::readPtr(this, 0x68);
                const u8 gval_9 = detail::readGlobal<u8>(0x10263a00u);
                u8 val_10 = detail::readField<u8>(ptr_8, 0x0);
                if (static_cast<u32>(val_10) == static_cast<u32>(gval_9)) {
                    return;
                }
                detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
                u32 val_11 = detail::readField<u32>(this, 0x68);
                u32 val_12 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                botw::abi::call<void>(0x037946f0u, this, val_11, 0u, 0u, val_12, -1.0f);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    void* ptr_13 = detail::readPtr(this, 0x68);
                    const u8 gval_14 = detail::readGlobal<u8>(0x10263a00u);
                    u8 val_15 = detail::readField<u8>(ptr_13, 0x0);
                    if (static_cast<u32>(val_15) == static_cast<u32>(gval_14)) {
                        return;
                    }
                    detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
                    u32 val_16 = detail::readField<u32>(this, 0x68);
                    u32 val_17 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                    botw::abi::call<void>(0x037946f0u, this, val_16, 0u, 0u, val_17, -1.0f);
                    return;
                } else {
                    u8 val_18 = detail::readField<u8>(detail::ptrOf(mIsEnableCloth_s), 0x0);
                    if (val_18 != 0) {
                        u8 val_19 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
                        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                                               static_cast<u8>((val_19 | 1u)));
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0xec4));
                        detail::writeField<f32>(detail::ptrOf(mActor), 0xf6c, 0.800000012f);
                        detail::writeField<f32>(detail::ptrOf(mActor), 0xf68, 0.800000012f);
                        void* ptr_20 = detail::readPtr(this, 0x68);
                        const u8 gval_21 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_22 = detail::readField<u8>(ptr_20, 0x0);
                        if (static_cast<u32>(val_22) == static_cast<u32>(gval_21)) {
                            return;
                        }
                        detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
                        u32 val_23 = detail::readField<u32>(this, 0x68);
                        u32 val_24 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                        botw::abi::call<void>(0x037946f0u, this, val_23, 0u, 0u, val_24, -1.0f);
                        return;
                    } else {
                        botw::abi::call<void>(0x020338e0u, detail::ptrOf(mActor));
                        u8 val_25 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
                        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                                               static_cast<u8>((val_25 | 1u)));
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0xec4));
                        detail::writeField<f32>(detail::ptrOf(mActor), 0xf6c, 0.800000012f);
                        detail::writeField<f32>(detail::ptrOf(mActor), 0xf68, 0.800000012f);
                        void* ptr_26 = detail::readPtr(this, 0x68);
                        const u8 gval_27 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_28 = detail::readField<u8>(ptr_26, 0x0);
                        if (static_cast<u32>(val_28) == static_cast<u32>(gval_27)) {
                            return;
                        }
                        detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
                        u32 val_29 = detail::readField<u32>(this, 0x68);
                        u32 val_30 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                        botw::abi::call<void>(0x037946f0u, this, val_29, 0u, 0u, val_30, -1.0f);
                        return;
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x10061e4cu));
        if (detail::ptrOf(mActor) == nullptr) {
            void* ptr_31 = detail::readPtr(this, 0x68);
            const u8 gval_32 = detail::readGlobal<u8>(0x10263a00u);
            u8 val_33 = detail::readField<u8>(ptr_31, 0x0);
            if (static_cast<u32>(val_33) == static_cast<u32>(gval_32)) {
                return;
            }
            detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c, detail::globalPtr(0x10486b24u));
            u32 val_34 = detail::readField<u32>(this, 0x68);
            u32 val_35 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
            botw::abi::call<void>(0x037946f0u, this, val_34, 0u, 0u, val_35, -1.0f);
            return;
        } else {
            u32 res_36 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x10486b24u));
            if (res_36 == 0) {
                void* ptr_37 = detail::readPtr(this, 0x68);
                const u8 gval_38 = detail::readGlobal<u8>(0x10263a00u);
                u8 val_39 = detail::readField<u8>(ptr_37, 0x0);
                if (static_cast<u32>(val_39) == static_cast<u32>(gval_38)) {
                    return;
                }
                detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
                u32 val_40 = detail::readField<u32>(this, 0x68);
                u32 val_41 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                botw::abi::call<void>(0x037946f0u, this, val_40, 0u, 0u, val_41, -1.0f);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    void* ptr_42 = detail::readPtr(this, 0x68);
                    const u8 gval_43 = detail::readGlobal<u8>(0x10263a00u);
                    u8 val_44 = detail::readField<u8>(ptr_42, 0x0);
                    if (static_cast<u32>(val_44) == static_cast<u32>(gval_43)) {
                        return;
                    }
                    detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
                    u32 val_45 = detail::readField<u32>(this, 0x68);
                    u32 val_46 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                    botw::abi::call<void>(0x037946f0u, this, val_45, 0u, 0u, val_46, -1.0f);
                    return;
                } else {
                    u8 val_47 = detail::readField<u8>(detail::ptrOf(mIsEnableCloth_s), 0x0);
                    if (val_47 != 0) {
                        u8 val_48 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
                        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                                               static_cast<u8>((val_48 | 1u)));
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0xec4));
                        detail::writeField<f32>(detail::ptrOf(mActor), 0xf6c, 0.800000012f);
                        detail::writeField<f32>(detail::ptrOf(mActor), 0xf68, 0.800000012f);
                        void* ptr_49 = detail::readPtr(this, 0x68);
                        const u8 gval_50 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_51 = detail::readField<u8>(ptr_49, 0x0);
                        if (static_cast<u32>(val_51) == static_cast<u32>(gval_50)) {
                            return;
                        }
                        detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
                        u32 val_52 = detail::readField<u32>(this, 0x68);
                        u32 val_53 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                        botw::abi::call<void>(0x037946f0u, this, val_52, 0u, 0u, val_53, -1.0f);
                        return;
                    } else {
                        botw::abi::call<void>(0x020338e0u, detail::ptrOf(mActor));
                        u8 val_54 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
                        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                                               static_cast<u8>((val_54 | 1u)));
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0xec4));
                        detail::writeField<f32>(detail::ptrOf(mActor), 0xf6c, 0.800000012f);
                        detail::writeField<f32>(detail::ptrOf(mActor), 0xf68, 0.800000012f);
                        void* ptr_55 = detail::readPtr(this, 0x68);
                        const u8 gval_56 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_57 = detail::readField<u8>(ptr_55, 0x0);
                        if (static_cast<u32>(val_57) == static_cast<u32>(gval_56)) {
                            return;
                        }
                        detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
                        u32 val_58 = detail::readField<u32>(this, 0x68);
                        u32 val_59 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                        botw::abi::call<void>(0x037946f0u, this, val_58, 0u, 0u, val_59, -1.0f);
                        return;
                    }
                }
            }
        }
    }
}

void GelJumpTackle::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486b28u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            void* ptr_2 = detail::readPtr(this, 0x70);
            const u8 gval_3 = detail::readGlobal<u8>(0x10263a00u);
            u8 val_4 = detail::readField<u8>(ptr_2, 0x0);
            if (static_cast<u32>(val_4) == static_cast<u32>(gval_3)) {
                botw::abi::call<void>(0x022bf694u, this);
                return;
            }
            detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c, detail::globalPtr(0x10486b24u));
            u32 val_5 = detail::readField<u32>(this, 0x70);
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
            botw::abi::call<void>(0x037946f0u, this, val_5, 0u, 0u, val_6, -1.0f);
            botw::abi::call<void>(0x022bf694u, this);
            return;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486b24u));
            if (res_7 == 0) {
                void* ptr_8 = detail::readPtr(this, 0x70);
                const u8 gval_9 = detail::readGlobal<u8>(0x10263a00u);
                u8 val_10 = detail::readField<u8>(ptr_8, 0x0);
                if (static_cast<u32>(val_10) == static_cast<u32>(gval_9)) {
                    botw::abi::call<void>(0x022bf694u, this);
                    return;
                }
                detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
                u32 val_11 = detail::readField<u32>(this, 0x70);
                u32 val_12 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                botw::abi::call<void>(0x037946f0u, this, val_11, 0u, 0u, val_12, -1.0f);
                botw::abi::call<void>(0x022bf694u, this);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    void* ptr_13 = detail::readPtr(this, 0x70);
                    const u8 gval_14 = detail::readGlobal<u8>(0x10263a00u);
                    u8 val_15 = detail::readField<u8>(ptr_13, 0x0);
                    if (static_cast<u32>(val_15) == static_cast<u32>(gval_14)) {
                        botw::abi::call<void>(0x022bf694u, this);
                        return;
                    }
                    detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
                    u32 val_16 = detail::readField<u32>(this, 0x70);
                    u32 val_17 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                    botw::abi::call<void>(0x037946f0u, this, val_16, 0u, 0u, val_17, -1.0f);
                    botw::abi::call<void>(0x022bf694u, this);
                    return;
                } else {
                    u8 val_18 = detail::readField<u8>(detail::ptrOf(mIsEnableCloth_s), 0x0);
                    if (val_18 != 0) {
                        u8 val_19 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
                        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                                               static_cast<u8>((val_19 & 0xfffffffeu)));
                        botw::abi::call<void>(0x020339ccu, detail::ptrOf(mActor));
                        botw::abi::call<void>(0x020339a0u, detail::ptrOf(mActor));
                        void* ptr_20 = detail::readPtr(this, 0x70);
                        const u8 gval_21 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_22 = detail::readField<u8>(ptr_20, 0x0);
                        if (static_cast<u32>(val_22) == static_cast<u32>(gval_21)) {
                            botw::abi::call<void>(0x022bf694u, this);
                            return;
                        }
                        detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
                        u32 val_23 = detail::readField<u32>(this, 0x70);
                        u32 val_24 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                        botw::abi::call<void>(0x037946f0u, this, val_23, 0u, 0u, val_24, -1.0f);
                        botw::abi::call<void>(0x022bf694u, this);
                        return;
                    } else {
                        botw::abi::call<void>(0x02033940u, detail::ptrOf(mActor));
                        u8 val_25 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
                        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                                               static_cast<u8>((val_25 & 0xfffffffeu)));
                        botw::abi::call<void>(0x020339ccu, detail::ptrOf(mActor));
                        botw::abi::call<void>(0x020339a0u, detail::ptrOf(mActor));
                        void* ptr_26 = detail::readPtr(this, 0x70);
                        const u8 gval_27 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_28 = detail::readField<u8>(ptr_26, 0x0);
                        if (static_cast<u32>(val_28) == static_cast<u32>(gval_27)) {
                            botw::abi::call<void>(0x022bf694u, this);
                            return;
                        }
                        detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
                        u32 val_29 = detail::readField<u32>(this, 0x70);
                        u32 val_30 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                        botw::abi::call<void>(0x037946f0u, this, val_29, 0u, 0u, val_30, -1.0f);
                        botw::abi::call<void>(0x022bf694u, this);
                        return;
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x10061e4cu));
        if (detail::ptrOf(mActor) == nullptr) {
            void* ptr_31 = detail::readPtr(this, 0x70);
            const u8 gval_32 = detail::readGlobal<u8>(0x10263a00u);
            u8 val_33 = detail::readField<u8>(ptr_31, 0x0);
            if (static_cast<u32>(val_33) == static_cast<u32>(gval_32)) {
                botw::abi::call<void>(0x022bf694u, this);
                return;
            }
            detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c, detail::globalPtr(0x10486b24u));
            u32 val_34 = detail::readField<u32>(this, 0x70);
            u32 val_35 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
            botw::abi::call<void>(0x037946f0u, this, val_34, 0u, 0u, val_35, -1.0f);
            botw::abi::call<void>(0x022bf694u, this);
            return;
        } else {
            u32 res_36 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x10486b24u));
            if (res_36 == 0) {
                void* ptr_37 = detail::readPtr(this, 0x70);
                const u8 gval_38 = detail::readGlobal<u8>(0x10263a00u);
                u8 val_39 = detail::readField<u8>(ptr_37, 0x0);
                if (static_cast<u32>(val_39) == static_cast<u32>(gval_38)) {
                    botw::abi::call<void>(0x022bf694u, this);
                    return;
                }
                detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
                u32 val_40 = detail::readField<u32>(this, 0x70);
                u32 val_41 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                botw::abi::call<void>(0x037946f0u, this, val_40, 0u, 0u, val_41, -1.0f);
                botw::abi::call<void>(0x022bf694u, this);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    void* ptr_42 = detail::readPtr(this, 0x70);
                    const u8 gval_43 = detail::readGlobal<u8>(0x10263a00u);
                    u8 val_44 = detail::readField<u8>(ptr_42, 0x0);
                    if (static_cast<u32>(val_44) == static_cast<u32>(gval_43)) {
                        botw::abi::call<void>(0x022bf694u, this);
                        return;
                    }
                    detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
                    u32 val_45 = detail::readField<u32>(this, 0x70);
                    u32 val_46 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                    botw::abi::call<void>(0x037946f0u, this, val_45, 0u, 0u, val_46, -1.0f);
                    botw::abi::call<void>(0x022bf694u, this);
                    return;
                } else {
                    u8 val_47 = detail::readField<u8>(detail::ptrOf(mIsEnableCloth_s), 0x0);
                    if (val_47 != 0) {
                        u8 val_48 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
                        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                                               static_cast<u8>((val_48 & 0xfffffffeu)));
                        botw::abi::call<void>(0x020339ccu, detail::ptrOf(mActor));
                        botw::abi::call<void>(0x020339a0u, detail::ptrOf(mActor));
                        void* ptr_49 = detail::readPtr(this, 0x70);
                        const u8 gval_50 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_51 = detail::readField<u8>(ptr_49, 0x0);
                        if (static_cast<u32>(val_51) == static_cast<u32>(gval_50)) {
                            botw::abi::call<void>(0x022bf694u, this);
                            return;
                        }
                        detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
                        u32 val_52 = detail::readField<u32>(this, 0x70);
                        u32 val_53 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                        botw::abi::call<void>(0x037946f0u, this, val_52, 0u, 0u, val_53, -1.0f);
                        botw::abi::call<void>(0x022bf694u, this);
                        return;
                    } else {
                        botw::abi::call<void>(0x02033940u, detail::ptrOf(mActor));
                        u8 val_54 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
                        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                                               static_cast<u8>((val_54 & 0xfffffffeu)));
                        botw::abi::call<void>(0x020339ccu, detail::ptrOf(mActor));
                        botw::abi::call<void>(0x020339a0u, detail::ptrOf(mActor));
                        void* ptr_55 = detail::readPtr(this, 0x70);
                        const u8 gval_56 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_57 = detail::readField<u8>(ptr_55, 0x0);
                        if (static_cast<u32>(val_57) == static_cast<u32>(gval_56)) {
                            botw::abi::call<void>(0x022bf694u, this);
                            return;
                        }
                        detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
                        u32 val_58 = detail::readField<u32>(this, 0x70);
                        u32 val_59 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
                        botw::abi::call<void>(0x037946f0u, this, val_58, 0u, 0u, val_59, -1.0f);
                        botw::abi::call<void>(0x022bf694u, this);
                        return;
                    }
                }
            }
        }
    }
}

BOTW_EXPORT(0x02251830, &GelJumpTackle::destroy);
BOTW_EXPORT(0x022518c4, &GelJumpTackle::enter_);
BOTW_EXPORT(0x02251c50, &GelJumpTackle::leave_);
BOTW_EXPORT(0x022518c0, &GelJumpTackle::init_);
BOTW_EXPORT(0x02251d68, &GelJumpTackle::loadParams_);

BOTW_EXPORT(0x02252100, &GelJumpTackle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
