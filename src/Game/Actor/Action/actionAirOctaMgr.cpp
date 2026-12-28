// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaMgr.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void copyVec3Global(void* base, s32 offset, u32 global_addr) {
    detail::writeField<u32>(base, offset + 0x0, detail::readGlobal<u32>(global_addr + 0x0u));
    detail::writeField<u32>(base, offset + 0x4, detail::readGlobal<u32>(global_addr + 0x4u));
    detail::writeField<u32>(base, offset + 0x8, detail::readGlobal<u32>(global_addr + 0x8u));
}

void initProcLinkHold(void* base, s32 offset) {
    void* obj = detail::addOffset(base, offset);
    botw::abi::call<void>(0x0378dca0u, obj);
    detail::writeField<u32>(obj, 0x0c, 0xffffffffu);
    detail::writeField<u32>(obj, 0x10, 0xffffffffu);
    detail::writeField<u32>(obj, 0x14, 0u);
    detail::writeField<u32>(obj, 0x18, 0u);
    detail::writeField<u8>(obj, 0x1c, 0u);
    detail::writeGuestPtr(obj, 0x20, 0x1001583cu);
}

void initPosLink(void* base, s32 offset) {
    void* obj = detail::addOffset(base, offset);
    botw::abi::call<void>(0x0378dca0u, obj);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(obj, 0x0c));
    detail::writeField<u32>(obj, 0x18, 0x7fffffffu);
    detail::writeField<u32>(obj, 0x1c, 0u);
    copyVec3Global(obj, 0x20, 0x10549dd0u);
    detail::writeField<u8>(obj, 0x2c, 0u);
    detail::writeField<u32>(obj, 0x30, 0u);
}

void initFixedObjArray4(void* base, s32 offset) {
    void* arr = detail::addOffset(base, offset);
    for (s32 off = 0; off < 0x14; off += 4) {
        detail::writeField<u32>(arr, off, 0u);
    }
    const u32 nodes_addr = detail::guestAddrOf(detail::addOffset(arr, 0x14));
    detail::writeField<u32>(arr, 0x0c, nodes_addr);
    for (u32 i = 0; i < 3u; ++i) {
        const s32 cur_off = 0x14 + static_cast<s32>(i * 0xcu);
        detail::writeField<u32>(arr, cur_off, nodes_addr + (i + 1u) * 0xcu);
    }
    detail::writeField<u32>(arr, 0x38, 0u);
    detail::writeField<u32>(arr, 0x10, nodes_addr);
    botw::abi::call<void>(0x0308ea24u, arr, 4u, detail::addOffset(arr, 0x44));
}

void initFixedArrayBuf(void* base, s32 offset, u32 count, u32 elem_size, u32 ctor_addr) {
    void* arr = detail::addOffset(base, offset);
    for (s32 off = 0; off < 0x10; off += 4) {
        detail::writeField<u32>(arr, off, 0u);
    }
    void* buf = detail::addOffset(arr, 0x10);
    botw::abi::call<void>(0x0200c00cu, buf, count, elem_size, ctor_addr);
    detail::writeField<u32>(arr, 0x0, detail::guestAddrOf(buf));
    detail::writeField<u32>(arr, 0x4, count);
    detail::writeField<u32>(arr, 0x8, 0u);
    detail::writeField<u32>(arr, 0xc, 0u);
}

struct AirOctaActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(AirOctaActorRef, 0x0c);

} // namespace

