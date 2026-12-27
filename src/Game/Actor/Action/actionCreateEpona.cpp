// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateEpona.h"

#include <bit>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "random/seadRandom.h"

namespace uking::action {

namespace {

struct CreateEponaSpawnArg {
    be<u32> header;
    u8 buf[0xc4];
    be<u32> vtbl;
};
BOTW_CHECK_SIZE(CreateEponaSpawnArg, 0xcc);

} // namespace

CreateEpona* CreateEpona::construct(CreateEpona* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CreateEpona*>(detail::allocObject(0x14cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1002df0cu);

    for (s32 off = 0x10; off < 0x20; off += 4)
        detail::writeField<u32>(self, off, 0u);

    botw::abi::call<void>(0x02022554u, detail::addOffset(self, 0x20), 0x120u);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    for (s32 off = 0x28; off < 0x100; ++off)
        detail::writeField<u8>(self, off, 0u);
    detail::writeField<u32>(self, 0x100, 0u);

    detail::writeField<u32>(self, 0x104, detail::guestAddrOf(detail::addOffset(self, 0x110)));
    detail::writeGuestPtr(self, 0x108, 0x10263910u);
    detail::writeField<u32>(self, 0x10c, 0x30u);
    detail::writeGuestPtr(self, 0x108, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, detail::addOffset(self, 0x104));
    detail::writeGuestPtr(self, 0x108, 0x1002dd58u);
    detail::writeField<u8>(self, 0x110, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(self, 0x108, 0x1002dd88u);

    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x140));
    detail::writeField<u32>(self, 0x148, 0u);
    return self;
}

bool CreateEpona::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d58u, 0x10487d5cu, 0x1002ddc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002dd38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002dd28u>>(type);
}

bool CreateEpona::init_(sead::Heap* heap) { return true; }

