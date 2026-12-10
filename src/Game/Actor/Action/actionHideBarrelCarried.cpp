// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHideBarrelCarried.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void HideBarrelCarried::loadParams_() {
    botw::abi::call<void>(0x02133554u, this); // uking::action::Carried::loadParams_
    getStaticParam(&mCutLength_s, "CutLength");
}

bool HideBarrelCarried::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893c0u, 0x104893c4u, 0x1006aad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b60u, 0x10487b64u, 0x1006aac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006aab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006aaa4u>>(type);
}

bool HideBarrelCarried::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02132984u, this, heap);
}
void HideBarrelCarried::calc_() { botw::abi::tail_call<void>(0x02132f34u, this); }

void HideBarrelCarried::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486e54u);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (gval_1 != nullptr) {
        if (val_2 == 0) {
            botw::abi::call<void>(0x021333d0u, this);
            return;
        }
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xc, 0x14,
                                         detail::globalPtr(0x104893bcu));
        if (res_3 == 0) {
            botw::abi::call<void>(0x021333d0u, this);
            return;
        }
        if (val_2 == 0) {
            botw::abi::call<void>(0x021333d0u, this);
            return;
        }
        botw::abi::call<void>(0x03491a88u, val_2, detail::fieldPtr(this, 0xf8),
                              detail::fieldPtr(this, 0x104));
        botw::abi::call<void>(0x021333d0u, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10486e54u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104893bcu, static_cast<u32>(0x1006aaf4u));
        if (val_2 == 0) {
            botw::abi::call<void>(0x021333d0u, this);
            return;
        }
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xc, 0x14,
                                         detail::globalPtr(0x104893bcu));
        if (res_4 == 0) {
            botw::abi::call<void>(0x021333d0u, this);
            return;
        }
        if (val_2 == 0) {
            botw::abi::call<void>(0x021333d0u, this);
            return;
        }
        botw::abi::call<void>(0x03491a88u, val_2, detail::fieldPtr(this, 0xf8),
                              detail::fieldPtr(this, 0x104));
        botw::abi::call<void>(0x021333d0u, this);
        return;
    }
}

BOTW_EXPORT(0x0227a9b4, &HideBarrelCarried::leave_);
BOTW_EXPORT(0x0227a878, &HideBarrelCarried::init_);
BOTW_EXPORT(0x0227a9b0, &HideBarrelCarried::calc_);
BOTW_EXPORT(0x0227aa58, &HideBarrelCarried::loadParams_);

BOTW_EXPORT(0x0227a824, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021329d8u>);
BOTW_EXPORT(0x0227abac, &HideBarrelCarried::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
