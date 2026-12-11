#include "Game/Actor/AI/aiAssassinMiddleAzitoDlcRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct GdtFlagBufferView {
    gptr<void> param{};
};

struct GdtMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<GdtFlagBufferView> flagBuffer{};
    u8 debugFlag{};
};
BOTW_CHECK_OFFSET(GdtMgrView, flagBuffer, 0x710);
BOTW_CHECK_OFFSET(GdtMgrView, debugFlag, 0x714);

} // namespace

bool AssassinMiddleAzitoDlcRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024fb288u, this, heap);
}

void AssassinMiddleAzitoDlcRoot::calc_() {
    botw::abi::call<void>(0x024fb700u, this);
    if (botw::abi::call<u32>(0x037b82e8u, this, botw::global_ptr_at<u8, 0x104cd408u>()) != 0)
        return;

    auto* gdt = reinterpret_cast<GdtMgrView*>(rawPtr(botw::global_at<gptr<void>, 0x1046d5b0u>()));
    if (gdt == nullptr)
        return;

    botw::GuestLocal<u8> flagValue;
    *flagValue = 0;
    void* flagName = botw::global_ptr_at<u8, 0x104cd434u>();
    botw::abi::call<void>(0x0320fa14u, rawPtr(rawPtr(gdt->flagBuffer)->param), flagValue.ptr(),
                          flagName, static_cast<u32>(gdt->debugFlag), 1);
    if (*flagValue != 0)
        botw::abi::call<void>(0x032002d4u, gdt, 0, flagName);
}

void AssassinMiddleAzitoDlcRoot::leave_() { botw::abi::call<void>(0x024fb8b8u, this); }

void AssassinMiddleAzitoDlcRoot::loadParams_() { botw::abi::call<void>(0x024fb9e0u, this); }

BOTW_EXPORT(0x024f9350, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024fb1c4u>);
BOTW_EXPORT(0x024f93a4, &AssassinMiddleAzitoDlcRoot::init_);
BOTW_EXPORT(0x024f93ac, &AssassinMiddleAzitoDlcRoot::calc_);
BOTW_EXPORT(0x024f944c, &AssassinMiddleAzitoDlcRoot::leave_);
BOTW_EXPORT(0x024f9e74, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f9eb0, &aiPostLeave);

BOTW_EXPORT(0x024f9450, &AssassinMiddleAzitoDlcRoot::loadParams_);

} // namespace uking::ai
