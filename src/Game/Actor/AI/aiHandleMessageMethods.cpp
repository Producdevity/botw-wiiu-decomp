// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool handleMessage_CommonPickedItem(ksys::act::ai::Ai* self, const ksys::Message* message) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100dd370u>("\xe9\x80\x9a\xe5\xb8\xb8"));
    if (!is_cur) {
        return false;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b62c58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            const u32 res_3 =
                botw::abi::call<u32>(0x02957474u, message, (reinterpret_cast<u8*>(self) + 0x48u),
                                     static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
            return (res_3 != 0);
        } else {
            return true;
        }
    }
}

bool handleMessage_EnemyWarnNoticeSelect(ksys::act::ai::Ai* self, const ksys::Message* message) {
    const u32 res =
        botw::abi::call<u32>(0x02b33a1cu, (reinterpret_cast<u8*>(self) + 0x6cu), message);
    if (res == 0) {
        return false;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0378daccu, (reinterpret_cast<u8*>(self) + 0x90u),
                                               static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)));
        if (res_2 == 0) {
            return false;
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xacu))) != 2) {
                return false;
            } else {
                fieldAt<u8>(self, 0xccu) = static_cast<u8>(0x1u);
                return true;
            }
        }
    }
}

bool handleMessage_GambleTreasureBoxRoot(ksys::act::ai::Ai* self, const ksys::Message* message) {
    const bool is_cur = aiIsCurrentChildRaw(
        self, rodataStr<0x100fb1dcu>(
                  "\xe3\x82\xaf\xe3\x83\xad\xe3\x83\xbc\xe3\x82\xba\xe5\xbe\x85\xe6\xa9\x9f"));
    if (!is_cur) {
        return false;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b3637cu, (reinterpret_cast<u8*>(self) + 0x28u), message);
        if (res_2 == 0) {
            return false;
        } else {
            return true;
        }
    }
}

bool handleMessage_GuardianMiniBlownOff(ksys::act::ai::Ai* self, const ksys::Message* message) {
    const u32 res =
        botw::abi::call<u32>(0x02b333e8u, (reinterpret_cast<u8*>(self) + 0x2cu), message);
    if (res == 0) {
        return false;
    } else {
        if (fieldAt<u8>(self, 0x60u) == 0) {
            return false;
        } else {
            aiSetFinished(self);
            return true;
        }
    }
}

bool handleMessage_GyroActivateTerminal(ksys::act::ai::Ai* self, const ksys::Message* message) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x1010d4ecu>("\xe5\xbe\x85\xe6\xa9\x9f"));
    if (!is_cur) {
        return false;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b343fcu, (reinterpret_cast<u8*>(self) + 0x20u), message);
        if (res_2 == 0) {
            return false;
        } else {
            return true;
        }
    }
}

