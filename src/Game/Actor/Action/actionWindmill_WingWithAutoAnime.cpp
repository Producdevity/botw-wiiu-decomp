// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindmill_WingWithAutoAnime.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Windmill_WingWithAutoAnime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b030u, 0x1048b034u, 0x100bd8e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b02cu, 0x1048b028u, 0x100bd8d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd8c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd8b4u>>(type);
}

BOTW_EXPORT(0x0246a5ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024698d8u>);
BOTW_EXPORT(0x0246a820, &Windmill_WingWithAutoAnime::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0246a548,
            &constructActionWithPad<Windmill_WingWithAutoAnime, 0x100bd904u, 0x0246982cu, 0x24u>);

} // namespace uking::action
