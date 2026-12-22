// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNpcMoveToAnchor.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct AnchorParamPack {
    u8 entries[32 * 52];
    be<s32> count;
};

} // namespace

NpcMoveToAnchor* NpcMoveToAnchor::construct(NpcMoveToAnchor* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NpcMoveToAnchor*>(detail::allocObject(0x58u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1012ff80u);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    for (s32 off = 0x28; off <= 0x38; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

void NpcMoveToAnchor::loadParams_() {
    getDynamicParam(&mIsTurnToAnchorDir_d, "IsTurnToAnchorDir");
    getDynamicParam(&mIsAlignmentAnchor_d, "IsAlignmentAnchor");
    getDynamicParam(&mAnchorName_d, "AnchorName");
    getDynamicParam(&mAnchorUniqueName_d, "AnchorUniqueName");
    getDynamicParam(&mASKeyName_d, "ASKeyName");
}

bool NpcMoveToAnchor::init_(sead::Heap*) { return true; }

void NpcMoveToAnchor::enter_(ksys::act::ai::InlineParamPack*) {
    if (!botw::abi::call<bool>(0x027b0cd0u, this, reinterpret_cast<u8*>(this) + 0x40u,
                               reinterpret_cast<u8*>(this) + 0x4Cu)) {
        aiSetFailed(this);
        return;
    }

    const char* as_key_top = rawPtr(mASKeyName_d.mStringTop);
    const u8 empty_ch = botw::global_at<u8, 0x10263a00u>();
    const char* chosen_key =
        (static_cast<u8>(as_key_top[0]) == empty_ch) ? rodataStr<0x1012feb0u>("Wait") : as_key_top;
    botw::GuestLocal<sead::SafeString> key_ss(chosen_key);

    botw::GuestLocal<AnchorParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027b1a94u);
    pack->count = 0;

    {
        botw::GuestCString cs("TargetPos");
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), reinterpret_cast<u8*>(this) + 0x40u,
                              key.ptr(), -1);
    }

    {
        botw::GuestCString cs("DynASKeyName");
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        virtualCall<void>(key_ss.ptr(), 0x04u, 2);
        botw::abi::call<void>(0x030ec604u, pack.ptr(), rawPtr(key_ss->mStringTop), key.ptr(), 0u,
                              -1);
    }

    aiChangeChildRaw(this, rodataStr<0x1012feb8u>("移動"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x027b1b30u, 0u, 0u);
}

void NpcMoveToAnchor::leave_() {}

bool NpcMoveToAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce78u, 0x1048ce7cu, 0x1012fea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012fe90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012fe80u>>(type);
}

BOTW_EXPORT(0x027b0b4c, &NpcMoveToAnchor::construct);
BOTW_EXPORT(0x027b13f4, &NpcMoveToAnchor::loadParams_);

BOTW_EXPORT(0x027b0c74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b0cc8, &NpcMoveToAnchor::init_);
BOTW_EXPORT(0x027b0d94, &NpcMoveToAnchor::enter_);
BOTW_EXPORT(0x027b13f0, &NpcMoveToAnchor::leave_);
BOTW_EXPORT(0x027b1f74, &NpcMoveToAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
