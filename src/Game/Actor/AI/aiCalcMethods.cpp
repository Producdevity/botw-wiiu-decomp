// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void calc_AddDemoCall(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x58u) != 0)) {
        const u32 res = botw::abi::call<u32>(0x024bf248u, self);
        fieldAt<u8>(self, 0x58u) = static_cast<u8>(res);
    }
}

void calc_AmbushableWeaponShoot(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100c8dc4u>("\xe6\x8a\x95\xe6\x93\xb2"));
    if (is_cur) {
        auto* res_2 = botw::abi::call<void*>(0x02c19610u);
        virtualCall<void>(res_2, 0x4u, 2u);
        const u32 res_3 =
            botw::abi::call<u32>(0x037a7ef0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u)));
        if (res_3 != 0) {
            botw::abi::call<void>(0x034a9cb8u, res_3,
                                  (static_cast<f32>(fieldAt<be<f32>>(
                                       rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u)) *
                                   1.5f));
        }
        const u32 res_4 =
            botw::abi::call<u32>(0x02c19808u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_4 != 0) {
            botw::abi::call<void>(0x024cb4ecu, self);
        }
    }
}

void calc_AroundEnemyCheckSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFailed(child_3);
        if (flag_4) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_ArrowDelete(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        botw::abi::call<void>(0x024e5838u, self);
        return;
    } else {
        const bool flag_3 = aiIsChildFailed(child);
        if (!flag_3) {
            aiIsChildChangeable(child);
            return;
        } else {
            botw::abi::call<void>(0x024e5838u, self);
            return;
        }
    }
}

void calc_AssassinBossEscapeFromTarget(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child != nullptr) {
        const bool flag_2 = aiIsChildFinished(child);
        if (flag_2) {
            const bool is_cur_3 = aiIsCurrentChildRaw(
                self,
                rodataStr<0x100cda64u>(
                    "\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5\x8b\x95\xe5\xae\x8c\xe4\xba\x86"));
            if (!is_cur_3) {
                const u32 res_4 = botw::abi::call<u32>(0x028a3188u, self);
                if (res_4 != 0) {
                    const bool is_cur_5 = aiIsCurrentChildRaw(
                        self, rodataStr<0x100cda78u>("\xe5\xbe\x8c\xe9\x80\x80\xe4\xb8\x8d\xe8\x83"
                                                     "\xbd\xe7\xa7\xbb\xe5\x8b\x95"));
                    if (!is_cur_5) {
                        const bool is_cur_6 = aiIsCurrentChildRaw(
                            self, rodataStr<0x100cda64u>("\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5"
                                                         "\x8b\x95\xe5\xae\x8c\xe4\xba\x86"));
                        if (!(is_cur_6)) {
                            botw::abi::call<void>(0x028a31c4u, self);
                        }
                        return;
                    } else {
                        aiSetFinished(self);
                        return;
                    }
                } else {
                    const bool is_cur_7 = aiIsCurrentChildRaw(
                        self, rodataStr<0x100cda78u>("\xe5\xbe\x8c\xe9\x80\x80\xe4\xb8\x8d\xe8\x83"
                                                     "\xbd\xe7\xa7\xbb\xe5\x8b\x95"));
                    if (!is_cur_7) {
                        const bool is_cur_8 = aiIsCurrentChildRaw(
                            self, rodataStr<0x100cda64u>("\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5"
                                                         "\x8b\x95\xe5\xae\x8c\xe4\xba\x86"));
                        if (!(is_cur_8)) {
                            botw::abi::call<void>(0x028a31c4u, self);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x028a2f98u, self);
                        return;
                    }
                }
            } else {
                const bool flag_9 = aiIsChildFinished(child);
                if (!flag_9) {
                    aiSetFailed(self);
                } else {
                    aiSetFinished(self);
                }
                const bool is_cur_10 = aiIsCurrentChildRaw(
                    self, rodataStr<0x100cda64u>("\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5\x8b\x95"
                                                 "\xe5\xae\x8c\xe4\xba\x86"));
                if (!(is_cur_10)) {
                    botw::abi::call<void>(0x028a31c4u, self);
                }
                return;
            }
        } else {
            const bool flag_11 = aiIsChildFailed(child);
            if (!flag_11) {
                aiIsChildChangeable(child);
                const bool is_cur_13 = aiIsCurrentChildRaw(
                    self, rodataStr<0x100cda64u>("\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5\x8b\x95"
                                                 "\xe5\xae\x8c\xe4\xba\x86"));
                if (!(is_cur_13)) {
                    botw::abi::call<void>(0x028a31c4u, self);
                }
                return;
            } else {
                const bool is_cur_14 = aiIsCurrentChildRaw(
                    self, rodataStr<0x100cda64u>("\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5\x8b\x95"
                                                 "\xe5\xae\x8c\xe4\xba\x86"));
                if (!is_cur_14) {
                    const u32 res_15 = botw::abi::call<u32>(0x028a3188u, self);
                    if (res_15 != 0) {
                        const bool is_cur_16 = aiIsCurrentChildRaw(
                            self, rodataStr<0x100cda78u>("\xe5\xbe\x8c\xe9\x80\x80\xe4\xb8\x8d\xe8"
                                                         "\x83\xbd\xe7\xa7\xbb\xe5\x8b\x95"));
                        if (!is_cur_16) {
                            const bool is_cur_17 = aiIsCurrentChildRaw(
                                self,
                                rodataStr<0x100cda64u>("\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5"
                                                       "\x8b\x95\xe5\xae\x8c\xe4\xba\x86"));
                            if (!(is_cur_17)) {
                                botw::abi::call<void>(0x028a31c4u, self);
                            }
                            return;
                        } else {
                            aiSetFinished(self);
                            return;
                        }
                    } else {
                        const bool is_cur_18 = aiIsCurrentChildRaw(
                            self, rodataStr<0x100cda78u>("\xe5\xbe\x8c\xe9\x80\x80\xe4\xb8\x8d\xe8"
                                                         "\x83\xbd\xe7\xa7\xbb\xe5\x8b\x95"));
                        if (!is_cur_18) {
                            const bool is_cur_19 = aiIsCurrentChildRaw(
                                self,
                                rodataStr<0x100cda64u>("\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5"
                                                       "\x8b\x95\xe5\xae\x8c\xe4\xba\x86"));
                            if (!(is_cur_19)) {
                                botw::abi::call<void>(0x028a31c4u, self);
                            }
                            return;
                        } else {
                            botw::abi::call<void>(0x028a2f98u, self);
                            return;
                        }
                    }
                } else {
                    const bool flag_20 = aiIsChildFinished(child);
                    if (!flag_20) {
                        aiSetFailed(self);
                    } else {
                        aiSetFinished(self);
                    }
                    const bool is_cur_21 = aiIsCurrentChildRaw(
                        self, rodataStr<0x100cda64u>("\xe5\xbe\x8c\xe9\x80\x80\xe7\xa7\xbb\xe5\x8b"
                                                     "\x95\xe5\xae\x8c\xe4\xba\x86"));
                    if (!(is_cur_21)) {
                        botw::abi::call<void>(0x028a31c4u, self);
                    }
                    return;
                }
            }
        }
    } else {
        aiSetFailed(self);
        return;
    }
}

void calc_AssassinBossFirstBattle(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildChangeable(child);
    if (!flag_2) {
        botw::abi::call<void>(0x02596facu, self);
        return;
    } else {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x100cdde8u>("\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83"));
        if (!is_cur_3) {
            botw::abi::call<void>(0x02596facu, self);
            return;
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x024edf80u, self);
            if (res_4 == 0) {
                botw::abi::call<void>(0x02596facu, self);
                return;
            } else {
                botw::abi::call<void>(0x024ee068u, self, 0x5u, 0x2du);
                virtualCall<void>(self, 0xcu, 36u);
                return;
            }
        }
    }
}

void calc_AssassinMiddleMagicAfter(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02921074u, self);
    const bool flag_2 = aiIsChildFinished(self);
    if (flag_2) {
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x1u);
    } else {
        const bool flag_3 = aiIsChildFailed(self);
        if (flag_3) {
            fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x1u);
        }
    }
}

void calc_BeamExplode(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028a2124u, self);
    auto* child_2 = self->vcallGetCurrentChild();
    if (child_2 != nullptr) {
        const bool flag_3 = aiIsChildFinished(child_2);
        if (flag_3) {
            const bool is_cur_4 =
                aiIsCurrentChildRaw(self, rodataStr<0x100d3220u>("\xe7\x88\x86\xe7\x99\xba"));
            if (is_cur_4) {
                botw::abi::call<void>(0x028a25d4u, self);
            }
        } else {
            const bool flag_5 = aiIsChildFailed(child_2);
            if (flag_5) {
                const bool is_cur_6 =
                    aiIsCurrentChildRaw(self, rodataStr<0x100d3220u>("\xe7\x88\x86\xe7\x99\xba"));
                if (is_cur_6) {
                    botw::abi::call<void>(0x028a25d4u, self);
                }
            } else {
                const bool flag_7 = aiIsChildChangeable(child_2);
                if (flag_7) {
                    const bool is_cur_8 = aiIsCurrentChildRaw(
                        self, rodataStr<0x100d3220u>("\xe7\x88\x86\xe7\x99\xba"));
                    if (is_cur_8) {
                        botw::abi::call<void>(0x028a25d4u, self);
                    }
                }
            }
        }
    }
}

void calc_BirdDead(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        aiSetFinished(self);
        return;
    } else {
        const bool flag_3 = aiIsChildFailed(child);
        if (!flag_3) {
            aiIsChildChangeable(child);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_ChangeWindTagRoot(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x03679320u,
                              static_cast<u32>(botw::global_at<be<u32>, 0x1047be88u>()));
        return;
    } else {
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 106u);
        botw::abi::call<void>(
            0x036792d4u, static_cast<u32>(botw::global_at<be<u32>, 0x1047be88u>()),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)),
            0x1u,
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
        return;
    }
}

void calc_ChemicalGiantArmorRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02652634u, self);
    if (!(fieldAt<u8>(self, 0x28u) == 0)) {
        botw::abi::call<void>(0x0253d340u, self);
    }
    const u32 res = botw::abi::call<u32>(0x0253d468u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0253d50cu, self);
        if (res_2 != 0) {
            botw::abi::call<void>(0x0253d4f0u, self, 0x0u);
        }
    } else {
        botw::abi::call<void>(0x0253d4f0u, self, 0x1u);
    }
}

void calc_ChildHaveSelect(ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)
        return;
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const u32 res_3 =
            botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_3 == 0) {
            const bool is_cur_4 = aiIsCurrentChildRaw(
                self, rodataStr<0x100da2bcu>("\xe5\xad\x90\xe6\x89\x80\xe6\x8c\x81"));
            if (is_cur_4) {
                botw::abi::call<void>(0x0254097cu, self, 0x0u);
            }
            return;
        } else {
            const bool is_cur_5 = aiIsCurrentChildRaw(
                self, rodataStr<0x100da2c8u>("\xe9\x9d\x9e\xe5\xad\x90\xe6\x89\x80\xe6\x8c\x81"));
            if (!is_cur_5)
                return;
            botw::abi::call<void>(0x0254096cu, self, 0x0u);
            return;
        }
    } else {
        const bool flag_6 = aiIsChildFailed(child);
        if (flag_6) {
            const u32 res_7 =
                botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_7 == 0) {
                const bool is_cur_8 = aiIsCurrentChildRaw(
                    self, rodataStr<0x100da2bcu>("\xe5\xad\x90\xe6\x89\x80\xe6\x8c\x81"));
                if (is_cur_8) {
                    botw::abi::call<void>(0x0254097cu, self, 0x0u);
                }
                return;
            } else {
                const bool is_cur_9 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x100da2c8u>("\xe9\x9d\x9e\xe5\xad\x90\xe6\x89\x80\xe6\x8c\x81"));
                if (!is_cur_9)
                    return;
                botw::abi::call<void>(0x0254096cu, self, 0x0u);
                return;
            }
        } else {
            const bool flag_10 = aiIsChildChangeable(child);
            if (!flag_10)
                return;
            const u32 res_11 =
                botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_11 == 0) {
                const bool is_cur_12 = aiIsCurrentChildRaw(
                    self, rodataStr<0x100da2bcu>("\xe5\xad\x90\xe6\x89\x80\xe6\x8c\x81"));
                if (is_cur_12) {
                    botw::abi::call<void>(0x0254097cu, self, 0x0u);
                }
                return;
            } else {
                const bool is_cur_13 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x100da2c8u>("\xe9\x9d\x9e\xe5\xad\x90\xe6\x89\x80\xe6\x8c\x81"));
                if (!is_cur_13)
                    return;
                botw::abi::call<void>(0x0254096cu, self, 0x0u);
                return;
            }
        }
    }
}

void calc_ChuchuJellyRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026dc754u, self);
    const bool is_cur = aiIsCurrentChildRaw(
        self, rodataStr<0x100daca8u>(
                  "\xe3\x83\xaa\xe3\x82\xa2\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7\xe3\x83\xb3"));
    if (!(is_cur)) {
        const u32 res_2 = botw::abi::call<u32>(0x025435e0u, self);
        if (res_2 != 0) {
            botw::abi::call<void>(0x025436b0u, self);
            aiChangeChildRaw(
                self,
                rodataStr<0x100daca8u>(
                    "\xe3\x83\xaa\xe3\x82\xa2\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7\xe3\x83\xb3"),
                nullptr);
        }
    }
}

void calc_ChuchuRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02b17e3cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x025e7950u, self);
}

void calc_ColGroundHitSelect(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)) {
        auto* child = self->vcallGetCurrentChild();
        const bool flag_2 = aiIsChildChangeable(child);
        if (flag_2) {
            const u32 res_3 = botw::abi::call<u32>(
                0x02c1b6c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
            if (res_3 == 0) {
                const bool is_cur_4 =
                    aiIsCurrentChildRaw(self, rodataStr<0x100dced0u>("\xe5\x9c\xb0\xe4\xb8\x8a"));
                if (is_cur_4) {
                    aiChangeChildRaw(self, rodataStr<0x100dcec8u>("\xe7\xa9\xba\xe4\xb8\xad"),
                                     nullptr);
                }
            } else {
                const bool is_cur_5 =
                    aiIsCurrentChildRaw(self, rodataStr<0x100dcec8u>("\xe7\xa9\xba\xe4\xb8\xad"));
                if (is_cur_5) {
                    aiChangeChildRaw(self, rodataStr<0x100dced0u>("\xe5\x9c\xb0\xe4\xb8\x8a"),
                                     nullptr);
                }
            }
        }
    }
}

void calc_DangerAvoidFlagSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFinished(child_3);
        if (!flag_4) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5)
            return;
        auto* child_6 = self->vcallGetCurrentChild();
        const bool flag_7 = aiIsChildFinished(child_6);
        if (!flag_7) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_DeadOrOtherState(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x100df518u>("\xe6\xad\xbb\xe4\xba\xa1"));
        if (is_cur_3) {
            botw::abi::call<void>(0x0294ba9cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x0u);
        }
        aiSetFinished(self);
    } else {
        const bool flag_4 = aiIsChildFailed(child);
        if (flag_4) {
            const bool is_cur_5 =
                aiIsCurrentChildRaw(self, rodataStr<0x100df518u>("\xe6\xad\xbb\xe4\xba\xa1"));
            if (is_cur_5) {
                botw::abi::call<void>(0x0294ba9cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x0u);
            }
            aiSetFinished(self);
        }
    }
}

void calc_DieSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        virtualCall<void>(self, 0xcu, 34u);
        botw::abi::call<void>(0x0294ba9cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        aiSetFinished(self);
    } else {
        const bool flag_3 = aiIsChildFailed(child);
        if (flag_3) {
            virtualCall<void>(self, 0xcu, 34u);
            botw::abi::call<void>(0x0294ba9cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x0u);
            aiSetFinished(self);
        }
    }
}

void calc_DisplaySelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!(flag_2)) {
        const bool flag_3 = aiIsChildFailed(child);
        if (!(flag_3)) {
            const bool flag_4 = aiIsChildChangeable(child);
            if (flag_4) {
                if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0)) {
                    botw::abi::call<void>(0x0256473cu, self, 0x0u);
                }
            }
        }
    }
}

void calc_DoChangeOneTime(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildChangeable(child);
    if (flag_2) {
        if (fieldAt<u8>(self, 0x3cu) == 0)
            return;
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x100e14c0u>("Off\xe5\xbe\x85\xe6\xa9\x9f"));
        if (!is_cur_3) {
            const bool is_cur_4 =
                aiIsCurrentChildRaw(self, rodataStr<0x100e14ccu>("On\xe5\xbe\x85\xe6\xa9\x9f"));
            if (is_cur_4) {
                botw::abi::call<void>(0x025669e0u, self);
            }
            return;
        } else {
            botw::abi::call<void>(0x02566970u, self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFinished(child);
        if (flag_5) {
            if (fieldAt<u8>(self, 0x3cu) == 0)
                return;
            const bool is_cur_6 =
                aiIsCurrentChildRaw(self, rodataStr<0x100e14c0u>("Off\xe5\xbe\x85\xe6\xa9\x9f"));
            if (!is_cur_6) {
                const bool is_cur_7 =
                    aiIsCurrentChildRaw(self, rodataStr<0x100e14ccu>("On\xe5\xbe\x85\xe6\xa9\x9f"));
                if (is_cur_7) {
                    botw::abi::call<void>(0x025669e0u, self);
                }
                return;
            } else {
                botw::abi::call<void>(0x02566970u, self);
                return;
            }
        } else {
            const bool flag_8 = aiIsChildFailed(child);
            if (!flag_8)
                return;
            if (fieldAt<u8>(self, 0x3cu) == 0)
                return;
            const bool is_cur_9 =
                aiIsCurrentChildRaw(self, rodataStr<0x100e14c0u>("Off\xe5\xbe\x85\xe6\xa9\x9f"));
            if (!is_cur_9) {
                const bool is_cur_10 =
                    aiIsCurrentChildRaw(self, rodataStr<0x100e14ccu>("On\xe5\xbe\x85\xe6\xa9\x9f"));
                if (is_cur_10) {
                    botw::abi::call<void>(0x025669e0u, self);
                }
                return;
            } else {
                botw::abi::call<void>(0x02566970u, self);
                return;
            }
        }
    }
}

void calc_DragonElecRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02579c2cu, self);
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100e26b4u>("\xe5\x81\x9c\xe6\xad\xa2"));
    if (is_cur) {
        aiChangeChildRaw(self, rodataStr<0x100e26bcu>("\xe5\xb8\xb0\xe9\x82\x84"), nullptr);
    }
}

void calc_DragonFireRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02579c2cu, self);
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100e2948u>("\xe5\x81\x9c\xe6\xad\xa2"));
    if (is_cur) {
        aiChangeChildRaw(self, rodataStr<0x100e2950u>("\xe5\xb8\xb0\xe9\x82\x84"), nullptr);
    }
    botw::abi::call<void>(0x0256e6dcu, self);
}

void calc_DrawnWeaponSelector(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!(flag_2)) {
        const bool flag_3 = aiIsChildFailed(child);
        if (!(flag_3)) {
            const bool flag_4 = aiIsChildChangeable(child);
            if (flag_4) {
                botw::abi::call<void>(0x02581c68u, self, 0x0u);
            }
        }
    }
}

void calc_DuckRoot(ksys::act::ai::Ai* self) {
    if ((static_cast<f32>(fieldAt<be<f32>>(self, 0x144u)) < -3.0f)) {
        const u32 res = virtualCall<u32>(self, 0xcu, 33u);
        if (res != 0) {
            botw::abi::call<void>(0x027fc090u, self);
        }
    }
    botw::abi::call<void>(0x027fc3c8u, self);
}

void calc_DungeonRotateTagCont(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) = static_cast<u8>(res);
    botw::abi::call<void>(0x0258a598u, self);
}

