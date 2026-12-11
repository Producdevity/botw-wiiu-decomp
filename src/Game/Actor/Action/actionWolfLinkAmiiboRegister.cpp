// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWolfLinkAmiiboRegister.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WolfLinkAmiiboRegister::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* mgr = detail::readGlobalPtr(0x10463830u);
    if (mgr == nullptr) {
        detail::setFailed(this);
        return;
    }
    struct FlagBuf {
        be<u8> a{};
        be<u8> b{};
    };
    botw::GuestLocal<FlagBuf> flags;
    const u8 flag = static_cast<u8>(static_cast<s32>(*mSpawnFlags_d));
    flags->a = flag;
    flags->b = flag;
    botw::abi::call<void>(0x02a3f8c4u, mgr, detail::ptrOf(mTargetPos_d), &flags->b);
}

void WolfLinkAmiiboRegister::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0)
        return;
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0)
        return;
    void* mgr = detail::readGlobalPtr(0x10463830u);
    if (!mgr) {
        detail::setFailed(this);
        return;
    }
    if (botw::abi::call<u32>(0x02a3ff00u, mgr) != 0) {
        detail::setFinished(this);
        return;
    }
    if (botw::abi::call<u32>(0x02a3ff4cu, mgr) != 0) {
        detail::setFailed(this);
    }
}

void WolfLinkAmiiboRegister::loadParams_() {
    getDynamicParam(&mSpawnFlags_d, "SpawnFlags");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool WolfLinkAmiiboRegister::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b050u, 0x1048b054u, 0x100be218u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be1f8u>>(type);
}

BOTW_EXPORT(0x0246ce54, &constructAction<WolfLinkAmiiboRegister, 0x100be254u>);
BOTW_EXPORT(0x0246cec4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246cf20, &WolfLinkAmiiboRegister::enter_);
BOTW_EXPORT(0x0246cf84, &WolfLinkAmiiboRegister::calc_);
BOTW_EXPORT(0x0246d044, &WolfLinkAmiiboRegister::loadParams_);
BOTW_EXPORT(0x0246d90c, &WolfLinkAmiiboRegister::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
