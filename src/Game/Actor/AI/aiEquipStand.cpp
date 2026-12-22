// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEquipStand.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using EquipActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100f5288u>;

struct EquipIterStorage {
    be<bool> valid;
    u8 pad[3];
    be<u32> idx;
    be<bool> flag;
    u8 pad2[3];
};

} // namespace

EquipStand* EquipStand::construct(EquipStand* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EquipStand*>(kOperatorNew, 0x7cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100f53f8u);

    fieldAt<be<u32>>(self, 0x40u) = 0x100f5298u;
    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x20u));
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0u;
    fieldAt<be<u32>>(self, 0x38u) = 0u;
    fieldAt<u8>(self, 0x3cu) = 0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x101ad020u;
    fieldAt<be<u32>>(self, 0x44u) = 0x01800029u;
    fieldAt<u8>(self, 0x48u) = 0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x100f52b8u;
    fieldAt<u8>(self, 0x4cu) = 0u;
    fieldAt<u8>(self, 0x4du) = 0u;

    self->mDisplayAttKey_s.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    self->mDisplayAttKey_s.mVtable = gptr<const void>::from_raw(0x10263910u);
    self->mTakeOutAttKey_s.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    self->mTakeOutAttKey_s.mVtable = gptr<const void>::from_raw(0x10263910u);
    self->mEquipStandSlot_m = nullptr;
    self->mEquipDisplayChild_a = nullptr;
    fieldAt<u8>(self, 0x68u) = 0u;

    fieldAt<be<u32>>(self, 0x6cu) = 0x100f52d8u;
    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x70u));
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool EquipStand::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf0cu, 0x1048bf10u, 0x100f5278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5258u>>(type);
}

bool EquipStand::init_(sead::Heap* heap) { return true; }

void EquipStand::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    *static_cast<gptr<void>*>(static_cast<void*>(mEquipDisplayChild_a)) = &fieldAt<u8>(this, 0x6C);
    botw::abi::call<void>(0x0339bd70u, static_cast<void*>(mActor));
    fieldAt<be<bool>>(this, 0x68) = false;
    if (botw::abi::call<bool>(0x02b26288u, static_cast<s32>(*mEquipStandSlot_m)))
        botw::abi::call<void>(0x02605c34u, this);
    else
        botw::abi::call<void>(0x02605cb0u, this);
    fieldAt<be<u32>>(this, 0x44) = 0x01800020u;
}

void EquipStand::leave_() {
    *static_cast<gptr<void>*>(static_cast<void*>(mEquipDisplayChild_a)) = nullptr;
}

void EquipStand::loadParams_() {
    getStaticParam(&mDisplayAttKey_s, "DisplayAttKey");
    getStaticParam(&mTakeOutAttKey_s, "TakeOutAttKey");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

BOTW_EXPORT(0x02605834, &EquipStand::construct);
BOTW_EXPORT(0x02606830, &EquipStand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02605b90, &EquipStand::init_);
BOTW_EXPORT(0x02605d2c, &EquipStand::enter_);
BOTW_EXPORT(0x02606248, &EquipStand::leave_);
BOTW_EXPORT(0x02606258, &EquipStand::loadParams_);
} // namespace uking::ai
