// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerDead.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool PlayerDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901fcu, 0x104911a4u, 0x101dee98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dee88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dee78u>>(type);
}

bool PlayerDead::init_(sead::Heap* heap) { return true; }

void PlayerDead::calc_() {
    botw::GuestLocal<sead::SafeString> dead_key(sead::SafeString::fromGuestAddr(0x101df1dcu));
    if (botw::abi::call<u32>(0x037b82e8u, this, dead_key.ptr()) != 0u) {
        botw::GuestLocal<sead::SafeString> empty_key(sead::SafeString::fromGuestAddr(0x101df1d4u));
        void* actor = rawPtr(mActor);
        auto* as_name = botw::abi::call<sead::SafeString*>(
            0x0370e458u, rawPtr(fieldAt<gptr<void>>(actor, 0x394u)), 0u, 0u);
        as_name->callAssureTermination();
        as_name->callAssureTermination();
        empty_key->callAssureTermination();

        const char* cur_str = as_name->cstr();
        const char* target_str = empty_key->cstr();
        bool is_equal = (cur_str == target_str);
        if (!is_equal) {
            const u8 nul = botw::global_at<u8, 0x10263a00u>();
            for (u32 i = 0; i < 0x80001u; ++i) {
                const u8 c1 = static_cast<u8>(cur_str[i]);
                const u8 c2 = static_cast<u8>(target_str[i]);
                if (c1 != c2)
                    break;
                if (c1 == nul) {
                    is_equal = true;
                    break;
                }
            }
        }
        if (is_equal) {
            botw::abi::call<void>(0x02d7a7d4u, rawPtr(mActor));
            botw::abi::call<void>(0x02d6b514u, rawPtr(mActor));
        }
    }
    botw::abi::call<void>(0x037b84ecu, this);
}

void PlayerDead::loadParams_() {
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePower_s, "RumblePower");
}

BOTW_EXPORT(0x02d054e0, &PlayerDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d0559c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d055f0, &PlayerDead::init_);
BOTW_EXPORT(0x02d04760, &PlayerDead::calc_);
BOTW_EXPORT(0x02d048ec, &PlayerDead::loadParams_);

} // namespace uking::ai
