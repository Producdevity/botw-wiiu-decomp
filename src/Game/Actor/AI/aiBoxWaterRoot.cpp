// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBoxWaterRoot.h"

#include <bit>
#include <cstring>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct BoxWaterActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidBody;
    BOTW_PAD(0xf8, 0x100);
    be<f32> mMtx[12];
    BOTW_PAD(0x228, 0x4c);
    sead::Vector3f mScale;
    BOTW_PAD(0x280, 0x120);
    gptr<void> mPhysicsCtrl;
    BOTW_PAD(0x3a4, 0x158);
    be<u32> mWaterfallEnabled;
};
BOTW_CHECK_OFFSET(BoxWaterActorView, mRigidBody, 0xf4);
BOTW_CHECK_OFFSET(BoxWaterActorView, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(BoxWaterActorView, mScale, 0x274);
BOTW_CHECK_OFFSET(BoxWaterActorView, mPhysicsCtrl, 0x3a0);
BOTW_CHECK_OFFSET(BoxWaterActorView, mWaterfallEnabled, 0x4fc);

struct BoxWaterRigidBodyBase {
    gptr<const char> name;
    be<u32> shape_type;
    be<u32> flags_08;
    be<f32> f_0c;
    be<u32> v_10[3];
    be<u32> v_1c[3];
    be<f32> f_28;
    be<f32> f_2c;
    be<f32> f_30;
    be<f32> f_34;
    be<f32> f_38;
    be<f32> f_3c;
    be<f32> f_40;
    be<f32> f_44[6];
    u8 b_5c;
    u8 b_5d;
    u8 b_5e;
    u8 pad_5f;
    be<u32> u_60;
    be<u32> u_64;
    be<u32> u_68;
    be<u32> collision_mask;
    be<u32> u_70;
    be<u32> u_74;
    u8 b_78[5];
    u8 pad_7d[3];
    gptr<const char> sub_name;
};
BOTW_CHECK_SIZE(BoxWaterRigidBodyBase, 0x84);
BOTW_CHECK_OFFSET(BoxWaterRigidBodyBase, collision_mask, 0x6c);
BOTW_CHECK_OFFSET(BoxWaterRigidBodyBase, sub_name, 0x80);

struct BoxWaterCylinderArg {
    BoxWaterRigidBodyBase base;
    be<u32> half_extents[3];
    be<f32> f_90;
    be<u32> axis[3];
    be<f32> f_a0;
    be<u32> material_id;
    gptr<const char> material_name;
    be<u32> u_ac;
    be<u32> u_b0;
    u8 b_b4;
    u8 pad_b5[3];
};
BOTW_CHECK_SIZE(BoxWaterCylinderArg, 0xb8);
BOTW_CHECK_OFFSET(BoxWaterCylinderArg, half_extents, 0x84);
BOTW_CHECK_OFFSET(BoxWaterCylinderArg, axis, 0x94);
BOTW_CHECK_OFFSET(BoxWaterCylinderArg, material_id, 0xa4);
BOTW_CHECK_OFFSET(BoxWaterCylinderArg, material_name, 0xa8);

struct BoxWaterBoxArg {
    BoxWaterRigidBodyBase base;
    be<u32> half_extents[3];
    be<u32> v_90[3];
    be<u32> v_9c[3];
    be<f32> f_a8;
    be<u32> material_id;
    gptr<const char> material_name;
    be<u32> u_b4;
    be<u32> u_b8;
    u8 b_bc;
    u8 pad_bd[3];
};
BOTW_CHECK_SIZE(BoxWaterBoxArg, 0xc0);
BOTW_CHECK_OFFSET(BoxWaterBoxArg, half_extents, 0x84);
BOTW_CHECK_OFFSET(BoxWaterBoxArg, v_90, 0x90);
BOTW_CHECK_OFFSET(BoxWaterBoxArg, v_9c, 0x9c);
BOTW_CHECK_OFFSET(BoxWaterBoxArg, material_id, 0xac);
BOTW_CHECK_OFFSET(BoxWaterBoxArg, material_name, 0xb0);

inline u32 readBits(const void* ptr) {
    be<u32> bits{};
    std::memcpy(&bits, ptr, sizeof(bits));
    return static_cast<u32>(bits);
}

inline void writeBits(void* ptr, u32 bits) {
    be<u32> v(bits);
    std::memcpy(ptr, &v, sizeof(v));
}

inline void copyVec3Bits(be<u32> (&dst)[3], const sead::Vector3f& src) {
    dst[0] = readBits(&src.x);
    dst[1] = readBits(&src.y);
    dst[2] = readBits(&src.z);
}

inline void initRigidBodyBase(BoxWaterRigidBodyBase& base, u32 shape_type) {
    base.name = botw::global_ptr_at<const char, 0x100d6e7cu>();
    base.shape_type = shape_type;
    base.flags_08 = 0u;
    base.f_0c = 1.0f;
    copyVec3Bits(base.v_10, botw::global_at<sead::Vector3f, 0x10549e00u>());
    copyVec3Bits(base.v_1c, botw::global_at<sead::Vector3f, 0x10549dd0u>());
    base.f_28 = 0.0f;
    base.f_2c = 0.05f;
    base.f_30 = 1.0f;
    base.f_34 = 1.0f;
    base.f_38 = 200.0f;
    base.f_3c = 200.0f;
    base.f_40 = -1.0f;
    for (int i = 0; i < 6; ++i)
        base.f_44[i] = 1.0f;
    base.b_5c = 1u;
    base.b_5d = 0u;
    base.b_5e = 0u;
    base.u_60 = 0u;
    base.u_64 = 0u;
    base.u_68 = 0xfu;
    base.collision_mask = 0u;
    base.u_70 = 0u;
    base.u_74 = 0x80000000u;
    std::memset(base.b_78, 0, sizeof(base.b_78));
    base.sub_name = botw::global_ptr_at<const char, 0x100d6eb4u>();
}

inline void addCollisionLayers(BoxWaterRigidBodyBase& base) {
    auto add_layer = [&](u32 layer) {
        botw::GuestLocal<be<u32>> value;
        *value = layer;
        base.collision_mask =
            botw::abi::call<u32>(0x034b9fb0u, static_cast<u32>(base.collision_mask), value.ptr());
    };
    add_layer(10u);
    add_layer(3u);
    add_layer(9u);
}

inline const char* resolveWaterMaterialName(s32 material) {
    auto& default_name = botw::global_at<sead::SafeString, 0x10549fecu>();
    default_name.callAssureTermination();
    if (material == 3)
        return botw::global_ptr_at<const char, 0x100d6f94u>();
    if (material == 4)
        return botw::global_ptr_at<const char, 0x100d6fa0u>();
    return default_name.cstr();
}

} // namespace

