// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossClonesSpawn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

PriestBossClonesSpawn* PriestBossClonesSpawn::construct(PriestBossClonesSpawn* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<PriestBossClonesSpawn*>(0x0308e578u, 0x98u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0208bfd8u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1008feacu);
    detail::writeField<u32>(self, 0x60, 0x10263a00u);
    detail::writeField<u32>(self, 0x64, 0x10263910u);
    detail::writeField<u32>(self, 0x68, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    detail::writeField<u8>(self, 0x74, 0u);
    detail::writeField<u32>(self, 0x6c, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x78, 0x1008fe20u);
    detail::writeField<u32>(self, 0x70, 0x080000d5u);

    detail::writeField<u32>(self, 0x78, 0x1008fe48u);
    detail::writeField<u32>(self, 0x7c, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0x80));
    detail::writeField<u8>(self, 0x8c, 0u);
    detail::writeField<u32>(self, 0x90, 0u);
    detail::writeField<u8>(self, 0x95, 0u);
    detail::writeField<u8>(self, 0x94, 0u);
    return self;
}

void PriestBossClonesSpawn::loadParams_() {
    botw::abi::call<void>(0x0208d074u, this); // base::loadParams_
    getStaticParam(&mASNameForAITree_s, "ASNameForAITree");
    getDynamicParam(&mDelayFrame_d, "DelayFrame");
}

bool PriestBossClonesSpawn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a144u, 0x1048a148u, 0x1008fe60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487128u, 0x10487124u, 0x1008fe38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008fe10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008fe00u>>(type);
}

bool PriestBossClonesSpawn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0208c16cu, this, heap);
}

void PriestBossClonesSpawn::calc_() {
    u8 val_1 = detail::readField<u8>(this, 0x95);
    if (val_1 == 0) {
        botw::abi::call<void>(0x0208ccc8u, this);
        u32 res_2 = botw::abi::call<u32>(0x0208c600u, this);
        if (res_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x0236370cu, this);
        return;
    } else {
        f32 fval_3 = detail::readField<f32>(this, 0x34);
        if (fval_3 < 1.0f) {
            botw::abi::call<void>(0x0208ccc8u, this);
            u32 res_4 = botw::abi::call<u32>(0x0208c600u, this);
            if (res_4 == 0) {
                return;
            }
            botw::abi::call<void>(0x0236370cu, this);
            return;
        } else {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
            detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                    static_cast<u32>((val_5 & 0xffffffdfu)));
            detail::writeField<u8>(this, 0x95, static_cast<u8>(0u));
            botw::abi::call<void>(0x0208ccc8u, this);
            u32 res_6 = botw::abi::call<u32>(0x0208c600u, this);
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x0236370cu, this);
            return;
        }
    }
}

void PriestBossClonesSpawn::leave_() {
    botw::abi::call<void>(0x0208d024u, this);
    botw::abi::call<void>(0x0236370cu, this);
}

BOTW_EXPORT(0x023632c4, &PriestBossClonesSpawn::construct);
BOTW_EXPORT(0x0236381c, &PriestBossClonesSpawn::calc_);
BOTW_EXPORT(0x0236389c, &PriestBossClonesSpawn::leave_);
BOTW_EXPORT(0x02363490, &PriestBossClonesSpawn::init_);
BOTW_EXPORT(0x023638d0, &PriestBossClonesSpawn::loadParams_);

BOTW_EXPORT(0x02363f60, &PriestBossClonesSpawn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
