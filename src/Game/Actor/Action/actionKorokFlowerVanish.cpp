// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKorokFlowerVanish.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool KorokFlowerVanish::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489868u, 0x1048986cu, 0x10075fc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075fb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075fa4u>>(type);
}

BOTW_EXPORT(0x022c86ac, &constructAction<KorokFlowerVanish, 0x10075fe8u>);
BOTW_EXPORT(0x022c8710, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c8ae8, &KorokFlowerVanish::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