void calc_EnemyBaseArrowAttack(ksys::act::ai::Ai* self) {
    virtualCall<void>(self, 0xcu, 35u);
    virtualCall<void>(self, 0xcu, 36u);
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3) {
        const bool is_cur_4 = aiIsCurrentChildRaw(
            self, rodataStr<0x100e7b70u>("\xe3\x83\xaa\xe3\x83\xad\xe3\x83\xbc\xe3\x83\x89"));
        if (!is_cur_4) {
            const bool is_cur_5 =
                aiIsCurrentChildRaw(self, rodataStr<0x100e7b60u>("\xe6\x94\xbb\xe6\x92\x83"));
            if (!is_cur_5) {
                const bool is_cur_6 =
                    aiIsCurrentChildRaw(self, rodataStr<0x100e7b68u>("\xe6\xba\x96\xe5\x82\x99"));
                if (is_cur_6) {
                    auto* child_7 = self->vcallGetCurrentChild();
                    const bool flag_8 = aiIsChildChangeable(child_7);
                    if (flag_8) {
                        const u32 res_9 = botw::abi::call<u32>(
                            0x0294d674u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            static_cast<u32>(
                                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
                        if (res_9 != 0) {
                            virtualCall<void>(self, 0xcu, 33u);
                        }
                    }
                }
                return;
            } else {
                aiSetFinished(self);
                return;
            }
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            return;
        }
    } else {
        const bool flag_10 = aiIsChildFailed(child_2);
        if (!flag_10) {
            const bool is_cur_11 =
                aiIsCurrentChildRaw(self, rodataStr<0x100e7b68u>("\xe6\xba\x96\xe5\x82\x99"));
            if (is_cur_11) {
                auto* child_12 = self->vcallGetCurrentChild();
                const bool flag_13 = aiIsChildChangeable(child_12);
                if (flag_13) {
                    const u32 res_14 = botw::abi::call<u32>(
                        0x0294d674u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                        static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
                    if (res_14 != 0) {
                        virtualCall<void>(self, 0xcu, 33u);
                    }
                }
            }
            return;
        } else {
            const bool is_cur_15 = aiIsCurrentChildRaw(
                self, rodataStr<0x100e7b70u>("\xe3\x83\xaa\xe3\x83\xad\xe3\x83\xbc\xe3\x83\x89"));
            if (!is_cur_15) {
                const bool is_cur_16 =
                    aiIsCurrentChildRaw(self, rodataStr<0x100e7b60u>("\xe6\x94\xbb\xe6\x92\x83"));
                if (!is_cur_16) {
                    const bool is_cur_17 = aiIsCurrentChildRaw(
                        self, rodataStr<0x100e7b68u>("\xe6\xba\x96\xe5\x82\x99"));
                    if (is_cur_17) {
                        auto* child_18 = self->vcallGetCurrentChild();
                        const bool flag_19 = aiIsChildChangeable(child_18);
                        if (flag_19) {
                            const u32 res_20 = botw::abi::call<u32>(
                                0x0294d674u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
                            if (res_20 != 0) {
                                virtualCall<void>(self, 0xcu, 33u);
                            }
                        }
                    }
                    return;
                } else {
                    aiSetFinished(self);
                    return;
                }
            } else {
                virtualCall<void>(self, 0xcu, 34u);
                return;
            }
        }
    }
}

void calc_EnemyFortressWatchKeepingWait(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025b0038u, (reinterpret_cast<u8*>(self) + 0x50u));
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3) {
        fieldAt<u8>(self, 0x2ccu) = static_cast<u8>((fieldAt<u8>(self, 0x2ccu) & 0xfffffff7u));
        const u32 res_4 = botw::abi::call<u32>(0x025b08c0u, (reinterpret_cast<u8*>(self) + 0x50u));
        if (static_cast<s32>(res_4) == 2) {
            botw::abi::call<void>(0x02603388u, self);
            return;
        } else {
            if (static_cast<s32>(res_4) != 1) {
                botw::abi::call<void>(0x02603ac0u, self);
            }
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child_2);
        if (!flag_5) {
            const bool flag_6 = aiIsChildChangeable(child_2);
            if (!flag_6) {
                botw::abi::call<void>(0x02603ac0u, self);
                return;
            } else {
                const u32 res_7 =
                    botw::abi::call<u32>(0x025b16a4u, (reinterpret_cast<u8*>(self) + 0x50u));
                if (static_cast<s32>(res_7) != 2) {
                    if (!(static_cast<s32>(res_7) == 1)) {
                        botw::abi::call<void>(0x02603ac0u, self);
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x02603388u, self);
                    return;
                }
            }
        } else {
            fieldAt<u8>(self, 0x2ccu) = static_cast<u8>((fieldAt<u8>(self, 0x2ccu) & 0xfffffff7u));
            const u32 res_8 =
                botw::abi::call<u32>(0x025b08c0u, (reinterpret_cast<u8*>(self) + 0x50u));
            if (static_cast<s32>(res_8) == 2) {
                botw::abi::call<void>(0x02603388u, self);
                return;
            } else {
                if (static_cast<s32>(res_8) != 1) {
                    botw::abi::call<void>(0x02603ac0u, self);
                }
                return;
            }
        }
    }
}

void calc_EnemyHideGrass(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        aiSetFinished(self);
        return;
    } else {
        const bool flag_3 = aiIsChildFailed(child);
        if (!flag_3) {
            aiIsChildChangeable(child);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_EnemyNoticeSoundSensitiveTimer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025d0138u, self);
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100eec4cu>("\xe8\xa1\x8c\xe5\x8b\x95"));
    if (is_cur) {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x48u), -1.0f);
    }
}

void calc_EnemyTargetInSightSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFinished(child_3);
        if (!flag_4) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5)
            return;
        auto* child_6 = self->vcallGetCurrentChild();
        const bool flag_7 = aiIsChildFinished(child_6);
        if (!flag_7) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_EnemyTired(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x100f3830u>("\xe5\xb8\xb0\xe9\x82\x84"));
        if (!is_cur_3) {
            botw::abi::call<void>(0x025faf68u, self);
            return;
        } else {
            const bool flag_4 = aiIsChildFailed(self);
            if (!flag_4) {
                aiSetFinished(self);
                return;
            } else {
                aiSetFailed(self);
                return;
            }
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5)
            return;
        const bool is_cur_6 =
            aiIsCurrentChildRaw(self, rodataStr<0x100f3830u>("\xe5\xb8\xb0\xe9\x82\x84"));
        if (!is_cur_6) {
            botw::abi::call<void>(0x025faf68u, self);
            return;
        } else {
            const bool flag_7 = aiIsChildFailed(self);
            if (!flag_7) {
                aiSetFinished(self);
                return;
            } else {
                aiSetFailed(self);
                return;
            }
        }
    }
}

void calc_EternalPlayerTarget(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildChangeable(child);
    if (flag_2) {
        botw::abi::call<void>(0x02609758u, self, 0x0u);
    }
}

void calc_ExplodeCheck(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100f6140u>("\xe9\x80\x9a\xe5\xb8\xb8"));
    if (is_cur) {
        const u32 res_2 = botw::abi::call<u32>(0x0260a644u, self);
        if (res_2 != 0) {
            aiChangeChildRaw(self, rodataStr<0x100f6148u>("\xe7\x88\x86\xe7\x99\xba"), nullptr);
        }
    }
}

void calc_GanonBeastDying(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0263b1e4u, self);
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3) {
        const bool is_cur_4 =
            aiIsCurrentChildRaw(self, rodataStr<0x100fc5a8u>("\xe5\xbe\xa9\xe5\xb8\xb0"));
        if (is_cur_4) {
            fieldAt<u8>(self, 0x25u) = static_cast<u8>(0x0u);
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child_2);
        if (flag_5) {
            const bool is_cur_6 =
                aiIsCurrentChildRaw(self, rodataStr<0x100fc5a8u>("\xe5\xbe\xa9\xe5\xb8\xb0"));
            if (is_cur_6) {
                fieldAt<u8>(self, 0x25u) = static_cast<u8>(0x0u);
            }
        }
    }
}

void calc_GanonBeastMoveSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x100fc79cu>("\xe7\xa7\xbb\xe5\x8b\x95"));
        if (!is_cur_3) {
            aiSetFinished(self);
            return;
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) != 0) {
                aiSetFinished(self);
                return;
            } else {
                botw::abi::call<void>(0x026371fcu, self);
                return;
            }
        }
    } else {
        const bool flag_4 = aiIsChildFailed(child);
        if (!flag_4) {
            aiIsChildChangeable(child);
            return;
        } else {
            const bool is_cur_6 =
                aiIsCurrentChildRaw(self, rodataStr<0x100fc79cu>("\xe7\xa7\xbb\xe5\x8b\x95"));
            if (!is_cur_6) {
                aiSetFinished(self);
                return;
            } else {
                if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) != 0) {
                    aiSetFinished(self);
                    return;
                } else {
                    botw::abi::call<void>(0x026371fcu, self);
                    return;
                }
            }
        }
    }
}

void calc_GanonGrudgeNormal(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100fe004u>("\xe5\x87\xba\xe7\x8f\xbe"));
    if (is_cur) {
        fieldAt<be<f32>>(self, 0x2a4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(self, 0x2a8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(self, 0x2acu) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    }
    const bool is_cur_2 =
        aiIsCurrentChildRaw(self, rodataStr<0x100fe00cu>("\xe6\xb6\x88\xe5\xa4\xb1"));
    if (!(is_cur_2)) {
        botw::abi::call<void>(0x025c6a20u, self);
    }
}

void calc_GanonNormalRoot(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x02950df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2u);
    if (res != 0) {
        botw::abi::call<void>(0x02950b50u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2u);
    }
    const u32 res_2 =
        botw::abi::call<u32>(0x02950df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x3u);
    if (res_2 != 0) {
        botw::abi::call<void>(0x02950b50u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x3u);
    }
    const bool is_cur_3 =
        aiIsCurrentChildRaw(self, rodataStr<0x100fe624u>("\xe6\x9c\xaa\xe7\x99\xba\xe8\xa6\x8b"));
    if (is_cur_3) {
        const u32 res_4 = botw::abi::call<u32>(0x02644118u, self);
        if (res_4 != 0) {
            botw::abi::call<void>(0x02644254u, self);
        }
    }
}

void calc_GanonReaction(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    const bool is_cur_2 = aiIsCurrentChildRaw(
        self, rodataStr<0x100fe840u>("\xe3\x83\x87\xe3\x83\xa2\xe5\xbe\x85\xe3\x81\xa1\xe5\xa4\xa7"
                                     "\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8"));
    if (is_cur_2)
        return;
    botw::abi::call<void>(0x02b757f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* res_3 =
        botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_3 == 0) {
        botw::abi::call<void>(0x025a0444u, self);
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(res_3, 0x1cu, 7u);
        if (res_4 < 0x9u) {
            if (!(static_cast<s32>(res_4) == 13)) {
                botw::abi::call<void>(0x025a0444u, self);
            }
            return;
        } else {
            if (res_4 <= 0xcu) {
                botw::abi::call<void>(0x025a1fccu, self);
                aiChangeChildRaw(
                    self,
                    rodataStr<0x100fe830u>(
                        "\xe5\xb0\x8f\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8"),
                    nullptr);
                return;
            } else {
                if (res_4 != 0xeu) {
                    if (!(static_cast<s32>(res_4) == 13)) {
                        botw::abi::call<void>(0x025a0444u, self);
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x025a1fccu, self);
                    aiChangeChildRaw(
                        self,
                        rodataStr<0x100fe830u>(
                            "\xe5\xb0\x8f\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8"),
                        nullptr);
                    return;
                }
            }
        }
    }
}

void calc_GanonRecognizeRoot(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100fea24u>("\xe5\x89\x8d\xe5\x8d\x8a"));
    if (is_cur) {
        auto* child_2 = self->vcallGetCurrentChild();
        const bool flag_3 = aiIsChildFinished(child_2);
        if (flag_3) {
            aiChangeChildRaw(self, rodataStr<0x100fea2cu>("\xe5\xbe\x8c\xe5\x8d\x8a"), nullptr);
        } else {
            const bool flag_4 = aiIsChildFailed(child_2);
            if (flag_4) {
                aiChangeChildRaw(self, rodataStr<0x100fea2cu>("\xe5\xbe\x8c\xe5\x8d\x8a"), nullptr);
            }
        }
    }
}

void calc_GiantEarthReleaseAttack(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x101009f8u>("\xe6\xba\x96\xe5\x82\x99"));
    if (!is_cur) {
        botw::abi::call<void>(0x0258cfccu, self);
        return;
    } else {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u) == 0)
            return;
        botw::abi::call<void>(0x0258cd88u, self);
        return;
    }
}

void calc_GiantNavMoveWithFirstAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026555b4u, self);
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3) {
        const bool is_cur_4 = aiIsCurrentChildRaw(
            self, rodataStr<0x10101224u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
        if (!is_cur_4)
            return;
        botw::abi::call<void>(0x02654828u, self);
        return;
    } else {
        const bool flag_5 = aiIsChildFailed(child_2);
        if (!flag_5) {
            const bool flag_6 = aiIsChildChangeable(child_2);
            if (flag_6) {
                const bool is_cur_7 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10101224u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                if (is_cur_7) {
                    botw::abi::call<void>(0x02655508u, self);
                }
            }
            return;
        } else {
            const bool is_cur_8 = aiIsCurrentChildRaw(
                self, rodataStr<0x10101224u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            if (!is_cur_8)
                return;
            botw::abi::call<void>(0x02654828u, self);
            return;
        }
    }
}

void calc_GiantSleepReaction(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        if (fieldAt<u8>(self, 0x20u) != 0) {
            aiSetFinished(self);
        } else {
            const bool is_cur_3 = aiIsCurrentChildRaw(
                self, rodataStr<0x101017acu>("\xe9\x9f\xb3\xe5\x8f\x8d\xe5\xbf\x9c"));
            if (!is_cur_3) {
                aiSetFinished(self);
            } else {
                aiChangeChildRaw(self, rodataStr<0x101017a4u>("\xe7\x9d\xa1\xe7\x9c\xa0"), nullptr);
            }
        }
    } else {
        const bool flag_4 = aiIsChildFailed(child);
        if (!flag_4) {
            aiIsChildChangeable(child);
        } else {
            if (fieldAt<u8>(self, 0x20u) != 0) {
                aiSetFinished(self);
            } else {
                const bool is_cur_6 = aiIsCurrentChildRaw(
                    self, rodataStr<0x101017acu>("\xe9\x9f\xb3\xe5\x8f\x8d\xe5\xbf\x9c"));
                if (!is_cur_6) {
                    aiSetFinished(self);
                } else {
                    aiChangeChildRaw(self, rodataStr<0x101017a4u>("\xe7\x9d\xa1\xe7\x9c\xa0"),
                                     nullptr);
                }
            }
        }
    }
    const bool is_cur_7 =
        aiIsCurrentChildRaw(self, rodataStr<0x101017a4u>("\xe7\x9d\xa1\xe7\x9c\xa0"));
    if (!is_cur_7)
        return;
    if (fieldAt<u8>(self, 0x20u) == 0) {
        const u32 res_8 = botw::abi::call<u32>(0x0265835cu, self);
        if (res_8 != 0) {
            aiChangeChildRaw(self, rodataStr<0x101017acu>("\xe9\x9f\xb3\xe5\x8f\x8d\xe5\xbf\x9c"),
                             nullptr);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_GolemChemicalResetSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x10101ae8u>(
                      "\xe3\x82\xb1\xe3\x83\x9f\xe3\x82\xab\xe3\x83\xab\xe5\xbe\xa9\xe5\xb8\xb0"));
        if (!is_cur_3)
            return;
        aiChangeChildRaw(self, rodataStr<0x10101ae0u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
        return;
    } else {
        const bool flag_4 = aiIsChildFailed(child);
        if (!flag_4) {
            aiIsChildChangeable(child);
            return;
        } else {
            const bool is_cur_6 = aiIsCurrentChildRaw(
                self,
                rodataStr<0x10101ae8u>(
                    "\xe3\x82\xb1\xe3\x83\x9f\xe3\x82\xab\xe3\x83\xab\xe5\xbe\xa9\xe5\xb8\xb0"));
            if (!is_cur_6)
                return;
            aiChangeChildRaw(self, rodataStr<0x10101ae0u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
            return;
        }
    }
}

void calc_GoronCannon(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025125e4u, self);
    const u32 res = botw::abi::call<u32>(0x02669ad0u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x02669b94u, self);
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x02669c44u, self);
            if (res_3 == 0) {
                const u32 res_4 = botw::abi::call<u32>(0x02669ce4u, self);
                if (res_4 != 0) {
                    botw::abi::call<void>(0x02669d84u, self);
                }
                return;
            } else {
                botw::abi::call<void>(0x02669a8cu, self);
                return;
            }
        } else {
            botw::abi::call<void>(0x02669c34u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x02669b4cu, self);
        return;
    }
}

void calc_GroundHitSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
            const bool is_cur_3 =
                aiIsCurrentChildRaw(self, rodataStr<0x101056b4u>("\xe6\x8e\xa5\xe5\x9c\xb0"));
            if (!is_cur_3) {
                const bool is_cur_4 =
                    aiIsCurrentChildRaw(self, rodataStr<0x101056bcu>("\xe9\x80\x9a\xe5\xb8\xb8"));
                if (is_cur_4) {
                    if (!(fieldAt<u8>(self, 0x28u) != 0)) {
                        const u32 res_5 = botw::abi::call<u32>(0x026705c4u, self);
                        if (res_5 != 0) {
                            botw::abi::call<void>(0x02670630u, self, 0x0u);
                        }
                    }
                }
                const u32 res_6 = botw::abi::call<u32>(0x026705c4u, self);
                fieldAt<u8>(self, 0x28u) = static_cast<u8>(res_6);
                return;
            } else {
                botw::abi::call<void>(0x02670640u, self, 0x0u);
                return;
            }
        } else {
            auto* child_7 = self->vcallGetCurrentChild();
            const bool flag_8 = aiIsChildFinished(child_7);
            if (!flag_8) {
                aiSetFailed(self);
                return;
            } else {
                aiSetFinished(self);
                return;
            }
        }
    } else {
        const bool flag_9 = aiIsChildFailed(child);
        if (!flag_9) {
            const bool is_cur_10 =
                aiIsCurrentChildRaw(self, rodataStr<0x101056bcu>("\xe9\x80\x9a\xe5\xb8\xb8"));
            if (is_cur_10) {
                if (!(fieldAt<u8>(self, 0x28u) != 0)) {
                    const u32 res_11 = botw::abi::call<u32>(0x026705c4u, self);
                    if (res_11 != 0) {
                        botw::abi::call<void>(0x02670630u, self, 0x0u);
                    }
                }
            }
            const u32 res_12 = botw::abi::call<u32>(0x026705c4u, self);
            fieldAt<u8>(self, 0x28u) = static_cast<u8>(res_12);
            return;
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
                const bool is_cur_13 =
                    aiIsCurrentChildRaw(self, rodataStr<0x101056b4u>("\xe6\x8e\xa5\xe5\x9c\xb0"));
                if (!is_cur_13) {
                    const bool is_cur_14 = aiIsCurrentChildRaw(
                        self, rodataStr<0x101056bcu>("\xe9\x80\x9a\xe5\xb8\xb8"));
                    if (is_cur_14) {
                        if (!(fieldAt<u8>(self, 0x28u) != 0)) {
                            const u32 res_15 = botw::abi::call<u32>(0x026705c4u, self);
                            if (res_15 != 0) {
                                botw::abi::call<void>(0x02670630u, self, 0x0u);
                            }
                        }
                    }
                    const u32 res_16 = botw::abi::call<u32>(0x026705c4u, self);
                    fieldAt<u8>(self, 0x28u) = static_cast<u8>(res_16);
                    return;
                } else {
                    botw::abi::call<void>(0x02670640u, self, 0x0u);
                    return;
                }
            } else {
                auto* child_17 = self->vcallGetCurrentChild();
                const bool flag_18 = aiIsChildFinished(child_17);
                if (!flag_18) {
                    aiSetFailed(self);
                    return;
                } else {
                    aiSetFinished(self);
                    return;
                }
            }
        }
    }
}