void CreateEpona::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* player = detail::readGlobalPtr(0x104634acu);
    detail::copyWords(detail::fieldPtr(this, 0x20), detail::fieldPtr(player, 0xe0), 57u);

    char* dst = detail::readPtr<char>(this, 0x104);
    void* player_str = detail::fieldPtr(player, 0x1c4);
    detail::vcallAt<void>(player_str, 0x4, 0x1c);
    const char* src = detail::readPtr<const char>(player, 0x1c4);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    if (dst != src) {
        detail::vcallAt<void>(player_str, 0x4, 0x1c);
        const char* cur_src = detail::readPtr<const char>(player, 0x1c4);
        s32 len = 0;
        while (static_cast<u8>(cur_src[len]) != nul) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 cap = detail::readField<s32>(this, 0x10c);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(0x0200bfccu, dst, src, static_cast<u32>(len), 0u);
        detail::writeField<u8>(dst, len, nul);
    }

    if (detail::readField<u8>(detail::readPtr(this, 0x104), 0) == nul) {
        setFailed();
        return;
    }

    botw::GuestLocal<be<u8>> flag1(0u);
    botw::GuestLocal<sead::SafeString> key1(detail::globalPtr<const char>(0x1002de6cu));
    void* gdm1 = detail::readGlobalPtr(0x1046d5b0u);
    const s32 ok1 =
        botw::abi::call<s32>(0x0320fa14u, detail::readPtr(detail::readPtr(gdm1, 0x710), 0),
                             flag1.ptr(), key1.ptr(), detail::readField<u8>(gdm1, 0x714), 1u);
    if (ok1 != 0 && static_cast<u8>(*flag1) == 0u) {
        setFailed();
        return;
    }

    botw::GuestLocal<be<u8>> flag2(0u);
    botw::GuestLocal<sead::SafeString> key2(detail::globalPtr<const char>(0x1002de80u));
    void* gdm2 = detail::readGlobalPtr(0x1046d5b0u);
    const s32 ok2 =
        botw::abi::call<s32>(0x0320fa14u, detail::readPtr(detail::readPtr(gdm2, 0x710), 0),
                             flag2.ptr(), key2.ptr(), detail::readField<u8>(gdm2, 0x714), 1u);
    if (ok2 != 0 && static_cast<u8>(*flag2) != 0u) {
        setFailed();
        return;
    }

    if (botw::abi::call<s32>(0x029e9334u, detail::readGlobalPtr(0x104634acu),
                             detail::fieldPtr(this, 0x20), 0u) != 0 &&
        botw::abi::call<s32>(0x029ef018u, detail::readGlobalPtr(0x104634acu)) == 0) {
        setFailed();
        return;
    }

    void* horse_mgr = detail::readGlobalPtr(0x1046d780u);
    if (horse_mgr == nullptr ||
        botw::abi::call<s32>(0x03317748u, horse_mgr, detail::fieldPtr(this, 0x104)) != 0) {
        const u32 r = detail::readGlobalPtr<sead::Random>(0x1046c948u)->getU32();
        const f32 rnd =
            std::bit_cast<f32>((r >> 9) | 0x3f800000u) - detail::readGlobal<f32>(0x1002de58u);
        if (!(rnd < static_cast<f32>(*detail::ptrOf(mCreateStartRate_s))) &&
            botw::abi::call<s32>(0x029ef018u, detail::readGlobalPtr(0x104634acu)) == 0) {
            setFailed();
            return;
        }
    }

    if (void* g_47be88 = detail::readGlobalPtr(0x1047be88u)) {
        const u32 zone = botw::abi::call<u32>(
            0x036728c0u, g_47be88, detail::fieldPtr(detail::readGlobalPtr(0x104634acu), 0x58));
        if ((zone >= 5u && zone <= 7u) || zone == 13u || zone == 14u || zone == 17u ||
            zone == 19u) {
            setFailed();
            return;
        }
    }

    if (horse_mgr != nullptr &&
        botw::abi::call<s32>(0x03317898u, horse_mgr, detail::fieldPtr(this, 0x104)) == 0) {
        setFailed();
        return;
    }

    if (detail::readPtr(this, 0x148) != nullptr)
        return;

    void* mgr_fe50 = detail::readGlobalPtr(0x1046fe50u);
    void* heap_158 = detail::readPtr(detail::readPtr(mgr_fe50, 0x20), 0x158);
    void* search = detail::vcallAt<void*>(heap_158, 0x0c, 0x34, 0x40u, 4u);
    if (search == nullptr) {
        detail::writePtr(this, 0x148, nullptr);
        setFailed();
        return;
    }

    const u32 f_de5c = detail::readGlobal<u32>(0x1002de5cu);
    detail::writeField<u8>(search, 0x01, 0u);
    detail::writeField<u8>(search, 0x00, 0u);
    detail::writeGuestPtr(search, 0x04, 0x1002de00u);
    detail::writeGuestPtr(search, 0x08, 0x1002de30u);
    detail::copyWords(detail::fieldPtr(search, 0x0c), detail::globalPtr(0x10549dd0u), 3u);
    detail::writeField<u8>(search, 0x20, 0xffu);
    detail::writeField<u32>(search, 0x18, f_de5c);
    detail::writeField<u32>(search, 0x1c, f_de5c);
    detail::writeField<u32>(search, 0x24, f_de5c);

    detail::writeField<u32>(search, 0x2c, f_de5c);
    detail::writeGuestPtr(search, 0x04, 0x102b04a0u);
    detail::writeGuestPtr(search, 0x08, 0x102b04d0u);
    detail::writeField<u32>(search, 0x28, 1u);
    detail::writeField<u32>(search, 0x30, f_de5c);

    if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
        detail::writeGlobal<u32>(0x10485d38u, 1u);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    const u32 nan_bits = detail::readGlobal<u32>(0x10486b1cu);
    detail::writeField<u32>(search, 0x34, nan_bits);
    detail::writeField<u32>(search, 0x38, nan_bits);
    detail::writeField<u32>(search, 0x3c, nan_bits);
    detail::writePtr(this, 0x148, search);

    void* cur_player = detail::readGlobalPtr(0x104634acu);
    detail::writeField<u32>(search, 0x0c, detail::readField<u32>(cur_player, 0x58));
    detail::writeField<u32>(search, 0x10, detail::readField<u32>(cur_player, 0x5c));
    detail::writeField<u32>(search, 0x14, detail::readField<u32>(cur_player, 0x60));

    void* search_cur = detail::readPtr(this, 0x148);
    detail::writeField<u32>(search_cur, 0x18,
                            detail::readField<u32>(detail::ptrOf(mAreaSearchRadius_s), 0));
    detail::writeField<f32>(detail::readPtr(this, 0x148), 0x1c,
                            static_cast<f32>(*detail::ptrOf(mAreaSearchCharacterRadius_s)));
    detail::writeField<u8>(detail::readPtr(this, 0x148), 0x20, 0u);
    detail::writeField<u32>(detail::readPtr(this, 0x148), 0x24,
                            detail::readGlobal<u32>(0x1002de68u));
    detail::writeField<u32>(detail::readPtr(this, 0x148), 0x28, 1u);
    detail::writeField<u32>(detail::readPtr(this, 0x148), 0x30,
                            detail::readField<u32>(detail::ptrOf(mAreaThreshold_s), 0));
    botw::abi::call<void>(0x03479bd0u, detail::readGlobalPtr(0x1046fe50u),
                          detail::readPtr(this, 0x148));
}

