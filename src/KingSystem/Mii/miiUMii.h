// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"

namespace ksys::act {
class Actor;
class ActorParam;
} // namespace ksys::act

namespace ksys::mii {

template <typename T> struct UMiiParam : agl::utl::ParameterBase {
    T mValue;
};

template <> struct UMiiParam<bool> : agl::utl::ParameterBase {
    be<u8> mValue;
    BOTW_PAD(0x0d, 3);
};

BOTW_CHECK_SIZE(UMiiParam<bool>, 0x10);
BOTW_CHECK_SIZE(UMiiParam<be<s32>>, 0x10);
BOTW_CHECK_SIZE(UMiiParam<be<f32>>, 0x10);
BOTW_CHECK_SIZE(UMiiParam<sead::Vector3f>, 0x18);
BOTW_CHECK_SIZE(UMiiParam<sead::SafeString>, 0x14);

class UMii : public agl::utl::IParameterIO {
  public:
    struct FFSD : agl::utl::IParameterObj {
        enum Type {
            Type_0 = 0,
            Type_1 = 1,
        };

        UMiiParam<bool> no_use_ffsd;
        UMiiParam<be<s32>> type;
    };

    struct Body : agl::utl::IParameterObj {
        enum Race {
            Race_Hylian = 0,
            Race_Korok = 1,
            Race_Goron = 2,
            Race_Sheikah = 3,
            Race_Gerudo = 4,
            Race_Zora = 5,
            Race_Rito = 6,
        };

        UMiiParam<be<s32>> race;
        UMiiParam<be<s32>> type;
        UMiiParam<be<s32>> number;
        UMiiParam<be<s32>> weight;
        UMiiParam<be<s32>> height;
    };

    struct Personal : agl::utl::IParameterObj {
        enum SexAge {
            SexAge_Boy = 0,
            SexAge_Man = 1,
            SexAge_OldMan = 2,
            SexAge_Girl = 3,
            SexAge_Woman = 4,
            SexAge_OldWoman = 5,
        };

        enum Age {
            Age_Child = 0,
            Age_Adult = 1,
            Age_OldAdult = 2,
        };

        UMiiParam<be<s32>> sex_age;
        UMiiParam<be<s32>> fav_color;
        UMiiParam<be<s32>> sub_color_1;
        UMiiParam<be<s32>> sub_color_2;
        UMiiParam<be<s32>> head_fav_color;
        UMiiParam<be<s32>> shoulder_fav_color;
        UMiiParam<be<s32>> shoulder_sub_color_1;
        UMiiParam<sead::SafeString> personality;
        UMiiParam<sead::SafeString> voice_type;
    };

    struct Common : agl::utl::IParameterObj {
        UMiiParam<be<s32>> backpack;
        UMiiParam<be<s32>> hat;
        UMiiParam<bool> no_hat_always;
        UMiiParam<be<s32>> body_correct;
        UMiiParam<bool> is_mid_age;
        UMiiParam<be<f32>> rot[4];
    };

    struct Shape : agl::utl::IParameterObj {
        UMiiParam<be<s32>> jaw;
        UMiiParam<be<s32>> wrinkle;
        UMiiParam<be<s32>> make;
        UMiiParam<be<f32>> trans_v;
        UMiiParam<be<f32>> scale;
        UMiiParam<be<s32>> skin_color;
    };

    struct Hair : agl::utl::IParameterObj {
        enum Type {
            Type_Invalid = 0x21,
        };

        UMiiParam<be<s32>> type;
        UMiiParam<be<s32>> color;
        UMiiParam<bool> flip;
    };

    struct Eye : agl::utl::IParameterObj {
        UMiiParam<be<s32>> type;
        UMiiParam<be<s32>> color;
        UMiiParam<be<f32>> trans_u;
        UMiiParam<be<f32>> trans_v;
        UMiiParam<be<f32>> rotate;
        UMiiParam<be<f32>> scale;
        UMiiParam<be<f32>> aspect;
        UMiiParam<be<f32>> eyeball_trans_u;
        UMiiParam<be<f32>> eyeball_trans_v;
        UMiiParam<be<f32>> eyeball_scale;
        UMiiParam<be<s32>> highlight_bright;
        be<f32> highlight_value;
    };

    struct EyeCtrl : agl::utl::IParameterObj {
        UMiiParam<sead::Vector3f> base_offset;
        UMiiParam<be<f32>> translim_out;
        UMiiParam<be<f32>> translim_in;
        UMiiParam<be<f32>> translim_d;
        UMiiParam<be<f32>> translim_u;
        UMiiParam<be<f32>> neck_offset_ud;
    };

    struct Eyebrow : agl::utl::IParameterObj {
        UMiiParam<be<s32>> type;
        UMiiParam<be<s32>> color;
        UMiiParam<be<f32>> trans_u;
        UMiiParam<be<f32>> trans_v;
        UMiiParam<be<f32>> rotate;
        UMiiParam<be<f32>> scale;
        UMiiParam<be<f32>> aspect;
    };

