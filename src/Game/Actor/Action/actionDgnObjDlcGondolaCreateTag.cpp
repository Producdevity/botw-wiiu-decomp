// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObjDlcGondolaCreateTag.h"

#include <bit>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void acquireGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

void eraseLinkArrayEntry(void* self, u32 idx) {
    const s32 cur_size = detail::readField<s32>(self, 0x20);
    const s32 end_idx = static_cast<s32>(idx) + 1;
    if (end_idx <= cur_size) {
        for (s32 k = static_cast<s32>(idx); k < end_idx; ++k) {
            void* node = detail::readPtr(detail::readPtr(self, 0x28), k * 4);
            if (node != nullptr)
                botw::abi::call<void>(0x0378da14u, node);
            detail::writeField<u32>(node, 0x0, detail::readField<u32>(self, 0x2c));
            detail::writePtr(self, 0x2c, node);
        }
    }
    botw::abi::call<void>(0x0308eb18u, detail::addOffset(self, 0x20), static_cast<s32>(idx), 1);
}

void initFixedObjArray(void* base, s32 offset, u32 count) {
    void* arr = detail::addOffset(base, offset);
    for (s32 off = 0; off < 0x14; off += 4)
        detail::writeField<u32>(arr, off, 0u);
    const u32 nodes_addr = detail::guestAddrOf(detail::addOffset(arr, 0x14));
    detail::writeField<u32>(arr, 0x0c, nodes_addr);
    for (u32 i = 0; i + 1u < count; ++i) {
        const s32 cur_off = 0x14 + static_cast<s32>(i * 0xcu);
        detail::writeField<u32>(arr, cur_off, nodes_addr + (i + 1u) * 0xcu);
    }
    detail::writeField<u32>(arr, 0x14 + static_cast<s32>((count - 1u) * 0xcu), 0u);
    detail::writeField<u32>(arr, 0x10, nodes_addr);
    botw::abi::call<void>(0x0308ea24u, arr, count,
                          detail::addOffset(arr, 0x14 + static_cast<s32>(count * 0xcu)));
}

} // namespace

DgnObjDlcGondolaCreateTag* DgnObjDlcGondolaCreateTag::construct(DgnObjDlcGondolaCreateTag* self,
                                                                const InitArg* arg) {
    if (!self) {
        self = static_cast<DgnObjDlcGondolaCreateTag*>(detail::allocObject(0x6b0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1000c9d4u);

    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeField<u32>(self, 0x18, 0u);
    detail::writeField<u32>(self, 0x1c, 0u);

    initFixedObjArray(self, 0x20, 32u);
    initFixedObjArray(self, 0x234, 64u);

    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x648), 5u, 8u, 0x0378c550u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x670));

    void* link678 = detail::addOffset(self, 0x678);
    detail::writeGuestPtr(link678, 0x20, 0x1000c8f8u);
    botw::abi::call<void>(0x0378dca0u, link678);
    detail::writeField<u32>(link678, 0x0c, 0xffffffffu);
    detail::writeField<u32>(link678, 0x10, 0xffffffffu);
    detail::writeField<u32>(link678, 0x14, 0u);
    detail::writeField<u32>(link678, 0x18, 0u);
    detail::writeField<u8>(link678, 0x1c, 0u);
    detail::writeGuestPtr(link678, 0x20, 0x1000c948u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(link678, 0x24));
    detail::writeField<u32>(link678, 0x30, 0u);

    detail::writeField<u32>(self, 0x6ac, detail::readGlobal<u32>(0x1000c968u));
    return self;
}

void DgnObjDlcGondolaCreateTag::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
    getMapUnitParam(&mIntervalTime_m, "IntervalTime");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

bool DgnObjDlcGondolaCreateTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e94u, 0x10486e98u, 0x1000c918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c8c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c8b8u>>(type);
}

bool DgnObjDlcGondolaCreateTag::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x02074c58u, this);
    for (s32 i = 1; i <= 5; ++i) {
        const f32 offset = static_cast<f32>(i) * static_cast<f32>(*mIntervalTime_m);
        botw::abi::call<void>(0x02074d90u, this, &mInitialGondolas[i - 1], offset);
    }
    return true;
}

void DgnObjDlcGondolaCreateTag::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02074c58u, this);
    botw::abi::call<void>(0x02074d90u, this, &mCurrentGondola, 0.0f);
    mSpawnTimer = *mIntervalTime_m;
}

void DgnObjDlcGondolaCreateTag::calc_() {
    for (s32 i = 0; i < 5; ++i) {
        GondolaSlot& slot = mInitialGondolas[i];
        if (detail::readField<u32>(&slot, 0x0) != 0u || detail::readField<u8>(&slot, 0x4) != 0u)
            botw::abi::call<void>(0x02075120u, this, &slot);
    }

    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_idx = botw::abi::call<u32>(0x020077c4u);
    const u32 slot_idx = detail::readGlobal<u32>(0x1054aba0u + core_idx * 4u);
    s32 dt_off = 0xcc;
    if (slot_idx < 3u)
        dt_off += static_cast<s32>(slot_idx * 4u);
    const f32 dt = detail::readField<f32>(detail::readPtr(world_mgr, dt_off), 0x0);

    const f32 new_timer = static_cast<f32>(mSpawnTimer) + dt;
    mSpawnTimer = new_timer;
    if (new_timer > static_cast<f32>(*mIntervalTime_m)) {
        botw::abi::call<void>(0x02075120u, this, &mCurrentGondola);
        if (detail::readField<u32>(&mCurrentGondola, 0x0) == 0u &&
            detail::readField<u8>(&mCurrentGondola, 0x4) == 0u) {
            const f32 zero = 0.0f;
            botw::abi::call<void>(0x02074d90u, this, &mCurrentGondola, zero);
            mSpawnTimer = zero;
        }
    }

    u32 size = detail::readField<u32>(this, 0x20);
    for (u32 idx = 0u; idx < size;) {
        void* elem = detail::readPtr(detail::readPtr(this, 0x28), static_cast<s32>(idx * 4u));
        if (botw::abi::call<u32>(0x0378da88u, elem) != 0u) {
            size = detail::readField<u32>(this, 0x20);
            ++idx;
        } else {
            eraseLinkArrayEntry(this, idx);
            size = detail::readField<u32>(this, 0x20);
            idx = 0u;
        }
    }
}

