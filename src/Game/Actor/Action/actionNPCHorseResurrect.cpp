// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseResurrect.h"
#include "Game/Actor/gameDataHelpers.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct HorseLink {
    gptr<void> mHandle;
    be<u32> mId;
};

struct HorseMgrView {
    BOTW_PAD(0x00, 0x74);
    HorseLink mHorseLink;
    BOTW_PAD(0x7c, 0x04);
    gptr<gptr<HorseLink>> mOwnedHorse;

    bool isOwnedHorseLoaded() const {
        auto* owned_horse = detail::ptrOf(mOwnedHorse);
        if (owned_horse == nullptr)
            return false;
        const auto* link = detail::ptrOf(*owned_horse);
        return link != nullptr &&
               detail::ptrOf(mHorseLink.mHandle) == detail::ptrOf(link->mHandle) &&
               mHorseLink.mId == link->mId;
    }
};
BOTW_CHECK_OFFSET(HorseMgrView, mHorseLink, 0x74);
BOTW_CHECK_OFFSET(HorseMgrView, mOwnedHorse, 0x80);

} // namespace

bool NPCHorseResurrect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d28u, 0x10489d2cu, 0x10083b9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083b8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083b7cu>>(type);
}

bool NPCHorseResurrect::oneShot_() {
    constexpr u32 kHorseMgr = 0x1046d780u;
    constexpr u32 kSelectedIndex = 0x10083bacu;
    constexpr u32 kGetInt = 0x0320fadcu;
    constexpr u32 kSetInt = 0x0320400cu;
    constexpr u32 kResurrectMessage = 0x0380001cu;
    auto* horse_mgr = detail::readGlobalPtr<HorseMgrView>(kHorseMgr);
    auto* game_data = actor::getGameDataMgr();
    if (horse_mgr == nullptr || game_data == nullptr)
        return true;

    botw::GuestLocal<be<s32>> index(-1);
    botw::GuestLocal<sead::SafeString> index_name(sead::SafeString::fromGuestAddr(kSelectedIndex));
    if (!actor::getGameData<kGetInt>(*game_data, index.ptr(), *index_name) || *index < 0)
        return true;

    const auto new_index = botw::abi::call<s32>(0x03316264u, horse_mgr, static_cast<s32>(*index));
    if (new_index >= 0) {
        if (horse_mgr->isOwnedHorseLoaded()) {
            botw::GuestLocal<be<u32>> message(kResurrectMessage);
            botw::abi::call<void>(0x030e9a28u, this, &horse_mgr->mHorseLink, message.ptr(),
                                  nullptr);
        }
        botw::abi::call<void>(kSetInt, game_data, new_index, index_name.ptr());
    } else {
        botw::abi::call<void>(kSetInt, game_data, -1, index_name.ptr());
    }
    return true;
}

BOTW_EXPORT(0x02317560, &constructAction<NPCHorseResurrect, 0x10083bc8u>);
BOTW_EXPORT(0x023175c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02317854, &NPCHorseResurrect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02317618, &NPCHorseResurrect::oneShot_);

} // namespace uking::action
