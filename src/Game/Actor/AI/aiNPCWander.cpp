// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCWander.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace {

inline void copyNpcPosBits(sead::Vector3f& dst, const void* actor) {
    std::memcpy(&dst.x, static_cast<const u8*>(actor) + 0x204u, sizeof(f32));
    std::memcpy(&dst.y, static_cast<const u8*>(actor) + 0x214u, sizeof(f32));
    std::memcpy(&dst.z, static_cast<const u8*>(actor) + 0x224u, sizeof(f32));
}

inline void copyNpcVec3Bits(sead::Vector3f& dst, const sead::Vector3f& src) {
    std::memcpy(&dst, &src, sizeof(sead::Vector3f));
}

inline void clearNpcFlags(void* npc_obj, u32 mask) {
    fieldAt<be<u32>>(npc_obj, 0xb34u) = static_cast<u32>(fieldAt<be<u32>>(npc_obj, 0xb34u)) & ~mask;
}

inline bool isActorInactive(const void* actor) {
    return fieldAt<u8>(actor, 0x54u) != 1u &&
           static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f4u)) == 0u &&
           static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f0u)) == 0u;
}

inline bool isActorActive(const void* actor) {
    return fieldAt<u8>(actor, 0x54u) != 1u &&
           (static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f4u)) != 0u ||
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f0u)) != 0u);
}

} // namespace

NPCWander* NPCWander::construct(NPCWander* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCWander*>(action::detail::allocObject(0xb4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027c4a70u, self, arg);
    action::detail::setVtable(self, 0xc, 0x10133784u);

    auto init_str = [&](s32 off) {
        action::detail::writeGuestPtr(self, off, 0x10263a00u);
        action::detail::writeGuestPtr(self, off + 4, 0x10263910u);
    };
    action::detail::writeField<u32>(self, 0x4c, 0u);
    action::detail::writeField<u32>(self, 0x50, 0u);
    action::detail::writeField<u32>(self, 0x54, 0u);
    init_str(0x58);
    init_str(0x60);
    init_str(0x68);
    init_str(0x70);
    action::detail::writeField<u32>(self, 0x78, 0u);
    action::detail::writeField<u32>(self, 0x7c, 0u);
    action::detail::writeField<u8>(self, 0x80, 0u);
    action::detail::writeField<u8>(self, 0x81, 0u);
    action::detail::writeField<u8>(self, 0x82, 0u);
    action::detail::writeField<u8>(self, 0x83, 0u);
    action::detail::writeField<u32>(self, 0x84, 0u);
    init_str(0x88);
    init_str(0x90);
    action::detail::writeField<u32>(self, 0x98, action::detail::readGlobal<u32>(0x10133368u));
    return self;
}

bool NPCWander::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf04u, 0x1048cf00u, 0x10133358u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ceb4u, 0x1048ceb0u, 0x10133318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101332f8u>>(type);
}

