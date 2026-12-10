// Wii U v208 forwarding of an AI virtual to a method of an embedded sub-object.
#pragma once

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

// `addi r3, r3, Offset; b Target`
template <u32 Offset, u32 Target, typename R, typename... Args>
R callSubobject(void* self, Args... args) {
    return botw::abi::call<R>(Target, static_cast<void*>(static_cast<u8*>(self) + Offset), args...);
}

} // namespace uking::ai
