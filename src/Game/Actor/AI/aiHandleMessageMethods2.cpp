// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool handleMessage_GiantSleepReaction(ksys::act::ai::Ai* self, const ksys::Message* message) {
    auto* res = virtualCall<void*>(message, 0x0u, 3u, message);
    if (static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) != 0x3000015u) {
        auto* res_2 = virtualCall<void*>(message, 0x0u, 3u);
        if (!(static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u)) != 0x3000016u)) {
            fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
        }
    } else {
        fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x0u);
    }
    return false;
}

bool handleMessage_KeeseNormal(ksys::act::ai::Ai* self, const ksys::Message* message) {
    const u32 res = virtualCall<u32>(self, 0xcu, 5u, message);
    if (res == 0) {
        const bool is_cur_2 = aiIsCurrentChildRaw(
            self,
            rodataStr<0x101163dcu>("\xe3\x81\xb6\xe3\x82\x89\xe3\x81\x95\xe3\x81\x8c\xe3\x82\x8a"));
        if (!is_cur_2) {
            const u32 res_3 = botw::abi::call<u32>(0x025c6f80u, self, message);
            return (res_3 != 0);
        } else {
            return false;
        }
    } else {
        const u32 res_4 =
            botw::abi::call<u32>(0x02b33cd4u, (reinterpret_cast<u8*>(self) + 0x2acu), message);
        if (res_4 == 0) {
            const bool is_cur_5 = aiIsCurrentChildRaw(
                self, rodataStr<0x101163dcu>(
                          "\xe3\x81\xb6\xe3\x82\x89\xe3\x81\x95\xe3\x81\x8c\xe3\x82\x8a"));
            if (!is_cur_5) {
                const u32 res_6 = botw::abi::call<u32>(0x025c6f80u, self, message);
                return (res_6 != 0);
            } else {
                return false;
            }
        } else {
            const bool is_cur_7 = aiIsCurrentChildRaw(
                self, rodataStr<0x101163dcu>(
                          "\xe3\x81\xb6\xe3\x82\x89\xe3\x81\x95\xe3\x81\x8c\xe3\x82\x8a"));
            if (is_cur_7) {
                return false;
            } else {
                return true;
            }
        }
    }
}

bool handleMessage_LinkageEnemyNormal(ksys::act::ai::Ai* self, const ksys::Message* message) {
    const u32 res = virtualCall<u32>(self, 0xcu, 5u, message);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x025c6f80u, self, message);
        return (res_2 != 0);
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x02b33cd4u, (reinterpret_cast<u8*>(self) + 0x2a4u), message);
        if (res_3 == 0) {
            const u32 res_4 = botw::abi::call<u32>(0x025c6f80u, self, message);
            return (res_4 != 0);
        } else {
            return true;
        }
    }
}

bool handleMessage_LynelTackleMove(ksys::act::ai::Ai* self, const ksys::Message* message) {
    auto* res = virtualCall<void*>(message, 0x0u, 3u, message);
    if (static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) != 0x3000003u) {
        auto* res_2 = virtualCall<void*>(message, 0x0u, 3u);
        if (!(static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u)) != 0x3000004u)) {
            botw::abi::call<void>(0x02753294u, self);
        }
    } else {
        botw::abi::call<void>(0x02753db4u, self);
    }
    return false;
}

bool handleMessage_MessageReceiveCheckEveryFrame(ksys::act::ai::Ai* self,
                                                 const ksys::Message* message) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) != 0) {
        return false;
    } else {
        auto* res = virtualCall<void*>(message, 0x0u, 3u, message);
        if (static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) != 0x3000009u) {
            return false;
        } else {
            fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
            return true;
        }
    }
}

bool handleMessage_PlayASSwitch(ksys::act::ai::Ai* self, const ksys::Message* message) {
    auto* res = virtualCall<void*>(message, 0x0u, 3u, message);
    if (!(static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) != 0x3000009u)) {
        fieldAt<u8>(self, 0x98u) = static_cast<u8>(0x1u);
    }
    const u32 res_2 = botw::abi::call<u32>(0x028a5080u, self, message);
    return (res_2 != 0);
}

bool handleMessage_ReuseBulletPartsRoot(ksys::act::ai::Ai* self, const ksys::Message* message) {
    auto* res = virtualCall<void*>(message, 0x0u, 3u, message);
    if (static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) != 0x3000007u) {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b3809cu, (reinterpret_cast<u8*>(self) + 0x20u), message);
        if (res_2 == 0) {
            return false;
        } else {
            fieldAt<u8>(self, 0x54u) = static_cast<u8>(0x1u);
            return true;
        }
    } else {
        botw::abi::call<void>(0x02874d98u, self);
        return true;
    }
}

bool handleMessage_StalPartRoot(ksys::act::ai::Ai* self, const ksys::Message* message) {
    auto* res = virtualCall<void*>(message, 0x0u, 3u, message);
    if (!(static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) != 0x3000003u)) {
        botw::abi::call<void>(0x028fed24u, self, 0x0u);
    }
    return false;
}

BOTW_EXPORT(0x02658544, &handleMessage_GiantSleepReaction);
BOTW_EXPORT(0x026e1cc0, &handleMessage_KeeseNormal);
BOTW_EXPORT(0x0273019c, &handleMessage_LinkageEnemyNormal);
BOTW_EXPORT(0x02754080, &handleMessage_LynelTackleMove);
BOTW_EXPORT(0x02762384, &handleMessage_MessageReceiveCheckEveryFrame);
BOTW_EXPORT(0x027e90e8, &handleMessage_PlayASSwitch);
BOTW_EXPORT(0x028750e8, &handleMessage_ReuseBulletPartsRoot);
BOTW_EXPORT(0x028ff290, &handleMessage_StalPartRoot);

} // namespace uking::ai