void calc_GuardFlagSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFinished(child_3);
        if (!flag_4) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5)
            return;
        auto* child_6 = self->vcallGetCurrentChild();
        const bool flag_7 = aiIsChildFinished(child_6);
        if (!flag_7) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_GuardFrequencySelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFinished(child_3);
        if (!flag_4) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5)
            return;
        auto* child_6 = self->vcallGetCurrentChild();
        const bool flag_7 = aiIsChildFinished(child_6);
        if (!flag_7) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_GuardianCloseBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02674a84u);
    const u32 res = botw::abi::call<u32>(0x02674b2cu, self);
    if (res == 0) {
        aiSetFailed(self);
        return;
    } else {
        auto* child_2 = self->vcallGetCurrentChild();
        const bool flag_3 = aiIsChildFinished(child_2);
        if (flag_3) {
            const u32 res_4 = botw::abi::call<u32>(0x02674eb0u, self);
            if (res_4 == 0) {
                const bool is_cur_5 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10107098u>(
                              "\xe3\x83\x93\xe3\x83\xbc\xe3\x83\xa0\xe6\x94\xbb\xe6\x92\x83"));
                if (!(is_cur_5)) {
                    aiIsCurrentChildRaw(
                        self,
                        rodataStr<0x101070a8u>("\xe6\x8e\xb4\xe3\x81\xbf\xe6\x94\xbb\xe6\x92\x83"));
                }
                botw::abi::call<void>(0x02674fb8u, self, 0x2u);
                aiChangeChildRaw(self, rodataStr<0x10107090u>("\xe5\xbe\x85\xe6\xa9\x9f"), nullptr);
                return;
            } else {
                aiSetFailed(self);
                return;
            }
        } else {
            const bool flag_7 = aiIsChildFailed(child_2);
            if (!flag_7)
                return;
            const u32 res_8 = botw::abi::call<u32>(0x02674eb0u, self);
            if (res_8 == 0) {
                const bool is_cur_9 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10107098u>(
                              "\xe3\x83\x93\xe3\x83\xbc\xe3\x83\xa0\xe6\x94\xbb\xe6\x92\x83"));
                if (!(is_cur_9)) {
                    aiIsCurrentChildRaw(
                        self,
                        rodataStr<0x101070a8u>("\xe6\x8e\xb4\xe3\x81\xbf\xe6\x94\xbb\xe6\x92\x83"));
                }
                botw::abi::call<void>(0x02674fb8u, self, 0x2u);
                aiChangeChildRaw(self, rodataStr<0x10107090u>("\xe5\xbe\x85\xe6\xa9\x9f"), nullptr);
                return;
            } else {
                aiSetFailed(self);
                return;
            }
        }
    }
}

void calc_GuardianMiniBattleStateSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildChangeable(child);
    if (flag_2) {
        if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) != 0)) {
            botw::abi::call<void>(0x026823a8u, self, 0x0u, 0x0u);
        }
    }
}

void calc_GuardianMiniBeamAttackNoWait(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02684054u, self);
    if (!(fieldAt<u8>(self, 0x1b4u) == 0)) {
        fieldAt<u8>(self, 0x1b4u) = static_cast<u8>(0x0u);
    }
}

void calc_GuardianMiniGuardSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFailed(child_3);
        if (flag_4) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_GuardianMiniTransformSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFinished(child_3);
        if (!flag_4) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5)
            return;
        auto* child_6 = self->vcallGetCurrentChild();
        const bool flag_7 = aiIsChildFinished(child_6);
        if (!flag_7) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_HorseDamageTypeSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFailed(child_3);
        if (flag_4) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_HorsePrevRiddenStatusSelector(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!(flag_2)) {
        const bool flag_3 = aiIsChildFailed(child);
        if (!(flag_3)) {
            const bool flag_4 = aiIsChildChangeable(child);
            if (flag_4) {
                botw::abi::call<void>(0x026bd0ecu, self, 0x0u);
            }
        }
    }
}

void calc_HorseRideChaseBattleAttackMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026c38a4u, self);
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3) {
        const bool is_cur_4 =
            aiIsCurrentChildRaw(self, rodataStr<0x10110d80u>("\xe6\x94\xbb\xe6\x92\x83"));
        if (!is_cur_4) {
            botw::abi::call<void>(0x026c2458u, self);
            return;
        } else {
            const bool flag_5 = aiIsChildFinished(child_2);
            if (!flag_5) {
                aiSetFailed(self);
                return;
            } else {
                aiSetFinished(self);
                return;
            }
        }
    } else {
        const bool flag_6 = aiIsChildFailed(child_2);
        if (!flag_6) {
            aiIsChildChangeable(child_2);
            return;
        } else {
            const bool is_cur_8 =
                aiIsCurrentChildRaw(self, rodataStr<0x10110d80u>("\xe6\x94\xbb\xe6\x92\x83"));
            if (!is_cur_8) {
                botw::abi::call<void>(0x026c2458u, self);
                return;
            } else {
                const bool flag_9 = aiIsChildFinished(child_2);
                if (!flag_9) {
                    aiSetFailed(self);
                    return;
                } else {
                    aiSetFinished(self);
                    return;
                }
            }
        }
    }
}

void calc_HorseRideChaseBattleMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026c38a4u, self);
    const bool flag_2 = aiIsChildFinished(self);
    if (flag_2)
        return;
    const bool flag_3 = aiIsChildFailed(self);
    if (flag_3)
        return;
    auto* child_4 = self->vcallGetCurrentChild();
    const bool flag_5 = aiIsChildFinished(child_4);
    if (flag_5) {
        botw::abi::call<void>(0x026c2ab0u, self);
        return;
    } else {
        const bool flag_6 = aiIsChildFailed(child_4);
        if (!flag_6) {
            aiIsChildChangeable(child_4);
            return;
        } else {
            botw::abi::call<void>(0x026c2ab0u, self);
            return;
        }
    }
}

void calc_HorseRideEnemyFindPlayer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02593bd4u, self);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildChangeable(child_2);
    if (flag_3) {
        const u32 res_4 = botw::abi::call<u32>(0x02592f60u, self);
        if (res_4 != 0) {
            aiSetFailed(self);
        }
    }
}

void calc_IbutsuWaterFallRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026cb868u, self);
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x101129d4u>("\xe5\x81\x9c\xe6\xad\xa2\xe4\xb8\xad"));
    if (is_cur) {
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 106u);
    }
    auto* child_3 = self->vcallGetCurrentChild();
    const bool flag_4 = aiIsChildFinished(child_3);
    if (flag_4) {
        const bool is_cur_5 = aiIsCurrentChildRaw(
            self, rodataStr<0x101129d4u>("\xe5\x81\x9c\xe6\xad\xa2\xe4\xb8\xad"));
        if (!is_cur_5) {
            const bool is_cur_6 =
                aiIsCurrentChildRaw(self, rodataStr<0x101129ccu>("\xe9\x80\x9a\xe5\xb8\xb8"));
            if (is_cur_6) {
                const u32 res_7 = botw::abi::call<u32>(
                    0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (res_7 != 0) {
                    botw::abi::call<void>(0x026cb960u, self);
                }
            }
            return;
        } else {
            botw::abi::call<void>(0x026cb278u, self);
            return;
        }
    } else {
        const bool flag_8 = aiIsChildFailed(child_3);
        if (!flag_8) {
            const bool is_cur_9 =
                aiIsCurrentChildRaw(self, rodataStr<0x101129ccu>("\xe9\x80\x9a\xe5\xb8\xb8"));
            if (is_cur_9) {
                const u32 res_10 = botw::abi::call<u32>(
                    0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (res_10 != 0) {
                    botw::abi::call<void>(0x026cb960u, self);
                }
            }
            return;
        } else {
            const bool is_cur_11 = aiIsCurrentChildRaw(
                self, rodataStr<0x101129d4u>("\xe5\x81\x9c\xe6\xad\xa2\xe4\xb8\xad"));
            if (!is_cur_11) {
                const bool is_cur_12 =
                    aiIsCurrentChildRaw(self, rodataStr<0x101129ccu>("\xe9\x80\x9a\xe5\xb8\xb8"));
                if (is_cur_12) {
                    const u32 res_13 = botw::abi::call<u32>(
                        0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (res_13 != 0) {
                        botw::abi::call<void>(0x026cb960u, self);
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x026cb278u, self);
                return;
            }
        }
    }
}

void calc_IncredibleAction(ksys::act::ai::Ai* self) {
    const bool flag = aiIsChildFinished(self);
    if (flag)
        return;
    const bool flag_2 = aiIsChildFailed(self);
    if (flag_2)
        return;
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0)) {
        botw::abi::call<void>(0x026d0704u, self);
    }
    auto* child_4 = self->vcallGetCurrentChild();
    const bool flag_5 = aiIsChildFinished(child_4);
    if (flag_5) {
        const bool flag_6 = aiIsChildFinished(child_4);
        if (!flag_6) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_7 = aiIsChildFailed(child_4);
        if (!flag_7)
            return;
        const bool flag_8 = aiIsChildFinished(child_4);
        if (!flag_8) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_InsectFairyRoot(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x10113a50u>("\xe8\xa7\xa3\xe5\x87\x8d\xe5\xbe\x8c"));
        if (!is_cur_3) {
            botw::abi::call<void>(0x026d4508u, self);
            return;
        } else {
            virtualCall<void>(self, 0xcu, 37u);
            return;
        }
    } else {
        const bool flag_4 = aiIsChildFailed(child);
        if (!flag_4) {
            botw::abi::call<void>(0x026d4508u, self);
            return;
        } else {
            const bool is_cur_5 = aiIsCurrentChildRaw(
                self, rodataStr<0x10113a50u>("\xe8\xa7\xa3\xe5\x87\x8d\xe5\xbe\x8c"));
            if (!is_cur_5) {
                botw::abi::call<void>(0x026d4508u, self);
                return;
            } else {
                virtualCall<void>(self, 0xcu, 37u);
                return;
            }
        }
    }
}

void calc_InWaterSelect(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0)) {
        auto* child = self->vcallGetCurrentChild();
        const bool flag_2 = aiIsChildChangeable(child);
        if (flag_2) {
            botw::abi::call<void>(0x026d83bcu, self, 0x0u);
        } else {
            if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0)) {
                botw::abi::call<void>(0x026d83bcu, self, 0x0u);
            }
        }
    }
}

void calc_ItemAmiiboRoot(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self,
            rodataStr<0x10114fd8u>(
                "\xe3\x82\xa8\xe3\x83\x9d\xe3\x83\x8a\xe5\xaf\xbe\xe5\xbf\x9c\xe5\xaf\xbe\xe8\xb1"
                "\xa1\xe3\x81\xae\xe3\x83\xaa\xe3\x83\xb3\xe3\x82\xaf\xe6\xa4\x9c\xe5\x87\xba"));
        if (!is_cur_3) {
            const bool flag_4 = aiIsChildFinished(child);
            if (!flag_4) {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) != 1)) {
                    fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu) =
                        0x3u;
                }
                aiSetFinished(self);
                botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x0u);
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) != 1) {
                    aiSetFinished(self);
                    botw::abi::call<void>(0x0378a374u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                } else {
                    fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu) =
                        0x2u;
                    aiSetFinished(self);
                    botw::abi::call<void>(0x0378a374u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                }
            }
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)) {
                const u32 res_5 = botw::abi::call<u32>(0x02b62a60u);
                botw::abi::call<void>(0x03486cd4u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                      res_5, 0x1u);
            }
            return;
        } else {
            const bool flag_6 = aiIsChildFinished(child);
            if (!flag_6) {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x1011500cu>(
                        "\xe3\x83\x89\xe3\x83\xad\xe3\x83\x83\xe3\x83\x97\xe3\x83\x86\xe3\x83\xbc"
                        "\xe3\x83\x96\xe3\x83\xab\xe3\x81\x8b\xe3\x82\x89\xe3\x82\xa2\xe3\x82\xaf"
                        "\xe3\x82\xbf\xe7\x94\x9f\xe6\x88\x90"),
                    nullptr);
                return;
            } else {
                {
                    botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10115000u>("AmiiboHit"));
                    botw::abi::call<void>(0x0359bd24u, key_0.ptr(), 0x0u);
                }
                const bool flag_8 = aiIsChildFinished(child);
                if (!flag_8) {
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) != 1)) {
                        fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()),
                                         0x20cu) = 0x3u;
                    }
                    aiSetFinished(self);
                    botw::abi::call<void>(0x0378a374u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) != 1) {
                        aiSetFinished(self);
                        botw::abi::call<void>(0x0378a374u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                    } else {
                        fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()),
                                         0x20cu) = 0x2u;
                        aiSetFinished(self);
                        botw::abi::call<void>(0x0378a374u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                    }
                }
                if (!(static_cast<u32>(
                          fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)) {
                    const u32 res_9 = botw::abi::call<u32>(0x02b62a60u);
                    botw::abi::call<void>(0x03486cd4u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                          res_9, 0x1u);
                }
                return;
            }
        }
    } else {
        const bool flag_10 = aiIsChildFailed(child);
        if (!flag_10) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)) {
                const u32 res_11 = botw::abi::call<u32>(0x02b62a60u);
                botw::abi::call<void>(0x03486cd4u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                      res_11, 0x1u);
            }
            return;
        } else {
            const bool is_cur_12 = aiIsCurrentChildRaw(
                self,
                rodataStr<0x10114fd8u>("\xe3\x82\xa8\xe3\x83\x9d\xe3\x83\x8a\xe5\xaf\xbe\xe5\xbf"
                                       "\x9c\xe5\xaf\xbe\xe8\xb1\xa1\xe3\x81\xae\xe3\x83\xaa\xe3"
                                       "\x83\xb3\xe3\x82\xaf\xe6\xa4\x9c\xe5\x87\xba"));
            if (!is_cur_12) {
                const bool flag_13 = aiIsChildFinished(child);
                if (!flag_13) {
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) != 1)) {
                        fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()),
                                         0x20cu) = 0x3u;
                    }
                    aiSetFinished(self);
                    botw::abi::call<void>(0x0378a374u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) != 1) {
                        aiSetFinished(self);
                        botw::abi::call<void>(0x0378a374u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                    } else {
                        fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()),
                                         0x20cu) = 0x2u;
                        aiSetFinished(self);
                        botw::abi::call<void>(0x0378a374u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                    }
                }
                if (!(static_cast<u32>(
                          fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)) {
                    const u32 res_14 = botw::abi::call<u32>(0x02b62a60u);
                    botw::abi::call<void>(0x03486cd4u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                          res_14, 0x1u);
                }
                return;
            } else {
                const bool flag_15 = aiIsChildFinished(child);
                if (!flag_15) {
                    aiChangeChildRaw(
                        self,
                        rodataStr<0x1011500cu>(
                            "\xe3\x83\x89\xe3\x83\xad\xe3\x83\x83\xe3\x83\x97\xe3\x83\x86\xe3\x83"
                            "\xbc\xe3\x83\x96\xe3\x83\xab\xe3\x81\x8b\xe3\x82\x89\xe3\x82\xa2\xe3"
                            "\x82\xaf\xe3\x82\xbf\xe7\x94\x9f\xe6\x88\x90"),
                        nullptr);
                    return;
                } else {
                    {
                        botw::GuestLocal<sead::SafeString> key_0(
                            rodataStr<0x10115000u>("AmiiboHit"));
                        botw::abi::call<void>(0x0359bd24u, key_0.ptr(), 0x0u);
                    }
                    const bool flag_17 = aiIsChildFinished(child);
                    if (!flag_17) {
                        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                  rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) !=
                              1)) {
                            fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()),
                                             0x20cu) = 0x3u;
                        }
                        aiSetFinished(self);
                        botw::abi::call<void>(0x0378a374u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                    } else {
                        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) !=
                            1) {
                            aiSetFinished(self);
                            botw::abi::call<void>(
                                0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                        } else {
                            fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()),
                                             0x20cu) = 0x2u;
                            aiSetFinished(self);
                            botw::abi::call<void>(
                                0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                        }
                    }
                    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                            0xf4u)) == 0)) {
                        const u32 res_18 = botw::abi::call<u32>(0x02b62a60u);
                        botw::abi::call<void>(0x03486cd4u,
                                              static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                              res_18, 0x1u);
                    }
                    return;
                }
            }
        }
    }
}

void calc_KorokStartStandRoot(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x0u);
    } else {
        if (!(fieldAt<u8>(self, 0x20u) != 0)) {
            botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x10118d94u, 0x2u, (reinterpret_cast<u8*>(self) + 0x24u));
            fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
        }
    }
}

void calc_LandHumEnemyFindBaitWeapon(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x10119778u>("\xe6\x8b\xbe\xe3\x81\x86"));
        if (!is_cur_3) {
            const bool is_cur_4 =
                aiIsCurrentChildRaw(self, rodataStr<0x10119780u>("\xe5\x96\x9c\xe3\x81\xb6"));
            if (!is_cur_4) {
                const bool is_cur_5 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10119788u>("\xe9\xa3\x9f\xe3\x81\xb9\xe3\x82\x8b"));
                if (!is_cur_5) {
                    const bool is_cur_6 = aiIsCurrentChildRaw(
                        self, rodataStr<0x10119794u>("\xe6\x80\xaa\xe3\x81\x97\xe3\x82\x80"));
                    if (!is_cur_6) {
                        const bool is_cur_7 = aiIsCurrentChildRaw(
                            self, rodataStr<0x101197a0u>("\xe6\x8d\xa8\xe3\x81\xa6\xe3\x82\x8b"));
                        if (is_cur_7) {
                            aiSetFinished(self);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x026f67d4u, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x026f67c4u, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x026f67b4u, self);
                return;
            }
        } else {
            auto* child_8 = self->vcallGetCurrentChild();
            const bool flag_9 = aiIsChildFinished(child_8);
            if (!flag_9) {
                aiSetFailed(self);
                return;
            } else {
                botw::abi::call<void>(0x026f67a4u, self);
                return;
            }
        }
    } else {
        const bool flag_10 = aiIsChildFailed(child);
        if (!flag_10)
            return;
        const bool is_cur_11 =
            aiIsCurrentChildRaw(self, rodataStr<0x10119778u>("\xe6\x8b\xbe\xe3\x81\x86"));
        if (!is_cur_11) {
            const bool is_cur_12 =
                aiIsCurrentChildRaw(self, rodataStr<0x10119780u>("\xe5\x96\x9c\xe3\x81\xb6"));
            if (!is_cur_12) {
                const bool is_cur_13 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10119788u>("\xe9\xa3\x9f\xe3\x81\xb9\xe3\x82\x8b"));
                if (!is_cur_13) {
                    const bool is_cur_14 = aiIsCurrentChildRaw(
                        self, rodataStr<0x10119794u>("\xe6\x80\xaa\xe3\x81\x97\xe3\x82\x80"));
                    if (!is_cur_14) {
                        const bool is_cur_15 = aiIsCurrentChildRaw(
                            self, rodataStr<0x101197a0u>("\xe6\x8d\xa8\xe3\x81\xa6\xe3\x82\x8b"));
                        if (is_cur_15) {
                            aiSetFinished(self);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x026f67d4u, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x026f67c4u, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x026f67b4u, self);
                return;
            }
        } else {
            auto* child_16 = self->vcallGetCurrentChild();
            const bool flag_17 = aiIsChildFinished(child_16);
            if (!flag_17) {
                aiSetFailed(self);
                return;
            } else {
                botw::abi::call<void>(0x026f67a4u, self);
                return;
            }
        }
    }
}

