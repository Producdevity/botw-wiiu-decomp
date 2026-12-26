// Checks for the child that an AI runs. Verified against Wii U v208.
#pragma once

#include "Game/Actor/AI/aiGuest.h"
#include "prim/seadSafeString.h"

namespace uking::ai {

/// Whether the AI runs the child with the name, which is given by its address in the game.
inline bool isCurrentChild(const ksys::act::ai::Ai& ai, u32 name) {
    botw::GuestLocal<sead::SafeString> child_name(sead::SafeString::fromGuestAddr(name));
    return botw::abi::call<u32>(kAiIsCurrentChild, &ai, child_name.ptr()) != 0u;
}

/// Whether the AI runs a child other than the one with the name.
inline bool isOtherChild(const ksys::act::ai::Ai& ai, u32 name) {
    botw::GuestLocal<sead::SafeString> child_name(sead::SafeString::fromGuestAddr(name));
    return botw::abi::call<u32>(kAiIsCurrentChild, &ai, child_name.ptr()) != 1u;
}

} // namespace uking::ai
