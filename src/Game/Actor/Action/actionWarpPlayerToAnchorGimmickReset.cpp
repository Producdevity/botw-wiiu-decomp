// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToAnchorGimmickReset.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::action {

void WarpPlayerToAnchorGimmickReset::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* warp_mgr = detail::readGlobalPtr(0x10463ee8u);
    if (warp_mgr == nullptr) {
        setFailed();
        return;
    }

    const auto* stage_name = botw::abi::call<const sead::SafeString*>(0x02c4fe8cu);
    void* res_handle = botw::abi::call<void*>(0x033217f4u, stage_name);
    if (res_handle == nullptr || botw::abi::call<s32>(0x037e6128u, res_handle) == 0) {
        setFailed();
        return;
    }

    void* res = botw::abi::call<void*>(0x037e61a8u, res_handle);
    if (detail::readGlobal<u32>(0x10485eecu) == 0u) {
        detail::writeGlobal<u32>(0x10485eecu, 1u);
        detail::writeGlobal<u32>(0x104868ecu, 0x100b944cu);
    }
    if (res == nullptr ||
        detail::vcallAt<u32>(res, 0x00, 0x0c, detail::globalPtr(0x104868ecu)) == 0u) {
        setFailed();
        return;
    }

    const u8* byml_data = detail::readPtr<const u8>(res, 0x04);
    botw::GuestLocal<al::ByamlIter> root_iter;
    botw::abi::call<void>(0x0396bdd8u, root_iter.ptr(), byml_data);
    if (!root_iter->isValid()) {
        setFailed();
        return;
    }

    botw::GuestLocal<al::ByamlIter> list_iter;
    mAnchorName_m.callAssureTermination();
    if (botw::abi::call<s32>(0x0396c2bcu, root_iter.ptr(), list_iter.ptr(), mAnchorName_m.cstr()) ==
        0) {
        setFailed();
        return;
    }

    botw::GuestLocal<sead::Vector3f> pos(sead::Vector3f::zero());
    botw::GuestLocal<sead::Vector3f> rot(sead::Vector3f::zero());
    const s32 count = list_iter->getSize();
    if (count >= 0) {
        if (count == 0) {
            setFailed();
            return;
        }
        bool found = false;
        const u32 rot_fallback_bits = detail::readGlobal<u32>(0x100b945cu);
        for (s32 i = 0; i < count; ++i) {
            botw::GuestLocal<al::ByamlIter> entry_iter;
            if (botw::abi::call<s32>(0x0396c904u, list_iter.ptr(), entry_iter.ptr(), i) == 0) {
                continue;
            }

            botw::GuestLocal<gptr<const char>> entry_name{nullptr};
            bool matched = false;
            if (entry_iter->tryGetStringByKey(reinterpret_cast<const char**>(entry_name.ptr()),
                                              detail::globalPtr<const char>(0x100b9484u))) {
                botw::GuestLocal<sead::SafeString> name_str(detail::ptrOf(*entry_name));
                matched = name_str->isEqual(mAnchorUniqueName_m);
            }
            if (!matched &&
                entry_iter->tryGetStringByKey(reinterpret_cast<const char**>(entry_name.ptr()),
                                              detail::globalPtr<const char>(0x100b9464u))) {
                botw::GuestLocal<sead::SafeString> name_str(detail::ptrOf(*entry_name));
                matched = name_str->isEqual(mAnchorUniqueName_m);
            }
            if (!matched) {
                continue;
            }

            if (botw::abi::call<s32>(0x0396d888u, pos.ptr(), entry_iter.ptr(),
                                     detail::globalPtr(0x100b9478u)) == 0) {
                setFailed();
                return;
            }
            if (botw::abi::call<s32>(0x0396d888u, rot.ptr(), entry_iter.ptr(),
                                     detail::globalPtr(0x100b9470u)) == 0) {
                detail::writeField<u32>(rot.ptr(), 0x0, rot_fallback_bits);
                detail::writeField<u32>(rot.ptr(), 0x4, rot_fallback_bits);
                detail::writeField<u32>(rot.ptr(), 0x8, rot_fallback_bits);
            }
            found = true;
            break;
        }
        if (!found) {
            setFailed();
            return;
        }
    }

    botw::GuestLocal<be<s32>> warp_type(0);
    botw::GuestLocal<be<s32>> warp_mode(1);
    botw::GuestLocal<sead::SafeString> empty_str(detail::globalPtr<const char>(0x100b946cu));
    if (botw::abi::call<s32>(0x02c585b8u, warp_mgr, warp_type.ptr(), warp_mode.ptr(), pos.ptr(),
                             rot.ptr(), &mPlayerScale, empty_str.ptr(), 0u) == 0) {
        setFailed();
        return;
    }

    void* game_data = detail::readGlobalPtr(0x1047c318u);
    detail::writeField<u32>(game_data, 0x188, 1u);
    detail::writeField<u32>(game_data, 0x17c, detail::readField<u32>(pos.ptr(), 0x0));
    detail::writeField<u32>(game_data, 0x180, detail::readField<u32>(pos.ptr(), 0x4));
    detail::writeField<u32>(game_data, 0x184, detail::readField<u32>(pos.ptr(), 0x8));
}