bool BoxWaterRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6e0u, 0x1048b6e4u, 0x100d6ea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d6e94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d6e84u>>(type);
}

bool BoxWaterRoot::init_(sead::Heap* heap) {
    auto* actor = reinterpret_cast<BoxWaterActorView*>(detail::ptrOf(mActor));
    void* physics_ctrl = detail::ptrOf(actor->mPhysicsCtrl);
    if (physics_ctrl == nullptr)
        return false;

    void* rigid_body = detail::ptrOf(actor->mRigidBody);
    auto& init_guard = botw::global_at<be<u32>, 0x1048b6d4u>();
    auto& type_info = botw::global_at<be<u32>, 0x1048b6d8u>();
    if (static_cast<u32>(init_guard) == 0u) {
        init_guard = 1u;
        type_info = 0x100d6f1cu;
    }
    if (rigid_body == nullptr ||
        detail::vcallAt<void*>(rigid_body, 0x0c, 0x14, &type_info) == nullptr) {
        return false;
    }

    const u32 material_id = botw::abi::call<u32>(0x0252bf1cu, static_cast<s32>(*mWaterMaterial_m));
    u32 radius_bits = readBits(detail::ptrOf(mWaterfallRadius_m));
    u32 thickness_bits = readBits(detail::ptrOf(mWaterfallThickness_m));
    u32 length_bits = readBits(detail::ptrOf(mWaterfallLength_m));
    if (static_cast<u32>(actor->mWaterfallEnabled) == 0u) {
        const u32 one_bits = std::bit_cast<u32>(1.0f);
        radius_bits = one_bits;
        thickness_bits = one_bits;
        length_bits = one_bits;
    }

    botw::abi::call<void>(0x034910e4u, rigid_body, &actor->mScale);
    botw::GuestLocal<sead::Vector3f> body_offset;
    body_offset->x = 0.0f;
    body_offset->y = -(static_cast<f32>(actor->mScale.y) * 0.5f);
    body_offset->z = 0.0f;
    botw::abi::call<void>(0x03491124u, rigid_body, body_offset.ptr());

    writeBits(detail::fieldPtr(rigid_body, 0x90), readBits(detail::ptrOf(mFlowSpeedFactor_m)));
    botw::abi::call<void>(0x0348dba8u, rigid_body, static_cast<f32>(*mFlowSpeedFactor_m));

    auto main_name = sead::SafeString::fromGuestAddr(0x100d6fb8u);
    botw::GuestLocal<sead::SafeString> main_name_local(main_name);
    void* main_water = botw::abi::call<void*>(0x03be25b4u, main_name_local.ptr(), heap);
    mMainWater = main_water;
    if (main_water != nullptr) {
        detail::writeField<u8>(main_water, 0x68, detail::readField<u8>(main_water, 0x68) & 0xfeu);
        void* cur_main = detail::ptrOf(mMainWater);
        detail::writeField<u8>(cur_main, 0x68, detail::readField<u8>(cur_main, 0x68) & 0xfdu);
        botw::abi::call<void>(0x03be1790u, detail::ptrOf(mMainWater), &actor->mMtx);
        detail::vcallAt<void>(detail::ptrOf(mMainWater), 0x08, 0x4c, &actor->mScale);
        const f32 half_neg_y = -(static_cast<f32>(actor->mScale.y) * 0.5f);
        void* water_obj = detail::ptrOf(mMainWater);
        detail::writeField<f32>(water_obj, 0x64, 0.0f);
        detail::writeField<f32>(water_obj, 0x5c, 0.0f);
        detail::writeField<f32>(water_obj, 0x60, half_neg_y);
    }

    const f32 radius = std::bit_cast<f32>(radius_bits);
    const f32 thickness = std::bit_cast<f32>(thickness_bits);
    const f32 length = std::bit_cast<f32>(length_bits);
    const auto& world_up = botw::global_at<sead::Vector3f, 0x10549de8u>();

    if (0.01f < radius) {
        if (void* old_cyl = detail::ptrOf(mWaterfallCylinder); old_cyl != nullptr) {
            detail::vcallAt<void>(old_cyl, 0x0c, 0x0c, 3u);
            mWaterfallCylinder = nullptr;
        }
        botw::GuestLocal<BoxWaterCylinderArg> arg;
        initRigidBodyBase(arg->base, 3u);
        arg->half_extents[0] = std::bit_cast<u32>(-static_cast<f32>(world_up.x) * 1.0f);
        arg->half_extents[1] = std::bit_cast<u32>(-static_cast<f32>(world_up.y) * 1.0f);
        arg->half_extents[2] = std::bit_cast<u32>(-static_cast<f32>(world_up.z) * 1.0f);
        arg->f_90 = 1.0f;
        arg->axis[0] = std::bit_cast<u32>(static_cast<f32>(world_up.x) * 1.0f);
        arg->axis[1] = std::bit_cast<u32>(static_cast<f32>(world_up.y) * 1.0f);
        arg->axis[2] = readBits(&world_up.z);
        arg->f_a0 = 0.05f;
        arg->material_id = 0u;
        const char* mat_name = resolveWaterMaterialName(static_cast<s32>(*mWaterMaterial_m));
        arg->base.name = botw::global_ptr_at<const char, 0x100d6f80u>();
        arg->base.flags_08 = 1u;
        arg->base.b_5d = 1u;
        arg->base.u_64 = 6u;
        arg->base.sub_name = botw::global_ptr_at<const char, 0x100d6edcu>();
        arg->half_extents[0] = readBits(&actor->mScale.x);
        arg->f_90 = 0.0f;
        arg->material_id = material_id;
        arg->material_name = mat_name;
        arg->u_ac = 0u;
        arg->u_b0 = 0u;
        arg->b_b4 = 0u;
        addCollisionLayers(arg->base);

        void* cyl = botw::abi::call<void*>(0x034c49c8u, physics_ctrl, arg.ptr(), heap);
        mWaterfallCylinder = cyl;
        detail::writeField<u32>(cyl, 0x60, detail::guestAddrOf(actor) + 0x374u);
        writeBits(detail::fieldPtr(cyl, 0x90), readBits(detail::ptrOf(mFlowSpeedFactor_m)));
        const u32 group = botw::abi::call<u32>(0x03491178u, rigid_body);
        botw::abi::call<void>(0x03491e60u, detail::ptrOf(mWaterfallCylinder), group);
        botw::abi::call<void>(0x0348dba8u, detail::ptrOf(mWaterfallCylinder),
                              static_cast<f32>(*mFlowSpeedFactor_m));
    }

    if (0.1f < thickness && 0.1 < static_cast<f64>(length)) {
        if (void* old_box = detail::ptrOf(mWaterfallBox); old_box != nullptr) {
            detail::vcallAt<void>(old_box, 0x0c, 0x0c, 3u);
            mWaterfallBox = nullptr;
        }
        if (void* old_sub = detail::ptrOf(mWaterfallBoxSub); old_sub != nullptr) {
            detail::vcallAt<void>(old_sub, 0x0c, 0x0c, 3u);
            mWaterfallBoxSub = nullptr;
        }

        botw::GuestLocal<BoxWaterBoxArg> arg;
        initRigidBodyBase(arg->base, 2u);
        arg->half_extents[0] = std::bit_cast<u32>(0.5f);
        arg->half_extents[1] = std::bit_cast<u32>(0.5f);
        arg->half_extents[2] = std::bit_cast<u32>(0.5f);
        copyVec3Bits(arg->v_90, botw::global_at<sead::Vector3f, 0x10549dd0u>());
        copyVec3Bits(arg->v_9c, botw::global_at<sead::Vector3f, 0x10549dd0u>());
        arg->f_a8 = 0.05f;
        arg->material_id = 0u;
        const char* mat_name = resolveWaterMaterialName(static_cast<s32>(*mWaterMaterial_m));
        arg->base.name = botw::global_ptr_at<const char, 0x100d6facu>();
        arg->base.flags_08 = 1u;
        arg->base.b_5d = 1u;
        arg->base.u_64 = 6u;
        arg->base.sub_name = botw::global_ptr_at<const char, 0x100d6ef4u>();
        arg->half_extents[0] = readBits(&actor->mScale.x);
        arg->half_extents[1] = thickness_bits;
        arg->half_extents[2] = length_bits;
        arg->material_id = material_id;
        arg->material_name = mat_name;
        arg->u_b4 = 0u;
        arg->u_b8 = 0u;
        arg->b_bc = 0u;
        addCollisionLayers(arg->base);

        void* box = botw::abi::call<void*>(0x034c4910u, physics_ctrl, arg.ptr(), heap);
        mWaterfallBox = box;
        detail::writeField<u32>(box, 0x60, detail::guestAddrOf(actor) + 0x374u);
        botw::abi::call<void>(0x0348dba8u, detail::ptrOf(mWaterfallBox), 0.0f);

        if (void* old_water = detail::ptrOf(mWater); old_water != nullptr) {
            if (void* mgr = botw::abi::call<void*>(0x0252bf5cu)) {
                botw::abi::call<void>(0x0355967cu, mgr, old_water);
                old_water = detail::ptrOf(mWater);
            }
            botw::abi::call<void>(0x03be1738u, old_water);
            mWater = nullptr;
        }

        auto wf_name = sead::SafeString::fromGuestAddr(0x100d6f6cu);
        botw::GuestLocal<sead::SafeString> wf_name_local(wf_name);
        void* wf_water = botw::abi::call<void*>(0x03be25b4u, wf_name_local.ptr(), heap);
        mWater = wf_water;
        if (wf_water != nullptr) {
            detail::writeField<u8>(wf_water, 0x68, detail::readField<u8>(wf_water, 0x68) & 0xfeu);
            void* cur_wf = detail::ptrOf(mWater);
            detail::writeField<u8>(cur_wf, 0x68, detail::readField<u8>(cur_wf, 0x68) & 0xfdu);
            botw::abi::call<void>(0x03be1790u, detail::ptrOf(mWater), &actor->mMtx);
            botw::GuestLocal<sead::Vector3f> wf_scale;
            wf_scale->x = static_cast<f32>(actor->mScale.x) * 2.0f;
            wf_scale->y = thickness * 2.0f;
            wf_scale->z = length + length;
            detail::vcallAt<void>(detail::ptrOf(mWater), 0x08, 0x4c, wf_scale.ptr());
        }

        arg->base.name = botw::global_ptr_at<const char, 0x100d6fc8u>();
        const f32 sub_y = radius - static_cast<f32>(*mWaterfallThickness_m);
        arg->half_extents[0] = readBits(&actor->mScale.x);
        arg->half_extents[1] = std::bit_cast<u32>(sub_y);
        arg->half_extents[2] = std::bit_cast<u32>(1.0f);
        if (0.1f < sub_y) {
            void* sub_box = botw::abi::call<void*>(0x034c4910u, physics_ctrl, arg.ptr(), heap);
            mWaterfallBoxSub = sub_box;
            detail::writeField<u32>(sub_box, 0x60, detail::guestAddrOf(actor) + 0x374u);
            botw::abi::call<void>(0x0348dba8u, detail::ptrOf(mWaterfallBoxSub),
                                  static_cast<f32>(*mFlowSpeedFactor_m));
        }
    }

    return true;
}

