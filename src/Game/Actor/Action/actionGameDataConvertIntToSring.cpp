// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataConvertIntToSring.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const gptr<T>& ptr) noexcept { return static_cast<T*>(ptr); }
#endif

} // namespace

bool GameDataConvertIntToSring::oneShot_() {
    void* game_data = detail::readGlobalPtr(0x1046d5b0u);
    if (!game_data)
        return false;

    botw::GuestLocal<be<s32>> int_val(0);
    botw::abi::call<void>(0x0320fadcu, detail::readPtr(detail::readPtr(game_data, 0x710), 0),
                          int_val.ptr(), &mGameDataIntInput_d,
                          static_cast<u32>(detail::readField<u8>(game_data, 0x714)), 1u);

    botw::GuestLocal<sead::FixedSafeString<64>> formatted(sead::SafeString::NoInitTag{});
    formatted->mStringTop = formatted->mBuffer;
    formatted->mBufferSize = 0x40;
    detail::writeField<u32>(formatted.ptr(), 0x04, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, formatted.ptr());
    detail::writeField<u8>(const_cast<char*>(rawPtr(formatted->mStringTop)), 0,
                           detail::readGlobal<u8>(0x10263a00u));
    detail::writeField<u32>(formatted.ptr(), 0x04, 0x1005dcecu);
    botw::abi::call<void>(0x030b0e10u, formatted.ptr(), botw::global_ptr_at<u8, 0x1005dd24u>(),
                          static_cast<s32>(*int_val));
    formatted->callAssureTermination();
    botw::abi::call<void>(0x032041ecu, game_data, rawPtr(formatted->mStringTop),
                          &mGameDataStringOutput_d);
    return true;
}

void GameDataConvertIntToSring::loadParams_() {
    getDynamicParam(&mGameDataIntInput_d, "GameDataIntInput");
    getDynamicParam(&mGameDataStringOutput_d, "GameDataStringOutput");
}

bool GameDataConvertIntToSring::init_(sead::Heap* heap) { return true; }

bool GameDataConvertIntToSring::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f04u, 0x10488f08u, 0x1005dcacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005dc9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005dc8cu>>(type);
}

BOTW_EXPORT(0x02235a3c, &GameDataConvertIntToSring::loadParams_);

BOTW_EXPORT(0x022358e8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0223593c, &GameDataConvertIntToSring::oneShot_);
BOTW_EXPORT(0x02235a34, &GameDataConvertIntToSring::init_);
BOTW_EXPORT(0x02236144, &GameDataConvertIntToSring::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
