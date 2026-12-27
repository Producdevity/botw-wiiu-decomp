// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaRoot.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct AreaRootHandle {
    u8 flag{};
    u8 pad0[3]{};
    be<u32> proc{};
    u8 extra{};
    u8 pad1[3]{};
};

struct AreaRootRawSafeString {
    be<u32> cstr{};
    be<u32> vtbl{};
};

s32 calcAreaRootSafeStringLen(const char* s, u8 nul) {
    s32 len = 0;
    while (static_cast<u8>(s[len]) != nul) {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

} // namespace

AreaRoot* AreaRoot::construct(AreaRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AreaRoot*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::setVtable(self, 0xc, 0x1001c5a8u);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x18, 0u);
    detail::writeField<u32>(self, 0x1c, 0u);
    for (s32 off = 0x20; off <= 0x38; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    const u32 vx = detail::readGlobal<u32>(0x10549dd0u);
    const u32 vy = detail::readGlobal<u32>(0x10549dd4u);
    const u32 vz = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(self, 0x40, vx);
    detail::writeField<u32>(self, 0x44, vy);
    detail::writeField<u32>(self, 0x48, vz);
    detail::writeField<u32>(self, 0x4c, vx);
    detail::writeField<u32>(self, 0x50, vy);
    detail::writeField<u32>(self, 0x54, vz);
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x1001c4e8u));
    detail::writeField<u8>(self, 0x5c, 1u);
    detail::writeField<u8>(self, 0x5d, 0u);
    return self;
}

bool AreaRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487670u, 0x10487674u, 0x1001c4a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001c498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001c488u>>(type);
}

void AreaRoot::loadParams_() {
    getStaticParam(&mAutoSaveInterval_s, "AutoSaveInterval");
    getMapUnitParam(&mCameraPriority_m, "CameraPriority");
    getMapUnitParam(&mAutoSave_m, "AutoSave");
    getMapUnitParam(&mForceCalcInEvent_m, "ForceCalcInEvent");
    getMapUnitParam(&mCameraSet_m, "CameraSet");
    getMapUnitParam(&mShape_m, "Shape");
    getMapUnitParam(&mWarpDestMapName_m, "WarpDestMapName");
    getMapUnitParam(&mWarpDestPosName_m, "WarpDestPosName");
}

bool AreaRoot::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x020dfebcu, this);
    detail::writeField<u8>(this, 0x5c, static_cast<u8>(1u));
    botw::abi::call<void>(0x020dff88u, this);
    return true;
}