void NPCWander::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027c4c34u, this, params);

    void* npc_obj = rawPtr(fieldAt<gptr<u8>>(this, 0x7cu));
    void* sub404 = nullptr;
    void* path_target = nullptr;
    void* path_ctrl = nullptr;
    if (npc_obj == nullptr ||
        (sub404 = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x404u))) == nullptr ||
        (path_target = botw::abi::call<void*>(0x027d1960u, this)) == nullptr ||
        (path_ctrl = rawPtr(fieldAt<gptr<u8>>(this, 0x84u))) == nullptr) {
        aiChangeChildRaw(this, rodataStr<0x10133540u>("何もしない"), nullptr);
        setFailed();
        return;
    }

    auto empty_name = sead::SafeString::fromGuestAddr(0x1013353cu);
    botw::GuestLocal<sead::SafeString> empty_str(empty_name);
    void* rain_dest = botw::abi::call<void*>(0x0339a630u, rawPtr(mActor), &mRainDestination_s,
                                             empty_str.ptr(), 0u);
    fieldAt<u8>(this, 0x81u) = rain_dest != nullptr ? 1u : 0u;

    if (fieldAt<u8>(rawPtr(fieldAt<gptr<u8>>(this, 0x88u)), 0u) == 0u)
        botw::abi::call<void>(0x027d1c34u, this);

    botw::GuestLocal<sead::SafeString> empty_assign_1(empty_name);
    botw::abi::call<void>(0x030b0cb8u, &fieldAt<u8>(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0xb64u),
                          empty_assign_1.ptr());
    botw::GuestLocal<sead::SafeString> empty_assign_2(empty_name);
    botw::abi::call<void>(0x030b0cb8u, &fieldAt<u8>(sub404, 0x60u), empty_assign_2.ptr());
    fieldAt<u8>(sub404, 0xb7u) = 1u;

    if (botw::abi::call<u32>(0x033a5e98u, path_ctrl) == 0u ||
        rawPtr(fieldAt<gptr<u8>>(path_ctrl, 0x1cu)) != path_target) {
        botw::abi::call<void>(0x033a613cu, path_ctrl, path_target, 0.0f);
    }

    npc_obj = rawPtr(fieldAt<gptr<u8>>(this, 0x7cu));
    if ((static_cast<u32>(fieldAt<be<u32>>(npc_obj, 0xb34u)) & 0x00400000u) != 0u) {
        botw::abi::call<void>(0x027d1c34u, this);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00400000u);
    } else if (fieldAt<u8>(rawPtr(mIsPathRest_d), 0u) != 0u) {
        void* sub39c = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x39cu));
        void* sub78 = rawPtr(fieldAt<gptr<u8>>(sub39c, 0x78u));
        const u32 count = static_cast<u32>(fieldAt<be<u32>>(sub78, 0x240u));
        u8* entries = rawPtr(fieldAt<gptr<u8>>(sub78, 0x244u));
        if (count > 0x26u)
            entries += 0x98u;
        void* entry = rawPtr(fieldAt<gptr<u8>>(entries, 0u));
        const char* name_ptr = rawPtr(fieldAt<gptr<const char>>(entry, 0xecu));
        botw::GuestLocal<sead::SafeString> name_str(name_ptr);
        if (static_cast<u8>(name_ptr[0]) == 0u ||
            botw::abi::call<u32>(0x02e1cc84u, name_str.ptr(), 0u) == 0u) {
            botw::abi::call<void>(0x027d1c34u, this);
            botw::abi::call<void>(0x027d1c54u, this);
        }
    }

    if (isActorActive(rawPtr(mActor))) {
        if (botw::abi::call<u32>(0x02b1702cu) != 0u)
            botw::abi::call<void>(0x02b16f7cu, rawPtr(mActor));
        botw::abi::call<void>(0x027c4f78u, this, 0u);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00100000u);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00080000u);
    }

    npc_obj = rawPtr(fieldAt<gptr<u8>>(this, 0x7cu));
    if ((static_cast<u32>(fieldAt<be<u32>>(npc_obj, 0xb34u)) & 0x00100000u) != 0u) {
        if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)); phys != nullptr) {
            botw::GuestLocal<be<u32>> layer;
            *layer = 3u;
            botw::abi::call<void>(0x0344a898u, phys, layer.ptr());
        }
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00100000u);
        botw::abi::call<void>(0x027d1d68u, this);
        return;
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(npc_obj, 0xb34u)) & 0x00080000u) != 0u) {
        clearNpcFlags(npc_obj, 0x00100000u);
        botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
        void* sub394 = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u));
        botw::abi::call<void>(0x027c520cu, this);
        botw::abi::call<void>(0x03713060u, sub394, 9u, 0u);
        aiChangeChildRaw(this, rodataStr<0x10133550u>("身体を起こす"), nullptr);
        return;
    }

    const u32 is_rain = botw::abi::call<u32>(0x02b40030u, 1u);
    fieldAt<u8>(this, 0x80u) = static_cast<u8>(is_rain);
    const u32 go_rain = (fieldAt<u8>(this, 0x81u) != 0u && is_rain != 0u) ? 1u : 0u;

    bool close_to_rain_dest = false;
    u32 path_result = 0u;
    if (isActorActive(rawPtr(mActor))) {
        if (go_rain != 0u) {
            botw::GuestLocal<sead::Vector3f> pos;
            copyNpcPosBits(*pos, rawPtr(mActor));
            botw::GuestLocal<sead::Vector3f> rain_pos;
            botw::abi::call<void>(0x027d1b60u, rain_pos.ptr(), this);
            const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), rain_pos.ptr());
            close_to_rain_dest = dist < 2.0f;
        } else {
            void* cur_ctrl = rawPtr(fieldAt<gptr<u8>>(this, 0x84u));
            const f32 param_f1 = static_cast<f32>(fieldAt<be<f32>>(cur_ctrl, 0x18u));
            const f32 param_f2 = static_cast<f32>(fieldAt<be<f32>>(cur_ctrl, 0x38u));
            const u32 param_r4 = botw::abi::call<u32>(0x033a63d0u, cur_ctrl);
            const s32 s_flag = static_cast<s8>(fieldAt<u8>(cur_ctrl, 0x40u));
            const f32 param_f3 = static_cast<f32>(s_flag);
            path_result =
                botw::abi::call<u32>(0x027d1f10u, this, param_r4, param_f1, param_f2, param_f3);
        }
    }

    if (isActorInactive(rawPtr(mActor)) || close_to_rain_dest) {
        botw::GuestLocal<sead::Vector3f> target_pos;
        botw::GuestLocal<sead::Vector3f> target_rot;
        bool skip_ground_snap = false;
        if (go_rain != 0u) {
            botw::GuestLocal<sead::Vector3f> rain_pos;
            botw::abi::call<void>(0x027d1b60u, rain_pos.ptr(), this);
            copyNpcVec3Bits(*target_pos, *rain_pos);
            botw::abi::call<void>(0x027d259cu, rain_pos.ptr(), this);
            target_rot->x = 0.0f;
            std::memcpy(&target_rot->y, &rain_pos->y, sizeof(f32));
            target_rot->z = 0.0f;
            skip_ground_snap = botw::abi::call<u32>(0x02b4006cu, rawPtr(mActor)) != 0u;
        } else {
            botw::GuestLocal<sead::Vector3f> pt_pos;
            botw::abi::call<void>(0x0314e300u, pt_pos.ptr(), path_target, 0.0f);
            copyNpcVec3Bits(*target_pos, *pt_pos);
            void* pt_rot = botw::abi::call<void*>(0x0314db80u, path_target, 0u);
            target_rot->x = 0.0f;
            std::memcpy(&target_rot->y, static_cast<const u8*>(pt_rot) + 4u, sizeof(f32));
            target_rot->z = 0.0f;
            skip_ground_snap = botw::abi::call<u32>(0x02b4006cu, rawPtr(mActor)) != 0u;
        }

        if (!skip_ground_snap) {
            botw::GuestLocal<sead::Vector3f> ray_start;
            copyNpcVec3Bits(*ray_start, *target_pos);
            ray_start->y = static_cast<f32>(ray_start->y) + 0.5f;

            botw::GuestLocal<sead::Vector3f> ray_end;
            copyNpcVec3Bits(*ray_end, *target_pos);
            ray_end->y = (static_cast<f32>(target_pos->y) + 0.5f) - 2.0f;

            const auto& base_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
            botw::GuestLocal<sead::Vector3f> local_offset;
            copyNpcVec3Bits(*local_offset, base_vec);
            local_offset->z = static_cast<f32>(local_offset->z) + 0.01f;

            botw::GuestLocal<LocalStorage<0x30u>> rot_mtx;
            botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), target_rot.ptr());
            botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), local_offset.ptr(),
                                  local_offset.ptr());

            ray_end->x = static_cast<f32>(ray_end->x) + static_cast<f32>(local_offset->x);
            ray_end->y = static_cast<f32>(ray_end->y) + static_cast<f32>(local_offset->y);
            ray_end->z = static_cast<f32>(ray_end->z) + static_cast<f32>(local_offset->z);

            botw::GuestLocal<be<u32>> query_flag;
            *query_flag = 2u;
            botw::GuestLocal<LocalStorage<0x90u>> query_obj;
            botw::abi::call<void>(0x034cc1f8u, query_obj.ptr(), 0u, query_flag.ptr());
            botw::abi::call<void>(0x033a5600u, query_obj.ptr());
            botw::abi::call<void>(0x034c9df4u, query_obj.ptr(), ray_start.ptr(), ray_end.ptr());
            if (botw::abi::call<u32>(0x034cc2ccu, query_obj.ptr(), 0u) != 0u) {
                botw::GuestLocal<sead::Vector3f> hit_pos;
                botw::abi::call<void>(0x034c9f68u, query_obj.ptr(), hit_pos.ptr());
                std::memcpy(&target_pos->y, &hit_pos->y, sizeof(f32));
            }
            botw::abi::call<void>(0x034cc278u, query_obj.ptr(), 2u);
        }

        botw::GuestLocal<LocalStorage<0x30u>> mtx;
        void* cur_actor = rawPtr(mActor);
        botw::abi::call<void>(0x0243f28cu, mtx.ptr(), &fieldAt<u8>(cur_actor, 0x274u),
                              target_rot.ptr(), target_pos.ptr());
        cur_actor = rawPtr(mActor);
        virtualCall<void>(cur_actor, 0xe8u, 0x54u, mtx.ptr(), 1u, 1u);
        botw::abi::call<void>(0x037b4ddcu, cur_actor);
        botw::abi::call<void>(0x027d2634u, this, 1u, go_rain);
        botw::abi::call<void>(0x027c4eb0u, this, 1u, go_rain);
        botw::abi::call<void>(0x027c4d04u, this, 1u, go_rain);
        botw::abi::call<void>(0x027d2980u, this);
    }

    if (go_rain != 0u) {
        botw::abi::call<void>(0x027d2f94u, this);
        return;
    }
    if (path_result == 0u)
        botw::abi::call<void>(0x027d32a8u, this);
}

void NPCWander::leave_() { botw::abi::tail_call<void>(0x027c4c70u, this); }

void NPCWander::loadParams_() {
    botw::abi::call<void>(0x027c4c94u, this); // base::loadParams_
    getStaticParam(&mRainWaitTime_s, "RainWaitTime");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mRailUpdateDistRate_s, "RailUpdateDistRate");
    getStaticParam(&mRainDestination_s, "RainDestination");
    getStaticParam(&mNormalASKeyName_s, "NormalASKeyName");
    getStaticParam(&mRainASKeyName_s, "RainASKeyName");
    getStaticParam(&mRailUniqueName_s, "RailUniqueName");
    getDynamicParam(&mIsPathRest_d, "IsPathRest");
}

BOTW_EXPORT(0x027d16a8, &NPCWander::construct);
BOTW_EXPORT(0x027d33bc, &NPCWander::enter_);
BOTW_EXPORT(0x027d6464, &NPCWander::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d1844, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027c4bd0u>);
BOTW_EXPORT(0x027d5c3c, &NPCWander::leave_);
BOTW_EXPORT(0x027d5c40, &NPCWander::loadParams_);

} // namespace uking::ai
