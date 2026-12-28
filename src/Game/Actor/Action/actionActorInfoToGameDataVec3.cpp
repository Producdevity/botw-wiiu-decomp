// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionActorInfoToGameDataVec3.h"

#include <array>

#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

namespace {

void readActorVec3Param(const void* actor, const sead::SafeString& param_name,
                        std::array<be<u32>, 3>& out_vec) {
    botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x10014d04u));
    if (ui_detail::findSubstring(param_name, *pos_key) >= 0) {
        out_vec[0] = detail::readField<u32>(actor, 0x204);
        out_vec[1] = detail::readField<u32>(actor, 0x214);
        out_vec[2] = detail::readField<u32>(actor, 0x224);
        return;
    }

    botw::GuestLocal<sead::SafeString> vel_key(sead::SafeString::fromGuestAddr(0x10014d08u));
    if (ui_detail::findSubstring(param_name, *vel_key) >= 0) {
        out_vec[0] = detail::readField<u32>(actor, 0x25c);
        out_vec[1] = detail::readField<u32>(actor, 0x260);
        out_vec[2] = detail::readField<u32>(actor, 0x264);
    }
}

} // namespace

ActorInfoToGameDataVec3* ActorInfoToGameDataVec3::construct(ActorInfoToGameDataVec3* self,
                                                            const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<ActorInfoToGameDataVec3*>(
            0x0308e578u, static_cast<u32>(sizeof(ActorInfoToGameDataVec3)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10014d60u);
    for (s32 off = 0x10; off <= 0x28; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
#if !BOTW_GUEST_LAYOUT
    self->mActorName_d.mStringTop = "";
    self->mUniqueName_d.mStringTop = "";
    self->mGameDataVec3fToName_d.mStringTop = "";
    self->mParameterName_d.mStringTop = "";
#endif
    return self;
}

bool ActorInfoToGameDataVec3::oneShot_() {
    void* gdt = detail::readGlobalPtr(ui_detail::kGameDataManagerPtrAddr);
    if (!gdt) {
        setFailed();
        mFlags.set(Flag_Changeable);
        return false;
    }

    void* actor_mgr = detail::readGlobalPtr(0x1047c244u);
    const u32 iter = botw::abi::call<u32>(0x0378f1dcu, actor_mgr);
    botw::GuestLocal<be<s32>> filter(13);
    void* actor = botw::abi::call<void*>(0x0378f55cu, actor_mgr, iter, nullptr, filter.ptr());

    while (actor) {
        void* checked = ui_detail::ensureActorRttiAndCheck(
            actor, ui_detail::kActorRttiGuardAddr, ui_detail::kActorRttiSlotAddr, 0x10014cf4u);
        if (checked) {
            auto* actor_name = detail::fieldPtr<sead::SafeString>(checked, 0x04);
            if (ui_detail::safeStringEqual(mActorName_d, *actor_name)) {
                botw::GuestLocal<std::array<be<u32>, 3>> value;
                (*value)[0] = detail::readGlobal<u32>(0x10549dd0u);
                (*value)[1] = detail::readGlobal<u32>(0x10549dd4u);
                (*value)[2] = detail::readGlobal<u32>(0x10549dd8u);

                bool any_unique = static_cast<u8>(*mUniqueName_d.cstr()) ==
                                  static_cast<u8>(ui_detail::nullChar());
                if (!any_unique) {
                    botw::GuestLocal<sead::SafeString> none_key(
                        sead::SafeString::fromGuestAddr(0x10014d0cu));
                    any_unique = ui_detail::safeStringEqual(mUniqueName_d, *none_key);
                }

                bool matched = any_unique;
                if (!matched) {
                    const char* unique_name = botw::abi::call<const char*>(0x0379a190u, checked);
                    if (!unique_name) {
                        matched = true;
                    } else {
                        botw::GuestLocal<sead::SafeString> actor_unique(
                            botw::abi::call<const char*>(0x0379a190u, checked));
                        matched = ui_detail::safeStringEqual(mUniqueName_d, *actor_unique);
                    }
                }

                if (matched) {
                    readActorVec3Param(checked, mParameterName_d, *value);
                    botw::abi::call<void>(0x032043b4u, gdt, value.ptr(), &mGameDataVec3fToName_d);
                }
            }
        }
        *filter = 13;
        actor = botw::abi::call<void*>(0x0378f55cu, actor_mgr, iter, actor, filter.ptr());
    }

    botw::abi::call<void>(0x0378f778u, actor_mgr);
    return true;
}

void ActorInfoToGameDataVec3::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mGameDataVec3fToName_d, "GameDataVec3fToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

bool ActorInfoToGameDataVec3::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487274u, 0x10487278u, 0x10014ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10014cd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10014cc4u>>(type);
}

BOTW_EXPORT(0x020b2640, &ActorInfoToGameDataVec3::construct);
BOTW_EXPORT(0x020b275c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b27b0, &ActorInfoToGameDataVec3::oneShot_);
BOTW_EXPORT(0x020b3658, &ActorInfoToGameDataVec3::loadParams_);
BOTW_EXPORT(0x020b3e10, &ActorInfoToGameDataVec3::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