void WarpPlayerToAnchorGimmickReset::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    const f32 timer = detail::readField<f32>(this, 0x34);
    const f32 step = detail::readGlobal<f32>(0x100b9460u);
    if (timer > detail::readGlobal<f32>(0x100b945cu)) {
        if (timer > static_cast<f32>(*detail::ptrOf(mWaitFrameAfterReset_s))) {
            detail::setFinished(this);
        }
        detail::writeField<f32>(this, 0x34, detail::readField<f32>(this, 0x34) + step);
        return;
    }

    if (detail::readField<u8>(this, 0x30) == 0u) {
        void* mgr = detail::readGlobalPtr(0x10463ee8u);
        if (mgr == nullptr) {
            detail::setFailed(this);
            return;
        }
        if (botw::abi::call<u32>(0x02c581dcu, mgr) != 0u) {
            detail::writeField<u8>(this, 0x30, 1u);
        }
        return;
    }

    const void* pause_mgr = detail::readGlobalPtr(0x1047be88u);
    const void* fade_entry = nullptr;
    if (detail::readField<u32>(pause_mgr, 0x45c) > 3u) {
        fade_entry = detail::readPtr(detail::readPtr(pause_mgr, 0x464), 0x0c);
    }
    if (!(detail::readField<f32>(fade_entry, 0x14) < step)) {
        detail::writeField<f32>(this, 0x34, timer + step);
    }
}

bool WarpPlayerToAnchorGimmickReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aebcu, 0x1048aec0u, 0x100b943cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b942cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b941cu>>(type);
}

void WarpPlayerToAnchorGimmickReset::leave_() {}

void WarpPlayerToAnchorGimmickReset::loadParams_() {
    getStaticParam(&mWaitFrameAfterReset_s, "WaitFrameAfterReset");
    getMapUnitParam(&mAnchorName_m, "AnchorName");
    getMapUnitParam(&mAnchorUniqueName_m, "AnchorUniqueName");
}

bool WarpPlayerToAnchorGimmickReset::init_(sead::Heap* heap) {
    constexpr u32 kGetPlayer = 0x02d41c94u;
    constexpr u32 kGetScale = 0x030e85ccu;
    (void)heap;
    actor::ActorAccess player;
    botw::abi::call<void>(kGetPlayer, player.ptr());
    if (player.hasProc())
        mPlayerScale = *botw::abi::call<const sead::Vector3f*>(kGetScale, player.ptr());
    else
        mPlayerScale = {1.0f, 1.0f, 1.0f};
    mIsReset = 0;
    mWaitTime = 0.0f;
    return true;
}

BOTW_EXPORT(0x02451718, &WarpPlayerToAnchorGimmickReset::enter_);
BOTW_EXPORT(0x02451ffc, &WarpPlayerToAnchorGimmickReset::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024515f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02451b1c, &WarpPlayerToAnchorGimmickReset::calc_);
BOTW_EXPORT(0x02451c9c, &WarpPlayerToAnchorGimmickReset::leave_);
BOTW_EXPORT(0x02451ca0, &WarpPlayerToAnchorGimmickReset::loadParams_);
BOTW_EXPORT(0x0245164c, &WarpPlayerToAnchorGimmickReset::init_);

} // namespace uking::action
