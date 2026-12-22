// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFortressMgrTag.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

bool EnemyFortressMgrTag::handleMessage_(const ksys::Message& msg) {
    const u32 type = msgType(msg);
    if (type == 0x08000006u || type == 0x08000017u || type == 0x080000c0u) {
        const void* type_ptr = virtualCall<const void*>(&msg, 0u, 3u);
        void* data = msgData(msg);
        callSubobject<0x30u, 0x02b0fd0cu, void>(this, type_ptr, data);
    }
    return callSubobject<0x30u, 0x02b0f8b8u, bool>(this, &msg);
}

bool EnemyFortressMgrTag::handleAck_(const ksys::MessageAck& ack) {
    return callSubobject<0x30u, 0x02b0faf8u, bool>(this, &ack);
}

bool EnemyFortressMgrTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcd8u, 0x1048bcdcu, 0x100eb170u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eb160u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eb150u>>(type);
}

void EnemyFortressMgrTag::leave_() {}

void EnemyFortressMgrTag::loadParams_() {
    getStaticParam(&mCheckInterval_s, "CheckInterval");
    getStaticParam(&mChangePer_s, "ChangePer");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

BOTW_EXPORT(0x025ae08c, &EnemyFortressMgrTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025ade34, &EnemyFortressMgrTag::leave_);
BOTW_EXPORT(0x025ade38, &EnemyFortressMgrTag::loadParams_);

BOTW_EXPORT(0x025adecc, &EnemyFortressMgrTag::handleMessage_);
BOTW_EXPORT(0x025adfa0, &EnemyFortressMgrTag::handleAck_);

} // namespace uking::ai