bool DgnObjDlcGondolaCreateTag::handleMessage_(const ksys::Message& message) {
    const void* msg = &message;
    const u32 type0 = detail::readField<u32>(detail::vcallAt<void*>(msg, 0x0, 0x24), 0x0);
    if (type0 == 0x08000041u) {
        void* user_data = detail::vcallAt<void*>(msg, 0x0, 0x2c);
        if (user_data != nullptr) {
            void* lock_addr = detail::addOffset(user_data, 0x0c);
            acquireGuestSpinLock(lock_addr);
            botw::abi::call<void>(0x0378dc60u, detail::addOffset(this, 0x69c), user_data);
            botw::abi::call<void>(0x02022594u);
            releaseGuestSpinLock(lock_addr);

            detail::writeField<u8>(this, 0x694, 1u);
            void* sender = detail::vcallAt<void*>(msg, 0x0, 0x14);
            detail::copyWords(detail::addOffset(this, 0x684), sender, 4u);

            u32 size = detail::readField<u32>(this, 0x20);
            for (u32 idx = 0u; idx < size; ++idx) {
                void* link =
                    detail::readPtr(detail::readPtr(this, 0x28), static_cast<s32>(idx * 4u));
                botw::GuestLocal<detail::LocalStorage<0x0c>> actor_ref;
                detail::writeField<u32>(actor_ref.ptr(), 0x4, 0u);
                detail::writeField<u8>(actor_ref.ptr(), 0x8, 0u);
                detail::writeField<u8>(actor_ref.ptr(), 0x0, 0u);

                const s32 link_id = detail::readField<s32>(link, 0x4);
                if (link_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), nullptr);
                } else {
                    void* handle = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(link, 0x0));
                    void* target = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(link, 0x0),
                                                          detail::readField<s32>(link, 0x4),
                                                          detail::readField<u8>(link, 0x8));
                    if (target != nullptr) {
#if BOTW_GUEST_LAYOUT
                        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                            detail::writeGlobal<u32>(0x10485cd8u, 1u);
                            detail::writeGlobal<u32>(0x10485cdcu, 0x1000c8e8u);
                        }
                        if (detail::vcallAt<u32>(target, 0xe8, 0x0c,
                                                 detail::globalPtr(0x10485cdcu)) == 0u) {
                            target = nullptr;
                        }
#endif
                        botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), target);
                    }
                    if (handle != nullptr)
                        botw::abi::call<void>(0x030bb69cu, handle);
                }

                if (detail::readField<u32>(actor_ref.ptr(), 0x4) != 0u) {
                    void* receiver_id = botw::abi::call<void*>(0x030e0414u, actor_ref.ptr());
                    void* msg_sender = detail::vcallAt<void*>(msg, 0x0, 0x14);
                    if (detail::readField<u32>(receiver_id, 0x0) ==
                            detail::readField<u32>(msg_sender, 0x0) &&
                        detail::readField<u32>(receiver_id, 0x4) ==
                            detail::readField<u32>(msg_sender, 0x4)) {
                        eraseLinkArrayEntry(this, idx);
                        botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
                        return false;
                    }
                }

                botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
                size = detail::readField<u32>(this, 0x20);
            }
            return false;
        }
    }

    const u32 type1 = detail::readField<u32>(detail::vcallAt<void*>(msg, 0x0, 0x24), 0x0);
    if (type1 >= 0x03000003u && type1 <= 0x03000004u) {
        u32 size1 = detail::readField<u32>(this, 0x234);
        for (u32 idx = 0u; idx < size1; ++idx) {
            void* elem = detail::readPtr(detail::readPtr(this, 0x23c), static_cast<s32>(idx * 4u));
            botw::abi::call<void>(0x020755b0u, this, elem, msg);
            size1 = detail::readField<u32>(this, 0x234);
        }
        u32 size2 = detail::readField<u32>(this, 0x20);
        for (u32 idx = 0u; idx < size2; ++idx) {
            void* elem = detail::readPtr(detail::readPtr(this, 0x28), static_cast<s32>(idx * 4u));
            botw::abi::call<void>(0x020755b0u, this, elem, msg);
            size2 = detail::readField<u32>(this, 0x20);
        }
    }
    return false;
}

BOTW_EXPORT(0x020748b0, &DgnObjDlcGondolaCreateTag::construct);
BOTW_EXPORT(0x02074f30, &DgnObjDlcGondolaCreateTag::init_);
BOTW_EXPORT(0x02074fd0, &DgnObjDlcGondolaCreateTag::enter_);
BOTW_EXPORT(0x020752f0, &DgnObjDlcGondolaCreateTag::calc_);
BOTW_EXPORT(0x0207551c, &DgnObjDlcGondolaCreateTag::loadParams_);
BOTW_EXPORT(0x02075810, &DgnObjDlcGondolaCreateTag::handleMessage_);
BOTW_EXPORT(0x02075cf0, &DgnObjDlcGondolaCreateTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
