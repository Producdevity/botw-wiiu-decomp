// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaMgr.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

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

BOTW_EXPORT(0x020b7c68, &AirOctaMgr::init_);
BOTW_EXPORT(0x020b9c84, &AirOctaMgr::calc_);
BOTW_EXPORT(0x020ba380, &AirOctaMgr::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020b9cdc, &AirOctaMgr::leave_);
BOTW_EXPORT(0x020b9ce0, &AirOctaMgr::loadParams_);

} // namespace uking::action