void calc_LandingChemicalBall(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x1011b898u>("\xe7\x9d\x80\xe5\xbc\xbe\xe5\x89\x8d"));
    if (is_cur) {
        const u32 res_2 = botw::abi::call<u32>(0x027145ccu, self);
        if (res_2 != 0) {
            botw::abi::call<void>(0x027146bcu, self);
            botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x0u);
        }
    }
}

void calc_LargeCannonAttackRoot(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        botw::abi::call<void>(0x02714b5cu, self);
        return;
    } else {
        const bool flag_3 = aiIsChildFailed(child);
        if (!flag_3) {
            const bool is_cur_4 = aiIsCurrentChildRaw(
                self, rodataStr<0x1011ba78u>("\xe6\x94\xbb\xe6\x92\x83\xe5\xbe\x85\xe6\xa9\x9f"));
            if (is_cur_4) {
                const u32 res_5 = botw::abi::call<u32>(0x02714bb0u, self);
                if (res_5 != 0) {
                    virtualCall<void>(self, 0xcu, 33u);
                }
            }
            return;
        } else {
            botw::abi::call<void>(0x02714b5cu, self);
            return;
        }
    }
}

void calc_LastBossDemoWarpMove(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self,
            rodataStr<0x1011c774u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe6\xb6\x88\xe5\xa4\xb1"));
        if (!is_cur_3) {
            const bool is_cur_4 = aiIsCurrentChildRaw(
                self, rodataStr<0x1011c784u>(
                          "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe7\xa7\xbb\xe5\x8b\x95"));
            if (is_cur_4) {
                aiSetFinished(self);
            }
            return;
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5)
            return;
        const bool is_cur_6 = aiIsCurrentChildRaw(
            self,
            rodataStr<0x1011c774u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe6\xb6\x88\xe5\xa4\xb1"));
        if (!is_cur_6) {
            const bool is_cur_7 = aiIsCurrentChildRaw(
                self, rodataStr<0x1011c784u>(
                          "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe7\xa7\xbb\xe5\x8b\x95"));
            if (is_cur_7) {
                aiSetFinished(self);
            }
            return;
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            return;
        }
    }
}

void calc_LastBossDemoWarpRoot(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x1011c97cu>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\x89\x8d"));
        if (!is_cur_3) {
            const bool is_cur_4 = aiIsCurrentChildRaw(
                self, rodataStr<0x1011c970u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"));
            if (!is_cur_4) {
                const bool is_cur_5 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x1011c98cu>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\xbe\x8c"));
                if (!is_cur_5)
                    return;
                const bool flag_6 = aiIsChildFinished(child);
                if (!flag_6) {
                    aiSetFailed(self);
                    return;
                } else {
                    aiSetFinished(self);
                    return;
                }
            } else {
                virtualCall<void>(self, 0xcu, 35u);
                return;
            }
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            return;
        }
    } else {
        const bool flag_7 = aiIsChildFailed(child);
        if (!flag_7)
            return;
        const bool is_cur_8 = aiIsCurrentChildRaw(
            self, rodataStr<0x1011c97cu>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\x89\x8d"));
        if (!is_cur_8) {
            const bool is_cur_9 = aiIsCurrentChildRaw(
                self, rodataStr<0x1011c970u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"));
            if (!is_cur_9) {
                const bool is_cur_10 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x1011c98cu>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\xbe\x8c"));
                if (!is_cur_10)
                    return;
                const bool flag_11 = aiIsChildFinished(child);
                if (!flag_11) {
                    aiSetFailed(self);
                    return;
                } else {
                    aiSetFinished(self);
                    return;
                }
            } else {
                virtualCall<void>(self, 0xcu, 35u);
                return;
            }
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            return;
        }
    }
}

void calc_LynelArrowAttackSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0273943cu);
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3) {
        const bool is_cur_4 = aiIsCurrentChildRaw(
            self, rodataStr<0x10120b78u>("\xe9\x80\x9a\xe5\xb8\xb8\xe6\x92\x83\xe3\x81\xa1"));
        if (is_cur_4) {
            botw::abi::call<void>(0x0273933cu, self, 0x0u);
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child_2);
        if (!flag_5) {
            const bool flag_6 = aiIsChildChangeable(child_2);
            if (flag_6) {
                const bool is_cur_7 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x10120b78u>("\xe9\x80\x9a\xe5\xb8\xb8\xe6\x92\x83\xe3\x81\xa1"));
                if (is_cur_7) {
                    const u32 res_8 = botw::abi::call<u32>(0x0273935cu, self);
                    if (res_8 == 0) {
                        botw::abi::call<void>(0x0273933cu, self, 0x0u);
                    }
                }
            }
        } else {
            const bool is_cur_9 = aiIsCurrentChildRaw(
                self, rodataStr<0x10120b78u>("\xe9\x80\x9a\xe5\xb8\xb8\xe6\x92\x83\xe3\x81\xa1"));
            if (is_cur_9) {
                botw::abi::call<void>(0x0273933cu, self, 0x0u);
            }
        }
    }
}

void calc_LynelCloseBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02596facu, self);
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3)
        return;
    const bool flag_4 = aiIsChildFailed(child_2);
    if (flag_4)
        return;
    const bool flag_5 = aiIsChildChangeable(child_2);
    if (!flag_5)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)) == 0)
        return;
    const bool is_cur_6 = aiIsCurrentChildRaw(
        self, rodataStr<0x10121bd4u>("\xe6\x88\xa6\xe9\x97\x98\xe6\xba\x96\xe5\x82\x99"));
    if (!is_cur_6)
        return;
    const u32 res_7 = botw::abi::call<u32>(0x027404dcu, self);
    if (res_7 == 0)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)) ==
        0x1u) {
        aiSetFailed(self);
        return;
    } else {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)) ==
              0x2u))
            return;
        virtualCall<void>(self, 0xcu, 37u);
        return;
    }
}

void calc_LynelNavMoveTarget(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool is_cur_2 = aiIsCurrentChildRaw(
        self, rodataStr<0x10122a4cu>("\xe3\x83\x96\xe3\x83\xac\xe3\x83\xbc\xe3\x82\xad"));
    if (!is_cur_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x10122a44u>("\xe5\x9b\x9e\xe8\xbb\xa2"));
        if (!is_cur_3) {
            const bool is_cur_4 = aiIsCurrentChildRaw(
                self, rodataStr<0x10122a5cu>("\xe8\xa6\x8b\xe3\x81\xbe\xe3\x82\x8f\xe3\x81\x99"));
            if (!is_cur_4) {
                botw::abi::call<void>(0x027456f8u, self);
                return;
            } else {
                const bool flag_5 = aiIsChildFinished(child);
                if (flag_5) {
                    const u32 res_6 = botw::abi::call<u32>(0x02746754u, self, 0x0u);
                    if (res_6 != 0)
                        return;
                    botw::abi::call<void>(0x02744b50u, self);
                    aiSetFailed(self);
                    return;
                } else {
                    const bool flag_7 = aiIsChildFailed(child);
                    if (!flag_7) {
                        const bool flag_8 = aiIsChildChangeable(child);
                        if (!flag_8) {
                            botw::abi::call<void>(0x02745540u, self);
                            botw::abi::call<void>(0x027455a4u, self);
                            return;
                        } else {
                            const u32 res_9 = botw::abi::call<u32>(0x02746754u, self, 0x0u);
                            if (res_9 != 0)
                                return;
                            botw::abi::call<void>(0x02745540u, self);
                            botw::abi::call<void>(0x027455a4u, self);
                            return;
                        }
                    } else {
                        const u32 res_10 = botw::abi::call<u32>(0x02746754u, self, 0x0u);
                        if (res_10 != 0)
                            return;
                        botw::abi::call<void>(0x02744b50u, self);
                        aiSetFailed(self);
                        return;
                    }
                }
            }
        } else {
            const bool flag_11 = aiIsChildFinished(child);
            if (flag_11) {
                const u32 res_12 = botw::abi::call<u32>(0x02746754u, self, 0x1u);
                if (res_12 != 0)
                    return;
                const u32 res_13 = botw::abi::call<u32>(0x02745188u, self);
                if (res_13 != 0) {
                    botw::abi::call<void>(0x02744b50u, self);
                    aiSetFailed(self);
                    return;
                } else {
                    botw::abi::call<void>(0x027469d0u, self);
                    return;
                }
            } else {
                const bool flag_14 = aiIsChildFailed(child);
                if (!flag_14) {
                    botw::abi::call<void>(0x02745540u, self);
                    return;
                } else {
                    const u32 res_15 = botw::abi::call<u32>(0x02746754u, self, 0x1u);
                    if (res_15 != 0)
                        return;
                    const u32 res_16 = botw::abi::call<u32>(0x02745188u, self);
                    if (res_16 != 0) {
                        botw::abi::call<void>(0x02744b50u, self);
                        aiSetFailed(self);
                        return;
                    } else {
                        botw::abi::call<void>(0x027469d0u, self);
                        return;
                    }
                }
            }
        }
    } else {
        const bool flag_17 = aiIsChildFinished(child);
        if (flag_17) {
            const u32 res_18 = botw::abi::call<u32>(0x02746754u, self, 0x0u);
            if (res_18 != 0)
                return;
            const u32 res_19 = botw::abi::call<u32>(0x02745188u, self);
            if (res_19 != 0) {
                botw::abi::call<void>(0x02744b50u, self);
                aiSetFailed(self);
                return;
            } else {
                botw::abi::call<void>(0x027469d0u, self);
                return;
            }
        } else {
            const bool flag_20 = aiIsChildFailed(child);
            if (!flag_20) {
                botw::abi::call<void>(0x02745540u, self);
                botw::abi::call<void>(0x027455a4u, self);
                return;
            } else {
                const u32 res_21 = botw::abi::call<u32>(0x02746754u, self, 0x0u);
                if (res_21 != 0)
                    return;
                const u32 res_22 = botw::abi::call<u32>(0x02745188u, self);
                if (res_22 != 0) {
                    botw::abi::call<void>(0x02744b50u, self);
                    aiSetFailed(self);
                    return;
                } else {
                    botw::abi::call<void>(0x027469d0u, self);
                    return;
                }
            }
        }
    }
}

void calc_LynelNoticeAttacked(ksys::act::ai::Ai* self) {
    if (static_cast<f32>(fieldAt<be<f32>>(self, 0x40u)) > 1.1920929e-07f) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x40u));
        if (!(static_cast<s32>(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))) <= 0)) {
            const u32 res = botw::abi::call<u32>(0x027484b4u, self);
            if (res != 0) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u) = 0x0u;
            }
        }
    } else {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u) = 0x0u;
        fieldAt<be<f32>>(self, 0x48u) = 0.0f;
        fieldAt<be<f32>>(self, 0x40u) = 1.0f;
        fieldAt<be<f32>>(self, 0x44u) = 1.0f;
        if (!(static_cast<s32>(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))) <= 0)) {
            const u32 res_2 = botw::abi::call<u32>(0x027484b4u, self);
            if (res_2 != 0) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u) = 0x0u;
            }
        }
    }
}

void calc_LynelWarp(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x10124954u>("\xe6\xb6\x88\xe5\xa4\xb1"));
        if (!is_cur_3) {
            const bool is_cur_4 = aiIsCurrentChildRaw(
                self, rodataStr<0x1012495cu>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"));
            if (!is_cur_4)
                return;
            botw::abi::call<void>(0x02755d5cu, self);
            return;
        } else {
            botw::abi::call<void>(0x02755cfcu, self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5) {
            aiIsChildChangeable(child);
            return;
        } else {
            const bool is_cur_7 =
                aiIsCurrentChildRaw(self, rodataStr<0x10124954u>("\xe6\xb6\x88\xe5\xa4\xb1"));
            if (!is_cur_7) {
                const bool is_cur_8 = aiIsCurrentChildRaw(
                    self, rodataStr<0x1012495cu>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"));
                if (!is_cur_8)
                    return;
                botw::abi::call<void>(0x02755d5cu, self);
                return;
            } else {
                botw::abi::call<void>(0x02755cfcu, self);
                return;
            }
        }
    }
}

void calc_MessageReceiveCheckBasic(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x10127410u>("\xe3\x82\xaa\xe3\x83\x95"));
    if (!is_cur) {
        const bool is_cur_2 =
            aiIsCurrentChildRaw(self, rodataStr<0x10127418u>("\xe3\x82\xaa\xe3\x83\xb3"));
        if (is_cur_2) {
            const u32 res_3 = virtualCall<u32>(self, 0xcu, 34u);
            if (res_3 != 0) {
                botw::abi::call<void>(0x02761de0u, self);
            }
        }
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(self, 0xcu, 33u);
        if (res_4 == 0)
            return;
        botw::abi::call<void>(0x02761e64u, self);
        return;
    }
}

void calc_MessageReceiveCheckEveryFrame(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02761eb0u, self);
    virtualCall<void>(self, 0xcu, 35u);
}

void calc_MimicryResetCheck(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027678ecu, self);
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (!flag_3) {
        auto* child_4 = self->vcallGetCurrentChild();
        const bool flag_5 = aiIsChildFailed(child_4);
        if (flag_5) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_NavMeshTurnAwayFromHitPos(ksys::act::ai::Ai* self) {
    const bool flag = aiIsChildFinished(self);
    if (flag)
        return;
    const bool flag_2 = aiIsChildFailed(self);
    if (flag_2)
        return;
    auto* child_3 = self->vcallGetCurrentChild();
    if (child_3 == nullptr) {
        aiSetFailed(self);
        return;
    } else {
        const bool flag_4 = aiIsChildFinished(child_3);
        if (flag_4) {
            const bool flag_5 = aiIsChildFailed(child_3);
            if (!flag_5) {
                const bool is_cur_6 =
                    aiIsCurrentChildRaw(self, rodataStr<0x1012b354u>("\xe5\x9b\x9e\xe8\xbb\xa2"));
                if (!is_cur_6) {
                    aiSetFinished(self);
                    return;
                } else {
                    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0) {
                        aiSetFinished(self);
                        return;
                    } else {
                        botw::abi::call<void>(0x0277dde0u, self);
                        return;
                    }
                }
            } else {
                aiSetFailed(self);
                return;
            }
        } else {
            const bool flag_7 = aiIsChildFailed(child_3);
            if (!flag_7)
                return;
            const bool flag_8 = aiIsChildFailed(child_3);
            if (!flag_8) {
                const bool is_cur_9 =
                    aiIsCurrentChildRaw(self, rodataStr<0x1012b354u>("\xe5\x9b\x9e\xe8\xbb\xa2"));
                if (!is_cur_9) {
                    aiSetFinished(self);
                    return;
                } else {
                    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0) {
                        aiSetFinished(self);
                        return;
                    } else {
                        botw::abi::call<void>(0x0277dde0u, self);
                        return;
                    }
                }
            } else {
                aiSetFailed(self);
                return;
            }
        }
    }
}

void calc_NewMannequinRoot(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!(flag_2)) {
        const bool flag_3 = aiIsChildFailed(child);
        if (!(flag_3)) {
            aiIsChildChangeable(child);
        }
    }
}

void calc_NPCAttentionAI(ksys::act::ai::Ai* self) {
    const bool is_cur = aiIsCurrentChildRaw(
        self, rodataStr<0x1012d5c0u>("\xe6\x8c\xaf\xe3\x82\x8a\xe5\x90\x91\xe3\x81\x8f"));
    if (!is_cur) {
        const bool is_cur_2 =
            aiIsCurrentChildRaw(self, rodataStr<0x1012d5b8u>("\xe6\xb3\xa8\xe7\x9b\xae"));
        if (is_cur_2) {
            const u32 res_3 =
                botw::abi::call<u32>(0x02b66890u, static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)),
                                     (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u),
                                     static_cast<f32>(fieldAt<be<f32>>(self, 0x44u)));
            if (res_3 == 0) {
                botw::abi::call<void>(0x0278fe6cu, self);
            }
        }
        if (static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) == -1)
            return;
        if (static_cast<f32>(fieldAt<be<f32>>(self, 0x38u)) > 1.1920929e-07f) {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x38u));
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        auto* child_4 = self->vcallGetCurrentChild();
        const bool flag_5 = aiIsChildFinished(child_4);
        if (!flag_5) {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) == -1)
                return;
            if (static_cast<f32>(fieldAt<be<f32>>(self, 0x38u)) > 1.1920929e-07f) {
                botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x38u));
                return;
            } else {
                aiSetFinished(self);
                return;
            }
        } else {
            virtualCall<void>(self, 0xcu, 33u);
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) == -1)
                return;
            if (static_cast<f32>(fieldAt<be<f32>>(self, 0x38u)) > 1.1920929e-07f) {
                botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x38u));
                return;
            } else {
                aiSetFinished(self);
                return;
            }
        }
    }
}

void calc_NPCReturnAnchor(ksys::act::ai::Ai* self) {
    const bool is_cur = aiIsCurrentChildRaw(
        self, rodataStr<0x1013059cu>("\xe6\x8c\xaf\xe3\x82\x8a\xe5\x90\x91\xe3\x81\x8f"));
    if (!is_cur) {
        const bool is_cur_2 = aiIsCurrentChildRaw(
            self, rodataStr<0x101305acu>("\xe5\xa7\xbf\xe5\x8b\xa2\xe5\xa4\x89\xe6\x9b\xb4"));
        if (is_cur_2) {
            auto* child_3 = self->vcallGetCurrentChild();
            const bool flag_4 = aiIsChildFinished(child_3);
            if (flag_4) {
                botw::abi::call<void>(0x027b4eb4u, self);
                aiSetFinished(self);
            }
        }
        return;
    } else {
        auto* child_5 = self->vcallGetCurrentChild();
        const bool flag_6 = aiIsChildFinished(child_5);
        if (!flag_6)
            return;
        botw::abi::call<void>(0x027b4fe4u, self);
        return;
    }
}

void calc_NPCSurprised(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x10131f60u>("\xe9\xa9\x9a\xe3\x81\x8f"));
    if (!is_cur) {
        const bool is_cur_2 =
            aiIsCurrentChildRaw(self, rodataStr<0x10131f68u>("\xe7\xb4\x8d\xe5\x88\x80"));
        if (is_cur_2) {
            auto* child_3 = self->vcallGetCurrentChild();
            const bool flag_4 = aiIsChildFinished(child_3);
            if (flag_4) {
                aiSetFinished(self);
            }
        }
        return;
    } else {
        auto* child_5 = self->vcallGetCurrentChild();
        const bool flag_6 = aiIsChildFinished(child_5);
        if (!flag_6)
            return;
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0) {
            aiSetFinished(self);
            return;
        } else {
            const u32 res_7 = botw::abi::call<u32>(
                0x02950df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
            if (res_7 != 0) {
                aiSetFinished(self);
                return;
            } else {
                aiChangeChildRaw(self, rodataStr<0x10131f68u>("\xe7\xb4\x8d\xe5\x88\x80"), nullptr);
                return;
            }
        }
    }
}

void calc_NushiEscapeSelector(ksys::act::ai::Ai* self) {
    const bool flag = aiIsChildFinished(self);
    if (flag)
        return;
    const bool flag_2 = aiIsChildFailed(self);
    if (flag_2)
        return;
    auto* child_3 = self->vcallGetCurrentChild();
    const bool flag_4 = aiIsChildFinished(child_3);
    if (flag_4) {
        const bool flag_5 = aiIsChildFinished(child_3);
        if (!flag_5) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_6 = aiIsChildFailed(child_3);
        if (!flag_6)
            return;
        const bool flag_7 = aiIsChildFinished(child_3);
        if (!flag_7) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_NushiWarp(ksys::act::ai::Ai* self) {
    const bool flag = aiIsChildFinished(self);
    if (flag)
        return;
    const bool flag_2 = aiIsChildFailed(self);
    if (flag_2)
        return;
    auto* child_3 = self->vcallGetCurrentChild();
    const bool flag_4 = aiIsChildFinished(child_3);
    if (flag_4) {
        const bool flag_5 = aiIsChildFinished(child_3);
        if (!flag_5) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_6 = aiIsChildFailed(child_3);
        if (!flag_6)
            return;
        const bool flag_7 = aiIsChildFinished(child_3);
        if (!flag_7) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_OneMemoryMagicBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02756a20u, self);
    auto* child_2 = self->vcallGetCurrentChild();
    aiIsChildChangeable(child_2);
}

void calc_PartHaveSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!(flag_2)) {
        const bool flag_3 = aiIsChildFailed(child);
        if (!(flag_3)) {
            const bool flag_4 = aiIsChildChangeable(child);
            if (flag_4) {
                if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)) {
                    botw::abi::call<void>(0x027e56acu, self, 0x0u);
                }
            }
        }
    }
}