void BoxWaterRoot::loadParams_() {
    getMapUnitParam(&mWaterMaterial_m, "WaterMaterial");
    getMapUnitParam(&mFlowSpeedFactor_m, "FlowSpeedFactor");
    getMapUnitParam(&mWaterfallRadius_m, "WaterfallRadius");
    getMapUnitParam(&mWaterfallLength_m, "WaterfallLength");
    getMapUnitParam(&mWaterfallThickness_m, "WaterfallThickness");
    getMapUnitParam(&mWaterfallAngle_m, "WaterfallAngle");
    getMapUnitParam(&mSoundInDoorType_m, "SoundInDoorType");
}

void BoxWaterRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kInitWater = 0x0252c91cu;
    constexpr u32 kGetWaterSoundMgr = 0x0252bf5cu;
    constexpr u32 kRegisterWater = 0x03559594u;
    constexpr s32 kActorScale = 0x274;
    enum WaterMaterial : s32 { WaterMaterial_Water = 0, WaterMaterial_ClearWater = 3 };
    enum InDoorType : s32 { InDoorType_Default = 0 };
    (void)params;
    botw::abi::call<void>(kInitWater, this);
    auto* water = detail::ptrOf(mWater);
    if (water == nullptr)
        return;
    const auto* in_door_type = detail::ptrOf(mSoundInDoorType_m);
    if (in_door_type != nullptr && *in_door_type != InDoorType_Default)
        return;
    const s32 material = *mWaterMaterial_m;
    if (material != WaterMaterial_Water && material != WaterMaterial_ClearWater)
        return;
    if (auto* mgr = botw::abi::call<void*>(kGetWaterSoundMgr)) {
        const auto* actor = detail::ptrOf(mActor);
        const f32 scale = actor != nullptr ? detail::readField<f32>(actor, kActorScale) : 0.0f;
        botw::abi::call<void>(kRegisterWater, mgr, water, scale);
    }
}

BOTW_EXPORT(0x0252bf88, &BoxWaterRoot::init_);
BOTW_EXPORT(0x0252ddf0, &BoxWaterRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0252da9c, &BoxWaterRoot::loadParams_);
BOTW_EXPORT(0x0252d830, &BoxWaterRoot::enter_);

} // namespace uking::ai
