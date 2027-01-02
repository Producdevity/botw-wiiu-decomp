// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Map/mapObject.h"

namespace ksys::act {

namespace ai {
class RootAi;
}

class Actor : public BaseProc {
  public:
    static constexpr u32 kOnAiEnter = 0x037afd00u;

    ai::RootAi* getRootAi() const { return mRootAi; }
    const ActorParam* getParam() const { return mParam; }
    const map::MubinIter& getMapObjIter() const { return mMapObjIter; }
    const map::Object* getMapObject() const { return mMapObject; }

    // Called when an action or an AI without children is entered.
    void onAiEnter(const char* name, const char* context) {
        botw::abi::call<void>(kOnAiEnter, this, name, context);
    }

    BOTW_PAD(0xec, 0x2a4);
    gptr<ai::RootAi> mRootAi;
    BOTW_PAD(0x394, 0x08);
    gptr<ActorParam> mParam;
    BOTW_PAD(0x3a0, 0x6c);
    map::MubinIter mMapObjIter;
    BOTW_PAD(0x414, 0xe8);
    gptr<map::Object> mMapObject;
};
BOTW_CHECK_OFFSET(Actor, mRootAi, 0x390);
BOTW_CHECK_OFFSET(Actor, mParam, 0x39c);
BOTW_CHECK_OFFSET(Actor, mMapObjIter, 0x40c);
BOTW_CHECK_OFFSET(Actor, mMapObject, 0x4fc);

} // namespace ksys::act