void calc_PartsNoticeSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildChangeable(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x101364c4u>(
                      "\xe3\x83\x91\xe3\x83\xbc\xe3\x83\x84\xe6\xb0\x97\xe3\x81\xa5\xe3\x81\x8d"));
        if (!is_cur_3) {
            const u32 res_4 = botw::abi::call<u32>(0x027e5e50u, self);
            if (res_4 != 0) {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x101364c4u>(
                        "\xe3\x83\x91\xe3\x83\xbc\xe3\x83\x84\xe6\xb0\x97\xe3\x81\xa5\xe3\x81\x8d"),
                    nullptr);
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(0x027e5e50u, self);
            if (res_5 == 0) {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x101364b4u>(
                        "\xe3\x83\x91\xe3\x83\xbc\xe3\x83\x84\xe9\x80\x9a\xe5\xb8\xb8"),
                    nullptr);
            }
        }
    }
}

void calc_PartsSleepSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildChangeable(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x10136694u>("\xe5\xaf\x9d\xe3\x81\xa6\xe3\x82\x8b"));
        if (!is_cur_3) {
            const u32 res_4 = botw::abi::call<u32>(0x027e665cu, self);
            if (res_4 != 0) {
                aiChangeChildRaw(
                    self, rodataStr<0x10136694u>("\xe5\xaf\x9d\xe3\x81\xa6\xe3\x82\x8b"), nullptr);
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(0x027e665cu, self);
            if (res_5 == 0) {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x101366a0u>("\xe8\xb5\xb7\xe3\x81\x8d\xe3\x81\xa6\xe3\x82\x8b"),
                    nullptr);
            }
        }
    }
}

void calc_PickShootItemRoot(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x10136a68u>("\xe5\xbe\x85\xe6\xa9\x9f"));
    if (!is_cur) {
        const bool is_cur_2 =
            aiIsCurrentChildRaw(self, rodataStr<0x10136a70u>("\xe6\x89\x80\xe6\x8c\x81"));
        if (!is_cur_2) {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x24u));
            if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u)) > 1.1920929e-07f)) {
                botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x0u);
            }
            return;
        } else {
            auto* child_3 = self->vcallGetCurrentChild();
            const bool flag_4 = aiIsChildFinished(child_3);
            if (flag_4) {
                botw::abi::call<void>(0x027e79d8u, self);
                return;
            } else {
                const bool flag_5 = aiIsChildFailed(child_3);
                if (!flag_5)
                    return;
                botw::abi::call<void>(0x027e79d8u, self);
                return;
            }
        }
    } else {
        const u32 res_6 =
            botw::abi::call<u32>(0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_6 == 0) {
            botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x0u);
            return;
        } else {
            const u32 res_7 =
                botw::abi::call<u32>(0x02951ac0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_7 == 0)
                return;
            botw::abi::call<void>(0x027e7984u, self);
            return;
        }
    }
}

void calc_PracticeGuardianMiniNormal(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        aiSetFailed(self);
    } else {
        const bool flag_3 = aiIsChildFailed(child);
        if (flag_3) {
            aiSetFailed(self);
        }
    }
}

void calc_PreSleepCheck(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x10137744u>("\xe5\x9b\x9e\xe8\xbb\xa2"));
        if (is_cur_3) {
            aiChangeChildRaw(self, rodataStr<0x1013774cu>("\xe7\x9d\xa1\xe7\x9c\xa0"), nullptr);
        }
    } else {
        const bool flag_4 = aiIsChildFailed(child);
        if (flag_4) {
            const bool is_cur_5 =
                aiIsCurrentChildRaw(self, rodataStr<0x10137744u>("\xe5\x9b\x9e\xe8\xbb\xa2"));
            if (is_cur_5) {
                aiChangeChildRaw(self, rodataStr<0x1013774cu>("\xe7\x9d\xa1\xe7\x9c\xa0"), nullptr);
            }
        }
    }
}

void calc_PrevASEndSeq(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x101378d8u>("\xe7\xb5\x82\xe4\xba\x86"));
        if (!is_cur_3) {
            const bool flag_4 = aiIsChildFinished(child);
            if (!flag_4) {
                aiSetFailed(self);
                return;
            } else {
                aiSetFinished(self);
                return;
            }
        } else {
            aiChangeChildRaw(self, rodataStr<0x101378e0u>("\xe8\xa1\x8c\xe5\x8b\x95"), nullptr);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5) {
            aiIsChildChangeable(child);
            return;
        } else {
            const bool is_cur_7 =
                aiIsCurrentChildRaw(self, rodataStr<0x101378d8u>("\xe7\xb5\x82\xe4\xba\x86"));
            if (!is_cur_7) {
                const bool flag_8 = aiIsChildFinished(child);
                if (!flag_8) {
                    aiSetFailed(self);
                    return;
                } else {
                    aiSetFinished(self);
                    return;
                }
            } else {
                aiChangeChildRaw(self, rodataStr<0x101378e0u>("\xe8\xa1\x8c\xe5\x8b\x95"), nullptr);
                return;
            }
        }
    }
}

void calc_PriestBossActorEnemyRoot(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x02b50b8cu);
    if (res == 0) {
        virtualCall<void>(self, 0xcu, 47u);
        virtualCall<void>(self, 0xcu, 48u);
        virtualCall<void>(self, 0xcu, 49u);
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 50u);
        if (res_3 == 0) {
            const u32 res_4 = virtualCall<u32>(self, 0xcu, 52u);
            if (res_4 == 0) {
                botw::abi::call<void>(0x025e7950u, self);
            }
        }
    }
}

void calc_PriestBossAttackGrave(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02504fccu, self);
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x1013ba34u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
    if (is_cur) {
        const u32 res_2 = botw::abi::call<u32>(0x0280ccb0u, self);
        if (res_2 != 0) {
            auto* child_3 = self->vcallGetCurrentChild();
            aiSetFinished(child_3);
        }
    }
}

void calc_PriestBossBlowoffDamageSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!flag_2)
        return;
    const bool is_cur_3 = aiIsCurrentChildRaw(
        self, rodataStr<0x1013c148u>("\xe3\x83\xaa\xe3\x82\xa2\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7"
                                     "\xe3\x83\xb3\xe6\xba\x96\xe5\x82\x99"));
    if (!is_cur_3) {
        aiSetFinished(self);
        return;
    } else {
        botw::abi::call<void>(0x0280f1b8u, self);
        return;
    }
}

void calc_PriestBossDamageTypeSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool flag_3 = aiIsChildFinished(child);
        if (!flag_3) {
            const bool flag_4 = aiIsChildFailed(child);
            if (flag_4) {
                aiSetFailed(self);
            }
            const bool flag_5 = aiIsChildChangeable(child);
            if (!flag_5) {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                return;
            } else {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                return;
            }
        } else {
            aiSetFinished(self);
            const bool flag_6 = aiIsChildChangeable(child);
            if (!flag_6) {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                return;
            } else {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                return;
            }
        }
    } else {
        const bool flag_7 = aiIsChildFailed(child);
        if (!flag_7) {
            const bool flag_8 = aiIsChildChangeable(child);
            if (!flag_8) {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                return;
            } else {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                return;
            }
        } else {
            const bool flag_9 = aiIsChildFinished(child);
            if (!flag_9) {
                const bool flag_10 = aiIsChildFailed(child);
                if (flag_10) {
                    aiSetFailed(self);
                }
                const bool flag_11 = aiIsChildChangeable(child);
                if (!flag_11) {
                    fieldAt<u8>(self, 0xbu) =
                        static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                    return;
                } else {
                    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                    return;
                }
            } else {
                aiSetFinished(self);
                const bool flag_12 = aiIsChildChangeable(child);
                if (!flag_12) {
                    fieldAt<u8>(self, 0xbu) =
                        static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                    return;
                } else {
                    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                    return;
                }
            }
        }
    }
}

void calc_PriestBossGiantDeadSelector(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        aiSetFinished(self);
    } else {
        const bool flag_3 = aiIsChildFailed(child);
        if (flag_3) {
            aiSetFinished(self);
        }
    }
}

void calc_PriestBossNormalQuickRecover(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027fea34u);
    auto* child_2 = self->vcallGetCurrentChild();
    if (child_2 == nullptr)
        return;
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3) {
        const bool flag_4 = aiIsChildFinished(child_2);
        if (!flag_4) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child_2);
        if (!flag_5)
            return;
        const bool flag_6 = aiIsChildFinished(child_2);
        if (!flag_6) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_PriestBossPhaseFinish(ksys::act::ai::Ai* self) {
    const bool flag = aiIsChildFinished(self);
    if (flag)
        return;
    const bool flag_2 = aiIsChildFailed(self);
    if (flag_2)
        return;
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x58u));
    if (static_cast<f32>(fieldAt<be<f32>>(self, 0x58u)) > 1.1920929e-07f) {
        if (!(fieldAt<u8>(self, 0x64u) != 0)) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x58u)) > 5.0f)) {
                botw::abi::call<void>(0x02836718u, self);
                fieldAt<u8>(self, 0x64u) = static_cast<u8>(0x1u);
            }
        }
        return;
    } else {
        botw::abi::call<void>(0x028366e0u);
        botw::abi::call<void>(0x0339a080u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        aiSetFinished(self);
        return;
    }
}

void calc_RemainsFireBattleStepSelector(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x0285db10u, self);
    if (res != 0) {
        botw::abi::call<void>(0x0285dbf0u, self);
    }
}

void calc_ReuseBulletPartsRoot(ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(self, 0x54u) != 0) {
        botw::abi::call<void>(0x02874d98u, self);
        return;
    } else {
        auto* child = self->vcallGetCurrentChild();
        const bool flag_2 = aiIsChildFinished(child);
        if (flag_2) {
            botw::abi::call<void>(0x02874d98u, self);
            const bool is_cur_3 = aiIsCurrentChildRaw(
                self, rodataStr<0x1014b1ccu>("\xe6\x8a\x95\xe6\x93\xb2\xe7\x94\x9f\xe6\x88\x90"));
            if (!is_cur_3)
                return;
            virtualCall<void>(self, 0xcu, 33u);
            return;
        } else {
            const bool flag_4 = aiIsChildFailed(child);
            if (!flag_4) {
                const bool flag_5 = aiIsChildChangeable(child);
                if (flag_5) {
                    auto* res_6 =
                        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
                    if (res_6 != 0) {
                        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res_6, 0x0u))) >
                              0)) {
                            botw::abi::call<void>(0x02874d98u, self);
                        }
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x02874d98u, self);
                const bool is_cur_7 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x1014b1ccu>("\xe6\x8a\x95\xe6\x93\xb2\xe7\x94\x9f\xe6\x88\x90"));
                if (!is_cur_7)
                    return;
                virtualCall<void>(self, 0xcu, 33u);
                return;
            }
        }
    }
}

void calc_RopeRoot(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        aiChangeChildRaw(self, rodataStr<0x1014bc34u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
    } else {
        const bool flag_3 = aiIsChildFailed(child);
        if (flag_3) {
            aiChangeChildRaw(self, rodataStr<0x1014bc34u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
        } else {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x28u));
            if (res_4 != 0) {
                const bool flag_5 = aiIsChildChangeable(child);
                if (flag_5) {
                    const bool is_cur_6 = aiIsCurrentChildRaw(
                        self, rodataStr<0x1014bc34u>("\xe9\x80\x9a\xe5\xb8\xb8"));
                    if (!is_cur_6) {
                        const bool is_cur_7 = aiIsCurrentChildRaw(
                            self, rodataStr<0x1014bc3cu>("\xe5\x88\x87\xe6\x96\xad"));
                        if (is_cur_7) {
                            aiChangeChildRaw(
                                self, rodataStr<0x1014bc34u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
                        } else {
                            const bool is_cur_8 = aiIsCurrentChildRaw(
                                self, rodataStr<0x1014bc44u>(
                                          "\xe7\x87\x83\xe3\x81\x88\xe5\xb0\xbd\xe3\x81\x8d"));
                            if (is_cur_8) {
                                if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x614u) ==
                                    0) {
                                    aiChangeChildRaw(
                                        self, rodataStr<0x1014bc34u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                                        nullptr);
                                } else {
                                    aiChangeChildRaw(
                                        self,
                                        rodataStr<0x1014bc44u>(
                                            "\xe7\x87\x83\xe3\x81\x88\xe5\xb0\xbd\xe3\x81\x8d"),
                                        nullptr);
                                }
                            }
                        }
                    } else {
                        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x5f9u) == 0) {
                            if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x614u) ==
                                  0)) {
                                aiChangeChildRaw(
                                    self,
                                    rodataStr<0x1014bc44u>(
                                        "\xe7\x87\x83\xe3\x81\x88\xe5\xb0\xbd\xe3\x81\x8d"),
                                    nullptr);
                            }
                        } else {
                            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x610u))) != 2) {
                                aiChangeChildRaw(self,
                                                 rodataStr<0x1014bc3cu>("\xe5\x88\x87\xe6\x96\xad"),
                                                 nullptr);
                            } else {
                                if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)),
                                                  0x614u) == 0)) {
                                    aiChangeChildRaw(
                                        self,
                                        rodataStr<0x1014bc44u>(
                                            "\xe7\x87\x83\xe3\x81\x88\xe5\xb0\xbd\xe3\x81\x8d"),
                                        nullptr);
                                }
                            }
                        }
                    }
                }
            } else {
                aiChangeChildRaw(self, rodataStr<0x1014bc34u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
            }
        }
    }
}

void calc_SandwormBlownOff(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x1014cae4u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
        if (!is_cur_3) {
            const bool is_cur_4 = aiIsCurrentChildRaw(
                self, rodataStr<0x1014cac4u>(
                          "\xe3\x81\xb4\xe3\x82\x88\xe3\x82\x8a\xe9\x96\x8b\xe5\xa7\x8b"));
            if (!is_cur_4) {
                const bool is_cur_5 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x1014cafcu>("\xe3\x81\xb4\xe3\x82\x88\xe3\x82\x8a\xe4\xb8\xad"));
                if (is_cur_5) {
                    botw::abi::call<void>(0x0287ee08u, self);
                    return;
                } else {
                    const bool is_cur_6 = aiIsCurrentChildRaw(
                        self, rodataStr<0x1014cad4u>(
                                  "\xe3\x81\xb4\xe3\x82\x88\xe3\x82\x8a\xe7\xb5\x82\xe4\xba\x86"));
                    if (!is_cur_6) {
                        const bool is_cur_7 = aiIsCurrentChildRaw(
                            self, rodataStr<0x1014caf0u>("\xe5\xbe\x8c\xe6\x94\xbb\xe6\x92\x83"));
                        if (!is_cur_7)
                            return;
                        aiSetFinished(self);
                        return;
                    } else {
                        botw::abi::call<void>(0x0287ee18u, self);
                        return;
                    }
                }
            } else {
                botw::abi::call<void>(0x0287eddcu, self);
                return;
            }
        } else {
            botw::abi::call<void>(0x0287ed34u, self);
            return;
        }
    } else {
        const bool flag_8 = aiIsChildFailed(child);
        if (!flag_8) {
            const bool is_cur_9 = aiIsCurrentChildRaw(
                self, rodataStr<0x1014cafcu>("\xe3\x81\xb4\xe3\x82\x88\xe3\x82\x8a\xe4\xb8\xad"));
            if (is_cur_9) {
                botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x24u));
                if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u)) > 1.1920929e-07f)) {
                    botw::abi::call<void>(0x0287ee08u, self);
                }
            }
            return;
        } else {
            const bool is_cur_10 = aiIsCurrentChildRaw(
                self, rodataStr<0x1014cae4u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            if (!is_cur_10) {
                const bool is_cur_11 = aiIsCurrentChildRaw(
                    self, rodataStr<0x1014cac4u>(
                              "\xe3\x81\xb4\xe3\x82\x88\xe3\x82\x8a\xe9\x96\x8b\xe5\xa7\x8b"));
                if (!is_cur_11) {
                    const bool is_cur_12 = aiIsCurrentChildRaw(
                        self,
                        rodataStr<0x1014cafcu>("\xe3\x81\xb4\xe3\x82\x88\xe3\x82\x8a\xe4\xb8\xad"));
                    if (is_cur_12) {
                        botw::abi::call<void>(0x0287ee08u, self);
                        return;
                    } else {
                        const bool is_cur_13 = aiIsCurrentChildRaw(
                            self,
                            rodataStr<0x1014cad4u>(
                                "\xe3\x81\xb4\xe3\x82\x88\xe3\x82\x8a\xe7\xb5\x82\xe4\xba\x86"));
                        if (!is_cur_13) {
                            const bool is_cur_14 = aiIsCurrentChildRaw(
                                self,
                                rodataStr<0x1014caf0u>("\xe5\xbe\x8c\xe6\x94\xbb\xe6\x92\x83"));
                            if (!is_cur_14)
                                return;
                            aiSetFinished(self);
                            return;
                        } else {
                            botw::abi::call<void>(0x0287ee18u, self);
                            return;
                        }
                    }
                } else {
                    botw::abi::call<void>(0x0287eddcu, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x0287ed34u, self);
                return;
            }
        }
    }
}

void calc_SandwormLost(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool is_cur_2 =
        aiIsCurrentChildRaw(self, rodataStr<0x1014d178u>("\xe6\xbd\x9c\xe3\x82\x8b"));
    if (!is_cur_2) {
        botw::abi::call<void>(0x025ba774u, self);
        return;
    } else {
        const bool flag_3 = aiIsChildFinished(child);
        if (flag_3) {
            virtualCall<void>(self, 0xcu, 33u);
            return;
        } else {
            const bool flag_4 = aiIsChildFailed(child);
            if (!flag_4)
                return;
            virtualCall<void>(self, 0xcu, 33u);
            return;
        }
    }
}

void calc_SandwormStun(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x1014e838u>("\xe6\xb0\x97\xe7\xb5\xb6"));
        if (!is_cur_3) {
            aiSetFinished(self);
            return;
        } else {
            botw::abi::call<void>(0x0288c7a0u, self);
            return;
        }
    } else {
        const bool flag_4 = aiIsChildFailed(child);
        if (!flag_4)
            return;
        const bool is_cur_5 =
            aiIsCurrentChildRaw(self, rodataStr<0x1014e838u>("\xe6\xb0\x97\xe7\xb5\xb6"));
        if (!is_cur_5) {
            aiSetFinished(self);
            return;
        } else {
            botw::abi::call<void>(0x0288c7a0u, self);
            return;
        }
    }
}

void calc_SeqAtHitAction(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x02c19940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x02898520u, self);
}

void calc_SeqCloseDistTwoAction(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x0288f1b4u, self);
    if (res != 0) {
        fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x02898520u, self);
}

