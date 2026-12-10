// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeachPlayerInAreaForRefActor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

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

BOTW_EXPORT(0x02420924, &TeachPlayerInAreaForRefActor::enter_);
BOTW_EXPORT(0x0242096c, &TeachPlayerInAreaForRefActor::calc_);
BOTW_EXPORT(0x02420aac, &TeachPlayerInAreaForRefActor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02420720, &TeachPlayerInAreaForRefActor::init_);
BOTW_EXPORT(0x02420974, &TeachPlayerInAreaForRefActor::leave_);
BOTW_EXPORT(0x02420978, &TeachPlayerInAreaForRefActor::loadParams_);

} // namespace uking::action
