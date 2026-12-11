// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitForFrame.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WaitForFrame::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0 ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0) {
        return;
    }
    botw::abi::call<void>(0x0379241cu, &mTimer18, -1.0f);
    if (auto* ctrlMgr =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x104640d0u)))) {
        botw::GuestLocal<be<s32>> id;
        *id = 2;
        if (const auto* buttons = botw::abi::call<const be<u32>*>(0x02de2e08u, ctrlMgr, id.ptr())) {
            const u32 mask = static_cast<u32>(mInputMask1c);
            if (mask != 0 && (mask & static_cast<u32>(*buttons)) != 0) {
                mTimer18 = 0.0f;
                detail::setFinished(this);
                mFlags.set(Flag_Changeable);
                return;
            }
        }
    }
    if (!(static_cast<f32>(mTimer18) > 0.0f)) {
        detail::setFinished(this);
        mFlags.set(Flag_Changeable);
    }
}

void WaitForFrame::loadParams_() {
    getStaticParam(&mValidInput_s, "ValidInput");
    getDynamicParam(&mFrame_d, "Frame");
}

bool WaitForFrame::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae14u, 0x1048ae18u, 0x100b7810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b77f0u>>(type);
}

BOTW_EXPORT(0x02448e74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02448f28, &WaitForFrame::calc_);
BOTW_EXPORT(0x02449034, &WaitForFrame::loadParams_);
BOTW_EXPORT(0x0244946c, &WaitForFrame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
