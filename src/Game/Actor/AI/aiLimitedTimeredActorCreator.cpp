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

bool LimitedTimeredActorCreator::init_(sead::Heap* heap) {
    const s32 limit = static_cast<s32>(*detail::ptrOf(mCreateLimit_m));
    if (limit > 0) {
        void* alloc_heap = heap;
        if (alloc_heap == nullptr) {
            alloc_heap = botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
        }
        u8* buf = detail::vcallAt<u8*>(alloc_heap, 0x0c, 0x34, static_cast<u32>(limit) << 4, 4);
        if (buf != nullptr) {
            for (s32 i = 0; i < limit; ++i) {
                void* elem = detail::addOffset(buf, i * 0x10);
                if (elem != nullptr) {
                    detail::writeGuestPtr(elem, 0x00, 0x1011f644u);
                    botw::abi::call<void>(0x0378dca0u, detail::addOffset(elem, 0x04));
                    detail::writeGuestPtr(elem, 0x00, 0x1011f664u);
                }
            }
            detail::writePtr(this, 0x5c, buf);
            detail::writeField<s32>(this, 0x58, limit);
        }
    }
    const u32 val_44 = detail::readGlobal<u32>(0x1011f6b4u);
    const u32 val_4c = detail::readGlobal<u32>(0x1011f6bcu);
    detail::writeField<u32>(this, 0x44, val_44);
    detail::writeField<u32>(this, 0x4c, val_4c);
    detail::writeField<u32>(this, 0x48, val_44);
    return true;
}

void LimitedTimeredActorCreator::loadParams_() {
    getStaticParam(&mCreateTimer_s, "CreateTimer");
    getStaticParam(&mCreateTimerRand_s, "CreateTimerRand");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getMapUnitParam(&mCreateLimit_m, "CreateLimit");
    getMapUnitParam(&mActorName_m, "ActorName");
    getAITreeVariable(&mGeneratedActorLink_a, "GeneratedActorLink");
}

BOTW_EXPORT(0x0272e8f0, &LimitedTimeredActorCreator::destroy);
BOTW_EXPORT(0x0272e9f0, &LimitedTimeredActorCreator::init_);
BOTW_EXPORT(0x0272f61c, &LimitedTimeredActorCreator::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272f1b8, &LimitedTimeredActorCreator::leave_);
BOTW_EXPORT(0x0272f1bc, &LimitedTimeredActorCreator::loadParams_);

} // namespace uking::ai