void AreaRoot::calc_() {
    const u8 flags_5d = detail::readField<u8>(this, 0x5d);
    if ((flags_5d & 1u) == 0u) {
        detail::writeField<u8>(this, 0x5d, static_cast<u8>(flags_5d | 1u));
        return;
    }

    const f32 val = botw::abi::call<f32>(0x020dfff0u, this);
    if (detail::readField<u8>(this, 0x5c) == 0u) {
        const f32 prev = detail::readField<f32>(this, 0x58);
        if (val < prev ||
            detail::readField<f32>(detail::ptrOf(mAutoSaveInterval_s), 0) < (val - prev))
            detail::writeField<u8>(this, 0x5c, 1u);
    }

    if (detail::readGlobal<u32>(0x10486e40u) == 0u) {
        detail::writeGlobal<u32>(0x10486e40u, 1u);
        detail::writeGlobal<u32>(0x1048766cu, 0x1001c4d8u);
    }
    void* actor = detail::ptrOf(mActor);
    if (!actor || !detail::vcallAt<u32>(actor, 0xe8, 0xc, detail::globalPtr(0x1048766cu)))
        return;

    botw::GuestLocal<AreaRootHandle> out_handle{};
    botw::GuestLocal<AreaRootHandle> actor_handle{};
    botw::abi::call<void>(0x031f9dc0u, actor_handle.ptr(), actor);

    bool found = false;
    void* state_obj = botw::abi::call<void*>(0x03284d44u, actor_handle.ptr());
    if (state_obj && detail::readField<s32>(state_obj, 0x58) != 0) {
        if (detail::readField<s32>(state_obj, 0x58) < 1 || !detail::readPtr(state_obj, 0x54)) {
            botw::abi::call<void>(0x030bb7f0u, detail::addOffset(state_obj, 0x8));
            botw::abi::call<void>(0x030bb7f8u, detail::addOffset(state_obj, 0x8));
        } else {
            const u32 node_offset = detail::readField<u32>(state_obj, 0x5c);
            u32 cur_addr = detail::readField<u32>(state_obj, 0x54) - node_offset;
            botw::abi::call<void>(0x030bb7f0u, detail::addOffset(state_obj, 0x8));
            while (cur_addr != 0u) {
                void* cur = detail::globalPtr(cur_addr);
                const u32 candidate = detail::readField<u32>(cur, 0x4);
                if (botw::abi::call<u32>(0x020e0040u, this, candidate) != 0u) {
                    found = true;
                    botw::abi::call<void>(0x0339e4d4u, out_handle.ptr(), candidate);
                    break;
                }
                const u32 next_node =
                    detail::readField<u32>(cur, static_cast<s32>(node_offset) + 4);
                const u32 sentinel_addr = detail::guestAddrOf(state_obj) + 0x50u;
                cur_addr = (next_node != sentinel_addr) ? (next_node - node_offset) : 0u;
            }
            botw::abi::call<void>(0x030bb7f8u, detail::addOffset(state_obj, 0x8));
        }
    }

    if (!found) {
        void* list_obj = botw::abi::call<void*>(0x03284e3cu, actor_handle.ptr());
        if (list_obj && detail::readField<u32>(list_obj, 0x8) != 0u) {
            botw::GuestLocal<detail::LocalStorage<0x0cu>> it_tmp{};
            botw::abi::call<void>(0x034cefacu, it_tmp.ptr(), detail::addOffset(list_obj, 0x34),
                                  detail::readField<u32>(list_obj, 0x8));
            if (detail::readField<u32>(it_tmp.ptr(), 0x0) !=
                detail::readField<u32>(it_tmp.ptr(), 0x8)) {
                botw::GuestLocal<detail::LocalStorage<0x0cu>> it_cur{};
                botw::GuestLocal<detail::LocalStorage<0x14u>> it_end{};
                botw::abi::call<void>(0x034cefacu, it_cur.ptr(), detail::addOffset(list_obj, 0x34),
                                      detail::readField<u32>(list_obj, 0x8));
                botw::abi::call<void>(0x034cf0b4u, it_end.ptr(), detail::addOffset(list_obj, 0x34),
                                      detail::readField<u32>(list_obj, 0x8), 1u);
                while (detail::readField<u32>(it_cur.ptr(), 0x0) !=
                       detail::readField<u32>(it_end.ptr(), 0x0)) {
                    const u32 ptr_val = detail::readField<u32>(it_cur.ptr(), 0x0);
                    const u32 elem = detail::readField<u32>(detail::globalPtr(ptr_val), 0x0);
                    const u32 candidate = detail::readField<u32>(detail::globalPtr(elem), 0x4);
                    if (botw::abi::call<u32>(0x020e0040u, this, candidate) != 0u) {
                        found = true;
                        botw::abi::call<void>(0x0339e4d4u, out_handle.ptr(), candidate);
                        break;
                    }
                    u32 cur_p = detail::readField<u32>(it_cur.ptr(), 0x0);
                    const u32 end_p = detail::readField<u32>(it_cur.ptr(), 0x8);
                    while (true) {
                        cur_p += 4u;
                        detail::writeField<u32>(it_cur.ptr(), 0x0, cur_p);
                        if (cur_p == end_p)
                            break;
                        const u32 elem_p = detail::readField<u32>(detail::globalPtr(cur_p), 0x0);
                        if ((detail::readField<u8>(detail::globalPtr(elem_p), 0x44) & 1u) == 0u)
                            break;
                    }
                }
            }
        }
    }

    botw::abi::call<void>(0x031f9d70u, actor_handle.ptr(), 2u);

    if (!found) {
        if (detail::readField<u8>(this, 0x5c) == 2u) {
            detail::writeField<f32>(this, 0x58, val);
            detail::writeField<u8>(this, 0x5c, 0u);
        }
        botw::abi::call<void>(0x0339a0c4u, actor);
        botw::abi::call<void>(0x031f9d70u, out_handle.ptr(), 2u);
        return;
    }

    botw::abi::call<void>(0x0339a080u, actor);

    botw::GuestLocal<AreaRootRawSafeString> dummy_str{};
    dummy_str->cstr = 0x1001c51cu;
    dummy_str->vtbl = 0x10263910u;
    detail::vcallAt<void>(&mCameraSet_m, 0x4, 0x1c);
    detail::vcallAt<void>(&mCameraSet_m, 0x4, 0x1c);
    const u32 cam_addr = detail::readField<u32>(this, 0x20);
    detail::vcallAt<void>(dummy_str.ptr(), 0x4, 0x1c);
    const u32 dummy_addr = detail::readField<u32>(dummy_str.ptr(), 0x0);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);

    bool cam_matches = (cam_addr == dummy_addr);
    if (!cam_matches) {
        const u8* cam_cstr = detail::readPtr<const u8>(this, 0x20);
        const u8* dummy_cstr = detail::readPtr<const u8>(dummy_str.ptr(), 0x0);
        if (cam_cstr && dummy_cstr) {
            for (s32 i = 0; i <= 0x80000; ++i) {
                if (cam_cstr[i] != dummy_cstr[i])
                    break;
                if (cam_cstr[i] == nul) {
                    cam_matches = true;
                    break;
                }
            }
        }
    }

    if (!cam_matches) {
        void* mgr = detail::readGlobalPtr(0x10467e08u);
        if (mgr != nullptr) {
            botw::GuestLocal<detail::LocalStorage<0x5cu>> entry{};
            botw::abi::call<void>(0x02c0324cu, entry.ptr());
            botw::abi::call<void>(0x0378dce8u, detail::addOffset(entry.ptr(), 0x50),
                                  detail::ptrOf(mActor), 0u);

            detail::vcallAt<void>(&mCameraSet_m, 0x4, 0x1c);
            const u32 entry_cstr_addr = detail::readField<u32>(entry.ptr(), 0x0);
            const u32 cam_cstr_addr = detail::readField<u32>(this, 0x20);
            if (entry_cstr_addr != cam_cstr_addr) {
                detail::vcallAt<void>(&mCameraSet_m, 0x4, 0x1c);
                const char* cam_cstr = detail::readPtr<const char>(this, 0x20);
                s32 len = calcAreaRootSafeStringLen(cam_cstr, nul);
                const s32 buf_size = detail::readField<s32>(entry.ptr(), 0x8);
                if (len >= buf_size)
                    len = buf_size - 1;
                char* entry_cstr = detail::readPtr<char>(entry.ptr(), 0x0);
                botw::abi::call<void>(0x0200bfccu, entry_cstr, cam_cstr, static_cast<u32>(len), 0u);
                entry_cstr[len] = static_cast<char>(nul);
            }

            detail::writeField<u32>(entry.ptr(), 0x4c,
                                    detail::readField<u32>(detail::ptrOf(mCameraPriority_m), 0x0));

            botw::GuestLocal<AreaRootHandle> tmp_handle{};
            botw::abi::call<void>(0x02e57cb8u, mgr, tmp_handle.ptr());
            botw::abi::call<void>(0x02c0dfd0u, tmp_handle.ptr(), entry.ptr());
            botw::abi::call<void>(0x031f9d70u, tmp_handle.ptr(), 2u);
            botw::abi::call<void>(0x0378da14u, detail::addOffset(entry.ptr(), 0x50));
        }
        detail::vcallAt<void>(actor, 0xe8, 0x35c);
    }

    if (detail::readField<u8>(this, 0x5c) == 1u &&
        botw::abi::call<u32>(0x02d3be6cu, out_handle.ptr()) != 0u) {
        if (detail::readField<u8>(detail::ptrOf(mAutoSave_m), 0) != 0u)
            botw::abi::call<void>(0x020e00d8u, this);
        detail::writeField<u8>(this, 0x5c, 2u);
    }

    const char* map_cstr = mWarpDestMapName_m.cstr();
    const char* pos_cstr = mWarpDestPosName_m.cstr();
    if (map_cstr && static_cast<u8>(*map_cstr) != nul && pos_cstr &&
        static_cast<u8>(*pos_cstr) != nul) {
        botw::abi::call<void>(0x02c3bdb0u, &mWarpDestMapName_m, &mWarpDestPosName_m, -1, 0u);
        botw::abi::call<void>(0x031f9d70u, out_handle.ptr(), 2u);
        return;
    }

    botw::abi::call<void>(0x031f9d70u, out_handle.ptr(), 2u);
}

BOTW_EXPORT(0x020dfd40, &AreaRoot::construct);
BOTW_EXPORT(0x020dffa8, &AreaRoot::init_);
BOTW_EXPORT(0x020e0154, &AreaRoot::calc_);
BOTW_EXPORT(0x020e0b20, &AreaRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020e0bdc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020e071c, &AreaRoot::loadParams_);

} // namespace uking::action
