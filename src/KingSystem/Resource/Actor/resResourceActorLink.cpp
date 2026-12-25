// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceActorLink.h"

namespace ksys::res {

namespace {

static constexpr ParamIOResourceVtables kActorLinkVtables = {
    0x1030b82cu, 0x1030b61cu, 0x1030b62cu, 0x1030b65cu,
    0x1030ba74u, 0x1030bb14u, 0x1030bb34u, 0x1030bb24u,
};

[[maybe_unused]] void destroyActorLinkSafeString(sead::SafeString* self, u32 flags) {
    if (self && (flags & 1u) != 0u)
        botw::abi::tail_call<void>(agl::utl::kOperatorDelete, self);
}

[[maybe_unused]] sead::SafeString* constructActorLinkSafeString(sead::SafeString* self,
                                                                const char* str) {
    if (!self) {
        self = botw::abi::call<sead::SafeString*>(agl::utl::kOperatorNew,
                                                  static_cast<u32>(sizeof(sead::SafeString)));
        if (!self)
            return nullptr;
    }
    self->mStringTop = str;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
    return self;
}

[[maybe_unused]] void initActorLinkF32Param(agl::utl::Parameter<f32>* self, const be<f32>* value,
                                            const sead::SafeString* name,
                                            const sead::SafeString* label,
                                            agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue = static_cast<f32>(static_cast<f64>(static_cast<f32>(*value)));
}

[[maybe_unused]] void initActorLinkStrParam(agl::utl::Parameter<sead::SafeString>* self,
                                            const sead::SafeString* value,
                                            const sead::SafeString* name,
                                            const sead::SafeString* label,
                                            agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue.mStringTop = value->mStringTop;
}

} // namespace

ActorLink::ActorLink()
    : ParamIOResource("xml", 0u, kActorLinkVtables), mActorScale(kParamF32Vtable), mHeap(nullptr) {
#if BOTW_GUEST_LAYOUT
    mActorNameJpn.mVtable = gptr<const void>::from_raw(kParamStrVtable);
    mActorNameJpn.mValue.mStringTop = botw::guest_to_host<const char>(0x10263a00u);
    mActorNameJpn.mValue.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
    mPriority.mVtable = gptr<const void>::from_raw(kParamStrVtable);
    mPriority.mValue.mStringTop = botw::guest_to_host<const char>(0x1030b8bcu);
    mPriority.mValue.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif

    auto init_user = [this](agl::utl::Parameter<sead::SafeString>& param, const char* key,
                            const char* def_val = "Dummy") {
        param.init(def_val, key, "", &mUsers.obj);
#if BOTW_GUEST_LAYOUT
        param.mValue.mStringTop =
            botw::guest_to_host<const char>(def_val[0] == '\0' ? 0x1030b8bcu : 0x1030b8b4u);
#endif
    };

    init_user(mUsers.params.profile, "ProfileUser");
    init_user(mUsers.params.actor_capture, "ActorCaptureUser");
    init_user(mUsers.params.as, "ASUser", "");
    init_user(mUsers.params.model, "ModelUser", "");
    init_user(mUsers.params.anim, "AnimUser", "");
    init_user(mUsers.params.ai_program, "AIProgramUser", "");
    init_user(mUsers.params.gparam, "GParamUser", "");
    init_user(mUsers.params.damage_param, "DamageParamUser");
    init_user(mUsers.params.rg_config_list, "RgConfigListUser");
    init_user(mUsers.params.rg_blend_weight, "RgBlendWeightUser");
    init_user(mUsers.params.awareness, "AwarenessUser");
    init_user(mUsers.params.elink, "ElinkUser");
    init_user(mUsers.params.slink, "SlinkUser");
    init_user(mUsers.params.xlink, "XlinkUser");
    init_user(mUsers.params.attention, "AttentionUser");
    init_user(mUsers.params.physics, "PhysicsUser");
    init_user(mUsers.params.chemical, "ChemicalUser");
    init_user(mUsers.params.drop_table, "DropTableUser");
    init_user(mUsers.params.shop_data, "ShopDataUser");
    init_user(mUsers.params.recipe, "RecipeUser");
    init_user(mUsers.params.lod, "LODUser");
    init_user(mUsers.params.ai_schedule, "AIScheduleUser");
    init_user(mUsers.params.bone_control, "BoneControlUser");
    init_user(mUsers.params.life_condition, "LifeConditionUser");
    init_user(mUsers.params.umii, "UMiiUser");
    init_user(mUsers.params.animation_info, "AnimationInfo");

    mActorScale.init(1.0f, "ActorScale", "", &mUsers.obj);
    mActorNameJpn.init("", "ActorNameJpn", "ActorNameJpn", &mUsers.obj);
    mPriority.init("", "Priority", "Priority", &mUsers.obj);
#if BOTW_GUEST_LAYOUT
    mActorNameJpn.mValue.mStringTop = botw::guest_to_host<const char>(0x1030b8e8u);
    mPriority.mValue.mStringTop = botw::guest_to_host<const char>(0x1030b8bcu);
#endif

    botw::GuestLocal<sead::SafeString> link_target(botw::guest_rodata_cstr("LinkTarget"));
    addObj(&mUsers.obj, *link_target);
}

BOTW_EXPORT(0x0371b268, &destroyActorLinkSafeString);
BOTW_EXPORT(0x0371b46c, &constructActorLinkSafeString);
BOTW_EXPORT(0x0371b4f4, &initActorLinkF32Param);
BOTW_EXPORT(0x0371b5f4, &initActorLinkStrParam);
BOTW_EXPORT(0x0371a2e4, &constructParamIOResource<ActorLink>);

} // namespace ksys::res
