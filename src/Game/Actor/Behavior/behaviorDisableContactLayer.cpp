// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorDisableContactLayer.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ContactFilterHolderView {
    BOTW_PAD(0x00, 0x3c);
    gptr<void> mFilter;
};
BOTW_CHECK_OFFSET(ContactFilterHolderView, mFilter, 0x3c);

struct ContactCharCtrlView {
    BOTW_PAD(0x00, 0x64);
    gptr<ContactFilterHolderView> mHolder;
};
BOTW_CHECK_OFFSET(ContactCharCtrlView, mHolder, 0x64);

struct ContactActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<ContactCharCtrlView> mCharCtrl;
};
BOTW_CHECK_OFFSET(ContactActorView, mCharCtrl, 0xf4);
#endif
/// Names of the contact layers, which the game splits up on first use.
class ContactLayerNames {
  public:
    static constexpr u32 kNum = 57;

    static const char* get(u32 index) {
        if (detail::readGlobal<u32>(kNamesGuard) == 0u) {
            detail::writeGlobal<u32>(kNames, 0u);
            detail::writeGlobal<u32>(kNamesGuard, 1u);
        }
        if (index >= kNum)
            return nullptr;
        if (detail::readGlobal<u32>(kNames) == 0u)
            init();
        return detail::ptrOf(detail::readGlobalPtr<gptr<const char>>(kNames)[index]);
    }

  private:
    static constexpr u32 kText = 0x1017ab24u;
    static constexpr s32 kTextSize = 912;
    static constexpr u32 kTextBuffer = 0x1048e928u;
    static constexpr u32 kTextBufferGuard = 0x10485e30u;
    static constexpr u32 kTextBufferDestructor = 0x10463488u;
    static constexpr u32 kNameArray = 0x1048ecc4u;
    static constexpr u32 kNames = 0x1048eda8u;
    static constexpr u32 kNamesGuard = 0x10485e2cu;

    static void init() {
        auto* lock = botw::abi::call<void*>(0x030ac724u);
        botw::abi::call<void>(0x030bb668u, lock);
        if (detail::readGlobal<u32>(kNames) == 0u) {
            auto* text = detail::globalPtr<sead::FixedSafeString<kTextSize>>(kTextBuffer);
            if (detail::readGlobal<u32>(kTextBufferGuard) == 0u) {
                detail::writeGlobal<u32>(kTextBufferGuard, 1u);
                botw::GuestLocal<sead::SafeString> src(sead::SafeString::fromGuestAddr(kText));
                new (text) sead::FixedSafeString<kTextSize>(*src, 0x1017aaecu);
                botw::abi::call<void>(0x0420ce6cu, detail::globalPtr(kTextBufferDestructor));
            }
            if (text->calcLength() == kTextSize - 1) {
                text->callAssureTermination();
                botw::abi::call<void>(0x030ac648u, detail::globalPtr(kNameArray), text->cstr(),
                                      kNum);
            }
            detail::writeGlobal<u32>(kNames, kNameArray);
        }
        botw::abi::call<void>(0x030bb69cu, lock);
    }
};
} // namespace

bool DisableContactLayer::init_(sead::Heap*) {
    bool found = false;
    for (u32 i = 0; i < ContactLayerNames::kNum && !found; ++i) {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString(ContactLayerNames::get(i)));
        found = name->isEqual(mLayerNameToDisable);
        if (found)
            mLayerId = i;
    }
    mContactFilter.mLayer = static_cast<u32>(mLayerId);
    return found;
}

void DisableContactLayer::enter() {
#if BOTW_GUEST_LAYOUT
    const u32 rb = botw::abi::call<u32>(0x037966a8u, mActor.raw());
    if (rb != 0u) {
        botw::GuestLocal<be<u32>> layer_id(static_cast<u32>(mLayerId));
        botw::abi::call<void>(0x0344ba94u, rb, layer_id.ptr());
        if (*mIgnoreContactPoint != 0) {
            auto* holder = botw::abi::call<ContactFilterHolderView*>(0x0344e750u, rb);
            if (holder)
                holder->mFilter = gptr<void>(&mContactFilter);
        }
        return;
    }
    const auto* actor = reinterpret_cast<const ContactActorView*>(static_cast<void*>(mActor));
    auto* ctrl = static_cast<ContactCharCtrlView*>(actor->mCharCtrl);
    if (!ctrl)
        return;
    botw::GuestLocal<be<u32>> layer_id(static_cast<u32>(mLayerId));
    botw::abi::call<void>(0x034878b0u, ctrl, layer_id.ptr());
    if (*mIgnoreContactPoint != 0) {
        auto* holder = static_cast<ContactFilterHolderView*>(ctrl->mHolder);
        if (holder)
            holder->mFilter = gptr<void>(&mContactFilter);
    }
#endif
}

void DisableContactLayer::leave() {
#if BOTW_GUEST_LAYOUT
    const u32 rb = botw::abi::call<u32>(0x037966a8u, mActor.raw());
    if (rb != 0u) {
        botw::GuestLocal<be<u32>> layer_id(static_cast<u32>(mLayerId));
        botw::abi::call<void>(0x0344baccu, rb, layer_id.ptr());
        if (*mIgnoreContactPoint != 0) {
            auto* holder = botw::abi::call<ContactFilterHolderView*>(0x0344e750u, rb);
            if (holder)
                holder->mFilter = gptr<void>::from_raw(0u);
        }
        return;
    }
    const auto* actor = reinterpret_cast<const ContactActorView*>(static_cast<void*>(mActor));
    auto* ctrl = static_cast<ContactCharCtrlView*>(actor->mCharCtrl);
    if (!ctrl)
        return;
    botw::GuestLocal<be<u32>> layer_id(static_cast<u32>(mLayerId));
    botw::abi::call<void>(0x0348792cu, ctrl, layer_id.ptr());
    if (*mIgnoreContactPoint != 0) {
        auto* holder = static_cast<ContactFilterHolderView*>(ctrl->mHolder);
        if (holder)
            holder->mFilter = gptr<void>::from_raw(0u);
    }
#endif
}

BOTW_EXPORT(0x029b646c, &DisableContactLayer::init_);
BOTW_EXPORT(0x029b67b8, &DisableContactLayer::enter);
BOTW_EXPORT(0x029b689c, &DisableContactLayer::leave);

} // namespace uking::behavior
