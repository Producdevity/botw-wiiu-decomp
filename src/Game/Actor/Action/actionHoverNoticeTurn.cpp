// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoverNoticeTurn.h"

namespace uking::action {

bool HoverNoticeTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895d8u, 0x104895dcu, 0x10070378u>,
        sead::RuntimeTypeInfo::TypeNode<0x104872f4u, 0x104872f8u, 0x10070368u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x10070358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10070348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10070338u>>(type);
}

bool HoverNoticeTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0230bab8u, this, heap);
}
void HoverNoticeTurn::calc_() { botw::abi::tail_call<void>(0x0230bac0u, this); }
void HoverNoticeTurn::loadParams_() { botw::abi::tail_call<void>(0x0230bb84u, this); }

BOTW_EXPORT(0x022a068c, &HoverNoticeTurn::init_);
BOTW_EXPORT(0x022a06c8, &HoverNoticeTurn::calc_);
BOTW_EXPORT(0x022a0708, &HoverNoticeTurn::loadParams_);
BOTW_EXPORT(0x022a0810, &HoverNoticeTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
