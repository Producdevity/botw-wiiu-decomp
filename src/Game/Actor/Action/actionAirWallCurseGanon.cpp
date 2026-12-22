// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirWallCurseGanon.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void AirWallCurseGanon::destroy(AirWallCurseGanon* self, u32 delete_flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x100162f8u);
    void* actor = detail::ptrOf(self->mActor);
    if (void* sub = detail::readPtr(actor, 0x3a0); sub != nullptr) {
        botw::abi::call<void>(0x034c44a4u, sub, detail::readField<u32>(sub, 0xd0));
        botw::abi::call<void>(0x034c44a4u, sub, detail::readField<u32>(sub, 0xd4));
    }
    botw::abi::call<void>(0x020be51cu, self, 0u);
    if ((delete_flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool AirWallCurseGanon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048733cu, 0x10487340u, 0x100162d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487334u, 0x10487338u, 0x100162c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100162b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100162a0u>>(type);
}

bool AirWallCurseGanon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020be570u, this, heap);
}
void AirWallCurseGanon::calc_() { botw::abi::tail_call<void>(0x020be6dcu, this); }
void AirWallCurseGanon::leave_() { botw::abi::tail_call<void>(0x020be6e0u, this); }
void AirWallCurseGanon::loadParams_() { botw::abi::tail_call<void>(0x020be6e4u, this); }

BOTW_EXPORT(0x020be038, &AirWallCurseGanon::destroy);
BOTW_EXPORT(0x020be0c8, &AirWallCurseGanon::init_);
BOTW_EXPORT(0x020be2bc, &AirWallCurseGanon::calc_);
BOTW_EXPORT(0x020be2c0, &AirWallCurseGanon::leave_);
BOTW_EXPORT(0x020be2c4, &AirWallCurseGanon::loadParams_);
BOTW_EXPORT(0x020be3bc, &AirWallCurseGanon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020bdfd4, &constructActionWithPad<AirWallCurseGanon, 0x100162f8u, 0x020be4b8u, 0x0u>);

} // namespace uking::action