void calc_SeqGroundHit(ksys::act::ai::Ai* self) {
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x1014f758u>("\xe7\xa9\xba\xe4\xb8\xad"));
    if (is_cur) {
        auto* child_2 = self->vcallGetCurrentChild();
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x02890c24u, self);
            if (res_3 != 0) {
                aiChangeChildRaw(self, rodataStr<0x1014f760u>("\xe5\x9c\xb0\xe4\xb8\x8a"), nullptr);
            } else {
                const bool flag_4 = aiIsChildFinished(child_2);
                if (flag_4) {
                    aiChangeChildRaw(self, rodataStr<0x1014f760u>("\xe5\x9c\xb0\xe4\xb8\x8a"),
                                     nullptr);
                } else {
                    const bool flag_5 = aiIsChildFailed(child_2);
                    if (flag_5) {
                        aiChangeChildRaw(self, rodataStr<0x1014f760u>("\xe5\x9c\xb0\xe4\xb8\x8a"),
                                         nullptr);
                    }
                }
            }
        } else {
            const bool flag_6 = aiIsChildChangeable(child_2);
            if (flag_6) {
                const u32 res_7 = botw::abi::call<u32>(0x02890c24u, self);
                if (res_7 != 0) {
                    aiChangeChildRaw(self, rodataStr<0x1014f760u>("\xe5\x9c\xb0\xe4\xb8\x8a"),
                                     nullptr);
                } else {
                    const bool flag_8 = aiIsChildFinished(child_2);
                    if (flag_8) {
                        aiChangeChildRaw(self, rodataStr<0x1014f760u>("\xe5\x9c\xb0\xe4\xb8\x8a"),
                                         nullptr);
                    } else {
                        const bool flag_9 = aiIsChildFailed(child_2);
                        if (flag_9) {
                            aiChangeChildRaw(
                                self, rodataStr<0x1014f760u>("\xe5\x9c\xb0\xe4\xb8\x8a"), nullptr);
                        }
                    }
                }
            }
        }
    }
}

void calc_SeqGroundHitAssassinBoss(ksys::act::ai::Ai* self) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu))) < 3) {
        fieldAt<be<u32>>(self, 0x2cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0x1u);
        return;
    } else {
        botw::abi::call<void>(0x02890d30u, self);
        return;
    }
}

void calc_SeqHiddenOctarockSearch(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x1014fa7cu>("\xe3\x82\xb5\xe3\x83\xbc\xe3\x83\x81"));
        if (!is_cur_3) {
            aiSetFinished(self);
            return;
        } else {
            const bool flag_4 = aiIsChildFinished(child);
            if (!flag_4) {
                botw::abi::call<void>(0x02891780u, self);
                return;
            } else {
                botw::abi::call<void>(0x02891770u, self);
                return;
            }
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5) {
            aiIsChildChangeable(child);
            return;
        } else {
            const bool is_cur_7 = aiIsCurrentChildRaw(
                self, rodataStr<0x1014fa7cu>("\xe3\x82\xb5\xe3\x83\xbc\xe3\x83\x81"));
            if (!is_cur_7) {
                aiSetFinished(self);
                return;
            } else {
                const bool flag_8 = aiIsChildFinished(child);
                if (!flag_8) {
                    botw::abi::call<void>(0x02891780u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x02891770u, self);
                    return;
                }
            }
        }
    }
}

void calc_SeqIfElseAction(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x1014fc04u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
        if (is_cur_3) {
            const bool flag_4 = aiIsChildFailed(child);
            if (!flag_4) {
                aiChangeChildRaw(
                    self, rodataStr<0x1014fc10u>("\xe5\xbe\x8c\xe8\xa1\x8c\xe5\x8b\x95"), nullptr);
            } else {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x1014fbf4u>(
                        "\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95\xe5\xa4\xb1\xe6\x95\x97"),
                    nullptr);
            }
        }
        return;
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5) {
            aiIsChildChangeable(child);
            return;
        } else {
            const bool is_cur_7 = aiIsCurrentChildRaw(
                self, rodataStr<0x1014fc04u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            if (is_cur_7) {
                const bool flag_8 = aiIsChildFailed(child);
                if (!flag_8) {
                    aiChangeChildRaw(self,
                                     rodataStr<0x1014fc10u>("\xe5\xbe\x8c\xe8\xa1\x8c\xe5\x8b\x95"),
                                     nullptr);
                } else {
                    aiChangeChildRaw(
                        self,
                        rodataStr<0x1014fbf4u>(
                            "\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95\xe5\xa4\xb1\xe6\x95\x97"),
                        nullptr);
                }
            }
            return;
        }
    }
}

void calc_SeqIfFailAction(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x1014fdc0u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
        if (!is_cur_3)
            return;
        const bool flag_4 = aiIsChildFailed(child);
        if (!flag_4)
            return;
        aiChangeChildRaw(
            self,
            rodataStr<0x1014fdb0u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95\xe5\xa4\xb1\xe6\x95\x97"),
            nullptr);
        return;
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5) {
            aiIsChildChangeable(child);
            return;
        } else {
            const bool is_cur_7 = aiIsCurrentChildRaw(
                self, rodataStr<0x1014fdc0u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            if (!is_cur_7)
                return;
            const bool flag_8 = aiIsChildFailed(child);
            if (!flag_8)
                return;
            aiChangeChildRaw(self,
                             rodataStr<0x1014fdb0u>(
                                 "\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95\xe5\xa4\xb1\xe6\x95\x97"),
                             nullptr);
            return;
        }
    }
}

void calc_SeqNextMessage(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02898520u, self);
    if (fieldAt<u8>(self, 0x60u) == 0) {
        if (!(fieldAt<u8>(self, 0x4cu) == 0)) {
            fieldAt<u8>(self, 0x60u) = static_cast<u8>(0x1u);
        }
        return;
    } else {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x54u), -1.0f);
        return;
    }
}

void calc_SeqOctarockAttack(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x10150128u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
        if (!(is_cur_3)) {
            const bool is_cur_4 = aiIsCurrentChildRaw(
                self, rodataStr<0x10150134u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"));
            if (is_cur_4) {
                botw::abi::call<void>(0x02892f64u, self, 0x0u);
            }
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (flag_5) {
            const bool is_cur_6 = aiIsCurrentChildRaw(
                self, rodataStr<0x10150128u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            if (!(is_cur_6)) {
                const bool is_cur_7 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10150134u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"));
                if (is_cur_7) {
                    botw::abi::call<void>(0x02892f64u, self, 0x0u);
                }
            }
        }
    }
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02896510u, self);
}

void calc_SeqThreeAction(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
            const bool is_cur_3 = aiIsCurrentChildRaw(
                self, rodataStr<0x10150b58u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            if (!is_cur_3) {
                const bool is_cur_4 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10150b64u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"));
                if (!is_cur_4) {
                    const bool flag_5 = aiIsChildFinished(child);
                    if (!flag_5) {
                        aiSetFailed(self);
                        return;
                    } else {
                        aiSetFinished(self);
                        return;
                    }
                } else {
                    aiChangeChildRaw(self,
                                     rodataStr<0x10150b70u>("\xe5\xbe\x8c\xe8\xa1\x8c\xe5\x8b\x95"),
                                     nullptr);
                    return;
                }
            } else {
                aiChangeChildRaw(
                    self, rodataStr<0x10150b64u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"), nullptr);
                return;
            }
        } else {
            const bool flag_6 = aiIsChildFailed(child);
            if (flag_6) {
                aiSetFailed(self);
                return;
            } else {
                const bool is_cur_7 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10150b58u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                if (!is_cur_7) {
                    const bool is_cur_8 = aiIsCurrentChildRaw(
                        self, rodataStr<0x10150b64u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"));
                    if (!is_cur_8) {
                        const bool flag_9 = aiIsChildFinished(child);
                        if (!flag_9) {
                            aiSetFailed(self);
                            return;
                        } else {
                            aiSetFinished(self);
                            return;
                        }
                    } else {
                        aiChangeChildRaw(
                            self, rodataStr<0x10150b70u>("\xe5\xbe\x8c\xe8\xa1\x8c\xe5\x8b\x95"),
                            nullptr);
                        return;
                    }
                } else {
                    aiChangeChildRaw(self,
                                     rodataStr<0x10150b64u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"),
                                     nullptr);
                    return;
                }
            }
        }
    } else {
        const bool flag_10 = aiIsChildFailed(child);
        if (!flag_10)
            return;
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
            const bool is_cur_11 = aiIsCurrentChildRaw(
                self, rodataStr<0x10150b58u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            if (!is_cur_11) {
                const bool is_cur_12 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10150b64u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"));
                if (!is_cur_12) {
                    const bool flag_13 = aiIsChildFinished(child);
                    if (!flag_13) {
                        aiSetFailed(self);
                        return;
                    } else {
                        aiSetFinished(self);
                        return;
                    }
                } else {
                    aiChangeChildRaw(self,
                                     rodataStr<0x10150b70u>("\xe5\xbe\x8c\xe8\xa1\x8c\xe5\x8b\x95"),
                                     nullptr);
                    return;
                }
            } else {
                aiChangeChildRaw(
                    self, rodataStr<0x10150b64u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"), nullptr);
                return;
            }
        } else {
            const bool flag_14 = aiIsChildFailed(child);
            if (flag_14) {
                aiSetFailed(self);
                return;
            } else {
                const bool is_cur_15 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10150b58u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                if (!is_cur_15) {
                    const bool is_cur_16 = aiIsCurrentChildRaw(
                        self, rodataStr<0x10150b64u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"));
                    if (!is_cur_16) {
                        const bool flag_17 = aiIsChildFinished(child);
                        if (!flag_17) {
                            aiSetFailed(self);
                            return;
                        } else {
                            aiSetFinished(self);
                            return;
                        }
                    } else {
                        aiChangeChildRaw(
                            self, rodataStr<0x10150b70u>("\xe5\xbe\x8c\xe8\xa1\x8c\xe5\x8b\x95"),
                            nullptr);
                        return;
                    }
                } else {
                    aiChangeChildRaw(self,
                                     rodataStr<0x10150b64u>("\xe4\xb8\xad\xe8\xa1\x8c\xe5\x8b\x95"),
                                     nullptr);
                    return;
                }
            }
        }
    }
}

void calc_SetPartBind(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFailed(child_3);
        if (flag_4) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_SimpleASBridge(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(self);
    if (!(flag_2)) {
        const bool flag_3 = aiIsChildFailed(self);
        if (!(flag_3)) {
            const bool flag_4 = aiIsChildFinished(child);
            if (!flag_4) {
                const bool flag_5 = aiIsChildFailed(child);
                if (flag_5) {
                    aiSetFailed(self);
                }
                if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                        0x394u)) == 0)) {
                    const u32 res_6 =
                        botw::abi::call<u32>(0x0370e3bcu,
                                             static_cast<u32>(fieldAt<be<u32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x0u, 0x0u);
                    if (res_6 != 0) {
                        aiSetFinished(self);
                    }
                }
            } else {
                aiSetFinished(self);
                if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                        0x394u)) == 0)) {
                    const u32 res_7 =
                        botw::abi::call<u32>(0x0370e3bcu,
                                             static_cast<u32>(fieldAt<be<u32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x0u, 0x0u);
                    if (res_7 != 0) {
                        aiSetFinished(self);
                    }
                }
            }
        }
    }
    const bool flag_8 = aiIsChildChangeable(self);
    if (!(flag_8)) {
        const bool flag_9 = aiIsChildChangeable(child);
        if (flag_9) {
            fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
        }
    }
}

void calc_SimpleLiftable(ksys::act::ai::Ai* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 35u);
    if (res == 0) {
        auto* child_2 = self->vcallGetCurrentChild();
        const bool flag_3 = aiIsChildFinished(child_2);
        if (flag_3) {
            const bool is_cur_4 =
                aiIsCurrentChildRaw(self, rodataStr<0x10153bdcu>("\xe6\x89\x80\xe6\x8c\x81"));
            if (!(is_cur_4)) {
                aiIsCurrentChildRaw(self, rodataStr<0x10153be4u>(
                                              "\xe6\x8a\x95\xe6\x93\xb2\xe7\x94\x9f\xe6\x88\x90"));
            }
            botw::abi::call<void>(0x028a4ddcu, self);
        } else {
            const bool flag_6 = aiIsChildFailed(child_2);
            if (flag_6) {
                const bool is_cur_7 =
                    aiIsCurrentChildRaw(self, rodataStr<0x10153bdcu>("\xe6\x89\x80\xe6\x8c\x81"));
                if (!(is_cur_7)) {
                    aiIsCurrentChildRaw(
                        self,
                        rodataStr<0x10153be4u>("\xe6\x8a\x95\xe6\x93\xb2\xe7\x94\x9f\xe6\x88\x90"));
                }
                botw::abi::call<void>(0x028a4ddcu, self);
            }
        }
        return;
    } else {
        if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0x40000000u) != 0) {
            botw::abi::call<void>(0x028a4d48u, self);
            return;
        } else {
            if (fieldAt<u8>(self, 0x3cu) == 0) {
                auto* child_9 = self->vcallGetCurrentChild();
                const bool flag_10 = aiIsChildFinished(child_9);
                if (flag_10) {
                    const bool is_cur_11 = aiIsCurrentChildRaw(
                        self, rodataStr<0x10153bdcu>("\xe6\x89\x80\xe6\x8c\x81"));
                    if (!(is_cur_11)) {
                        aiIsCurrentChildRaw(
                            self, rodataStr<0x10153be4u>(
                                      "\xe6\x8a\x95\xe6\x93\xb2\xe7\x94\x9f\xe6\x88\x90"));
                    }
                    botw::abi::call<void>(0x028a4ddcu, self);
                } else {
                    const bool flag_13 = aiIsChildFailed(child_9);
                    if (flag_13) {
                        const bool is_cur_14 = aiIsCurrentChildRaw(
                            self, rodataStr<0x10153bdcu>("\xe6\x89\x80\xe6\x8c\x81"));
                        if (!(is_cur_14)) {
                            aiIsCurrentChildRaw(
                                self, rodataStr<0x10153be4u>(
                                          "\xe6\x8a\x95\xe6\x93\xb2\xe7\x94\x9f\xe6\x88\x90"));
                        }
                        botw::abi::call<void>(0x028a4ddcu, self);
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x028a4d48u, self);
                return;
            }
        }
    }
}

void calc_SimpleLiftableDLC(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028a5b34u, self);
    const u32 res = botw::abi::call<u32>(0x028a5bd0u, self);
    if (res == 0) {
        auto* child_2 = self->vcallGetCurrentChild();
        const bool flag_3 = aiIsChildFinished(child_2);
        if (flag_3) {
            botw::abi::call<void>(0x028a594cu, self);
        } else {
            const bool flag_4 = aiIsChildFailed(child_2);
            if (flag_4) {
                botw::abi::call<void>(0x028a594cu, self);
            }
        }
        return;
    } else {
        if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0x40000000u) != 0) {
            botw::abi::call<void>(0x028a58b8u, self);
            return;
        } else {
            if (fieldAt<u8>(self, 0x40u) == 0) {
                auto* child_5 = self->vcallGetCurrentChild();
                const bool flag_6 = aiIsChildFinished(child_5);
                if (flag_6) {
                    botw::abi::call<void>(0x028a594cu, self);
                } else {
                    const bool flag_7 = aiIsChildFailed(child_5);
                    if (flag_7) {
                        botw::abi::call<void>(0x028a594cu, self);
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x028a58b8u, self);
                return;
            }
        }
    }
}

void calc_SimpleLineBeam(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!(flag_2)) {
        const bool flag_3 = aiIsChildFailed(child);
        if (!(flag_3)) {
            const bool flag_4 = aiIsChildChangeable(child);
            if (flag_4) {
                const bool is_cur_5 =
                    aiIsCurrentChildRaw(self, rodataStr<0x10153facu>("\xe6\x94\xbb\xe6\x92\x83"));
                if (!is_cur_5) {
                    if (!((static_cast<u16>(fieldAt<be<u16>>(self, 0x68u)) & 0x2u) == 0)) {
                        aiChangeChildRaw(self, rodataStr<0x10153facu>("\xe6\x94\xbb\xe6\x92\x83"),
                                         nullptr);
                    }
                } else {
                    if (!((static_cast<u16>(fieldAt<be<u16>>(self, 0x68u)) & 0x4u) == 0)) {
                        aiChangeChildRaw(self, rodataStr<0x10153fb4u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                                         nullptr);
                    }
                }
            }
        }
    }
}

void calc_SiteBossBlowOff(ksys::act::ai::Ai* self) {
    const bool is_cur = aiIsCurrentChildRaw(
        self,
        rodataStr<0x10154f2cu>("\xe5\xa4\xa7\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8"));
    auto* child_2 = self->vcallGetCurrentChild();
    if (!is_cur) {
        const bool flag_3 = aiIsChildFinished(child_2);
        if (!flag_3) {
            auto* child_4 = self->vcallGetCurrentChild();
            const bool flag_5 = aiIsChildFailed(child_4);
            if (flag_5) {
                aiSetFailed(self);
            }
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_6 = aiIsChildFinished(child_2);
        if (flag_6) {
            aiChangeChildRaw(
                self, rodataStr<0x10154f3cu>("\xe3\x81\xb5\xe3\x81\xa3\xe3\x81\xa8\xe3\x81\xb3"),
                nullptr);
            return;
        } else {
            const bool flag_7 = aiIsChildFailed(child_2);
            if (!flag_7)
                return;
            aiChangeChildRaw(
                self, rodataStr<0x10154f3cu>("\xe3\x81\xb5\xe3\x81\xa3\xe3\x81\xa8\xe3\x81\xb3"),
                nullptr);
            return;
        }
    }
}

void calc_SiteBossNormalRoot(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        aiChangeChildRaw(self, rodataStr<0x101570e4u>("\xe6\x94\xbb\xe6\x92\x83"), nullptr);
    } else {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x101570ecu>("\xe5\xbe\x85\xe6\xa9\x9f"));
        if (is_cur_3) {
            const u32 res_4 = botw::abi::call<u32>(0x028be6a4u, self);
            if (res_4 != 0) {
                aiChangeChildRaw(self, rodataStr<0x101570e4u>("\xe6\x94\xbb\xe6\x92\x83"), nullptr);
            }
        }
    }
}

void calc_SiteBossSpearLifeSelector(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (!flag_3) {
        auto* child_4 = self->vcallGetCurrentChild();
        const bool flag_5 = aiIsChildFailed(child_4);
        if (flag_5) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_StalEnemyDoShootPartSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool flag_3 = aiIsChildFinished(child);
        if (flag_3) {
            aiSetFinished(self);
        }
        const bool flag_4 = aiIsChildFailed(child);
        if (!flag_4)
            return;
        aiSetFailed(self);
        return;
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5) {
            aiIsChildChangeable(child);
            return;
        } else {
            const bool flag_7 = aiIsChildFinished(child);
            if (flag_7) {
                aiSetFinished(self);
            }
            const bool flag_8 = aiIsChildFailed(child);
            if (!flag_8)
                return;
            aiSetFailed(self);
            return;
        }
    }
}

void calc_StalEnemySleep(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028e8150u, self);
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x1015dc44u>("\xe7\x9d\xa1\xe7\x9c\xa0"));
    if (!is_cur)
        return;
    const u32 res_2 =
        botw::abi::call<u32>(0x03399fdcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_2 == 0)
        return;
    if (fieldAt<u8>(self, 0x50u) == 0) {
        fieldAt<u8>(self, 0x50u) = static_cast<u8>(0x0u);
        auto* res_3 =
            botw::abi::call<void*>(0x02b5d81cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_3 != 0) {
            fieldAt<u8>(res_3, 0x4u) = static_cast<u8>((fieldAt<u8>(res_3, 0x4u) | 0x10u));
        }
        return;
    } else {
        const u32 res_4 = botw::abi::call<u32>(0x028f6340u, self);
        if (res_4 == 0) {
            fieldAt<u8>(self, 0x50u) = static_cast<u8>(0x0u);
            auto* res_5 =
                botw::abi::call<void*>(0x02b5d81cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_5 != 0) {
                fieldAt<u8>(res_5, 0x4u) = static_cast<u8>((fieldAt<u8>(res_5, 0x4u) | 0x10u));
            }
            return;
        } else {
            botw::abi::call<void>(0x03797a04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
                                  0x0u, 0x0u);
            return;
        }
    }
}

