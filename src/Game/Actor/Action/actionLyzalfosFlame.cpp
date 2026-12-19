// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLyzalfosFlame.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

LyzalfosFlame* LyzalfosFlame::construct(LyzalfosFlame* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<LyzalfosFlame*>(detail::allocObject(0x150u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0213edc4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007b7f4u);

    for (s32 off = 0x58; off < 0x74; off += 4)
        detail::writeField<u32>(self, off, 0u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x74));

    const u32 val_b73c = detail::readGlobal<u32>(0x1007b73cu);
    const u32 val_b740 = detail::readGlobal<u32>(0x1007b740u);
    for (s32 off = 0xe4; off < 0x120; off += 4)
        detail::writeField<u32>(self, off, val_b73c);
    for (s32 off = 0x120; off < 0x144; off += 12) {
        detail::writeField<u32>(self, off, val_b73c);
        detail::writeField<u32>(self, off + 4, val_b73c);
        detail::writeField<u32>(self, off + 8, val_b740);
    }

    detail::writeField<u32>(self, 0x144, 0u);
    detail::writeField<u32>(self, 0x148, 0u);
    detail::writeField<u8>(self, 0x14c, 0u);
    return self;
}

void LyzalfosFlame::loadParams_() {
    botw::abi::call<void>(0x0213efc0u, this); // uking::action::ChemicalAttack::loadParams_
    getStaticParam(&mLengthFrame_s, "LengthFrame");
    getStaticParam(&mAtResetTime_s, "AtResetTime");
    getStaticParam(&mAtChaseFrame_s, "AtChaseFrame");
    getStaticParam(&mBindGrabNodeIdx_s, "BindGrabNodeIdx");
    getStaticParam(&mChaseMax_s, "ChaseMax");
    getStaticParam(&mChaseRate_s, "ChaseRate");
    getStaticParam(&mOffsetRot_s, "OffsetRot");
}

bool LyzalfosFlame::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a24u, 0x10489a20u, 0x1007b6e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x1007b6b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1007b6a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b684u>>(type);
}

bool LyzalfosFlame::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0213ee88u, this, heap);
    if (res_1 == 0) {
        return false;
    }
    auto* gval_2 = detail::readGlobalPtr(0x104864c8u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864ccu));
        if (res_3 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u16 val_4 = detail::readField<u16>(detail::ptrOf(mActor), 0x90c);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x90c, static_cast<u16>((val_4 | 0x200u)));
        return true;
    } else {
        detail::writeGlobal<u32>(0x104864c8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104864ccu, static_cast<u32>(0x1007b704u));
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864ccu));
        if (res_5 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u16 val_6 = detail::readField<u16>(detail::ptrOf(mActor), 0x90c);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x90c, static_cast<u16>((val_6 | 0x200u)));
        return true;
    }
}

BOTW_EXPORT(0x022ef7f0, &LyzalfosFlame::construct);
BOTW_EXPORT(0x022efa88, &LyzalfosFlame::init_);
BOTW_EXPORT(0x022f18f8, &LyzalfosFlame::loadParams_);

BOTW_EXPORT(0x022f1d14, &LyzalfosFlame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
