// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "container/seadBuffer.h"

namespace ksys::res {

class ActorLink : public ParamIOResource {
  public:
    static constexpr u32 kUsersObjVtable = 0x1030b7e4u;
    static constexpr u32 kParamStrVtable = 0x1030b754u;
    static constexpr u32 kParamF32Vtable = 0x1030b6c4u;
    static constexpr u32 kUserStrParamCtor = 0x0371b588u;

    struct Users {
        Users() {
#if BOTW_GUEST_LAYOUT
            botw::abi::call<void>(kVecCtor, &profile, 26u,
                                  static_cast<u32>(sizeof(agl::utl::Parameter<sead::SafeString>)),
                                  kUserStrParamCtor);
            botw::abi::call<void>(agl::utl::kIParameterObjCtor, &obj);
            obj.mVtable = gptr<const void>::from_raw(kUsersObjVtable);
#endif
        }

        union {
            struct {
                agl::utl::Parameter<sead::SafeString> profile;
                agl::utl::Parameter<sead::SafeString> actor_capture;
                agl::utl::Parameter<sead::SafeString> as;
                agl::utl::Parameter<sead::SafeString> model;
                agl::utl::Parameter<sead::SafeString> anim;
                agl::utl::Parameter<sead::SafeString> ai_program;
                agl::utl::Parameter<sead::SafeString> gparam;
                agl::utl::Parameter<sead::SafeString> damage_param;
                agl::utl::Parameter<sead::SafeString> rg_config_list;
                agl::utl::Parameter<sead::SafeString> rg_blend_weight;
                agl::utl::Parameter<sead::SafeString> awareness;
                agl::utl::Parameter<sead::SafeString> physics;
                agl::utl::Parameter<sead::SafeString> chemical;
                agl::utl::Parameter<sead::SafeString> attention;
                agl::utl::Parameter<sead::SafeString> elink;
                agl::utl::Parameter<sead::SafeString> slink;
                agl::utl::Parameter<sead::SafeString> xlink;
                agl::utl::Parameter<sead::SafeString> drop_table;
                agl::utl::Parameter<sead::SafeString> shop_data;
                agl::utl::Parameter<sead::SafeString> recipe;
                agl::utl::Parameter<sead::SafeString> lod;
                agl::utl::Parameter<sead::SafeString> bone_control;
                agl::utl::Parameter<sead::SafeString> ai_schedule;
                agl::utl::Parameter<sead::SafeString> life_condition;
                agl::utl::Parameter<sead::SafeString> umii;
                agl::utl::Parameter<sead::SafeString> animation_info;
            };
            u8 raw_params[26 * 0x14];
        };
        agl::utl::IParameterObj obj;
    };
    BOTW_CHECK_SIZE(Users, 0x224);

    ActorLink();

    Users mUsers;
    agl::utl::Parameter<sead::SafeString> mActorNameJpn;
    agl::utl::Parameter<sead::SafeString> mPriority;
    agl::utl::Parameter<f32> mActorScale;
    sead::Buffer<be<u32>> mTags;
    gptr<void> mHeap;
};
BOTW_CHECK_SIZE(ActorLink, 0x4a8);

} // namespace ksys::res