AirOctaMgr* AirOctaMgr::construct(AirOctaMgr* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AirOctaMgr*>(detail::allocObject(0x29cu));
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001597cu);

    for (s32 off = 0x10; off < 0x28; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }
    copyVec3Global(self, 0x28, 0x10549dd0u);
    detail::writeField<u32>(self, 0x34, 0u);
    detail::writeField<u32>(self, 0x38, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x3c));

    initProcLinkHold(self, 0x48);
    detail::writeGuestPtr(self, 0x68, 0x101acf10u);
    initPosLink(self, 0x6c);

    detail::writeField<u32>(self, 0xa0, detail::readGlobal<u32>(0x100158ecu));
    detail::writeField<u8>(self, 0xa4, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0xa8));

    const u32 f_zero = detail::readGlobal<u32>(0x100158f0u);
    detail::writeField<u32>(self, 0xb4, 0u);
    detail::writeField<u32>(self, 0xb8, 0u);
    detail::writeField<u32>(self, 0xbc, f_zero);
    copyVec3Global(self, 0xc0, 0x10549dd0u);
    detail::writeField<u32>(self, 0xcc, f_zero);
    detail::writeField<u32>(self, 0xd0, f_zero);
    detail::writeField<u32>(self, 0xd4, f_zero);
    copyVec3Global(self, 0xd8, 0x10549dd0u);
    initFixedObjArray4(self, 0xe4);
    detail::writeField<u8>(self, 0x138, 0u);
    detail::writeField<u8>(self, 0x139, 0u);
    detail::writeField<u8>(self, 0x13a, 0u);

    initFixedArrayBuf(self, 0x13c, 8u, 0x20u, 0x020ba2bcu);
    initFixedArrayBuf(self, 0x24c, 2u, 0xcu, 0x020ba320u);

    detail::writeField<u32>(self, 0x274, f_zero);
    detail::writeField<u32>(self, 0x278, 2u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    void* slot = detail::addOffset(self, 0x27c);
    detail::writeField<u32>(slot, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(slot, 0x4, 0x080000ccu);
    detail::writeField<u8>(slot, 0x8, 0u);
    detail::writeGuestPtr(slot, 0xc, 0x100158d4u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(slot, 0x10));
    detail::writeField<u32>(slot, 0x1c, 0u);
    detail::writeField<u32>(slot, 0x1c, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(slot, 0x10), detail::globalPtr(actor_addr),
                          0u);
    botw::abi::call<void>(0x02022594u);
    detail::writeField<u32>(slot, 0x1c, 0u);
    return self;
}

bool AirOctaMgr::init_(sead::Heap* heap) {
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u16>(actor, 0x4a6,
                            static_cast<u16>(detail::readField<u16>(actor, 0x4a6) | 2u));
    void* links = botw::abi::call<void*>(0x020b7c44u, this, detail::ptrOf(mActor));
    if (links != nullptr) {
        const s32 count = detail::readField<s32>(links, 8);
        if (count > 0) {
            void* cur_heap = heap;
            if (cur_heap == nullptr) {
                cur_heap = botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
            }
            void* buf =
                detail::vcallAt<void*>(cur_heap, 0x0c, 0x34, static_cast<u32>(count) << 4, 4u);
            if (buf != nullptr) {
                for (s32 i = 0; i < count; ++i) {
                    void* elem = detail::fieldPtr(buf, i * 16);
                    if (elem != nullptr) {
                        botw::abi::call<void>(0x0378dca0u, elem);
                        detail::writeField<u8>(elem, 12, 0u);
                    }
                }
                detail::writePtr(this, 0x38, buf);
                detail::writeField<s32>(this, 0x34, count);
            }
        }
    }
    return true;
}

bool AirOctaMgr::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872e8u, 0x104872ecu, 0x10015874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001580cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100157fcu>>(type);
}

void AirOctaMgr::leave_() {}

void AirOctaMgr::loadParams_() {
    getStaticParam(&mLeaveDistance_s, "LeaveDistance");
    getStaticParam(&mLeaveDownY_s, "LeaveDownY");
    getStaticParam(&monGraundEscapeDist_s, "onGraundEscapeDist");
    getStaticParam(&mPlayerLostTime_s, "PlayerLostTime");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mReactHorn_m, "ReactHorn");
}

void AirOctaMgr::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x278);
    detail::writeField<u32>(this, 0x278, static_cast<u32>((val_1 & 0xffffff7fu)));
    u32 res_2 = botw::abi::call<u32>(0x020b89e8u, this);
    if (res_2 == 0) {
        return;
    }
    botw::abi::call<void>(0x020b9610u, this);
    botw::abi::call<void>(0x020b9920u, this);
    botw::abi::call<void>(0x020b9a68u, this);
}