void CreateEpona::calc_() {
    if (detail::readField<u32>(this, 0x140) == 0u && detail::readField<u8>(this, 0x144) == 0u) {
        void* search = detail::readPtr(this, 0x148);
        if (search == nullptr || detail::readField<s8>(search, 0x0) != 2)
            return;

        if (detail::readField<f32>(search, 0x2c) < detail::readField<f32>(search, 0x30)) {
            setFailed();
            botw::abi::call<void>(0x03479bc8u, detail::readGlobalPtr(0x1046fe50u),
                                  detail::readPtr(this, 0x148));
            detail::writePtr(this, 0x148, nullptr);
            return;
        }

        botw::GuestLocal<sead::Vector3f> spawn_pos;
        detail::copyWords(spawn_pos.ptr(), detail::fieldPtr(search, 0x34), 3u);

        botw::GuestLocal<detail::LocalStorage<0x98>> raycast{};
        botw::GuestLocal<be<s32>> layer(15);
        botw::abi::call<void>(0x034cc1f8u, raycast.ptr(), 0u, layer.ptr());
        for (s32 id : {2, 8, 9}) {
            *layer = id;
            botw::abi::call<void>(0x034c9b4cu, raycast.ptr(), layer.ptr());
        }

        const f32 offset = detail::readGlobal<f32>(0x1002de68u);
        botw::GuestLocal<sead::Vector3f> ray_pt;
        detail::writeField<u32>(ray_pt.ptr(), 0x0, detail::readField<u32>(spawn_pos.ptr(), 0x0));
        ray_pt->y = static_cast<f32>(spawn_pos->y) + offset;
        detail::writeField<u32>(ray_pt.ptr(), 0x8, detail::readField<u32>(spawn_pos.ptr(), 0x8));
        botw::abi::call<void>(0x034c9dbcu, raycast.ptr(), ray_pt.ptr());

        detail::writeField<u32>(ray_pt.ptr(), 0x0, detail::readField<u32>(spawn_pos.ptr(), 0x0));
        ray_pt->y = static_cast<f32>(spawn_pos->y) - offset;
        detail::writeField<u32>(ray_pt.ptr(), 0x8, detail::readField<u32>(spawn_pos.ptr(), 0x8));
        botw::abi::call<void>(0x034c9dd8u, raycast.ptr(), ray_pt.ptr());

        if (botw::abi::call<s32>(0x034cc2ccu, raycast.ptr(), 0u) != 0)
            botw::abi::call<void>(0x034c9f68u, raycast.ptr(), spawn_pos.ptr());
        botw::abi::call<void>(0x034cc278u, raycast.ptr(), 2u);

        botw::GuestLocal<CreateEponaSpawnArg> spawn_arg{};
        spawn_arg->header = 0u;
        spawn_arg->vtbl = 0x1002ddd0u;
        botw::abi::call<void>(0x031f9818u, spawn_arg->buf);
        botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(0x1002de98u));
        botw::abi::call<void>(0x031f9870u, spawn_arg->buf, spawn_pos.ptr(), key.ptr(), 0xcu, 4u);

        void* heap_10 = detail::readPtr(detail::readGlobalPtr(0x10463f6cu), 0x10);
        botw::abi::call<void>(0x037b5e8cu, detail::readGlobalPtr(0x1047c2b8u),
                              detail::globalPtr(0x1002de9cu), heap_10,
                              detail::fieldPtr(this, 0x140), spawn_arg.ptr(), 0u, 2u);
        botw::abi::call<void>(0x03479bc8u, detail::readGlobalPtr(0x1046fe50u),
                              detail::readPtr(this, 0x148));
        detail::writePtr(this, 0x148, nullptr);
        return;
    }

    if (botw::abi::call<s32>(0x0378c788u, detail::fieldPtr(this, 0x140)) != 0) {
        void* actor = botw::abi::call<void*>(0x0378c87cu, detail::fieldPtr(this, 0x140));
        if (detail::readGlobal<u32>(0x1048688cu) == 0u) {
            detail::writeGlobal<u32>(0x1048688cu, 1u);
            detail::writeGlobal<u32>(0x104868f0u, 0x1002de48u);
        }
        if (actor != nullptr &&
            detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104868f0u)) != 0u) {
            if (void* horse_mgr = detail::readGlobalPtr(0x1046d780u)) {
                botw::abi::call<void>(0x03317bc8u, horse_mgr, actor, detail::fieldPtr(this, 0x104));
            }
            botw::abi::call<void>(0x0378c980u, detail::fieldPtr(this, 0x140));
            botw::abi::call<void>(0x029ea398u, detail::readGlobalPtr(0x104634acu),
                                  detail::fieldPtr(this, 0x20));
            setFinished();
            return;
        }
        botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x140));
        setFailed();
        return;
    }

    if (botw::abi::call<s32>(0x0378c7b0u, detail::fieldPtr(this, 0x140)) != 0) {
        botw::abi::call<void>(0x0378c840u, detail::fieldPtr(this, 0x140));
        setFailed();
    }
}

