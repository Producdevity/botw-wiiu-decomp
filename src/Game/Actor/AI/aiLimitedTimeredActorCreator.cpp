// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLimitedTimeredActorCreator.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void LimitedTimeredActorCreator::destroy(LimitedTimeredActorCreator* self, u32 flags) {
    if (!self)
        return;
    detail::writeField<u32>(self, 0x0c, 0x1011f758u);
    botw::abi::call<void>(0x0272e8e0u, self);

    u8* buf = detail::readPtr<u8>(self, 0x5c);
    if (buf != nullptr) {
        s32 count = detail::readField<s32>(self, 0x58);
        for (s32 i = 0; i < count; ++i) {
            detail::vcallAt<void>(detail::addOffset(buf, i * 0x10), 0x00, 0x1c, 2u);
            count = detail::readField<s32>(self, 0x58);
            buf = detail::readPtr<u8>(self, 0x5c);
        }
        void* mgr = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobal<u32>(0x1046c8b0u),
                                           detail::readPtr<u8>(self, 0x5c));
        detail::vcallAt<void>(mgr, 0x0c, 0x3c, detail::readPtr<u8>(self, 0x5c));
        detail::writeField<u32>(self, 0x58, 0u);
        detail::writeField<u32>(self, 0x5c, 0u);
    }

    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x50));
    botw::abi::call<void>(0x037b7d90u, self, 0u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool LimitedTimeredActorCreator::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca40u, 0x1048ca44u, 0x1011f634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011f624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011f614u>>(type);
}

void LimitedTimeredActorCreator::leave_() { botw::abi::tail_call<void>(0x0272e8e0u, this); }

void LimitedTimeredActorCreator::loadParams_() {
    getStaticParam(&mCreateTimer_s, "CreateTimer");
    getStaticParam(&mCreateTimerRand_s, "CreateTimerRand");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getMapUnitParam(&mCreateLimit_m, "CreateLimit");
    getMapUnitParam(&mActorName_m, "ActorName");
    getAITreeVariable(&mGeneratedActorLink_a, "GeneratedActorLink");
}

BOTW_EXPORT(0x0272e8f0, &LimitedTimeredActorCreator::destroy);
BOTW_EXPORT(0x0272f61c, &LimitedTimeredActorCreator::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272f1b8, &LimitedTimeredActorCreator::leave_);
BOTW_EXPORT(0x0272f1bc, &LimitedTimeredActorCreator::loadParams_);

} // namespace uking::ai