bool AirOctaMgr::handleMessage_(const ksys::Message& message) {
    const auto* type_ptr = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    const u32 msg_type = static_cast<u32>(*type_ptr);

    if (msg_type == 0x08000006u) {
        if (detail::readBool(*detail::ptrOf(mReactHorn_m)) &&
            botw::abi::call<u32>(0x02b33a1cu, detail::fieldPtr(this, 0x48), &message) != 0u &&
            ((detail::readField<u8>(this, 0x98) >> 2u) & 1u) != 0u) {
            detail::writeField<u32>(this, 0x278, detail::readField<u32>(this, 0x278) | 1u);
        }
        return true;
    }

    if (msg_type != 0x080000c8u)
        return false;

    const auto* payload = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x2c);
    if (payload == nullptr)
        return true;

    const u32 kind = static_cast<u32>(*payload);
    if (kind == 0u)
        return true;

    if (kind == 1u) {
        s32 remaining = detail::readField<s32>(this, 0xb4) - 1;
        if (remaining < 0)
            remaining = 0;
        detail::writeField<s32>(this, 0xb4, remaining);

        s32 count = detail::readField<s32>(this, 0x34);
        for (s32 idx = 0; idx < count; count = detail::readField<s32>(this, 0x34), ++idx) {
            botw::GuestLocal<AirOctaActorRef> ref{};
            u8* slot = detail::readPtr<u8>(this, 0x38);
            if (static_cast<u32>(idx) < static_cast<u32>(count))
                slot += idx * 0x10;

            if (detail::readField<s32>(slot, 0x04) == -1) {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
                botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                continue;
            }

            void* pool = detail::readPtr(slot, 0x00);
            void* lock = botw::abi::call<void*>(0x0378d87cu, pool);
            void* obj =
                botw::abi::call<void*>(0x0378d8dcu, pool, detail::readField<s32>(slot, 0x04),
                                       detail::readField<u8>(slot, 0x08));
            u32 ok = 0u;
            if (obj != nullptr) {
                const auto* rtti =
                    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1001582cu>::get();
                if (detail::vcallAt<u32>(obj, 0xe8, 0x0c, rtti) == 0u)
                    obj = nullptr;
                ok = botw::abi::call<u32>(0x031f9dc0u, ref.ptr(), obj);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);

            if (ok != 0u) {
                const auto* ref_id = botw::abi::call<const be<u32>*>(0x030e0414u, ref.ptr());
                const auto* sender_id = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x14);
                if (static_cast<u32>(ref_id[0]) == static_cast<u32>(sender_id[0]) &&
                    static_cast<u32>(ref_id[1]) == static_cast<u32>(sender_id[1])) {
                    u8* match_slot = detail::readPtr<u8>(this, 0x38);
                    if (static_cast<u32>(idx) < detail::readField<u32>(this, 0x34))
                        match_slot += idx * 0x10;
                    detail::writeField<u8>(match_slot, 0x0c, 1u);
                    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);

                    const u32 msg_buf = botw::abi::call<u32>(0x020b7d6cu, this);
                    detail::writeGuest<u32>(msg_buf, 11u);
                    detail::writeGuest<u32>(msg_buf + 8u, 1u);
                    detail::writeGuest<u32>(msg_buf + 12u, detail::readField<u32>(this, 0xb4));
                    botw::abi::call<void>(0x020b7e0cu, this, detail::globalPtr(msg_buf));
                    return true;
                }
            }
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }

        const u32 msg_buf = botw::abi::call<u32>(0x020b7d6cu, this);
        detail::writeGuest<u32>(msg_buf, 11u);
        detail::writeGuest<u32>(msg_buf + 8u, 1u);
        detail::writeGuest<u32>(msg_buf + 12u, detail::readField<u32>(this, 0xb4));
        botw::abi::call<void>(0x020b7e0cu, this, detail::globalPtr(msg_buf));
        return true;
    }

    if (kind < 3u) {
        const u32 msg_buf = botw::abi::call<u32>(0x020b7d6cu, this);
        detail::writeGuest<u32>(msg_buf, 3u);
        botw::abi::call<void>(0x020b7e0cu, this, detail::globalPtr(msg_buf));
        return true;
    }

    if (kind == 3u) {
        const u32 msg_buf = botw::abi::call<u32>(0x020b7d6cu, this);
        detail::writeGuest<u32>(msg_buf, 4u);
        botw::abi::call<void>(0x020b7e0cu, this, detail::globalPtr(msg_buf));

        if (botw::abi::call<u32>(0x020b9700u, this) != 0u &&
            ((detail::readField<u32>(this, 0x278) >> 7u) & 1u) != 1u) {
            const u32 msg2_buf = botw::abi::call<u32>(0x020b9674u, this);
            detail::writeGuest<u32>(msg2_buf, 1u);
            detail::writeGuest<u8>(msg2_buf + 8u, 0u);
            detail::writeGuest<u32>(msg2_buf + 4u, 4u);
            botw::abi::call<void>(0x020b97bcu, this, detail::globalPtr(msg2_buf));
            detail::writeField<u32>(this, 0x278, detail::readField<u32>(this, 0x278) | 0x80u);
        }
    }
    return true;
}

BOTW_EXPORT(0x020b7594, &AirOctaMgr::construct);
BOTW_EXPORT(0x020b7c68, &AirOctaMgr::init_);
BOTW_EXPORT(0x020b9c84, &AirOctaMgr::calc_);
BOTW_EXPORT(0x020b9dd4, &AirOctaMgr::handleMessage_);
BOTW_EXPORT(0x020ba380, &AirOctaMgr::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020b9cdc, &AirOctaMgr::leave_);
BOTW_EXPORT(0x020b9ce0, &AirOctaMgr::loadParams_);

} // namespace uking::action
