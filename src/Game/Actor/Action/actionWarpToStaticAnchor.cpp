// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToStaticAnchor.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::action {

bool WarpToStaticAnchor::oneShot_() {
    const auto* stage_name = botw::abi::call<const sead::SafeString*>(0x02c4fe8cu);
    void* res_handle = botw::abi::call<void*>(0x033217f4u, stage_name);
    if (res_handle == nullptr || botw::abi::call<s32>(0x037e6128u, res_handle) == 0)
        return false;

    void* res = botw::abi::call<void*>(0x037e61a8u, res_handle);
    if (static_cast<u32>(botw::global_at<be<u32>, 0x10485eecu>()) == 0u) {
        botw::global_at<be<u32>, 0x10485eecu>() = 1u;
        botw::global_at<be<u32>, 0x104868ecu>() = 0x100ba758u;
    }
    if (res == nullptr ||
        detail::vcallAt<u32>(res, 0x00, 0x0c, botw::global_ptr_at<u8, 0x104868ecu>()) == 0u) {
        return false;
    }

    const u8* byml_data = detail::readPtr<const u8>(res, 0x04);
    botw::GuestLocal<al::ByamlIter> root_iter;
    botw::abi::call<void>(0x0396bdd8u, root_iter.ptr(), byml_data);
    if (!root_iter->isValid())
        return false;

    botw::GuestLocal<al::ByamlIter> list_iter;
    botw::abi::call<void>(0x0396bd98u, list_iter.ptr());
    mAnchorName_d.callAssureTermination();
    if (botw::abi::call<s32>(0x0396c2bcu, root_iter.ptr(), list_iter.ptr(), mAnchorName_d.cstr()) ==
        0) {
        return false;
    }

    const s32 count = list_iter->getSize();
    if (count <= 0)
        return false;

    const u32 rot_fallback_bits = detail::readGlobal<u32>(0x100ba768u);
    const f32 deg_to_rad = detail::readGlobal<f32>(0x100ba76cu);

    for (s32 i = 0; i < count; ++i) {
        botw::GuestLocal<al::ByamlIter> entry_iter;
        botw::abi::call<void>(0x0396bd98u, entry_iter.ptr());
        if (botw::abi::call<s32>(0x0396c904u, list_iter.ptr(), entry_iter.ptr(), i) == 0)
            continue;

        botw::GuestLocal<gptr<const char>> entry_name{nullptr};
        bool matched = false;
        if (entry_iter->tryGetStringByKey(reinterpret_cast<const char**>(entry_name.ptr()),
                                          detail::globalPtr<const char>(0x100ba78cu))) {
            botw::GuestLocal<sead::SafeString> name_str(detail::ptrOf(*entry_name));
            matched = name_str->isEqual(mUniqueName_d);
        }
        if (!matched &&
            entry_iter->tryGetStringByKey(reinterpret_cast<const char**>(entry_name.ptr()),
                                          detail::globalPtr<const char>(0x100ba770u))) {
            botw::GuestLocal<sead::SafeString> name_str(detail::ptrOf(*entry_name));
            matched = name_str->isEqual(mUniqueName_d);
        }
        if (!matched)
            continue;

        botw::GuestLocal<sead::Vector3f> pos;
        if (botw::abi::call<s32>(0x0396d888u, pos.ptr(), entry_iter.ptr(),
                                 detail::globalPtr(0x100ba780u)) == 0) {
            break;
        }

        botw::GuestLocal<sead::Vector3f> rot;
        if (botw::abi::call<s32>(0x0396d888u, rot.ptr(), entry_iter.ptr(),
                                 detail::globalPtr(0x100ba778u)) != 0) {
            rot->x = static_cast<f32>(rot->x) * deg_to_rad;
            rot->y = static_cast<f32>(rot->y) * deg_to_rad;
            rot->z = static_cast<f32>(rot->z) * deg_to_rad;
        } else {
            detail::writeField<u32>(rot.ptr(), 0x0, rot_fallback_bits);
            detail::writeField<u32>(rot.ptr(), 0x4, rot_fallback_bits);
            detail::writeField<u32>(rot.ptr(), 0x8, rot_fallback_bits);
        }

        botw::GuestLocal<std::array<be<u32>, 12>> mtx{};
        botw::abi::call<void>(0x02000afcu, mtx.ptr(), rot.ptr(), pos.ptr());
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x2ac, mtx.ptr(), 0u, 1u);
        return true;
    }

    return false;
}

void WarpToStaticAnchor::loadParams_() {
    getDynamicParam(&mAnchorName_d, "AnchorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool WarpToStaticAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af1cu, 0x1048af20u, 0x100ba748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba728u>>(type);
}

BOTW_EXPORT(0x02459d90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02459de4, &WarpToStaticAnchor::oneShot_);
BOTW_EXPORT(0x0245a1f0, &WarpToStaticAnchor::loadParams_);
BOTW_EXPORT(0x0245a728, &WarpToStaticAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
