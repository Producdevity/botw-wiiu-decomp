// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "botw/types.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"

namespace uking {

void reportKorok(const sead::Vector3f& position);
s32 getQuestId(const sead::SafeString* name);

} // namespace uking
