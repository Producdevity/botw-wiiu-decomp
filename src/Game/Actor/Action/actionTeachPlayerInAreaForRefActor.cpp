// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeachPlayerInAreaForRefActor.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

TeachPlayerInAreaForRefActor*
TeachPlayerInAreaForRefActor::construct(TeachPlayerInAreaForRefActor* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<TeachPlayerInAreaForRefActor*>(detail::allocObject(0x48u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x14, 0u);
    detail::writeGuestPtr(self, 0x0c, 0x100b0644u);

    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x10, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x100b0624u);
    detail::writeField<u32>(self, 0x18, actor_addr);
    detail::writeField<u32>(self, 0x1c, f_val);
    detail::writeField<u32>(self, 0x24, f_val);
    detail::writeField<u32>(self, 0x20, f_val);

    detail::writeField<u8>(self, 0x30, 0u);
    detail::writeField<u32>(self, 0x28, actor_addr + 0x3d4u);
    detail::writeGuestPtr(self, 0x34, 0x100b05e4u);
    detail::writeField<u32>(self, 0x2c, 0x080000b8u);
    detail::writeGuestPtr(self, 0x34, 0x100b060cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x38));
    detail::writeField<u32>(self, 0x44, 0u);

    detail::writeField<u32>(self, 0x44, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x38), detail::globalPtr(actor_addr),
                          0u);
    botw::abi::call<void>(0x04005140u);
    detail::writeField<u32>(self, 0x44, 0u);
    return self;
}

bool TeachPlayerInAreaForRefActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abc4u, 0x1048abc8u, 0x100b05fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b05d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b05c4u>>(type);
}

bool TeachPlayerInAreaForRefActor::init_(sead::Heap* heap) { return true; }

void TeachPlayerInAreaForRefActor::leave_() {}

void TeachPlayerInAreaForRefActor::loadParams_() { getStaticParam(&mNextTimer_s, "NextTimer"); }

void TeachPlayerInAreaForRefActor::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor));
    detail::writeField<u8>(this, 0x14, static_cast<u8>(res_1));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x02420878u, this, 1u);
}

void TeachPlayerInAreaForRefActor::calc_() { botw::abi::tail_call<void>(0x02420878u, this, 0u); }

BOTW_EXPORT(0x0242052c, &TeachPlayerInAreaForRefActor::construct);
BOTW_EXPORT(0x02420924, &TeachPlayerInAreaForRefActor::enter_);
BOTW_EXPORT(0x0242096c, &TeachPlayerInAreaForRefActor::calc_);
BOTW_EXPORT(0x02420aac, &TeachPlayerInAreaForRefActor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02420720, &TeachPlayerInAreaForRefActor::init_);
BOTW_EXPORT(0x02420974, &TeachPlayerInAreaForRefActor::leave_);
BOTW_EXPORT(0x02420978, &TeachPlayerInAreaForRefActor::loadParams_);

} // namespace uking::action