    struct Nose : agl::utl::IParameterObj {
        UMiiParam<be<s32>> type;
        UMiiParam<be<f32>> trans_v;
        UMiiParam<be<f32>> scale;
    };

    struct Mouth : agl::utl::IParameterObj {
        UMiiParam<be<s32>> type;
        UMiiParam<be<s32>> color;
        UMiiParam<be<f32>> trans_v;
        UMiiParam<be<f32>> scale;
        UMiiParam<be<f32>> aspect;
    };

    struct Beard : agl::utl::IParameterObj {
        UMiiParam<be<s32>> mustache;
        UMiiParam<be<f32>> scale;
        UMiiParam<be<s32>> type;
        UMiiParam<be<s32>> color;
    };

    struct Glass : agl::utl::IParameterObj {
        UMiiParam<be<s32>> type;
        UMiiParam<be<s32>> color;
    };

    struct Korok : agl::utl::IParameterObj {
        UMiiParam<be<s32>> mask;
        UMiiParam<be<s32>> skin_color;
        UMiiParam<be<s32>> left_plant;
        UMiiParam<be<s32>> right_plant;
    };

    struct Goron : agl::utl::IParameterObj {
        UMiiParam<be<s32>> skin_color;
    };

    struct Gerudo : agl::utl::IParameterObj {
        UMiiParam<be<s32>> hair;
        UMiiParam<be<s32>> hair_color;
        UMiiParam<be<s32>> glass;
        UMiiParam<be<s32>> glass_color;
        UMiiParam<be<s32>> skin_color;
        UMiiParam<be<s32>> lip_color;
    };

    struct Rito : agl::utl::IParameterObj {
        UMiiParam<be<s32>> body_color;
        UMiiParam<be<s32>> hair_color;
    };

    struct Zora : agl::utl::IParameterObj {
        UMiiParam<be<s32>> body_color;
    };

    struct Face {
        Shape shape;
        Hair hair;
        Eye eye;
        EyeCtrl eye_ctrl;
        Eyebrow eyebrow;
        Nose nose;
        Mouth mouth;
        Beard beard;
        Glass glass;
    };

    static UMii* construct(UMii* self);

    void reset();
    bool isFemale() const;
    s32 getHeightWeightIndex() const;
    Personal::Age getAge() const;
    s32 getBodyTypeIndex() const;
    s32 getVoiceTypeIndex() const;

#if BOTW_GUEST_LAYOUT
    gptr<const void> mUMiiBaseVtable;
#endif
    sead::FixedSafeString<64> mUser;
    FFSD ffsd;
    Body body;
    Personal personal;
    Common common;
    Face face;
    Korok korok;
    Goron goron;
    Gerudo gerudo;
    Rito rito;
    Zora zora;
    gptr<act::Actor> mActor;
    gptr<act::ActorParam> mActorParam;
    u8 mResHandle[0x30];
    sead::SafeString mActorName;
};

BOTW_CHECK_SIZE(UMii::FFSD, 0x3c);
BOTW_CHECK_SIZE(UMii::Body, 0x6c);
BOTW_CHECK_SIZE(UMii::Personal, 0xb4);
BOTW_CHECK_SIZE(UMii::Common, 0xac);
BOTW_CHECK_SIZE(UMii::Face, 0x3f8);
BOTW_CHECK_SIZE(UMii::Korok, 0x5c);
BOTW_CHECK_SIZE(UMii::Goron, 0x2c);
BOTW_CHECK_SIZE(UMii::Gerudo, 0x7c);
BOTW_CHECK_SIZE(UMii::Rito, 0x3c);
BOTW_CHECK_SIZE(UMii::Zora, 0x2c);
BOTW_CHECK_OFFSET(UMii, mUser, 0x190);
BOTW_CHECK_OFFSET(UMii, ffsd, 0x1dc);
BOTW_CHECK_OFFSET(UMii, body, 0x218);
BOTW_CHECK_OFFSET(UMii, personal, 0x284);
BOTW_CHECK_OFFSET(UMii, common, 0x338);
BOTW_CHECK_OFFSET(UMii, face, 0x3e4);
BOTW_CHECK_OFFSET(UMii, korok, 0x7dc);
BOTW_CHECK_OFFSET(UMii, goron, 0x838);
BOTW_CHECK_OFFSET(UMii, gerudo, 0x864);
BOTW_CHECK_OFFSET(UMii, rito, 0x8e0);
BOTW_CHECK_OFFSET(UMii, zora, 0x91c);
BOTW_CHECK_OFFSET(UMii, mActor, 0x948);
BOTW_CHECK_OFFSET(UMii, mResHandle, 0x950);
BOTW_CHECK_OFFSET(UMii, mActorName, 0x980);
BOTW_CHECK_SIZE(UMii, 0x988);

} // namespace ksys::mii
