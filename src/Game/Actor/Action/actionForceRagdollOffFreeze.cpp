// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceRagdollOffFreeze.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void ForceRagdollOffFreeze::destroy(ForceRagdollOffFreeze* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1004a0b0u);
    void* slot = detail::readPtr(self, 0x44);
    if (slot != nullptr) {
        void* unit = detail::readPtr(slot, 0x00);
        if (detail::readGlobal<u32>(0x10487b54u) == 0u) {
            detail::writeGlobal<u32>(0x10487b54u, 1u);
            detail::writeGlobal<u32>(0x10488774u, 0x1004a078u);
        }
        if (unit != nullptr &&
            detail::vcallAt<u32>(unit, 0x00, 0x0c, detail::globalPtr<u8>(0x10488774u)) == 0u) {
            unit = nullptr;
        }
        if (unit != nullptr) {
            s32 ref_count = detail::readField<s32>(unit, 0x80);
            if (ref_count > 0) {
                --ref_count;
                detail::writeField<s32>(unit, 0x80, ref_count);
                if (ref_count <= 0) {
                    detail::writeField<u32>(slot, 0x00, 0u);
                    detail::vcallAt<void>(unit, 0x00, 0x1c, 3u);
                }
            }
        }
        detail::writeField<u32>(self, 0x44, 0u);
    }

    botw::abi::call<void>(0x022319d8u, self, 0u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool ForceRagdollOffFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048877cu, 0x10488780u, 0x1004a008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x10049ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10049fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10049fc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10049fb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049fa8u>>(type);
}

void ForceRagdollOffFreeze::calc_() { botw::abi::tail_call<void>(0x02232060u, this); }
void ForceRagdollOffFreeze::leave_() { botw::abi::tail_call<void>(0x022321ecu, this); }

void ForceRagdollOffFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

void ForceRagdollOffFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02231d20u, this, params);
    auto* gval_1 = detail::readGlobalPtr(0x10485ce0u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
            if (val_2 == 0) {
                void* ptr_3 = detail::readPtr(this, 0x44);
                auto* gval_4 = detail::readGlobalPtr(0x10487b54u);
                u32 val_5 = detail::readField<u32>(ptr_3, 0x0);
                if (gval_4 != nullptr) {
                    if (val_5 == 0) {
                        if (0u == 0) {
                            return;
                        }
                        if (4u == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        return;
                    } else {
                        u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                        if (res_6 != 0) {
                            if (val_5 == 0) {
                                return;
                            }
                            if ((val_5 + 4u) == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  ((val_5 + 4u) + 0x38u));
                            return;
                        } else {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                    detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                    if (val_5 == 0) {
                        if (0u == 0) {
                            return;
                        }
                        if (4u == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        return;
                    } else {
                        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                        if (res_7 != 0) {
                            if (val_5 == 0) {
                                return;
                            }
                            if ((val_5 + 4u) == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  ((val_5 + 4u) + 0x38u));
                            return;
                        } else {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        }
                    }
                }
            } else {
                u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                botw::abi::call<void>(0x0370e628u, val_8, 0u, 0u, 0.0f);
                void* ptr_9 = detail::readPtr(this, 0x44);
                auto* gval_10 = detail::readGlobalPtr(0x10487b54u);
                u32 val_11 = detail::readField<u32>(ptr_9, 0x0);
                if (gval_10 != nullptr) {
                    if (val_11 == 0) {
                        if (0u == 0) {
                            return;
                        }
                        if (4u == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        return;
                    } else {
                        u32 res_12 = detail::vcallAt<u32>(detail::globalPtr(val_11), 0x0, 0xc,
                                                          detail::globalPtr(0x10488774u));
                        if (res_12 != 0) {
                            if (val_11 == 0) {
                                return;
                            }
                            if ((val_11 + 4u) == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  ((val_11 + 4u) + 0x38u));
                            return;
                        } else {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                    detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                    if (val_11 == 0) {
                        if (0u == 0) {
                            return;
                        }
                        if (4u == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        return;
                    } else {
                        u32 res_13 = detail::vcallAt<u32>(detail::globalPtr(val_11), 0x0, 0xc,
                                                          detail::globalPtr(0x10488774u));
                        if (res_13 != 0) {
                            if (val_11 == 0) {
                                return;
                            }
                            if ((val_11 + 4u) == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  ((val_11 + 4u) + 0x38u));
                            return;
                        } else {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        }
                    }
                }
            }
        } else {
            u32 res_14 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x10485ce4u));
            if (res_14 == 0) {
                u32 val_15 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                if (val_15 == 0) {
                    void* ptr_16 = detail::readPtr(this, 0x44);
                    auto* gval_17 = detail::readGlobalPtr(0x10487b54u);
                    u32 val_18 = detail::readField<u32>(ptr_16, 0x0);
                    if (gval_17 != nullptr) {
                        if (val_18 == 0) {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        } else {
                            u32 res_19 = detail::vcallAt<u32>(detail::globalPtr(val_18), 0x0, 0xc,
                                                              detail::globalPtr(0x10488774u));
                            if (res_19 != 0) {
                                if (val_18 == 0) {
                                    return;
                                }
                                if ((val_18 + 4u) == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      ((val_18 + 4u) + 0x38u));
                                return;
                            } else {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            }
                        }
                    } else {
                        detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                        detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                        if (val_18 == 0) {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        } else {
                            u32 res_20 = detail::vcallAt<u32>(detail::globalPtr(val_18), 0x0, 0xc,
                                                              detail::globalPtr(0x10488774u));
                            if (res_20 != 0) {
                                if (val_18 == 0) {
                                    return;
                                }
                                if ((val_18 + 4u) == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      ((val_18 + 4u) + 0x38u));
                                return;
                            } else {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            }
                        }
                    }
                } else {
                    u32 val_21 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                    botw::abi::call<void>(0x0370e628u, val_21, 0u, 0u, 0.0f);
                    void* ptr_22 = detail::readPtr(this, 0x44);
                    auto* gval_23 = detail::readGlobalPtr(0x10487b54u);
                    u32 val_24 = detail::readField<u32>(ptr_22, 0x0);
                    if (gval_23 != nullptr) {
                        if (val_24 == 0) {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        } else {
                            u32 res_25 = detail::vcallAt<u32>(detail::globalPtr(val_24), 0x0, 0xc,
                                                              detail::globalPtr(0x10488774u));
                            if (res_25 != 0) {
                                if (val_24 == 0) {
                                    return;
                                }
                                if ((val_24 + 4u) == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      ((val_24 + 4u) + 0x38u));
                                return;
                            } else {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            }
                        }
                    } else {
                        detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                        detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                        if (val_24 == 0) {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        } else {
                            u32 res_26 = detail::vcallAt<u32>(detail::globalPtr(val_24), 0x0, 0xc,
                                                              detail::globalPtr(0x10488774u));
                            if (res_26 != 0) {
                                if (val_24 == 0) {
                                    return;
                                }
                                if ((val_24 + 4u) == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      ((val_24 + 4u) + 0x38u));
                                return;
                            } else {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            }
                        }
                    }
                }
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    u32 val_27 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                    if (val_27 == 0) {
                        void* ptr_28 = detail::readPtr(this, 0x44);
                        auto* gval_29 = detail::readGlobalPtr(0x10487b54u);
                        u32 val_30 = detail::readField<u32>(ptr_28, 0x0);
                        if (gval_29 != nullptr) {
                            if (val_30 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_31 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_30), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_31 != 0) {
                                    if (val_30 == 0) {
                                        return;
                                    }
                                    if ((val_30 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_30 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                            if (val_30 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_32 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_30), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_32 != 0) {
                                    if (val_30 == 0) {
                                        return;
                                    }
                                    if ((val_30 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_30 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        }
                    } else {
                        u32 val_33 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                        botw::abi::call<void>(0x0370e628u, val_33, 0u, 0u, 0.0f);
                        void* ptr_34 = detail::readPtr(this, 0x44);
                        auto* gval_35 = detail::readGlobalPtr(0x10487b54u);
                        u32 val_36 = detail::readField<u32>(ptr_34, 0x0);
                        if (gval_35 != nullptr) {
                            if (val_36 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_37 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_36), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_37 != 0) {
                                    if (val_36 == 0) {
                                        return;
                                    }
                                    if ((val_36 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_36 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                            if (val_36 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_38 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_36), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_38 != 0) {
                                    if (val_36 == 0) {
                                        return;
                                    }
                                    if ((val_36 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_36 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x02af4174u, detail::ptrOf(mActor), 0x0u);
                    u32 val_39 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                    if (val_39 == 0) {
                        void* ptr_40 = detail::readPtr(this, 0x44);
                        auto* gval_41 = detail::readGlobalPtr(0x10487b54u);
                        u32 val_42 = detail::readField<u32>(ptr_40, 0x0);
                        if (gval_41 != nullptr) {
                            if (val_42 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_43 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_42), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_43 != 0) {
                                    if (val_42 == 0) {
                                        return;
                                    }
                                    if ((val_42 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_42 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                            if (val_42 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_44 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_42), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_44 != 0) {
                                    if (val_42 == 0) {
                                        return;
                                    }
                                    if ((val_42 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_42 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        }
                    } else {
                        u32 val_45 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                        botw::abi::call<void>(0x0370e628u, val_45, 0u, 0u, 0.0f);
                        void* ptr_46 = detail::readPtr(this, 0x44);
                        auto* gval_47 = detail::readGlobalPtr(0x10487b54u);
                        u32 val_48 = detail::readField<u32>(ptr_46, 0x0);
                        if (gval_47 != nullptr) {
                            if (val_48 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_49 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_48), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_49 != 0) {
                                    if (val_48 == 0) {
                                        return;
                                    }
                                    if ((val_48 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_48 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                            if (val_48 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_50 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_48), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_50 != 0) {
                                    if (val_48 == 0) {
                                        return;
                                    }
                                    if ((val_48 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_48 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10485ce0u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485ce4u, static_cast<u32>(0x1004a018u));
        if (detail::ptrOf(mActor) == nullptr) {
            u32 val_51 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
            if (val_51 == 0) {
                void* ptr_52 = detail::readPtr(this, 0x44);
                auto* gval_53 = detail::readGlobalPtr(0x10487b54u);
                u32 val_54 = detail::readField<u32>(ptr_52, 0x0);
                if (gval_53 != nullptr) {
                    if (val_54 == 0) {
                        if (0u == 0) {
                            return;
                        }
                        if (4u == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        return;
                    } else {
                        u32 res_55 = detail::vcallAt<u32>(detail::globalPtr(val_54), 0x0, 0xc,
                                                          detail::globalPtr(0x10488774u));
                        if (res_55 != 0) {
                            if (val_54 == 0) {
                                return;
                            }
                            if ((val_54 + 4u) == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  ((val_54 + 4u) + 0x38u));
                            return;
                        } else {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                    detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                    if (val_54 == 0) {
                        if (0u == 0) {
                            return;
                        }
                        if (4u == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        return;
                    } else {
                        u32 res_56 = detail::vcallAt<u32>(detail::globalPtr(val_54), 0x0, 0xc,
                                                          detail::globalPtr(0x10488774u));
                        if (res_56 != 0) {
                            if (val_54 == 0) {
                                return;
                            }
                            if ((val_54 + 4u) == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  ((val_54 + 4u) + 0x38u));
                            return;
                        } else {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        }
                    }
                }
            } else {
                u32 val_57 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                botw::abi::call<void>(0x0370e628u, val_57, 0u, 0u, 0.0f);
                void* ptr_58 = detail::readPtr(this, 0x44);
                auto* gval_59 = detail::readGlobalPtr(0x10487b54u);
                u32 val_60 = detail::readField<u32>(ptr_58, 0x0);
                if (gval_59 != nullptr) {
                    if (val_60 == 0) {
                        if (0u == 0) {
                            return;
                        }
                        if (4u == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        return;
                    } else {
                        u32 res_61 = detail::vcallAt<u32>(detail::globalPtr(val_60), 0x0, 0xc,
                                                          detail::globalPtr(0x10488774u));
                        if (res_61 != 0) {
                            if (val_60 == 0) {
                                return;
                            }
                            if ((val_60 + 4u) == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  ((val_60 + 4u) + 0x38u));
                            return;
                        } else {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                    detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                    if (val_60 == 0) {
                        if (0u == 0) {
                            return;
                        }
                        if (4u == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        return;
                    } else {
                        u32 res_62 = detail::vcallAt<u32>(detail::globalPtr(val_60), 0x0, 0xc,
                                                          detail::globalPtr(0x10488774u));
                        if (res_62 != 0) {
                            if (val_60 == 0) {
                                return;
                            }
                            if ((val_60 + 4u) == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  ((val_60 + 4u) + 0x38u));
                            return;
                        } else {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        }
                    }
                }
            }
        } else {
            u32 res_63 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x10485ce4u));
            if (res_63 == 0) {
                u32 val_64 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                if (val_64 == 0) {
                    void* ptr_65 = detail::readPtr(this, 0x44);
                    auto* gval_66 = detail::readGlobalPtr(0x10487b54u);
                    u32 val_67 = detail::readField<u32>(ptr_65, 0x0);
                    if (gval_66 != nullptr) {
                        if (val_67 == 0) {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        } else {
                            u32 res_68 = detail::vcallAt<u32>(detail::globalPtr(val_67), 0x0, 0xc,
                                                              detail::globalPtr(0x10488774u));
                            if (res_68 != 0) {
                                if (val_67 == 0) {
                                    return;
                                }
                                if ((val_67 + 4u) == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      ((val_67 + 4u) + 0x38u));
                                return;
                            } else {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            }
                        }
                    } else {
                        detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                        detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                        if (val_67 == 0) {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        } else {
                            u32 res_69 = detail::vcallAt<u32>(detail::globalPtr(val_67), 0x0, 0xc,
                                                              detail::globalPtr(0x10488774u));
                            if (res_69 != 0) {
                                if (val_67 == 0) {
                                    return;
                                }
                                if ((val_67 + 4u) == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      ((val_67 + 4u) + 0x38u));
                                return;
                            } else {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            }
                        }
                    }
                } else {
                    u32 val_70 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                    botw::abi::call<void>(0x0370e628u, val_70, 0u, 0u, 0.0f);
                    void* ptr_71 = detail::readPtr(this, 0x44);
                    auto* gval_72 = detail::readGlobalPtr(0x10487b54u);
                    u32 val_73 = detail::readField<u32>(ptr_71, 0x0);
                    if (gval_72 != nullptr) {
                        if (val_73 == 0) {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        } else {
                            u32 res_74 = detail::vcallAt<u32>(detail::globalPtr(val_73), 0x0, 0xc,
                                                              detail::globalPtr(0x10488774u));
                            if (res_74 != 0) {
                                if (val_73 == 0) {
                                    return;
                                }
                                if ((val_73 + 4u) == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      ((val_73 + 4u) + 0x38u));
                                return;
                            } else {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            }
                        }
                    } else {
                        detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                        detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                        if (val_73 == 0) {
                            if (0u == 0) {
                                return;
                            }
                            if (4u == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                  0x3cu);
                            return;
                        } else {
                            u32 res_75 = detail::vcallAt<u32>(detail::globalPtr(val_73), 0x0, 0xc,
                                                              detail::globalPtr(0x10488774u));
                            if (res_75 != 0) {
                                if (val_73 == 0) {
                                    return;
                                }
                                if ((val_73 + 4u) == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      ((val_73 + 4u) + 0x38u));
                                return;
                            } else {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            }
                        }
                    }
                }
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    u32 val_76 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                    if (val_76 == 0) {
                        void* ptr_77 = detail::readPtr(this, 0x44);
                        auto* gval_78 = detail::readGlobalPtr(0x10487b54u);
                        u32 val_79 = detail::readField<u32>(ptr_77, 0x0);
                        if (gval_78 != nullptr) {
                            if (val_79 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_80 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_79), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_80 != 0) {
                                    if (val_79 == 0) {
                                        return;
                                    }
                                    if ((val_79 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_79 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                            if (val_79 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_81 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_79), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_81 != 0) {
                                    if (val_79 == 0) {
                                        return;
                                    }
                                    if ((val_79 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_79 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        }
                    } else {
                        u32 val_82 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                        botw::abi::call<void>(0x0370e628u, val_82, 0u, 0u, 0.0f);
                        void* ptr_83 = detail::readPtr(this, 0x44);
                        auto* gval_84 = detail::readGlobalPtr(0x10487b54u);
                        u32 val_85 = detail::readField<u32>(ptr_83, 0x0);
                        if (gval_84 != nullptr) {
                            if (val_85 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_86 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_85), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_86 != 0) {
                                    if (val_85 == 0) {
                                        return;
                                    }
                                    if ((val_85 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_85 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                            if (val_85 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_87 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_85), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_87 != 0) {
                                    if (val_85 == 0) {
                                        return;
                                    }
                                    if ((val_85 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_85 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x02af4174u, detail::ptrOf(mActor), 0x0u);
                    u32 val_88 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                    if (val_88 == 0) {
                        void* ptr_89 = detail::readPtr(this, 0x44);
                        auto* gval_90 = detail::readGlobalPtr(0x10487b54u);
                        u32 val_91 = detail::readField<u32>(ptr_89, 0x0);
                        if (gval_90 != nullptr) {
                            if (val_91 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_92 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_91), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_92 != 0) {
                                    if (val_91 == 0) {
                                        return;
                                    }
                                    if ((val_91 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_91 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                            if (val_91 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_93 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_91), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_93 != 0) {
                                    if (val_91 == 0) {
                                        return;
                                    }
                                    if ((val_91 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_91 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        }
                    } else {
                        u32 val_94 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
                        botw::abi::call<void>(0x0370e628u, val_94, 0u, 0u, 0.0f);
                        void* ptr_95 = detail::readPtr(this, 0x44);
                        auto* gval_96 = detail::readGlobalPtr(0x10487b54u);
                        u32 val_97 = detail::readField<u32>(ptr_95, 0x0);
                        if (gval_96 != nullptr) {
                            if (val_97 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_98 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_97), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_98 != 0) {
                                    if (val_97 == 0) {
                                        return;
                                    }
                                    if ((val_97 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_97 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x1004a078u));
                            if (val_97 == 0) {
                                if (0u == 0) {
                                    return;
                                }
                                if (4u == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                                      0x3cu);
                                return;
                            } else {
                                u32 res_99 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_97), 0x0, 0xc,
                                                         detail::globalPtr(0x10488774u));
                                if (res_99 != 0) {
                                    if (val_97 == 0) {
                                        return;
                                    }
                                    if ((val_97 + 4u) == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u),
                                                          ((val_97 + 4u) + 0x38u));
                                    return;
                                } else {
                                    if (0u == 0) {
                                        return;
                                    }
                                    if (4u == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          detail::globalPtr(0x10549864u), 0x3cu);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

BOTW_EXPORT(0x021df270, &ForceRagdollOffFreeze::destroy);
BOTW_EXPORT(0x021df5d8, &ForceRagdollOffFreeze::enter_);
BOTW_EXPORT(0x021df720, &ForceRagdollOffFreeze::loadParams_);
BOTW_EXPORT(0x021df718, &ForceRagdollOffFreeze::calc_);
BOTW_EXPORT(0x021df71c, &ForceRagdollOffFreeze::leave_);
BOTW_EXPORT(0x021df9f0, &ForceRagdollOffFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