void calc_StalPartsHasSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildChangeable(child);
    if (flag_2) {
        const u32 res_3 = botw::abi::call<u32>(
            0x02b5c744u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
        if (res_3 == 0) {
            const bool is_cur_4 =
                aiIsCurrentChildRaw(self, rodataStr<0x1015f120u>("\xe3\x81\x82\xe3\x82\x8b"));
            if (is_cur_4) {
                aiChangeChildRaw(self, rodataStr<0x1015f118u>("\xe3\x81\xaa\xe3\x81\x84"), nullptr);
            }
        } else {
            const bool is_cur_5 =
                aiIsCurrentChildRaw(self, rodataStr<0x1015f118u>("\xe3\x81\xaa\xe3\x81\x84"));
            if (is_cur_5) {
                aiChangeChildRaw(self, rodataStr<0x1015f120u>("\xe3\x81\x82\xe3\x82\x8b"), nullptr);
            }
        }
    }
}

void calc_SwarmStopTimerEscape(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0290c184u, self);
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x50u)) != 0) {
        const u32 res = botw::abi::call<u32>(0x0378c788u, (reinterpret_cast<u8*>(self) + 0x50u));
        if (res == 0) {
            const u32 res_2 =
                botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x50u));
            if (res_2 != 0) {
                botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x50u));
            }
            return;
        } else {
            botw::abi::call<void>(0x0290e9d0u, self);
            return;
        }
    } else {
        if (fieldAt<u8>(self, 0x54u) == 0)
            return;
        const u32 res_3 = botw::abi::call<u32>(0x0378c788u, (reinterpret_cast<u8*>(self) + 0x50u));
        if (res_3 == 0) {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x50u));
            if (res_4 != 0) {
                botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x50u));
            }
            return;
        } else {
            botw::abi::call<void>(0x0290e9d0u, self);
            return;
        }
    }
}

void calc_SwitchHitOnce(ksys::act::ai::Ai* self) {
    const bool is_cur = aiIsCurrentChildRaw(
        self, rodataStr<0x101632c8u>("\xe3\x82\xaa\xe3\x83\xb3\xe5\xbe\x85\xe6\xa9\x9f"));
    if (!(is_cur)) {
        botw::abi::call<void>(0x02913d94u, self);
    }
}

void calc_TargetBaitTypeSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFinished(child_3);
        if (!flag_4) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5)
            return;
        auto* child_6 = self->vcallGetCurrentChild();
        const bool flag_7 = aiIsChildFinished(child_6);
        if (!flag_7) {
            aiSetFailed(self);
            return;
        } else {
            aiSetFinished(self);
            return;
        }
    }
}

void calc_TargetClimbSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2)
        return;
    const bool flag_3 = aiIsChildFailed(child);
    if (flag_3)
        return;
    const bool flag_4 = aiIsChildChangeable(child);
    if (!flag_4)
        return;
    const bool is_cur_5 = aiIsCurrentChildRaw(
        self, rodataStr<0x101655e0u>("\xe5\xaf\xbe\xe8\xb1\xa1\xe9\x80\x9a\xe5\xb8\xb8"));
    if (!is_cur_5) {
        const bool is_cur_6 = aiIsCurrentChildRaw(
            self, rodataStr<0x101655f0u>(
                      "\xe5\xaf\xbe\xe8\xb1\xa1\xe3\x82\x88\xe3\x81\x98\xe7\x99\xbb\xe3\x82\x8a"));
        if (is_cur_6) {
            const u32 res_7 = botw::abi::call<u32>(0x0291de44u, self);
            if (res_7 == 0) {
                botw::abi::call<void>(0x0291dfacu, self, 0x0u);
            }
        }
        return;
    } else {
        const u32 res_8 = botw::abi::call<u32>(0x0291de44u, self);
        if (res_8 == 0)
            return;
        botw::abi::call<void>(0x0291df9cu, self, 0x0u);
        return;
    }
}

void calc_TargetMyUp(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x10167720u>("\xe8\xa1\x8c\xe5\x8b\x95"));
        if (is_cur_3) {
            aiChangeChildRaw(self, rodataStr<0x10167728u>("\xe7\xb5\x82\xe4\xba\x86"), nullptr);
            return;
        } else {
            const bool flag_4 = aiIsChildFinished(child);
            if (!flag_4) {
                aiSetFailed(self);
                return;
            } else {
                aiSetFinished(self);
                return;
            }
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child);
        if (!flag_5) {
            const bool flag_6 = aiIsChildChangeable(child);
            if (flag_6) {
                const bool is_cur_7 =
                    aiIsCurrentChildRaw(self, rodataStr<0x10167720u>("\xe8\xa1\x8c\xe5\x8b\x95"));
                if (is_cur_7) {
                    if ((static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u)) >
                         static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))) {
                        aiChangeChildRaw(self, rodataStr<0x10167728u>("\xe7\xb5\x82\xe4\xba\x86"),
                                         nullptr);
                    }
                }
            }
            return;
        } else {
            const bool is_cur_8 =
                aiIsCurrentChildRaw(self, rodataStr<0x10167720u>("\xe8\xa1\x8c\xe5\x8b\x95"));
            if (is_cur_8) {
                aiChangeChildRaw(self, rodataStr<0x10167728u>("\xe7\xb5\x82\xe4\xba\x86"), nullptr);
                return;
            } else {
                const bool flag_9 = aiIsChildFinished(child);
                if (!flag_9) {
                    aiSetFailed(self);
                    return;
                } else {
                    aiSetFinished(self);
                    return;
                }
            }
        }
    }
}

void calc_TimeControlTagRoot(ksys::act::ai::Ai* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 106u);
    const u32 res = botw::abi::call<u32>(0x02935100u, self);
    if (res == 0) {
        const bool is_cur_2 = aiIsCurrentChildRaw(self, rodataStr<0x1016a618u>("On"));
        if (is_cur_2) {
            aiChangeChildRaw(self, rodataStr<0x1016a614u>("Off"), nullptr);
        }
    } else {
        const bool is_cur_3 = aiIsCurrentChildRaw(self, rodataStr<0x1016a614u>("Off"));
        if (is_cur_3) {
            aiChangeChildRaw(self, rodataStr<0x1016a618u>("On"), nullptr);
        }
    }
}

void calc_TimeredViewWait(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0295f69cu, self);
    botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x44u), -1.0f);
    if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x44u)) > 0.0f)) {
        const bool flag = aiIsChildChangeable(self);
        if (flag) {
            aiSetFinished(self);
        }
    }
}

void calc_UnarmedWeaponEquipableEnemyAct(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x5c4u) != 0)) {
        botw::abi::call<void>(0x025eb7dcu, self);
    }
    auto* child_2 = self->vcallGetCurrentChild();
    const bool flag_3 = aiIsChildFinished(child_2);
    if (flag_3) {
        const bool is_cur_4 = aiIsCurrentChildRaw(
            self, rodataStr<0x1016ce68u>("\xe8\xa6\x8b\xe3\x81\xbe\xe3\x82\x8f\xe3\x81\x99"));
        if (is_cur_4) {
            aiSetFinished(self);
        }
    } else {
        const bool flag_5 = aiIsChildFailed(child_2);
        if (flag_5) {
            const bool is_cur_6 = aiIsCurrentChildRaw(
                self, rodataStr<0x1016ce68u>("\xe8\xa6\x8b\xe3\x81\xbe\xe3\x82\x8f\xe3\x81\x99"));
            if (is_cur_6) {
                aiSetFinished(self);
            }
        }
    }
}

void calc_UrbosasFuryDamageSelector(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool flag_3 = aiIsChildFinished(child);
        if (!flag_3) {
            aiSetFailed(self);
            const bool flag_4 = aiIsChildChangeable(child);
            if (!flag_4) {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                return;
            } else {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                return;
            }
        } else {
            aiSetFinished(self);
            const bool flag_5 = aiIsChildChangeable(child);
            if (!flag_5) {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                return;
            } else {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                return;
            }
        }
    } else {
        const bool flag_6 = aiIsChildFailed(child);
        if (!flag_6) {
            const bool flag_7 = aiIsChildChangeable(child);
            if (!flag_7) {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                return;
            } else {
                fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                return;
            }
        } else {
            const bool flag_8 = aiIsChildFinished(child);
            if (!flag_8) {
                aiSetFailed(self);
                const bool flag_9 = aiIsChildChangeable(child);
                if (!flag_9) {
                    fieldAt<u8>(self, 0xbu) =
                        static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                    return;
                } else {
                    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                    return;
                }
            } else {
                aiSetFinished(self);
                const bool flag_10 = aiIsChildChangeable(child);
                if (!flag_10) {
                    fieldAt<u8>(self, 0xbu) =
                        static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
                    return;
                } else {
                    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
                    return;
                }
            }
        }
    }
}

void calc_ViewWaitWithFaceView(ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u) == 0) {
        const u32 face_view = virtualCall<u32>(self, 0xcu, 33u);
        botw::abi::call<void>(0x029505e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              face_view);
        botw::abi::call<void>(0x0295f69cu, self);
    } else {
        const u32 face_view = virtualCall<u32>(self, 0xcu, 33u);
        botw::abi::call<void>(0x02950718u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              face_view);
        botw::abi::call<void>(0x0295f69cu, self);
    }
}

void calc_WaterFallWithSound(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0) {
        botw::abi::call<void>(0x0296b4f0u, self);
    } else {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0xcu)) ==
              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)))) {
            botw::abi::call<void>(0x0296b4f0u, self);
        }
    }
    botw::abi::call<void>(0x0296b2b0u, self);
}

void calc_WaterSurface(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0296d10cu, self);
    virtualCall<void>(self, 0xcu, 34u);
}

void calc_WeaponSelector(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildChangeable(child);
    if (!flag_2)
        return;
    const bool is_cur_3 =
        aiIsCurrentChildRaw(self, rodataStr<0x10171710u>("\xe7\xb4\xa0\xe6\x89\x8b"));
    if (!is_cur_3) {
        const u32 res_4 =
            botw::abi::call<u32>(0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        if (static_cast<s32>(res_4) != -1) {
            const bool is_cur_5 = aiIsCurrentChildRaw(
                self, rodataStr<0x10171718u>("\xe5\x89\xa3\xe8\xa3\x85\xe5\x82\x99"));
            if (!is_cur_5) {
                const bool is_cur_6 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x10171730u>("\xe5\x89\xa3\xe7\x9b\xbe\xe8\xa3\x85\xe5\x82\x99"));
                if (!is_cur_6)
                    return;
                const u32 res_7 = botw::abi::call<u32>(
                    0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                const u32 res_8 = botw::abi::call<u32>(
                    0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_7);
                if (res_8 != 0) {
                    const u32 res_9 = botw::abi::call<u32>(
                        0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                    if (res_9 != 0) {
                        aiChangeChildRaw(
                            self, rodataStr<0x10171724u>("\xe7\x9b\xbe\xe8\xa3\x85\xe5\x82\x99"),
                            nullptr);
                    }
                    return;
                } else {
                    aiChangeChildRaw(self,
                                     rodataStr<0x10171718u>("\xe5\x89\xa3\xe8\xa3\x85\xe5\x82\x99"),
                                     nullptr);
                    return;
                }
            } else {
                const u32 res_10 = botw::abi::call<u32>(
                    0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                const u32 res_11 = botw::abi::call<u32>(
                    0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_10);
                if (res_11 == 0) {
                    const u32 res_12 = botw::abi::call<u32>(
                        0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                    if (res_12 == 0)
                        return;
                    botw::abi::call<void>(0x0297233cu, self, 0x0u);
                    return;
                } else {
                    aiChangeChildRaw(
                        self,
                        rodataStr<0x10171730u>("\xe5\x89\xa3\xe7\x9b\xbe\xe8\xa3\x85\xe5\x82\x99"),
                        nullptr);
                    return;
                }
            }
        } else {
            const u32 res_13 =
                botw::abi::call<u32>(0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const u32 res_14 = botw::abi::call<u32>(
                0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_13);
            if (res_14 != 0) {
                const bool is_cur_15 = aiIsCurrentChildRaw(
                    self, rodataStr<0x10171718u>("\xe5\x89\xa3\xe8\xa3\x85\xe5\x82\x99"));
                if (!is_cur_15) {
                    const bool is_cur_16 = aiIsCurrentChildRaw(
                        self,
                        rodataStr<0x10171730u>("\xe5\x89\xa3\xe7\x9b\xbe\xe8\xa3\x85\xe5\x82\x99"));
                    if (!is_cur_16)
                        return;
                    const u32 res_17 = botw::abi::call<u32>(
                        0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    const u32 res_18 = botw::abi::call<u32>(
                        0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_17);
                    if (res_18 != 0) {
                        const u32 res_19 = botw::abi::call<u32>(
                            0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                        if (res_19 != 0) {
                            aiChangeChildRaw(
                                self,
                                rodataStr<0x10171724u>("\xe7\x9b\xbe\xe8\xa3\x85\xe5\x82\x99"),
                                nullptr);
                        }
                        return;
                    } else {
                        aiChangeChildRaw(
                            self, rodataStr<0x10171718u>("\xe5\x89\xa3\xe8\xa3\x85\xe5\x82\x99"),
                            nullptr);
                        return;
                    }
                } else {
                    const u32 res_20 = botw::abi::call<u32>(
                        0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    const u32 res_21 = botw::abi::call<u32>(
                        0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_20);
                    if (res_21 == 0) {
                        const u32 res_22 = botw::abi::call<u32>(
                            0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                        if (res_22 == 0)
                            return;
                        botw::abi::call<void>(0x0297233cu, self, 0x0u);
                        return;
                    } else {
                        aiChangeChildRaw(self,
                                         rodataStr<0x10171730u>(
                                             "\xe5\x89\xa3\xe7\x9b\xbe\xe8\xa3\x85\xe5\x82\x99"),
                                         nullptr);
                        return;
                    }
                }
            } else {
                aiChangeChildRaw(self, rodataStr<0x10171710u>("\xe7\xb4\xa0\xe6\x89\x8b"), nullptr);
                return;
            }
        }
    } else {
        const u32 res_23 =
            botw::abi::call<u32>(0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        if (static_cast<s32>(res_23) != -1) {
            botw::abi::call<void>(0x0297233cu, self, 0x0u);
            return;
        } else {
            const u32 res_24 =
                botw::abi::call<u32>(0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const u32 res_25 = botw::abi::call<u32>(
                0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_24);
            if (res_25 == 0)
                return;
            botw::abi::call<void>(0x0297233cu, self, 0x0u);
            return;
        }
    }
}

void calc_WeaponSubTypeSelect(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (!flag_2) {
        auto* child_3 = self->vcallGetCurrentChild();
        const bool flag_4 = aiIsChildFailed(child_3);
        if (flag_4) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_WizzrobeFindPlayer(ksys::act::ai::Ai* self) {
    const u32 result =
        botw::abi::call<u32>(0x0294ecd8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x029505e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), result);
    auto* child_3 = self->vcallGetCurrentChild();
    const u32 res_4 = botw::abi::call<u32>(0x0298616cu, self);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) = static_cast<u8>(res_4);
    const bool flag_5 = aiIsChildFinished(child_3);
    if (flag_5) {
        const bool is_cur_6 = aiIsCurrentChildRaw(
            self, rodataStr<0x10174368u>("\xe6\xb0\x97\xe3\x81\xa5\xe3\x81\x8d"));
        if (is_cur_6) {
            botw::abi::call<void>(0x02985f28u, self);
            botw::abi::call<void>(0x02986324u, self);
        } else {
            const bool is_cur_7 =
                aiIsCurrentChildRaw(self, rodataStr<0x10174360u>("\xe6\x88\xa6\xe9\x97\x98"));
            if (!is_cur_7) {
                botw::abi::call<void>(0x02986324u, self);
            } else {
                const bool flag_8 = aiIsChildFinished(child_3);
                if (!flag_8) {
                    aiSetFailed(self);
                    botw::abi::call<void>(0x02986324u, self);
                } else {
                    botw::abi::call<void>(0x02985f28u, self);
                    botw::abi::call<void>(0x02986324u, self);
                }
            }
        }
    } else {
        const bool flag_9 = aiIsChildFailed(child_3);
        if (!flag_9) {
            botw::abi::call<void>(0x02986324u, self);
        } else {
            const bool is_cur_10 = aiIsCurrentChildRaw(
                self, rodataStr<0x10174368u>("\xe6\xb0\x97\xe3\x81\xa5\xe3\x81\x8d"));
            if (is_cur_10) {
                botw::abi::call<void>(0x02985f28u, self);
                botw::abi::call<void>(0x02986324u, self);
            } else {
                const bool is_cur_11 =
                    aiIsCurrentChildRaw(self, rodataStr<0x10174360u>("\xe6\x88\xa6\xe9\x97\x98"));
                if (!is_cur_11) {
                    botw::abi::call<void>(0x02986324u, self);
                } else {
                    const bool flag_12 = aiIsChildFinished(child_3);
                    if (!flag_12) {
                        aiSetFailed(self);
                        botw::abi::call<void>(0x02986324u, self);
                    } else {
                        botw::abi::call<void>(0x02985f28u, self);
                        botw::abi::call<void>(0x02986324u, self);
                    }
                }
            }
        }
    }
}

void calc_WolfLinkWarp(ksys::act::ai::Ai* self) {
    const bool flag = aiIsChildFinished(self);
    if (flag)
        return;
    const bool flag_2 = aiIsChildFailed(self);
    if (flag_2)
        return;
    const bool is_cur_3 = aiIsCurrentChildRaw(
        self, rodataStr<0x10177290u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\x89\x8d"));
    if (!is_cur_3) {
        const bool is_cur_4 = aiIsCurrentChildRaw(
            self,
            rodataStr<0x10177274u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe9\x96\x8b\xe5\xa7\x8b"));
        if (!is_cur_4) {
            const bool is_cur_5 = aiIsCurrentChildRaw(
                self, rodataStr<0x10177284u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"));
            if (!is_cur_5) {
                const bool is_cur_6 = aiIsCurrentChildRaw(
                    self,
                    rodataStr<0x101772a0u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\xbe\x8c"));
                if (is_cur_6) {
                    botw::abi::call<void>(0x029a23c4u, self);
                }
                return;
            } else {
                botw::abi::call<void>(0x029a2328u, self);
                return;
            }
        } else {
            botw::abi::call<void>(0x029a1fe0u, self);
            return;
        }
    } else {
        if (static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))) == 4) {
            botw::abi::call<void>(0x029a1b78u, self);
            return;
        } else {
            const u32 res_7 = botw::abi::call<u32>(0x029a0d18u, self);
            if (res_7 != 0) {
                aiSetFailed(self);
                return;
            } else {
                botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x5cu));
                if (static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu)) > 1.1920929e-07f) {
                    botw::abi::call<void>(0x029a1b78u, self);
                    return;
                } else {
                    aiSetFailed(self);
                    return;
                }
            }
        }
    }
}

void calc_ZoraHeroWarp2Player(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    const bool flag_2 = aiIsChildFinished(child);
    if (flag_2) {
        const bool is_cur_3 = aiIsCurrentChildRaw(
            self, rodataStr<0x10178530u>("\xe3\x82\x82\xe3\x81\x90\xe3\x82\x8b"));
        if (!is_cur_3) {
            aiSetFinished(self);
            return;
        } else {
            botw::abi::call<void>(0x029ac94cu, self);
            return;
        }
    } else {
        const bool flag_4 = aiIsChildFailed(child);
        if (!flag_4)
            return;
        const bool is_cur_5 = aiIsCurrentChildRaw(
            self, rodataStr<0x10178530u>("\xe3\x82\x82\xe3\x81\x90\xe3\x82\x8b"));
        if (!is_cur_5) {
            aiSetFinished(self);
            return;
        } else {
            botw::abi::call<void>(0x029ac94cu, self);
            return;
        }
    }
}

void calc_PlayerCamera(ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b84ecu, self))
        return;
    if (aiIsCurrentChildRaw(self, rodataStr<0x101de83cu>("\351\200\232\345\270\270")) &&
        botw::abi::call<bool>(0x0307a2e4u)) {
        botw::abi::call<void>(0x02d01040u, self,
                              rodataStr<0x101de844u>("\350\207\252\346\222\256\343\202\212"),
                              nullptr);
    } else if (aiIsCurrentChildRaw(
                   self, rodataStr<0x101de844u>("\350\207\252\346\222\256\343\202\212")) &&
               !botw::abi::call<bool>(0x0307a2e4u)) {
        botw::abi::call<void>(0x02d97c40u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u, 0u);
        botw::abi::call<void>(0x02d01040u, self, rodataStr<0x101de83cu>("\351\200\232\345\270\270"),
                              nullptr);
    }
}

void calc_PlayerGrab(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x037b84ecu, self);
    if (res == 0) {
        botw::abi::call<void>(0x02d6b990u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(static_cast<s32>(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x16dcu))) == -1)) {
            const u32 res_2 =
                botw::abi::call<u32>(0x02de42bcu,
                                     static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)),
                                     0x0u);
            if (res_2 != 0) {
                if (!((static_cast<u32>(
                           fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x16dcu)) +
                       0xffffffeau) > 0x3u)) {
                    botw::abi::call<void>(0x03073758u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x16dcu)));
                    botw::abi::call<void>(0x02d6cb54u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                }
            }
        }
        const bool is_cur_3 =
            aiIsCurrentChildRaw(self, rodataStr<0x101df4f8u>("\xe7\xbd\xae\xe3\x81\x8d"));
        if (is_cur_3) {
            const u32 res_4 =
                botw::abi::call<u32>(0x02de42bcu,
                                     static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)),
                                     0x11u);
            if (res_4 != 0) {
                fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
            }
        }
        const auto* child = self->vcallGetCurrentChild();
        if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
            return;
        const char* next = nullptr;
        if (aiIsCurrentChildRaw(self, rodataStr<0x101df500u>("\346\272\226\345\202\231"))) {
            if (aiIsChildFailed(self->vcallGetCurrentChild()))
                return;
            next = rodataStr<0x101df518u>("\346\214\201\344\270\212\343\201\222");
        } else if (aiIsCurrentChildRaw(self, rodataStr<0x101df4f8u>("\347\275\256\343\201\215"))) {
            if (fieldAt<u8>(self, 0x20u) != 0u)
                next = rodataStr<0x101df524u>("\343\201\227\343\202\203\343\201\214\343\201\277");
            else if (fieldAt<u8>(self, 0x21u) != 0u)
                next = rodataStr<0x101df534u>(
                    "\351\242\250\343\201\256\345\212\240\350\255\267\343\202\270\343\203\243\343"
                    "\203\263\343\203\227\346\272\234\343\202\201");
            else
                next = rodataStr<0x101df508u>(
                    "\347\253\213\343\201\241\344\270\212\343\201\214\343\202\212");
        } else {
            return;
        }
        botw::abi::call<void>(0x02d05b60u, self, next, nullptr);
    }
}