void CreateEpona::loadParams_() {
    getStaticParam(&mAreaSearchCharacterRadius_s, "AreaSearchCharacterRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mAreaSearchRadius_s, "AreaSearchRadius");
    getStaticParam(&mCreateStartRate_s, "CreateStartRate");
}

void CreateEpona::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x140);
    if (val_1 != 0) {
        botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x140));
        u32 val_2 = detail::readField<u32>(this, 0x148);
        if (val_2 == 0) {
            return;
        }
        auto* gval_3 = detail::readGlobalPtr(0x1046fe50u);
        botw::abi::call<void>(0x03479bc8u, gval_3, val_2);
        return;
    } else {
        u8 val_4 = detail::readField<u8>(this, 0x144);
        if (val_4 == 0) {
            u32 val_5 = detail::readField<u32>(this, 0x148);
            if (val_5 == 0) {
                return;
            }
            auto* gval_6 = detail::readGlobalPtr(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_6, val_5);
            return;
        } else {
            botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x140));
            u32 val_7 = detail::readField<u32>(this, 0x148);
            if (val_7 == 0) {
                return;
            }
            auto* gval_8 = detail::readGlobalPtr(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_8, val_7);
            return;
        }
    }
}

BOTW_EXPORT(0x0214bdb8, &CreateEpona::construct);
BOTW_EXPORT(0x0214c010, &CreateEpona::enter_);
BOTW_EXPORT(0x0214c5cc, &CreateEpona::calc_);
BOTW_EXPORT(0x0214c93c, &CreateEpona::leave_);
BOTW_EXPORT(0x0214cddc, &CreateEpona::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0214c008, &CreateEpona::init_);
BOTW_EXPORT(0x0214c99c, &CreateEpona::loadParams_);

} // namespace uking::action
