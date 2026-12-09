// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SeqTwoAction : public ksys::act::ai::Ai {
  public:
    static constexpr u32 kLoadParamsAddr = 0x028986c0u;

    void loadParams_() { botw::abi::call<void>(kLoadParamsAddr, this); }

  protected:
    BOTW_PAD(0x20, 0x0C);
};
BOTW_CHECK_SIZE(SeqTwoAction, 0x2C);

} // namespace uking::ai