void calc_PlayerRoot(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x037b7cacu, self);
    if (res != 0) {
        aiChangeChildIdx(self, static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)), nullptr);
    }
}

void calc_PlayerSit(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x037b84ecu, self);
    if (res == 0) {
        auto* child_2 = self->vcallGetCurrentChild();
        const bool flag_3 = aiIsChildFinished(child_2);
        if (flag_3) {
            const bool is_cur_4 =
                aiIsCurrentChildRaw(self, rodataStr<0x101e1cc4u>("\xe9\x96\x8b\xe5\xa7\x8b"));
            if (is_cur_4) {
                botw::abi::call<void>(0x02d2be74u, self,
                                      rodataStr<0x101e1cccu>("\345\276\205\346\251\237"), 0x0u);
            } else {
                const bool is_cur_5 =
                    aiIsCurrentChildRaw(self, rodataStr<0x101e1cccu>("\xe5\xbe\x85\xe6\xa9\x9f"));
                if (is_cur_5) {
                    botw::abi::call<void>(0x02d2be74u, self,
                                          rodataStr<0x101e1cd4u>("\347\265\202\344\272\206"), 0x0u);
                }
            }
        } else {
            const bool flag_6 = aiIsChildFailed(child_2);
            if (flag_6) {
                const bool is_cur_7 =
                    aiIsCurrentChildRaw(self, rodataStr<0x101e1cc4u>("\xe9\x96\x8b\xe5\xa7\x8b"));
                if (is_cur_7) {
                    botw::abi::call<void>(0x02d2be74u, self,
                                          rodataStr<0x101e1cccu>("\345\276\205\346\251\237"), 0x0u);
                } else {
                    const bool is_cur_8 = aiIsCurrentChildRaw(
                        self, rodataStr<0x101e1cccu>("\xe5\xbe\x85\xe6\xa9\x9f"));
                    if (is_cur_8) {
                        botw::abi::call<void>(0x02d2be74u, self,
                                              rodataStr<0x101e1cd4u>("\347\265\202\344\272\206"),
                                              0x0u);
                    }
                }
            }
        }
    }
}

void calc_BattleBgmRequestFinishTag(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(fieldAt<u8>(self, 0x20u) != 0)) {
        if (res != 0) {
            auto* res_2 = botw::abi::call<void*>(0x035195b0u);
            if (res_2 != 0) {
                virtualCall<void>(res_2, 0x0u, 9u);
            }
        }
    }
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(res);
}

void calc_SoundTriggerTag(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) != 0)) {
        const u32 res =
            botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const bool is_cur_2 =
            aiIsCurrentChildRaw(self, rodataStr<0x1029d698u>("\xe5\xbe\x85\xe6\xa9\x9f"));
        if (!is_cur_2) {
            auto* child_3 = self->vcallGetCurrentChild();
            const bool flag_4 = aiIsChildFinished(child_3);
            if (flag_4) {
                aiChangeChildRaw(self, rodataStr<0x1029d698u>("\xe5\xbe\x85\xe6\xa9\x9f"), nullptr);
            } else {
                const bool flag_5 = aiIsChildFailed(child_3);
                if (flag_5) {
                    aiChangeChildRaw(self, rodataStr<0x1029d698u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                                     nullptr);
                }
            }
            fieldAt<u8>(self, 0x38u) = static_cast<u8>(res);
        } else {
            if (fieldAt<u8>(self, 0x38u) != 0) {
                fieldAt<u8>(self, 0x38u) = static_cast<u8>(res);
            } else {
                if (res == 0) {
                    fieldAt<u8>(self, 0x38u) = static_cast<u8>(res);
                } else {
                    botw::abi::call<void>(0x032766a8u, self);
                    fieldAt<u8>(self, 0x38u) = static_cast<u8>(res);
                }
            }
        }
    }
}

void calc_HorseNatureSelectAI(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    const bool flag_2 = aiIsChildFinished(child);
    if (!flag_2) {
        const bool flag_3 = aiIsChildFailed(child);
        if (flag_3) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

void calc_HorseWanderAI(ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == nullptr)
        return;
    const bool flag_2 = aiIsChildFinished(child);
    if (!flag_2) {
        const bool flag_3 = aiIsChildFailed(child);
        if (flag_3) {
            aiSetFailed(self);
        }
        return;
    } else {
        aiSetFinished(self);
        return;
    }
}

BOTW_EXPORT(0x024bf478, &calc_AddDemoCall);
BOTW_EXPORT(0x024cb790, &calc_AmbushableWeaponShoot);
BOTW_EXPORT(0x024e4f8c, &calc_AroundEnemyCheckSelect);
BOTW_EXPORT(0x024e5848, &calc_ArrowDelete);
BOTW_EXPORT(0x024ec728, &calc_AssassinBossEscapeFromTarget);
BOTW_EXPORT(0x024ee318, &calc_AssassinBossFirstBattle);
BOTW_EXPORT(0x0250030c, &calc_AssassinMiddleMagicAfter);
BOTW_EXPORT(0x0250c7dc, &calc_BeamExplode);
BOTW_EXPORT(0x02513bf0, &calc_BirdDead);
BOTW_EXPORT(0x02539254, &calc_ChangeWindTagRoot);
BOTW_EXPORT(0x0253d594, &calc_ChemicalGiantArmorRoot);
BOTW_EXPORT(0x025409f8, &calc_ChildHaveSelect);
BOTW_EXPORT(0x02543754, &calc_ChuchuJellyRoot);
BOTW_EXPORT(0x025451bc, &calc_ChuchuRoot);
BOTW_EXPORT(0x0254f55c, &calc_ColGroundHitSelect);
BOTW_EXPORT(0x0255b3ec, &calc_DangerAvoidFlagSelect);
BOTW_EXPORT(0x0255ea30, &calc_DeadOrOtherState);
BOTW_EXPORT(0x02563590, &calc_DieSelect);
BOTW_EXPORT(0x02564858, &calc_DisplaySelect);
BOTW_EXPORT(0x02566a50, &calc_DoChangeOneTime);
BOTW_EXPORT(0x0256d92c, &calc_DragonElecRoot);
BOTW_EXPORT(0x0256e8b0, &calc_DragonFireRoot);
BOTW_EXPORT(0x02581eac, &calc_DrawnWeaponSelector);
BOTW_EXPORT(0x02582414, &calc_DuckRoot);
BOTW_EXPORT(0x0258a1f0, &calc_DungeonRotateTagCont);
BOTW_EXPORT(0x02590b28, &calc_EnemyBaseArrowAttack);
BOTW_EXPORT(0x025b3474, &calc_EnemyFortressWatchKeepingWait);
BOTW_EXPORT(0x025b52b0, &calc_EnemyHideGrass);
BOTW_EXPORT(0x025d0684, &calc_EnemyNoticeSoundSensitiveTimer);
BOTW_EXPORT(0x025f9b04, &calc_EnemyTargetInSightSelect);
BOTW_EXPORT(0x025fb01c, &calc_EnemyTired);
BOTW_EXPORT(0x02609930, &calc_EternalPlayerTarget);
BOTW_EXPORT(0x0260a74c, &calc_ExplodeCheck);
BOTW_EXPORT(0x02636844, &calc_GanonBeastDying);
BOTW_EXPORT(0x02637260, &calc_GanonBeastMoveSelect);
BOTW_EXPORT(0x0264210c, &calc_GanonGrudgeNormal);
BOTW_EXPORT(0x0264443c, &calc_GanonNormalRoot);
BOTW_EXPORT(0x02644de8, &calc_GanonReaction);
BOTW_EXPORT(0x02645448, &calc_GanonRecognizeRoot);
BOTW_EXPORT(0x02652c00, &calc_GiantEarthReleaseAttack);
BOTW_EXPORT(0x0265698c, &calc_GiantNavMoveWithFirstAction);
BOTW_EXPORT(0x026583e8, &calc_GiantSleepReaction);
BOTW_EXPORT(0x026594d4, &calc_GolemChemicalResetSelect);
BOTW_EXPORT(0x02669d94, &calc_GoronCannon);
BOTW_EXPORT(0x026706f4, &calc_GroundHitSelect);
BOTW_EXPORT(0x026723d0, &calc_GuardFlagSelect);
BOTW_EXPORT(0x02672acc, &calc_GuardFrequencySelect);
BOTW_EXPORT(0x0267a648, &calc_GuardianCloseBattle);
BOTW_EXPORT(0x02682624, &calc_GuardianMiniBattleStateSelect);
BOTW_EXPORT(0x02686988, &calc_GuardianMiniBeamAttackNoWait);
BOTW_EXPORT(0x0268ce48, &calc_GuardianMiniGuardSelect);
BOTW_EXPORT(0x0269f7d8, &calc_GuardianMiniTransformSelect);
BOTW_EXPORT(0x026b335c, &calc_HorseDamageTypeSelect);
BOTW_EXPORT(0x026bd2a4, &calc_HorsePrevRiddenStatusSelector);
BOTW_EXPORT(0x026c2508, &calc_HorseRideChaseBattleAttackMove);
BOTW_EXPORT(0x026c2b60, &calc_HorseRideChaseBattleMove);
BOTW_EXPORT(0x026c53ec, &calc_HorseRideEnemyFindPlayer);
BOTW_EXPORT(0x026cb9b8, &calc_IbutsuWaterFallRoot);
BOTW_EXPORT(0x026d0788, &calc_IncredibleAction);
BOTW_EXPORT(0x026d2bc8, &calc_InsectFairyRoot);
BOTW_EXPORT(0x026d8500, &calc_InWaterSelect);
BOTW_EXPORT(0x026d9c7c, &calc_ItemAmiiboRoot);
BOTW_EXPORT(0x026effd0, &calc_KorokStartStandRoot);
BOTW_EXPORT(0x026f6900, &calc_LandHumEnemyFindBaitWeapon);
BOTW_EXPORT(0x02714738, &calc_LandingChemicalBall);
BOTW_EXPORT(0x02714c04, &calc_LargeCannonAttackRoot);
BOTW_EXPORT(0x0271a074, &calc_LastBossDemoWarpMove);
BOTW_EXPORT(0x0271a7c4, &calc_LastBossDemoWarpRoot);
BOTW_EXPORT(0x02738f88, &calc_LynelArrowAttackSelect);
BOTW_EXPORT(0x0274098c, &calc_LynelCloseBattle);
BOTW_EXPORT(0x02746bfc, &calc_LynelNavMoveTarget);
BOTW_EXPORT(0x02748520, &calc_LynelNoticeAttacked);
BOTW_EXPORT(0x02755dc8, &calc_LynelWarp);
BOTW_EXPORT(0x02761eb0, &calc_MessageReceiveCheckBasic);
BOTW_EXPORT(0x027622ec, &calc_MessageReceiveCheckEveryFrame);
BOTW_EXPORT(0x02767b90, &calc_MimicryResetCheck);
BOTW_EXPORT(0x0277de88, &calc_NavMeshTurnAwayFromHitPos);
BOTW_EXPORT(0x0278782c, &calc_NewMannequinRoot);
BOTW_EXPORT(0x0278fff8, &calc_NPCAttentionAI);
BOTW_EXPORT(0x027b56b4, &calc_NPCReturnAnchor);
BOTW_EXPORT(0x027c7c0c, &calc_NPCSurprised);
BOTW_EXPORT(0x027d6780, &calc_NushiEscapeSelector);
BOTW_EXPORT(0x027d6ed4, &calc_NushiWarp);
BOTW_EXPORT(0x027e3758, &calc_OneMemoryMagicBattle);
BOTW_EXPORT(0x027e5810, &calc_PartHaveSelect);
BOTW_EXPORT(0x027e6088, &calc_PartsNoticeSelect);
BOTW_EXPORT(0x027e6888, &calc_PartsSleepSelect);
BOTW_EXPORT(0x027e7a6c, &calc_PickShootItemRoot);
BOTW_EXPORT(0x027ea188, &calc_PracticeGuardianMiniNormal);
BOTW_EXPORT(0x027ea94c, &calc_PreSleepCheck);
BOTW_EXPORT(0x027eb060, &calc_PrevASEndSeq);
BOTW_EXPORT(0x02800598, &calc_PriestBossActorEnemyRoot);
BOTW_EXPORT(0x0280ccdc, &calc_PriestBossAttackGrave);
BOTW_EXPORT(0x0280f314, &calc_PriestBossBlowoffDamageSelect);
BOTW_EXPORT(0x02814c64, &calc_PriestBossDamageTypeSelect);
BOTW_EXPORT(0x0281d164, &calc_PriestBossGiantDeadSelector);
BOTW_EXPORT(0x02832cd8, &calc_PriestBossNormalQuickRecover);
BOTW_EXPORT(0x02836938, &calc_PriestBossPhaseFinish);
BOTW_EXPORT(0x0285dd18, &calc_RemainsFireBattleStepSelector);
BOTW_EXPORT(0x02874f5c, &calc_ReuseBulletPartsRoot);
BOTW_EXPORT(0x02878d68, &calc_RopeRoot);
BOTW_EXPORT(0x0287eec0, &calc_SandwormBlownOff);
BOTW_EXPORT(0x02883760, &calc_SandwormLost);
BOTW_EXPORT(0x0288c7b0, &calc_SandwormStun);
BOTW_EXPORT(0x0288ecec, &calc_SeqAtHitAction);
BOTW_EXPORT(0x0288f30c, &calc_SeqCloseDistTwoAction);
BOTW_EXPORT(0x02890d30, &calc_SeqGroundHit);
BOTW_EXPORT(0x028912a0, &calc_SeqGroundHitAssassinBoss);
BOTW_EXPORT(0x02891790, &calc_SeqHiddenOctarockSearch);
BOTW_EXPORT(0x02891bbc, &calc_SeqIfElseAction);
BOTW_EXPORT(0x0289228c, &calc_SeqIfFailAction);
BOTW_EXPORT(0x0289299c, &calc_SeqNextMessage);
BOTW_EXPORT(0x02892fd0, &calc_SeqOctarockAttack);
BOTW_EXPORT(0x02896510, &calc_SeqThreeAction);
BOTW_EXPORT(0x02899e60, &calc_SetPartBind);
BOTW_EXPORT(0x028a1b2c, &calc_SimpleASBridge);
BOTW_EXPORT(0x028a4f60, &calc_SimpleLiftable);
BOTW_EXPORT(0x028a5c3c, &calc_SimpleLiftableDLC);
BOTW_EXPORT(0x028a6360, &calc_SimpleLineBeam);
BOTW_EXPORT(0x028ac0c8, &calc_SiteBossBlowOff);
BOTW_EXPORT(0x028be6c8, &calc_SiteBossNormalRoot);
BOTW_EXPORT(0x028d3498, &calc_SiteBossSpearLifeSelector);
BOTW_EXPORT(0x028ed24c, &calc_StalEnemyDoShootPartSelect);
BOTW_EXPORT(0x028f63dc, &calc_StalEnemySleep);
BOTW_EXPORT(0x028ff7cc, &calc_StalPartsHasSelect);
BOTW_EXPORT(0x0290ed40, &calc_SwarmStopTimerEscape);
BOTW_EXPORT(0x0291446c, &calc_SwitchHitOnce);
BOTW_EXPORT(0x0291c258, &calc_TargetBaitTypeSelect);
BOTW_EXPORT(0x0291e024, &calc_TargetClimbSelect);
BOTW_EXPORT(0x02927274, &calc_TargetMyUp);
BOTW_EXPORT(0x02935584, &calc_TimeControlTagRoot);
BOTW_EXPORT(0x02935ac0, &calc_TimeredViewWait);
BOTW_EXPORT(0x0294ab10, &calc_UnarmedWeaponEquipableEnemyAct);
BOTW_EXPORT(0x0294b7e0, &calc_UrbosasFuryDamageSelector);
BOTW_EXPORT(0x02962cc8, &calc_ViewWaitWithFaceView);
BOTW_EXPORT(0x0296b598, &calc_WaterFallWithSound);
BOTW_EXPORT(0x0296ba80, &calc_WaterSurface);
BOTW_EXPORT(0x029724b8, &calc_WeaponSelector);
BOTW_EXPORT(0x02972c8c, &calc_WeaponSubTypeSelect);
BOTW_EXPORT(0x029865cc, &calc_WizzrobeFindPlayer);
BOTW_EXPORT(0x029a2444, &calc_WolfLinkWarp);
BOTW_EXPORT(0x029ac9d8, &calc_ZoraHeroWarp2Player);
BOTW_EXPORT(0x02d01044, &calc_PlayerCamera);
BOTW_EXPORT(0x02d05ce0, &calc_PlayerGrab);
BOTW_EXPORT(0x02d2babc, &calc_PlayerRoot);
BOTW_EXPORT(0x02d2be78, &calc_PlayerSit);
BOTW_EXPORT(0x03271934, &calc_BattleBgmRequestFinishTag);
BOTW_EXPORT(0x0327685c, &calc_SoundTriggerTag);
BOTW_EXPORT(0x032d9198, &calc_HorseNatureSelectAI);
BOTW_EXPORT(0x032dc6ac, &calc_HorseWanderAI);

} // namespace uking::ai
