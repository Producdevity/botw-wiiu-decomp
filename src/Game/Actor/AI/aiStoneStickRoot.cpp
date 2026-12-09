// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStoneStickRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool StoneStickRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcccu, 0x1048dcd0u, 0x1015fe78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015fe68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015fe58u>>(type);
}

void StoneStickRoot::enter_(ksys::act::ai::InlineParamPack*) {
    if (void* p34 = fieldAt<gptr<void>>(this, 0x34u))
        botw::abi::call<void>(0x03485e4cu, p34);
    if (void* p38 = fieldAt<gptr<void>>(this, 0x38u))
        botw::abi::call<void>(0x03485e4cu, p38);

    ksys::act::Actor* actor = mActor;
    if (!actor)
        return;

    struct NameHashKey {
        gptr<const char> name;
        be<u32> hash;
    };
    botw::GuestLocal<be<s32>> idx(-1);
    botw::GuestLocal<NameHashKey> key;
    key->name = rodataStr<0x1015fe88u>("");
    key->hash = 0x7fe6e43fu;
    fieldAt<gptr<void>>(this, 0x2Cu) =
        botw::abi::call<void*>(0x02902ba4u, actor, idx.ptr(), key.ptr());

    const bool flag_a = botw::abi::call<bool>(0x0339a0e0u, actor);
    if (flag_a && botw::abi::call<bool>(0x0339a0d0u, actor)) {
        botw::abi::call<void>(0x02902dc8u, this);
        return;
    }
    if (botw::abi::call<bool>(0x02902f84u, this)) {
        botw::abi::call<void>(0x02902dc8u, this);
        return;
    }
    aiChangeChildRaw(this, rodataStr<0x1015fee0u>("通常"));
}

void StoneStickRoot::leave_() {
    if (void* p30 = fieldAt<gptr<void>>(this, 0x30u))
        botw::abi::call<void>(0x03458474u, p30);
    if (void* p34 = fieldAt<gptr<void>>(this, 0x34u))
        botw::abi::call<void>(0x03485f68u, p34);
    if (void* p38 = fieldAt<gptr<void>>(this, 0x38u))
        botw::abi::call<void>(0x03485f68u, p38);
    botw::abi::call<void>(0x0290315cu, this);
}

void StoneStickRoot::loadParams_() { getStaticParam(&mFixPoint_s, "FixPoint"); }

bool StoneStickRoot::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x029036dc, &StoneStickRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02903068, &StoneStickRoot::enter_);
BOTW_EXPORT(0x02903444, &StoneStickRoot::leave_);
BOTW_EXPORT(0x029034a4, &StoneStickRoot::loadParams_);
BOTW_EXPORT(0x02903798, &StoneStickRoot::hasUpdateForPreDeleteCb);

} // namespace uking::ai
