// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace ksys::act {

namespace ai {
class RootAi;
}

class Actor : public BaseProc {
  public:
    static constexpr u32 kOnAiEnter = 0x037afd00u;

    ai::RootAi* getRootAi() const { return mRootAi; }
    const ActorParam* getParam() const { return mParam; }

    // Called when an action or an AI without children is entered.
    void onAiEnter(const char* name, const char* context) {
        botw::abi::call<void>(kOnAiEnter, this, name, context);
    }

    BOTW_PAD(0xec, 0x2a4);
    gptr<ai::RootAi> mRootAi;
    BOTW_PAD(0x394, 0x08);
    gptr<ActorParam> mParam;
};
BOTW_CHECK_OFFSET(Actor, mRootAi, 0x390);
BOTW_CHECK_OFFSET(Actor, mParam, 0x39c);

} // namespace ksys::act
