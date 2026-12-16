// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseManeCollarSyncAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct ManeASSub98View {
    BOTW_PAD(0x00, 0x18);
    be<s32> mVal18{};
};
BOTW_CHECK_OFFSET(ManeASSub98View, mVal18, 0x18);

struct ManeASListView {
    BOTW_PAD(0x00, 0x94);
    be<s32> mCount94{};
    gptr<ManeASSub98View> mSub98{};
};
BOTW_CHECK_OFFSET(ManeASListView, mCount94, 0x94);
BOTW_CHECK_OFFSET(ManeASListView, mSub98, 0x98);

struct ManeParamEntryView {
    BOTW_PAD(0x00, 0x60);
    be<u32> mVal60{};
};
BOTW_CHECK_OFFSET(ManeParamEntryView, mVal60, 0x60);

struct ManeParamTableView {
    BOTW_PAD(0x000, 0x240);
    be<u32> mCount{};
    gptr<gptr<ManeParamEntryView>> mEntries{};
};
BOTW_CHECK_OFFSET(ManeParamTableView, mCount, 0x240);
BOTW_CHECK_OFFSET(ManeParamTableView, mEntries, 0x244);

struct ManeParamOwnerView {
    BOTW_PAD(0x00, 0x78);
    gptr<ManeParamTableView> mTable{};
};
BOTW_CHECK_OFFSET(ManeParamOwnerView, mTable, 0x78);

struct ManeSelfActorView {
    BOTW_PAD(0x000, 0x394);
    gptr<ManeASListView> mASList{};
    BOTW_PAD(0x398, 0x08);
    gptr<void> mModel3a0{};
    BOTW_PAD(0x3a4, 0x198);
    u8 mSub53c[0x04]{};
};
BOTW_CHECK_OFFSET(ManeSelfActorView, mASList, 0x394);
BOTW_CHECK_OFFSET(ManeSelfActorView, mModel3a0, 0x3a0);
BOTW_CHECK_OFFSET(ManeSelfActorView, mSub53c, 0x53c);

struct ManeHorseActorView {
    BOTW_PAD(0x000, 0x394);
    gptr<ManeASListView> mASList{};
    BOTW_PAD(0x398, 0x04);
    gptr<ManeParamOwnerView> mParamOwner{};
};
BOTW_CHECK_OFFSET(ManeHorseActorView, mASList, 0x394);
BOTW_CHECK_OFFSET(ManeHorseActorView, mParamOwner, 0x39c);

struct ManeHorseCtrlView {
    BOTW_PAD(0x000, 0x100);
    u8 mSub100[0x04]{};
};
BOTW_CHECK_OFFSET(ManeHorseCtrlView, mSub100, 0x100);

} // namespace

void HorseManeCollarSyncAction::calc_() {
    if (static_cast<s32>(mSyncSlot) >= 0) {
        auto* self_actor =
            dynamicCastActor<ManeSelfActorView, 0x104868a0u, 0x1048689cu, 0x102a7ec4u>(
                detail::ptrOf(mActor));
        if (self_actor) {
            auto* horse_raw =
                botw::abi::call<ksys::act::Actor*>(0x0378de50u, self_actor->mSub53c, 0, 0);
            auto* horse =
                dynamicCastActor<ManeHorseActorView, 0x10485cd8u, 0x10485cdcu, 0x102a7eb4u>(
                    horse_raw);
            if (horse) {
                botw::abi::call<void>(0x0370e494u, detail::ptrOf(self_actor->mASList),
                                      detail::ptrOf(horse->mASList), 0, 0, 0,
                                      static_cast<s32>(mSyncSlot));
            }
        }
    }

    const auto* actor = reinterpret_cast<const ManeSelfActorView*>(detail::ptrOf(mActor));
    auto* model = detail::ptrOf(actor->mModel3a0);
    if (!model || botw::abi::call<s32>(0x032c8e3cu, this) == 0 ||
        botw::abi::call<s32>(0x034c42bcu, model) == 0) {
        botw::abi::call<void>(0x0370d910u, detail::ptrOf(actor->mASList), 0, 1, 1);
        return;
    }

    const auto* cur =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, detail::ptrOf(actor->mASList), 0, 0);
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    detail::vcallAt<void>(cur, 0x04, 0x1c);

    botw::GuestLocal<sead::SafeString> target_name(detail::globalPtr<const char>(0x102a7ed8u));
    detail::vcallAt<void>(target_name.ptr(), 0x04, 0x1c);

    const char* s1 = cur->cstr();
    const char* s2 = target_name->cstr();
    if (s1 == s2)
        return;
    const u8 term = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = static_cast<u8>(s1[i]);
        const u8 c2 = static_cast<u8>(s2[i]);
        if (c1 != c2)
            break;
        if (c1 == term)
            return;
    }

    botw::GuestLocal<sead::SafeString> play_name(detail::globalPtr<const char>(0x102a7ed8u));
    const f32 kNeg1 = detail::readGlobal<f32>(0x102a7ed4u);
    botw::abi::call<void>(0x0370dcf8u, detail::ptrOf(actor->mASList), play_name.ptr(), 0, 1, 1,
                          kNeg1, kNeg1);
}

bool HorseManeCollarSyncAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdd0u, 0x10492ce0u, 0x102a7ea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a7e94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7e84u>>(type);
}

BOTW_EXPORT(0x032c8ad4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032c8f74, &HorseManeCollarSyncAction::calc_);
BOTW_EXPORT(0x032c9324, &HorseManeCollarSyncAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
