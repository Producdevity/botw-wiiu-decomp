// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChuchuDissappearEscape.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ChuchuDissappearEscape::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c98u, 0x10487c9cu, 0x1002c224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c90u, 0x10487c94u, 0x1002c214u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1002c204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1002c1f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002c1e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002c1d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002c1c4u>>(type);
}

bool ChuchuDissappearEscape::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02161e98u, this, heap);
}
void ChuchuDissappearEscape::loadParams_() { botw::abi::tail_call<void>(0x02161ef8u, this); }

BOTW_EXPORT(0x02144430, &ChuchuDissappearEscape::init_);
BOTW_EXPORT(0x021445e0, &ChuchuDissappearEscape::loadParams_);
BOTW_EXPORT(0x021443dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02161e44u>);
BOTW_EXPORT(0x02144894, &ChuchuDissappearEscape::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02144378,
            &constructActionWithPad<ChuchuDissappearEscape, 0x1002c298u, 0x02161de0u, 0x8u>);

} // namespace uking::action
