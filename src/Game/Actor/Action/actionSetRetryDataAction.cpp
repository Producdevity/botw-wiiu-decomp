// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetRetryDataAction.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetRetryDataAction::oneShot_() {
    void* game_data = detail::readGlobalPtr(0x1046d5b0u);
    void* aoc_mgr = detail::readGlobalPtr(0x10469978u);
    bool has_aoc = false;
    if (game_data != nullptr && aoc_mgr != nullptr) {
        botw::GuestLocal<sead::SafeString> key_str(sead::SafeString::fromGuestAddr(0x1009c504u));
        if (botw::abi::call<s32>(0x02eafed0u, aoc_mgr, key_str.ptr(), 1u) != 0)
            has_aoc = true;
    }

    if (has_aoc) {
        botw::GuestLocal<be<s32>> max_retry(0);
        const char* flag_name_cstr = botw::abi::call<const char*>(0x02e1eb60u);
        botw::GuestLocal<sead::SafeString> flag_name(flag_name_cstr);
        void* int_mgr = detail::readPtr(detail::readPtr(game_data, 0x70c), 0);
        if (botw::abi::call<s32>(0x0321072cu, int_mgr, max_retry.ptr(), flag_name.ptr()) != 0) {
            const s32 cur_val = botw::abi::call<s32>(0x02e17774u, 0);
            if (cur_val < static_cast<s32>(*max_retry)) {
                botw::abi::call<void>(0x02e17784u, cur_val + 1, 0);
                botw::abi::call<void>(0x02e19684u, 1, 0);
            }
        }
    }

    void* save_mgr = detail::readGlobalPtr(0x10467c80u);
    if (save_mgr == nullptr || botw::abi::call<s32>(0x02e3fb44u, save_mgr) != 0)
        return true;
    return false;
}

bool SetRetryDataAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a55cu, 0x1048a560u, 0x1009c4f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c4d4u>>(type);
}

BOTW_EXPORT(0x023a95b0, &constructAction<SetRetryDataAction, 0x1009c528u>);
BOTW_EXPORT(0x023a9614, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a9668, &SetRetryDataAction::oneShot_);
BOTW_EXPORT(0x023a9a5c, &SetRetryDataAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
