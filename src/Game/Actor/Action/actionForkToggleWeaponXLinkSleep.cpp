// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkToggleWeaponXLinkSleep.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkToggleWeaponXLinkSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1000e690u);
    }
    if (actor != nullptr && detail::vcallAt<u32>(actor, 0xe8, 0x0c) != 0u &&
        detail::vcallAt<u32>(actor, 0xe8, 0x314) != 0u) {
        void* mgr = detail::vcallAt<void*>(actor, 0xe8, 0x314);
        if (botw::abi::call<void*>(0x033bccd8u, mgr, 0u) != nullptr) {
            void* mgr2 = detail::vcallAt<void*>(actor, 0xe8, 0x314);
            void* sub = botw::abi::call<void*>(0x033bccd8u, mgr2, 0u);
            if (detail::readPtr(sub, 0x398) != nullptr) {
                const u32 toggle = static_cast<u32>(*detail::ptrOf(mToggle_s));
                if (toggle == 0u) {
                    void* mgr3 = detail::vcallAt<void*>(actor, 0xe8, 0x314);
                    void* sub3 = botw::abi::call<void*>(0x033bccd8u, mgr3, 0u);
                    botw::GuestLocal<be<u32>> arg(1u);
                    botw::abi::call<void>(0x0382bde4u, detail::readPtr(sub3, 0x398), arg.ptr());
                    mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
                    detail::setFinished(this);
                    return;
                }
                if (toggle == 1u) {
                    void* mgr3 = detail::vcallAt<void*>(actor, 0xe8, 0x314);
                    void* sub3 = botw::abi::call<void*>(0x033bccd8u, mgr3, 0u);
                    botw::GuestLocal<be<u32>> arg(1u);
                    botw::abi::call<void>(0x03828af8u, detail::readPtr(sub3, 0x398), arg.ptr());
                    mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
                    detail::setFinished(this);
                    return;
                }
                if (toggle == 2u) {
                    void* mgr3 = detail::vcallAt<void*>(actor, 0xe8, 0x314);
                    void* sub3 = botw::abi::call<void*>(0x033bccd8u, mgr3, 0u);
                    botw::GuestLocal<be<u32>> arg(1u);
                    botw::abi::call<void>(0x0382bd34u, detail::readPtr(sub3, 0x398), arg.ptr());
                }
            }
        }
    }
    mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
    detail::setFinished(this);
}

bool ForkToggleWeaponXLinkSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486fc0u, 0x10486fc4u, 0x1000e650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000e640u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000e630u>>(type);
}

void ForkToggleWeaponXLinkSleep::loadParams_() { getStaticParam(&mToggle_s, "Toggle"); }

BOTW_EXPORT(0x0207e4b8, &ForkToggleWeaponXLinkSleep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0207df50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207dfa4, &ForkToggleWeaponXLinkSleep::enter_);
BOTW_EXPORT(0x0207e1a0, &ForkToggleWeaponXLinkSleep::loadParams_);

BOTW_EXPORT(0x0207dee4, &constructAction<ForkToggleWeaponXLinkSleep, 0x1000e6bcu>);

} // namespace uking::action