bool handleMessage_PreyNormal(ksys::act::ai::Ai* self, const ksys::Message* message) {
    if (fieldAt<u8>(self, 0x184u) != 0) {
        if (fieldAt<u8>(self, 0x218u) != 0) {
            return false;
        } else {
            if ((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                 0x8000000u) != 0) {
                return false;
            } else {
                const u32 res = botw::abi::call<u32>(
                    0x02b33858u, (reinterpret_cast<u8*>(self) + 0x1fcu), message);
                if (res == 0) {
                    return false;
                } else {
                    return true;
                }
            }
        }
    } else {
        if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0x8000000u) != 0) {
            if (fieldAt<u8>(self, 0x218u) != 0) {
                return false;
            } else {
                if ((static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                     0x8000000u) != 0) {
                    return false;
                } else {
                    const u32 res_2 = botw::abi::call<u32>(
                        0x02b33858u, (reinterpret_cast<u8*>(self) + 0x1fcu), message);
                    if (res_2 == 0) {
                        return false;
                    } else {
                        return true;
                    }
                }
            }
        } else {
            if ((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                 0x2000000u) != 0) {
                if (fieldAt<u8>(self, 0x218u) != 0) {
                    return false;
                } else {
                    if ((static_cast<u32>(
                             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                         0x8000000u) != 0) {
                        return false;
                    } else {
                        const u32 res_3 = botw::abi::call<u32>(
                            0x02b33858u, (reinterpret_cast<u8*>(self) + 0x1fcu), message);
                        if (res_3 == 0) {
                            return false;
                        } else {
                            return true;
                        }
                    }
                }
            } else {
                const u32 res_4 = botw::abi::call<u32>(
                    0x02b33cd4u, (reinterpret_cast<u8*>(self) + 0x168u), message);
                if (res_4 != 0) {
                    return true;
                } else {
                    if (fieldAt<u8>(self, 0x218u) != 0) {
                        return false;
                    } else {
                        if ((static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                             0x8000000u) != 0) {
                            return false;
                        } else {
                            const u32 res_5 = botw::abi::call<u32>(
                                0x02b33858u, (reinterpret_cast<u8*>(self) + 0x1fcu), message);
                            if (res_5 == 0) {
                                return false;
                            } else {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
}

bool handleMessage_PriestBossCloneBulletRoot(ksys::act::ai::Ai* self,
                                             const ksys::Message* message) {
    const u32 res =
        botw::abi::call<u32>(0x02b36ea0u, (reinterpret_cast<u8*>(self) + 0x40u), message);
    return ((res ^ 0x1u) != 0);
}

bool handleMessage_PriestBossGiantDownSeq(ksys::act::ai::Ai* self, const ksys::Message* message) {
    if (fieldAt<u8>(self, 0x84u) != 0) {
        return false;
    } else {
        const u32 res =
            botw::abi::call<u32>(0x02b37068u, (reinterpret_cast<u8*>(self) + 0x68u), message);
        if (res == 0) {
            return false;
        } else {
            return true;
        }
    }
}

bool handleMessage_PriestBossGiantStageRotate(ksys::act::ai::Ai* self,
                                              const ksys::Message* message) {
    if (fieldAt<u8>(self, 0x70u) != 0) {
        return false;
    } else {
        const u32 res =
            botw::abi::call<u32>(0x02b37068u, (reinterpret_cast<u8*>(self) + 0x54u), message);
        if (res == 0) {
            return false;
        } else {
            return true;
        }
    }
}

bool handleMessage_SleepBedRoot(ksys::act::ai::Ai* self, const ksys::Message* message) {
    if (fieldAt<u8>(self, 0x3cu) != 0) {
        return false;
    } else {
        const bool is_cur = aiIsCurrentChildRaw(self, rodataStr<0x1015bbf8u>("Wait"));
        if (!is_cur) {
            return false;
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x02b343fcu, (reinterpret_cast<u8*>(self) + 0x20u), message);
            return (res_2 != 0);
        }
    }
}

bool handleMessage_TrolleyRoot(ksys::act::ai::Ai* self, const ksys::Message* message) {
    if (!(fieldAt<u8>(self, 0x64u) != 0)) {
        botw::abi::call<void>(0x02b33cd4u, (reinterpret_cast<u8*>(self) + 0x48u), message);
    }
    return false;
}

bool handleMessage_WarpActivateTerminal(ksys::act::ai::Ai* self, const ksys::Message* message) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
        const u32 res = botw::abi::call<u32>(0x0296927cu, self);
        if (res == 0) {
            return false;
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x02b344f4u, (reinterpret_cast<u8*>(self) + 0x38u), message);
            if (res_2 == 0) {
                return false;
            } else {
                return true;
            }
        }
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x02969794u, self);
        if (res_3 != 0) {
            return true;
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x0296927cu, self);
            if (res_4 == 0) {
                return false;
            } else {
                const u32 res_5 = botw::abi::call<u32>(
                    0x02b344f4u, (reinterpret_cast<u8*>(self) + 0x38u), message);
                if (res_5 == 0) {
                    return false;
                } else {
                    return true;
                }
            }
        }
    }
}

BOTW_EXPORT(0x02551360, &handleMessage_CommonPickedItem);
BOTW_EXPORT(0x0260252c, &handleMessage_EnemyWarnNoticeSelect);
BOTW_EXPORT(0x0262b538, &handleMessage_GambleTreasureBoxRoot);
BOTW_EXPORT(0x02688840, &handleMessage_GuardianMiniBlownOff);
BOTW_EXPORT(0x026a5f90, &handleMessage_GyroActivateTerminal);
BOTW_EXPORT(0x027f63c0, &handleMessage_PreyNormal);
BOTW_EXPORT(0x028145fc, &handleMessage_PriestBossCloneBulletRoot);
BOTW_EXPORT(0x0281dfa4, &handleMessage_PriestBossGiantDownSeq);
BOTW_EXPORT(0x02822410, &handleMessage_PriestBossGiantStageRotate);
BOTW_EXPORT(0x028e757c, &handleMessage_SleepBedRoot);
BOTW_EXPORT(0x029436b4, &handleMessage_TrolleyRoot);
BOTW_EXPORT(0x029698b0, &handleMessage_WarpActivateTerminal);

} // namespace uking::ai
