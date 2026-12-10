// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
namespace uking::action {

ksys::act::ai::ActionBase* action_helper_02ca34d4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051a668u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffa668u);
    detail::writeGuest<f32>(0x1051a65cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051a664u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051a658u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051a660u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a688u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffa688u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051a665u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051a678u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffa678u);
    detail::writeGuest<f32>(0x1051a6a4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a6b4u, 1.0f);
    detail::writeGuest<f32>(0x1051a6dcu, 0.0f);
    detail::writeGuest<f32>(0x1051a6d8u, 1.0f);
    detail::writeGuest<f32>(0x1051a6c4u, 0.5f);
    detail::writeGuest<u32>(0x1051a654u, 0x0u);
    detail::writeGuest<f32>(0x1051a6e0u, 0.0f);
    detail::writeGuest<f32>(0x1051a6e4u, 0.5f);
    detail::writeGuest<f32>(0x1051a708u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffa708u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a6b8u, 1.0f);
    detail::writeGuest<f32>(0x1051a6b0u, 1.0f);
    detail::writeGuest<f32>(0x1051a718u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffa718u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a6ecu, 1.0f);
    detail::writeGuest<f32>(0x1051a6f0u, 0.0f);
    detail::writeGuest<f32>(0x1051a6bcu, 1.0f);
    detail::writeGuest<f32>(0x1051a6c0u, 1.0f);
    detail::writeGuest<f32>(0x1051a6a8u, 1.0f);
    detail::writeGuest<f32>(0x1051a6acu, 1.0f);
    detail::writeGuest<f32>(0x1051a6a0u, 0.5f);
    detail::writeGuest<f32>(0x1051a6f4u, 1.0f);
    detail::writeGuest<f32>(0x1051a69cu, 0.5f);
    detail::writeGuest<f32>(0x1051a6d4u, 1.0f);
    detail::writeGuest<f32>(0x1051a6c8u, 1.0f);
    detail::writeGuest<f32>(0x1051a6d0u, 0.0f);
    detail::writeGuest<f32>(0x1051a6e8u, 0.0f);
    detail::writeGuest<f32>(0x1051a6ccu, 0.0f);
    detail::writeGuest<f32>(0x1051a6f8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffa6f8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051a728u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffa728u);
    detail::writeGuest<f32>(0x1051a698u, 0.5f);
    detail::writeGuest<f32>(0x1051a774u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a780u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a788u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffa788u);
    detail::writeGuest<f32>(0x1051a764u, 0.5f);
    detail::writeGuest<f32>(0x1051a7a0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a758u, 1.0f);
    detail::writeGuest<f32>(0x1051a75cu, 0.0f);
    detail::writeGuest<f32>(0x1051a760u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051a79cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a798u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051a77cu, 1.0f);
    detail::writeGuest<f32>(0x1051a778u, 0.0f);
    detail::writeGuest<f32>(0x1051a784u, 0.5f);
    detail::writeGuest<f32>(0x1051a744u, 0.5f);
    detail::writeGuest<f32>(0x1051a738u, 1.0f);
    detail::writeGuest<f32>(0x1051a73cu, 1.0f);
    detail::writeGuest<f32>(0x1051a740u, 0.0f);
    detail::writeGuest<f32>(0x1051a770u, 1.0f);
    detail::writeGuest<f32>(0x1051a76cu, 1.0f);
    detail::writeGuest<f32>(0x1051a768u, 0.0f);
    detail::writeGuest<f32>(0x1051a754u, 1.0f);
    detail::writeGuest<f32>(0x1051a748u, 1.0f);
    detail::writeGuest<f32>(0x1051a750u, 1.0f);
    detail::writeGuest<f32>(0x1051a74cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca34d4, &action_helper_02ca34d4);

ksys::act::ai::ActionBase* action_helper_02ca3e70(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051a7b8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffa7b8u);
    detail::writeGuest<f32>(0x1051a7acu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051a7b4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051a7a8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051a7b0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a7d8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffa7d8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051a7b5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051a7c8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffa7c8u);
    detail::writeGuest<f32>(0x1051a7f4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a804u, 1.0f);
    detail::writeGuest<f32>(0x1051a82cu, 0.0f);
    detail::writeGuest<f32>(0x1051a828u, 1.0f);
    detail::writeGuest<f32>(0x1051a814u, 0.5f);
    detail::writeGuest<u32>(0x1051a7a4u, 0x0u);
    detail::writeGuest<f32>(0x1051a830u, 0.0f);
    detail::writeGuest<f32>(0x1051a834u, 0.5f);
    detail::writeGuest<f32>(0x1051a858u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffa858u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a808u, 1.0f);
    detail::writeGuest<f32>(0x1051a800u, 1.0f);
    detail::writeGuest<f32>(0x1051a868u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffa868u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a83cu, 1.0f);
    detail::writeGuest<f32>(0x1051a840u, 0.0f);
    detail::writeGuest<f32>(0x1051a80cu, 1.0f);
    detail::writeGuest<f32>(0x1051a810u, 1.0f);
    detail::writeGuest<f32>(0x1051a7f8u, 1.0f);
    detail::writeGuest<f32>(0x1051a7fcu, 1.0f);
    detail::writeGuest<f32>(0x1051a7f0u, 0.5f);
    detail::writeGuest<f32>(0x1051a844u, 1.0f);
    detail::writeGuest<f32>(0x1051a7ecu, 0.5f);
    detail::writeGuest<f32>(0x1051a824u, 1.0f);
    detail::writeGuest<f32>(0x1051a818u, 1.0f);
    detail::writeGuest<f32>(0x1051a820u, 0.0f);
    detail::writeGuest<f32>(0x1051a838u, 0.0f);
    detail::writeGuest<f32>(0x1051a81cu, 0.0f);
    detail::writeGuest<f32>(0x1051a848u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffa848u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051a878u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffa878u);
    detail::writeGuest<f32>(0x1051a7e8u, 0.5f);
    detail::writeGuest<f32>(0x1051a8c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a8d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a8d8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffa8d8u);
    detail::writeGuest<f32>(0x1051a8b4u, 0.5f);
    detail::writeGuest<f32>(0x1051a8f0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a8a8u, 1.0f);
    detail::writeGuest<f32>(0x1051a8acu, 0.0f);
    detail::writeGuest<f32>(0x1051a8b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051a8ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a8e8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051a8ccu, 1.0f);
    detail::writeGuest<f32>(0x1051a8c8u, 0.0f);
    detail::writeGuest<f32>(0x1051a8d4u, 0.5f);
    detail::writeGuest<f32>(0x1051a894u, 0.5f);
    detail::writeGuest<f32>(0x1051a888u, 1.0f);
    detail::writeGuest<f32>(0x1051a88cu, 1.0f);
    detail::writeGuest<f32>(0x1051a890u, 0.0f);
    detail::writeGuest<f32>(0x1051a8c0u, 1.0f);
    detail::writeGuest<f32>(0x1051a8bcu, 1.0f);
    detail::writeGuest<f32>(0x1051a8b8u, 0.0f);
    detail::writeGuest<f32>(0x1051a8a4u, 1.0f);
    detail::writeGuest<f32>(0x1051a898u, 1.0f);
    detail::writeGuest<f32>(0x1051a8a0u, 1.0f);
    detail::writeGuest<f32>(0x1051a89cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca3e70, &action_helper_02ca3e70);

ksys::act::ai::ActionBase* action_helper_02ca48dc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051a908u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffa908u);
    detail::writeGuest<f32>(0x1051a8fcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051a904u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051a8f8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051a900u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a928u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffa928u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051a905u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051a918u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffa918u);
    detail::writeGuest<f32>(0x1051a944u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a954u, 1.0f);
    detail::writeGuest<f32>(0x1051a97cu, 0.0f);
    detail::writeGuest<f32>(0x1051a978u, 1.0f);
    detail::writeGuest<f32>(0x1051a964u, 0.5f);
    detail::writeGuest<u32>(0x1051a8f4u, 0x0u);
    detail::writeGuest<f32>(0x1051a980u, 0.0f);
    detail::writeGuest<f32>(0x1051a984u, 0.5f);
    detail::writeGuest<f32>(0x1051a9a8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffa9a8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a958u, 1.0f);
    detail::writeGuest<f32>(0x1051a950u, 1.0f);
    detail::writeGuest<f32>(0x1051a9b8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffa9b8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a98cu, 1.0f);
    detail::writeGuest<f32>(0x1051a990u, 0.0f);
    detail::writeGuest<f32>(0x1051a95cu, 1.0f);
    detail::writeGuest<f32>(0x1051a960u, 1.0f);
    detail::writeGuest<f32>(0x1051a948u, 1.0f);
    detail::writeGuest<f32>(0x1051a94cu, 1.0f);
    detail::writeGuest<f32>(0x1051a940u, 0.5f);
    detail::writeGuest<f32>(0x1051a994u, 1.0f);
    detail::writeGuest<f32>(0x1051a93cu, 0.5f);
    detail::writeGuest<f32>(0x1051a974u, 1.0f);
    detail::writeGuest<f32>(0x1051a968u, 1.0f);
    detail::writeGuest<f32>(0x1051a970u, 0.0f);
    detail::writeGuest<f32>(0x1051a988u, 0.0f);
    detail::writeGuest<f32>(0x1051a96cu, 0.0f);
    detail::writeGuest<f32>(0x1051a998u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffa998u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051a9c8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffa9c8u);
    detail::writeGuest<f32>(0x1051a938u, 0.5f);
    detail::writeGuest<f32>(0x1051aa14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051aa20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051aa28u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffaa28u);
    detail::writeGuest<f32>(0x1051aa04u, 0.5f);
    detail::writeGuest<f32>(0x1051aa40u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a9f8u, 1.0f);
    detail::writeGuest<f32>(0x1051a9fcu, 0.0f);
    detail::writeGuest<f32>(0x1051aa00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051aa3cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051aa38u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051aa1cu, 1.0f);
    detail::writeGuest<f32>(0x1051aa18u, 0.0f);
    detail::writeGuest<f32>(0x1051aa24u, 0.5f);
    detail::writeGuest<f32>(0x1051a9e4u, 0.5f);
    detail::writeGuest<f32>(0x1051a9d8u, 1.0f);
    detail::writeGuest<f32>(0x1051a9dcu, 1.0f);
    detail::writeGuest<f32>(0x1051a9e0u, 0.0f);
    detail::writeGuest<f32>(0x1051aa10u, 1.0f);
    detail::writeGuest<f32>(0x1051aa0cu, 1.0f);
    detail::writeGuest<f32>(0x1051aa08u, 0.0f);
    detail::writeGuest<f32>(0x1051a9f4u, 1.0f);
    detail::writeGuest<f32>(0x1051a9e8u, 1.0f);
    detail::writeGuest<f32>(0x1051a9f0u, 1.0f);
    detail::writeGuest<f32>(0x1051a9ecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca48dc, &action_helper_02ca48dc);

ksys::act::ai::ActionBase* action_helper_02ca57c0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051aa58u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffaa58u);
    detail::writeGuest<f32>(0x1051aa4cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051aa54u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051aa48u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051aa50u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051aa78u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffaa78u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051aa55u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051aa68u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffaa68u);
    detail::writeGuest<f32>(0x1051aa94u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051aaa4u, 1.0f);
    detail::writeGuest<f32>(0x1051aaccu, 0.0f);
    detail::writeGuest<f32>(0x1051aac8u, 1.0f);
    detail::writeGuest<f32>(0x1051aab4u, 0.5f);
    detail::writeGuest<u32>(0x1051aa44u, 0x0u);
    detail::writeGuest<f32>(0x1051aad0u, 0.0f);
    detail::writeGuest<f32>(0x1051aad4u, 0.5f);
    detail::writeGuest<f32>(0x1051aaf8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffaaf8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051aaa8u, 1.0f);
    detail::writeGuest<f32>(0x1051aaa0u, 1.0f);
    detail::writeGuest<f32>(0x1051ab08u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffab08u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051aadcu, 1.0f);
    detail::writeGuest<f32>(0x1051aae0u, 0.0f);
    detail::writeGuest<f32>(0x1051aaacu, 1.0f);
    detail::writeGuest<f32>(0x1051aab0u, 1.0f);
    detail::writeGuest<f32>(0x1051aa98u, 1.0f);
    detail::writeGuest<f32>(0x1051aa9cu, 1.0f);
    detail::writeGuest<f32>(0x1051aa90u, 0.5f);
    detail::writeGuest<f32>(0x1051aae4u, 1.0f);
    detail::writeGuest<f32>(0x1051aa8cu, 0.5f);
    detail::writeGuest<f32>(0x1051aac4u, 1.0f);
    detail::writeGuest<f32>(0x1051aab8u, 1.0f);
    detail::writeGuest<f32>(0x1051aac0u, 0.0f);
    detail::writeGuest<f32>(0x1051aad8u, 0.0f);
    detail::writeGuest<f32>(0x1051aabcu, 0.0f);
    detail::writeGuest<f32>(0x1051aae8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffaae8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051ab18u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffab18u);
    detail::writeGuest<f32>(0x1051aa88u, 0.5f);
    detail::writeGuest<f32>(0x1051ab64u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ab70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ab78u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffab78u);
    detail::writeGuest<f32>(0x1051ab54u, 0.5f);
    detail::writeGuest<f32>(0x1051ab90u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ab48u, 1.0f);
    detail::writeGuest<f32>(0x1051ab4cu, 0.0f);
    detail::writeGuest<f32>(0x1051ab50u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051ab8cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ab88u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051ab6cu, 1.0f);
    detail::writeGuest<f32>(0x1051ab68u, 0.0f);
    detail::writeGuest<f32>(0x1051ab74u, 0.5f);
    detail::writeGuest<f32>(0x1051ab34u, 0.5f);
    detail::writeGuest<f32>(0x1051ab28u, 1.0f);
    detail::writeGuest<f32>(0x1051ab2cu, 1.0f);
    detail::writeGuest<f32>(0x1051ab30u, 0.0f);
    detail::writeGuest<f32>(0x1051ab60u, 1.0f);
    detail::writeGuest<f32>(0x1051ab5cu, 1.0f);
    detail::writeGuest<f32>(0x1051ab58u, 0.0f);
    detail::writeGuest<f32>(0x1051ab44u, 1.0f);
    detail::writeGuest<f32>(0x1051ab38u, 1.0f);
    detail::writeGuest<f32>(0x1051ab40u, 1.0f);
    detail::writeGuest<f32>(0x1051ab3cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca57c0, &action_helper_02ca57c0);

ksys::act::ai::ActionBase* action_helper_02ca6620(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051aba8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffaba8u);
    detail::writeGuest<f32>(0x1051ab9cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051aba4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ab98u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051aba0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051abc8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffabc8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051aba5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051abb8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffabb8u);
    detail::writeGuest<f32>(0x1051abe4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051abf4u, 1.0f);
    detail::writeGuest<f32>(0x1051ac1cu, 0.0f);
    detail::writeGuest<f32>(0x1051ac18u, 1.0f);
    detail::writeGuest<f32>(0x1051ac04u, 0.5f);
    detail::writeGuest<u32>(0x1051ab94u, 0x0u);
    detail::writeGuest<f32>(0x1051ac20u, 0.0f);
    detail::writeGuest<f32>(0x1051ac24u, 0.5f);
    detail::writeGuest<f32>(0x1051ac48u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffac48u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051abf8u, 1.0f);
    detail::writeGuest<f32>(0x1051abf0u, 1.0f);
    detail::writeGuest<f32>(0x1051ac58u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffac58u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ac2cu, 1.0f);
    detail::writeGuest<f32>(0x1051ac30u, 0.0f);
    detail::writeGuest<f32>(0x1051abfcu, 1.0f);
    detail::writeGuest<f32>(0x1051ac00u, 1.0f);
    detail::writeGuest<f32>(0x1051abe8u, 1.0f);
    detail::writeGuest<f32>(0x1051abecu, 1.0f);
    detail::writeGuest<f32>(0x1051abe0u, 0.5f);
    detail::writeGuest<f32>(0x1051ac34u, 1.0f);
    detail::writeGuest<f32>(0x1051abdcu, 0.5f);
    detail::writeGuest<f32>(0x1051ac14u, 1.0f);
    detail::writeGuest<f32>(0x1051ac08u, 1.0f);
    detail::writeGuest<f32>(0x1051ac10u, 0.0f);
    detail::writeGuest<f32>(0x1051ac28u, 0.0f);
    detail::writeGuest<f32>(0x1051ac0cu, 0.0f);
    detail::writeGuest<f32>(0x1051ac38u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffac38u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051ac68u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffac68u);
    detail::writeGuest<f32>(0x1051abd8u, 0.5f);
    detail::writeGuest<f32>(0x1051acb4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051acc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051acc8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffacc8u);
    detail::writeGuest<f32>(0x1051aca4u, 0.5f);
    detail::writeGuest<f32>(0x1051ace0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ac98u, 1.0f);
    detail::writeGuest<f32>(0x1051ac9cu, 0.0f);
    detail::writeGuest<f32>(0x1051aca0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051acdcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051acd8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051acbcu, 1.0f);
    detail::writeGuest<f32>(0x1051acb8u, 0.0f);
    detail::writeGuest<f32>(0x1051acc4u, 0.5f);
    detail::writeGuest<f32>(0x1051ac84u, 0.5f);
    detail::writeGuest<f32>(0x1051ac78u, 1.0f);
    detail::writeGuest<f32>(0x1051ac7cu, 1.0f);
    detail::writeGuest<f32>(0x1051ac80u, 0.0f);
    detail::writeGuest<f32>(0x1051acb0u, 1.0f);
    detail::writeGuest<f32>(0x1051acacu, 1.0f);
    detail::writeGuest<f32>(0x1051aca8u, 0.0f);
    detail::writeGuest<f32>(0x1051ac94u, 1.0f);
    detail::writeGuest<f32>(0x1051ac88u, 1.0f);
    detail::writeGuest<f32>(0x1051ac90u, 1.0f);
    detail::writeGuest<f32>(0x1051ac8cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca6620, &action_helper_02ca6620);

ksys::act::ai::ActionBase* action_helper_02ca6e00(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051acf8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffacf8u);
    detail::writeGuest<f32>(0x1051acecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051acf4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ace8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051acf0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ad18u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffad18u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051acf5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ad08u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffad08u);
    detail::writeGuest<f32>(0x1051ad34u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ad44u, 1.0f);
    detail::writeGuest<f32>(0x1051ad6cu, 0.0f);
    detail::writeGuest<f32>(0x1051ad68u, 1.0f);
    detail::writeGuest<f32>(0x1051ad54u, 0.5f);
    detail::writeGuest<u32>(0x1051ace4u, 0x0u);
    detail::writeGuest<f32>(0x1051ad70u, 0.0f);
    detail::writeGuest<f32>(0x1051ad74u, 0.5f);
    detail::writeGuest<f32>(0x1051ad98u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffad98u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ad48u, 1.0f);
    detail::writeGuest<f32>(0x1051ad40u, 1.0f);
    detail::writeGuest<f32>(0x1051ada8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffada8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ad7cu, 1.0f);
    detail::writeGuest<f32>(0x1051ad80u, 0.0f);
    detail::writeGuest<f32>(0x1051ad4cu, 1.0f);
    detail::writeGuest<f32>(0x1051ad50u, 1.0f);
    detail::writeGuest<f32>(0x1051ad38u, 1.0f);
    detail::writeGuest<f32>(0x1051ad3cu, 1.0f);
    detail::writeGuest<f32>(0x1051ad30u, 0.5f);
    detail::writeGuest<f32>(0x1051ad84u, 1.0f);
    detail::writeGuest<f32>(0x1051ad2cu, 0.5f);
    detail::writeGuest<f32>(0x1051ad64u, 1.0f);
    detail::writeGuest<f32>(0x1051ad58u, 1.0f);
    detail::writeGuest<f32>(0x1051ad60u, 0.0f);
    detail::writeGuest<f32>(0x1051ad78u, 0.0f);
    detail::writeGuest<f32>(0x1051ad5cu, 0.0f);
    detail::writeGuest<f32>(0x1051ad88u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffad88u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051adb8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffadb8u);
    detail::writeGuest<f32>(0x1051ad28u, 0.5f);
    detail::writeGuest<f32>(0x1051ae04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ae10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ae18u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffae18u);
    detail::writeGuest<f32>(0x1051adf4u, 0.5f);
    detail::writeGuest<f32>(0x1051ae30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ade8u, 1.0f);
    detail::writeGuest<f32>(0x1051adecu, 0.0f);
    detail::writeGuest<f32>(0x1051adf0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051ae2cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ae28u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051ae0cu, 1.0f);
    detail::writeGuest<f32>(0x1051ae08u, 0.0f);
    detail::writeGuest<f32>(0x1051ae14u, 0.5f);
    detail::writeGuest<f32>(0x1051add4u, 0.5f);
    detail::writeGuest<f32>(0x1051adc8u, 1.0f);
    detail::writeGuest<f32>(0x1051adccu, 1.0f);
    detail::writeGuest<f32>(0x1051add0u, 0.0f);
    detail::writeGuest<f32>(0x1051ae00u, 1.0f);
    detail::writeGuest<f32>(0x1051adfcu, 1.0f);
    detail::writeGuest<f32>(0x1051adf8u, 0.0f);
    detail::writeGuest<f32>(0x1051ade4u, 1.0f);
    detail::writeGuest<f32>(0x1051add8u, 1.0f);
    detail::writeGuest<f32>(0x1051ade0u, 1.0f);
    detail::writeGuest<f32>(0x1051addcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca6e00, &action_helper_02ca6e00);

ksys::act::ai::ActionBase* action_helper_02ca7518(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ae48u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffae48u);
    detail::writeGuest<f32>(0x1051ae3cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051ae44u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ae38u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051ae40u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ae68u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffae68u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051ae45u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ae58u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffae58u);
    detail::writeGuest<f32>(0x1051ae84u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ae94u, 1.0f);
    detail::writeGuest<f32>(0x1051aebcu, 0.0f);
    detail::writeGuest<f32>(0x1051aeb8u, 1.0f);
    detail::writeGuest<f32>(0x1051aea4u, 0.5f);
    detail::writeGuest<u32>(0x1051ae34u, 0x0u);
    detail::writeGuest<f32>(0x1051aec0u, 0.0f);
    detail::writeGuest<f32>(0x1051aec4u, 0.5f);
    detail::writeGuest<f32>(0x1051aee8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffaee8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ae98u, 1.0f);
    detail::writeGuest<f32>(0x1051ae90u, 1.0f);
    detail::writeGuest<f32>(0x1051aef8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffaef8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051aeccu, 1.0f);
    detail::writeGuest<f32>(0x1051aed0u, 0.0f);
    detail::writeGuest<f32>(0x1051ae9cu, 1.0f);
    detail::writeGuest<f32>(0x1051aea0u, 1.0f);
    detail::writeGuest<f32>(0x1051ae88u, 1.0f);
    detail::writeGuest<f32>(0x1051ae8cu, 1.0f);
    detail::writeGuest<f32>(0x1051ae80u, 0.5f);
    detail::writeGuest<f32>(0x1051aed4u, 1.0f);
    detail::writeGuest<f32>(0x1051ae7cu, 0.5f);
    detail::writeGuest<f32>(0x1051aeb4u, 1.0f);
    detail::writeGuest<f32>(0x1051aea8u, 1.0f);
    detail::writeGuest<f32>(0x1051aeb0u, 0.0f);
    detail::writeGuest<f32>(0x1051aec8u, 0.0f);
    detail::writeGuest<f32>(0x1051aeacu, 0.0f);
    detail::writeGuest<f32>(0x1051aed8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffaed8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051af08u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffaf08u);
    detail::writeGuest<f32>(0x1051ae78u, 0.5f);
    detail::writeGuest<f32>(0x1051af54u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051af60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051af68u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffaf68u);
    detail::writeGuest<f32>(0x1051af44u, 0.5f);
    detail::writeGuest<f32>(0x1051af80u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051af38u, 1.0f);
    detail::writeGuest<f32>(0x1051af3cu, 0.0f);
    detail::writeGuest<f32>(0x1051af40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051af7cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051af78u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051af5cu, 1.0f);
    detail::writeGuest<f32>(0x1051af58u, 0.0f);
    detail::writeGuest<f32>(0x1051af64u, 0.5f);
    detail::writeGuest<f32>(0x1051af24u, 0.5f);
    detail::writeGuest<f32>(0x1051af18u, 1.0f);
    detail::writeGuest<f32>(0x1051af1cu, 1.0f);
    detail::writeGuest<f32>(0x1051af20u, 0.0f);
    detail::writeGuest<f32>(0x1051af50u, 1.0f);
    detail::writeGuest<f32>(0x1051af4cu, 1.0f);
    detail::writeGuest<f32>(0x1051af48u, 0.0f);
    detail::writeGuest<f32>(0x1051af34u, 1.0f);
    detail::writeGuest<f32>(0x1051af28u, 1.0f);
    detail::writeGuest<f32>(0x1051af30u, 1.0f);
    detail::writeGuest<f32>(0x1051af2cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca7518, &action_helper_02ca7518);

ksys::act::ai::ActionBase* action_helper_02ca7f00(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051af98u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffaf98u);
    detail::writeGuest<f32>(0x1051af8cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051af94u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051af88u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051af90u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051afb8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffafb8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051af95u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051afa8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffafa8u);
    detail::writeGuest<f32>(0x1051afd4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051afe4u, 1.0f);
    detail::writeGuest<f32>(0x1051b00cu, 0.0f);
    detail::writeGuest<f32>(0x1051b008u, 1.0f);
    detail::writeGuest<f32>(0x1051aff4u, 0.5f);
    detail::writeGuest<u32>(0x1051af84u, 0x0u);
    detail::writeGuest<f32>(0x1051b010u, 0.0f);
    detail::writeGuest<f32>(0x1051b014u, 0.5f);
    detail::writeGuest<f32>(0x1051b038u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffb038u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051afe8u, 1.0f);
    detail::writeGuest<f32>(0x1051afe0u, 1.0f);
    detail::writeGuest<f32>(0x1051b048u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffb048u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b01cu, 1.0f);
    detail::writeGuest<f32>(0x1051b020u, 0.0f);
    detail::writeGuest<f32>(0x1051afecu, 1.0f);
    detail::writeGuest<f32>(0x1051aff0u, 1.0f);
    detail::writeGuest<f32>(0x1051afd8u, 1.0f);
    detail::writeGuest<f32>(0x1051afdcu, 1.0f);
    detail::writeGuest<f32>(0x1051afd0u, 0.5f);
    detail::writeGuest<f32>(0x1051b024u, 1.0f);
    detail::writeGuest<f32>(0x1051afccu, 0.5f);
    detail::writeGuest<f32>(0x1051b004u, 1.0f);
    detail::writeGuest<f32>(0x1051aff8u, 1.0f);
    detail::writeGuest<f32>(0x1051b000u, 0.0f);
    detail::writeGuest<f32>(0x1051b018u, 0.0f);
    detail::writeGuest<f32>(0x1051affcu, 0.0f);
    detail::writeGuest<f32>(0x1051b028u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffb028u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051b058u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffb058u);
    detail::writeGuest<f32>(0x1051afc8u, 0.5f);
    detail::writeGuest<f32>(0x1051b0a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b0b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b0b8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffb0b8u);
    detail::writeGuest<f32>(0x1051b094u, 0.5f);
    detail::writeGuest<f32>(0x1051b0d0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b088u, 1.0f);
    detail::writeGuest<f32>(0x1051b08cu, 0.0f);
    detail::writeGuest<f32>(0x1051b090u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051b0ccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b0c8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051b0acu, 1.0f);
    detail::writeGuest<f32>(0x1051b0a8u, 0.0f);
    detail::writeGuest<f32>(0x1051b0b4u, 0.5f);
    detail::writeGuest<f32>(0x1051b074u, 0.5f);
    detail::writeGuest<f32>(0x1051b068u, 1.0f);
    detail::writeGuest<f32>(0x1051b06cu, 1.0f);
    detail::writeGuest<f32>(0x1051b070u, 0.0f);
    detail::writeGuest<f32>(0x1051b0a0u, 1.0f);
    detail::writeGuest<f32>(0x1051b09cu, 1.0f);
    detail::writeGuest<f32>(0x1051b098u, 0.0f);
    detail::writeGuest<f32>(0x1051b084u, 1.0f);
    detail::writeGuest<f32>(0x1051b078u, 1.0f);
    detail::writeGuest<f32>(0x1051b080u, 1.0f);
    detail::writeGuest<f32>(0x1051b07cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca7f00, &action_helper_02ca7f00);

ksys::act::ai::ActionBase* action_helper_02ca8d04(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051b0e8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffb0e8u);
    detail::writeGuest<f32>(0x1051b0dcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051b0e4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051b0d8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051b0e0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b108u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffb108u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051b0e5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051b0f8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffb0f8u);
    detail::writeGuest<f32>(0x1051b124u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b134u, 1.0f);
    detail::writeGuest<f32>(0x1051b15cu, 0.0f);
    detail::writeGuest<f32>(0x1051b158u, 1.0f);
    detail::writeGuest<f32>(0x1051b144u, 0.5f);
    detail::writeGuest<u32>(0x1051b0d4u, 0x0u);
    detail::writeGuest<f32>(0x1051b160u, 0.0f);
    detail::writeGuest<f32>(0x1051b164u, 0.5f);
    detail::writeGuest<f32>(0x1051b188u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffb188u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b138u, 1.0f);
    detail::writeGuest<f32>(0x1051b130u, 1.0f);
    detail::writeGuest<f32>(0x1051b198u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffb198u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b16cu, 1.0f);
    detail::writeGuest<f32>(0x1051b170u, 0.0f);
    detail::writeGuest<f32>(0x1051b13cu, 1.0f);
    detail::writeGuest<f32>(0x1051b140u, 1.0f);
    detail::writeGuest<f32>(0x1051b128u, 1.0f);
    detail::writeGuest<f32>(0x1051b12cu, 1.0f);
    detail::writeGuest<f32>(0x1051b120u, 0.5f);
    detail::writeGuest<f32>(0x1051b174u, 1.0f);
    detail::writeGuest<f32>(0x1051b11cu, 0.5f);
    detail::writeGuest<f32>(0x1051b154u, 1.0f);
    detail::writeGuest<f32>(0x1051b148u, 1.0f);
    detail::writeGuest<f32>(0x1051b150u, 0.0f);
    detail::writeGuest<f32>(0x1051b168u, 0.0f);
    detail::writeGuest<f32>(0x1051b14cu, 0.0f);
    detail::writeGuest<f32>(0x1051b178u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffb178u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051b1a8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffb1a8u);
    detail::writeGuest<f32>(0x1051b118u, 0.5f);
    detail::writeGuest<f32>(0x1051b1f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b200u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b208u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffb208u);
    detail::writeGuest<f32>(0x1051b1e4u, 0.5f);
    detail::writeGuest<f32>(0x1051b220u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b1d8u, 1.0f);
    detail::writeGuest<f32>(0x1051b1dcu, 0.0f);
    detail::writeGuest<f32>(0x1051b1e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051b21cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b218u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051b1fcu, 1.0f);
    detail::writeGuest<f32>(0x1051b1f8u, 0.0f);
    detail::writeGuest<f32>(0x1051b204u, 0.5f);
    detail::writeGuest<f32>(0x1051b1c4u, 0.5f);
    detail::writeGuest<f32>(0x1051b1b8u, 1.0f);
    detail::writeGuest<f32>(0x1051b1bcu, 1.0f);
    detail::writeGuest<f32>(0x1051b1c0u, 0.0f);
    detail::writeGuest<f32>(0x1051b1f0u, 1.0f);
    detail::writeGuest<f32>(0x1051b1ecu, 1.0f);
    detail::writeGuest<f32>(0x1051b1e8u, 0.0f);
    detail::writeGuest<f32>(0x1051b1d4u, 1.0f);
    detail::writeGuest<f32>(0x1051b1c8u, 1.0f);
    detail::writeGuest<f32>(0x1051b1d0u, 1.0f);
    detail::writeGuest<f32>(0x1051b1ccu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca8d04, &action_helper_02ca8d04);

ksys::act::ai::ActionBase* action_helper_02ca9560(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051b238u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffb238u);
    detail::writeGuest<f32>(0x1051b22cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051b234u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051b228u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051b230u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b258u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffb258u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051b235u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051b248u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffb248u);
    detail::writeGuest<f32>(0x1051b274u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b284u, 1.0f);
    detail::writeGuest<f32>(0x1051b2acu, 0.0f);
    detail::writeGuest<f32>(0x1051b2a8u, 1.0f);
    detail::writeGuest<f32>(0x1051b294u, 0.5f);
    detail::writeGuest<u32>(0x1051b224u, 0x0u);
    detail::writeGuest<f32>(0x1051b2b0u, 0.0f);
    detail::writeGuest<f32>(0x1051b2b4u, 0.5f);
    detail::writeGuest<f32>(0x1051b2d8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffb2d8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b288u, 1.0f);
    detail::writeGuest<f32>(0x1051b280u, 1.0f);
    detail::writeGuest<f32>(0x1051b2e8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffb2e8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b2bcu, 1.0f);
    detail::writeGuest<f32>(0x1051b2c0u, 0.0f);
    detail::writeGuest<f32>(0x1051b28cu, 1.0f);
    detail::writeGuest<f32>(0x1051b290u, 1.0f);
    detail::writeGuest<f32>(0x1051b278u, 1.0f);
    detail::writeGuest<f32>(0x1051b27cu, 1.0f);
    detail::writeGuest<f32>(0x1051b270u, 0.5f);
    detail::writeGuest<f32>(0x1051b2c4u, 1.0f);
    detail::writeGuest<f32>(0x1051b26cu, 0.5f);
    detail::writeGuest<f32>(0x1051b2a4u, 1.0f);
    detail::writeGuest<f32>(0x1051b298u, 1.0f);
    detail::writeGuest<f32>(0x1051b2a0u, 0.0f);
    detail::writeGuest<f32>(0x1051b2b8u, 0.0f);
    detail::writeGuest<f32>(0x1051b29cu, 0.0f);
    detail::writeGuest<f32>(0x1051b2c8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffb2c8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051b2f8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffb2f8u);
    detail::writeGuest<f32>(0x1051b268u, 0.5f);
    detail::writeGuest<f32>(0x1051b344u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b350u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b358u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffb358u);
    detail::writeGuest<f32>(0x1051b334u, 0.5f);
    detail::writeGuest<f32>(0x1051b370u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b328u, 1.0f);
    detail::writeGuest<f32>(0x1051b32cu, 0.0f);
    detail::writeGuest<f32>(0x1051b330u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051b36cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b368u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051b34cu, 1.0f);
    detail::writeGuest<f32>(0x1051b348u, 0.0f);
    detail::writeGuest<f32>(0x1051b354u, 0.5f);
    detail::writeGuest<f32>(0x1051b314u, 0.5f);
    detail::writeGuest<f32>(0x1051b308u, 1.0f);
    detail::writeGuest<f32>(0x1051b30cu, 1.0f);
    detail::writeGuest<f32>(0x1051b310u, 0.0f);
    detail::writeGuest<f32>(0x1051b340u, 1.0f);
    detail::writeGuest<f32>(0x1051b33cu, 1.0f);
    detail::writeGuest<f32>(0x1051b338u, 0.0f);
    detail::writeGuest<f32>(0x1051b324u, 1.0f);
    detail::writeGuest<f32>(0x1051b318u, 1.0f);
    detail::writeGuest<f32>(0x1051b320u, 1.0f);
    detail::writeGuest<f32>(0x1051b31cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca9560, &action_helper_02ca9560);

ksys::act::ai::ActionBase* action_helper_02cad404(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051b4d8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffb4d8u);
    detail::writeGuest<f32>(0x1051b4ccu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051b4d4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051b4c8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051b4d0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b4f8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffb4f8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051b4d5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051b4e8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffb4e8u);
    detail::writeGuest<f32>(0x1051b514u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b524u, 1.0f);
    detail::writeGuest<f32>(0x1051b54cu, 0.0f);
    detail::writeGuest<f32>(0x1051b548u, 1.0f);
    detail::writeGuest<f32>(0x1051b534u, 0.5f);
    detail::writeGuest<u32>(0x1051b4c4u, 0x0u);
    detail::writeGuest<f32>(0x1051b550u, 0.0f);
    detail::writeGuest<f32>(0x1051b554u, 0.5f);
    detail::writeGuest<f32>(0x1051b578u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffb578u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b528u, 1.0f);
    detail::writeGuest<f32>(0x1051b520u, 1.0f);
    detail::writeGuest<f32>(0x1051b588u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffb588u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b55cu, 1.0f);
    detail::writeGuest<f32>(0x1051b560u, 0.0f);
    detail::writeGuest<f32>(0x1051b52cu, 1.0f);
    detail::writeGuest<f32>(0x1051b530u, 1.0f);
    detail::writeGuest<f32>(0x1051b518u, 1.0f);
    detail::writeGuest<f32>(0x1051b51cu, 1.0f);
    detail::writeGuest<f32>(0x1051b510u, 0.5f);
    detail::writeGuest<f32>(0x1051b564u, 1.0f);
    detail::writeGuest<f32>(0x1051b50cu, 0.5f);
    detail::writeGuest<f32>(0x1051b544u, 1.0f);
    detail::writeGuest<f32>(0x1051b538u, 1.0f);
    detail::writeGuest<f32>(0x1051b540u, 0.0f);
    detail::writeGuest<f32>(0x1051b558u, 0.0f);
    detail::writeGuest<f32>(0x1051b53cu, 0.0f);
    detail::writeGuest<f32>(0x1051b568u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffb568u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051b598u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffb598u);
    detail::writeGuest<f32>(0x1051b508u, 0.5f);
    detail::writeGuest<f32>(0x1051b5e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b5f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b5f8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffb5f8u);
    detail::writeGuest<f32>(0x1051b5d4u, 0.5f);
    detail::writeGuest<f32>(0x1051b610u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b5c8u, 1.0f);
    detail::writeGuest<f32>(0x1051b5ccu, 0.0f);
    detail::writeGuest<f32>(0x1051b5d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051b60cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b608u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051b5ecu, 1.0f);
    detail::writeGuest<f32>(0x1051b5e8u, 0.0f);
    detail::writeGuest<f32>(0x1051b5f4u, 0.5f);
    detail::writeGuest<f32>(0x1051b5b4u, 0.5f);
    detail::writeGuest<f32>(0x1051b5a8u, 1.0f);
    detail::writeGuest<f32>(0x1051b5acu, 1.0f);
    detail::writeGuest<f32>(0x1051b5b0u, 0.0f);
    detail::writeGuest<f32>(0x1051b5e0u, 1.0f);
    detail::writeGuest<f32>(0x1051b5dcu, 1.0f);
    detail::writeGuest<f32>(0x1051b5d8u, 0.0f);
    detail::writeGuest<f32>(0x1051b5c4u, 1.0f);
    detail::writeGuest<f32>(0x1051b5b8u, 1.0f);
    detail::writeGuest<f32>(0x1051b5c0u, 1.0f);
    detail::writeGuest<f32>(0x1051b5bcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cad404, &action_helper_02cad404);

ksys::act::ai::ActionBase* action_helper_02caf31c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051b778u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffb778u);
    detail::writeGuest<f32>(0x1051b76cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051b774u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051b768u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051b770u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b798u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffb798u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051b775u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051b788u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffb788u);
    detail::writeGuest<f32>(0x1051b7b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b7c4u, 1.0f);
    detail::writeGuest<f32>(0x1051b7ecu, 0.0f);
    detail::writeGuest<f32>(0x1051b7e8u, 1.0f);
    detail::writeGuest<f32>(0x1051b7d4u, 0.5f);
    detail::writeGuest<u32>(0x1051b764u, 0x0u);
    detail::writeGuest<f32>(0x1051b7f0u, 0.0f);
    detail::writeGuest<f32>(0x1051b7f4u, 0.5f);
    detail::writeGuest<f32>(0x1051b818u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffb818u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b7c8u, 1.0f);
    detail::writeGuest<f32>(0x1051b7c0u, 1.0f);
    detail::writeGuest<f32>(0x1051b828u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffb828u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b7fcu, 1.0f);
    detail::writeGuest<f32>(0x1051b800u, 0.0f);
    detail::writeGuest<f32>(0x1051b7ccu, 1.0f);
    detail::writeGuest<f32>(0x1051b7d0u, 1.0f);
    detail::writeGuest<f32>(0x1051b7b8u, 1.0f);
    detail::writeGuest<f32>(0x1051b7bcu, 1.0f);
    detail::writeGuest<f32>(0x1051b7b0u, 0.5f);
    detail::writeGuest<f32>(0x1051b804u, 1.0f);
    detail::writeGuest<f32>(0x1051b7acu, 0.5f);
    detail::writeGuest<f32>(0x1051b7e4u, 1.0f);
    detail::writeGuest<f32>(0x1051b7d8u, 1.0f);
    detail::writeGuest<f32>(0x1051b7e0u, 0.0f);
    detail::writeGuest<f32>(0x1051b7f8u, 0.0f);
    detail::writeGuest<f32>(0x1051b7dcu, 0.0f);
    detail::writeGuest<f32>(0x1051b808u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffb808u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051b838u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffb838u);
    detail::writeGuest<f32>(0x1051b7a8u, 0.5f);
    detail::writeGuest<f32>(0x1051b884u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b890u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b898u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffb898u);
    detail::writeGuest<f32>(0x1051b874u, 0.5f);
    detail::writeGuest<f32>(0x1051b8b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b868u, 1.0f);
    detail::writeGuest<f32>(0x1051b86cu, 0.0f);
    detail::writeGuest<f32>(0x1051b870u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051b8acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b8a8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051b88cu, 1.0f);
    detail::writeGuest<f32>(0x1051b888u, 0.0f);
    detail::writeGuest<f32>(0x1051b894u, 0.5f);
    detail::writeGuest<f32>(0x1051b854u, 0.5f);
    detail::writeGuest<f32>(0x1051b848u, 1.0f);
    detail::writeGuest<f32>(0x1051b84cu, 1.0f);
    detail::writeGuest<f32>(0x1051b850u, 0.0f);
    detail::writeGuest<f32>(0x1051b880u, 1.0f);
    detail::writeGuest<f32>(0x1051b87cu, 1.0f);
    detail::writeGuest<f32>(0x1051b878u, 0.0f);
    detail::writeGuest<f32>(0x1051b864u, 1.0f);
    detail::writeGuest<f32>(0x1051b858u, 1.0f);
    detail::writeGuest<f32>(0x1051b860u, 1.0f);
    detail::writeGuest<f32>(0x1051b85cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02caf31c, &action_helper_02caf31c);

ksys::act::ai::ActionBase* action_helper_02caf5dc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x7c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02caf5dc, &action_helper_02caf5dc);

ksys::act::ai::ActionBase* action_helper_02caf9d8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051b8c8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffb8c8u);
    detail::writeGuest<f32>(0x1051b8bcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051b8c4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051b8b8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051b8c0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b8e8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffb8e8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051b8c5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051b8d8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffb8d8u);
    detail::writeGuest<f32>(0x1051b904u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b914u, 1.0f);
    detail::writeGuest<f32>(0x1051b93cu, 0.0f);
    detail::writeGuest<f32>(0x1051b938u, 1.0f);
    detail::writeGuest<f32>(0x1051b924u, 0.5f);
    detail::writeGuest<u32>(0x1051b8b4u, 0x0u);
    detail::writeGuest<f32>(0x1051b940u, 0.0f);
    detail::writeGuest<f32>(0x1051b944u, 0.5f);
    detail::writeGuest<f32>(0x1051b968u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffb968u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b918u, 1.0f);
    detail::writeGuest<f32>(0x1051b910u, 1.0f);
    detail::writeGuest<f32>(0x1051b978u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffb978u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b94cu, 1.0f);
    detail::writeGuest<f32>(0x1051b950u, 0.0f);
    detail::writeGuest<f32>(0x1051b91cu, 1.0f);
    detail::writeGuest<f32>(0x1051b920u, 1.0f);
    detail::writeGuest<f32>(0x1051b908u, 1.0f);
    detail::writeGuest<f32>(0x1051b90cu, 1.0f);
    detail::writeGuest<f32>(0x1051b900u, 0.5f);
    detail::writeGuest<f32>(0x1051b954u, 1.0f);
    detail::writeGuest<f32>(0x1051b8fcu, 0.5f);
    detail::writeGuest<f32>(0x1051b934u, 1.0f);
    detail::writeGuest<f32>(0x1051b928u, 1.0f);
    detail::writeGuest<f32>(0x1051b930u, 0.0f);
    detail::writeGuest<f32>(0x1051b948u, 0.0f);
    detail::writeGuest<f32>(0x1051b92cu, 0.0f);
    detail::writeGuest<f32>(0x1051b958u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffb958u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051b988u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffb988u);
    detail::writeGuest<f32>(0x1051b8f8u, 0.5f);
    detail::writeGuest<f32>(0x1051b9d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051b9e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051b9e8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffb9e8u);
    detail::writeGuest<f32>(0x1051b9c4u, 0.5f);
    detail::writeGuest<f32>(0x1051ba00u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b9b8u, 1.0f);
    detail::writeGuest<f32>(0x1051b9bcu, 0.0f);
    detail::writeGuest<f32>(0x1051b9c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051b9fcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051b9f8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051b9dcu, 1.0f);
    detail::writeGuest<f32>(0x1051b9d8u, 0.0f);
    detail::writeGuest<f32>(0x1051b9e4u, 0.5f);
    detail::writeGuest<f32>(0x1051b9a4u, 0.5f);
    detail::writeGuest<f32>(0x1051b998u, 1.0f);
    detail::writeGuest<f32>(0x1051b99cu, 1.0f);
    detail::writeGuest<f32>(0x1051b9a0u, 0.0f);
    detail::writeGuest<f32>(0x1051b9d0u, 1.0f);
    detail::writeGuest<f32>(0x1051b9ccu, 1.0f);
    detail::writeGuest<f32>(0x1051b9c8u, 0.0f);
    detail::writeGuest<f32>(0x1051b9b4u, 1.0f);
    detail::writeGuest<f32>(0x1051b9a8u, 1.0f);
    detail::writeGuest<f32>(0x1051b9b0u, 1.0f);
    detail::writeGuest<f32>(0x1051b9acu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02caf9d8, &action_helper_02caf9d8);

ksys::act::ai::ActionBase* action_helper_02cb1374(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ba18u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffba18u);
    detail::writeGuest<f32>(0x1051ba0cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051ba14u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ba08u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051ba10u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ba38u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffba38u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051ba15u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ba28u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffba28u);
    detail::writeGuest<f32>(0x1051ba54u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ba64u, 1.0f);
    detail::writeGuest<f32>(0x1051ba8cu, 0.0f);
    detail::writeGuest<f32>(0x1051ba88u, 1.0f);
    detail::writeGuest<f32>(0x1051ba74u, 0.5f);
    detail::writeGuest<u32>(0x1051ba04u, 0x0u);
    detail::writeGuest<f32>(0x1051ba90u, 0.0f);
    detail::writeGuest<f32>(0x1051ba94u, 0.5f);
    detail::writeGuest<f32>(0x1051bab8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffbab8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ba68u, 1.0f);
    detail::writeGuest<f32>(0x1051ba60u, 1.0f);
    detail::writeGuest<f32>(0x1051bac8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffbac8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ba9cu, 1.0f);
    detail::writeGuest<f32>(0x1051baa0u, 0.0f);
    detail::writeGuest<f32>(0x1051ba6cu, 1.0f);
    detail::writeGuest<f32>(0x1051ba70u, 1.0f);
    detail::writeGuest<f32>(0x1051ba58u, 1.0f);
    detail::writeGuest<f32>(0x1051ba5cu, 1.0f);
    detail::writeGuest<f32>(0x1051ba50u, 0.5f);
    detail::writeGuest<f32>(0x1051baa4u, 1.0f);
    detail::writeGuest<f32>(0x1051ba4cu, 0.5f);
    detail::writeGuest<f32>(0x1051ba84u, 1.0f);
    detail::writeGuest<f32>(0x1051ba78u, 1.0f);
    detail::writeGuest<f32>(0x1051ba80u, 0.0f);
    detail::writeGuest<f32>(0x1051ba98u, 0.0f);
    detail::writeGuest<f32>(0x1051ba7cu, 0.0f);
    detail::writeGuest<f32>(0x1051baa8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffbaa8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051bad8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffbad8u);
    detail::writeGuest<f32>(0x1051ba48u, 0.5f);
    detail::writeGuest<f32>(0x1051bb24u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051bb30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051bb38u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffbb38u);
    detail::writeGuest<f32>(0x1051bb14u, 0.5f);
    detail::writeGuest<f32>(0x1051bb50u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051bb08u, 1.0f);
    detail::writeGuest<f32>(0x1051bb0cu, 0.0f);
    detail::writeGuest<f32>(0x1051bb10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051bb4cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051bb48u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051bb2cu, 1.0f);
    detail::writeGuest<f32>(0x1051bb28u, 0.0f);
    detail::writeGuest<f32>(0x1051bb34u, 0.5f);
    detail::writeGuest<f32>(0x1051baf4u, 0.5f);
    detail::writeGuest<f32>(0x1051bae8u, 1.0f);
    detail::writeGuest<f32>(0x1051baecu, 1.0f);
    detail::writeGuest<f32>(0x1051baf0u, 0.0f);
    detail::writeGuest<f32>(0x1051bb20u, 1.0f);
    detail::writeGuest<f32>(0x1051bb1cu, 1.0f);
    detail::writeGuest<f32>(0x1051bb18u, 0.0f);
    detail::writeGuest<f32>(0x1051bb04u, 1.0f);
    detail::writeGuest<f32>(0x1051baf8u, 1.0f);
    detail::writeGuest<f32>(0x1051bb00u, 1.0f);
    detail::writeGuest<f32>(0x1051bafcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cb1374, &action_helper_02cb1374);

ksys::act::ai::ActionBase* action_helper_02cb1a14(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051bb68u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffbb68u);
    detail::writeGuest<f32>(0x1051bb5cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051bb64u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051bb58u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051bb60u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051bb88u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffbb88u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051bb65u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051bb78u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffbb78u);
    detail::writeGuest<f32>(0x1051bba4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051bbb4u, 1.0f);
    detail::writeGuest<f32>(0x1051bbdcu, 0.0f);
    detail::writeGuest<f32>(0x1051bbd8u, 1.0f);
    detail::writeGuest<f32>(0x1051bbc4u, 0.5f);
    detail::writeGuest<u32>(0x1051bb54u, 0x0u);
    detail::writeGuest<f32>(0x1051bbe0u, 0.0f);
    detail::writeGuest<f32>(0x1051bbe4u, 0.5f);
    detail::writeGuest<f32>(0x1051bc08u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffbc08u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051bbb8u, 1.0f);
    detail::writeGuest<f32>(0x1051bbb0u, 1.0f);
    detail::writeGuest<f32>(0x1051bc18u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffbc18u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051bbecu, 1.0f);
    detail::writeGuest<f32>(0x1051bbf0u, 0.0f);
    detail::writeGuest<f32>(0x1051bbbcu, 1.0f);
    detail::writeGuest<f32>(0x1051bbc0u, 1.0f);
    detail::writeGuest<f32>(0x1051bba8u, 1.0f);
    detail::writeGuest<f32>(0x1051bbacu, 1.0f);
    detail::writeGuest<f32>(0x1051bba0u, 0.5f);
    detail::writeGuest<f32>(0x1051bbf4u, 1.0f);
    detail::writeGuest<f32>(0x1051bb9cu, 0.5f);
    detail::writeGuest<f32>(0x1051bbd4u, 1.0f);
    detail::writeGuest<f32>(0x1051bbc8u, 1.0f);
    detail::writeGuest<f32>(0x1051bbd0u, 0.0f);
    detail::writeGuest<f32>(0x1051bbe8u, 0.0f);
    detail::writeGuest<f32>(0x1051bbccu, 0.0f);
    detail::writeGuest<f32>(0x1051bbf8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffbbf8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051bc28u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffbc28u);
    detail::writeGuest<f32>(0x1051bb98u, 0.5f);
    detail::writeGuest<f32>(0x1051bc74u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051bc80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051bc88u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffbc88u);
    detail::writeGuest<f32>(0x1051bc64u, 0.5f);
    detail::writeGuest<f32>(0x1051bca0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051bc58u, 1.0f);
    detail::writeGuest<f32>(0x1051bc5cu, 0.0f);
    detail::writeGuest<f32>(0x1051bc60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051bc9cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051bc98u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051bc7cu, 1.0f);
    detail::writeGuest<f32>(0x1051bc78u, 0.0f);
    detail::writeGuest<f32>(0x1051bc84u, 0.5f);
    detail::writeGuest<f32>(0x1051bc44u, 0.5f);
    detail::writeGuest<f32>(0x1051bc38u, 1.0f);
    detail::writeGuest<f32>(0x1051bc3cu, 1.0f);
    detail::writeGuest<f32>(0x1051bc40u, 0.0f);
    detail::writeGuest<f32>(0x1051bc70u, 1.0f);
    detail::writeGuest<f32>(0x1051bc6cu, 1.0f);
    detail::writeGuest<f32>(0x1051bc68u, 0.0f);
    detail::writeGuest<f32>(0x1051bc54u, 1.0f);
    detail::writeGuest<f32>(0x1051bc48u, 1.0f);
    detail::writeGuest<f32>(0x1051bc50u, 1.0f);
    detail::writeGuest<f32>(0x1051bc4cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cb1a14, &action_helper_02cb1a14);

ksys::act::ai::ActionBase* action_helper_02cb6050(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051be08u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffbe08u);
    detail::writeGuest<f32>(0x1051bdfcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051be04u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051bdf8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051be00u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051be28u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffbe28u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051be05u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051be18u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffbe18u);
    detail::writeGuest<f32>(0x1051be44u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051be54u, 1.0f);
    detail::writeGuest<f32>(0x1051be7cu, 0.0f);
    detail::writeGuest<f32>(0x1051be78u, 1.0f);
    detail::writeGuest<f32>(0x1051be64u, 0.5f);
    detail::writeGuest<u32>(0x1051bdf4u, 0x0u);
    detail::writeGuest<f32>(0x1051be80u, 0.0f);
    detail::writeGuest<f32>(0x1051be84u, 0.5f);
    detail::writeGuest<f32>(0x1051bea8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffbea8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051be58u, 1.0f);
    detail::writeGuest<f32>(0x1051be50u, 1.0f);
    detail::writeGuest<f32>(0x1051beb8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffbeb8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051be8cu, 1.0f);
    detail::writeGuest<f32>(0x1051be90u, 0.0f);
    detail::writeGuest<f32>(0x1051be5cu, 1.0f);
    detail::writeGuest<f32>(0x1051be60u, 1.0f);
    detail::writeGuest<f32>(0x1051be48u, 1.0f);
    detail::writeGuest<f32>(0x1051be4cu, 1.0f);
    detail::writeGuest<f32>(0x1051be40u, 0.5f);
    detail::writeGuest<f32>(0x1051be94u, 1.0f);
    detail::writeGuest<f32>(0x1051be3cu, 0.5f);
    detail::writeGuest<f32>(0x1051be74u, 1.0f);
    detail::writeGuest<f32>(0x1051be68u, 1.0f);
    detail::writeGuest<f32>(0x1051be70u, 0.0f);
    detail::writeGuest<f32>(0x1051be88u, 0.0f);
    detail::writeGuest<f32>(0x1051be6cu, 0.0f);
    detail::writeGuest<f32>(0x1051be98u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffbe98u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051bec8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffbec8u);
    detail::writeGuest<f32>(0x1051be38u, 0.5f);
    detail::writeGuest<f32>(0x1051bf14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051bf20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051bf28u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffbf28u);
    detail::writeGuest<f32>(0x1051bf04u, 0.5f);
    detail::writeGuest<f32>(0x1051bf40u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051bef8u, 1.0f);
    detail::writeGuest<f32>(0x1051befcu, 0.0f);
    detail::writeGuest<f32>(0x1051bf00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051bf3cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051bf38u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051bf1cu, 1.0f);
    detail::writeGuest<f32>(0x1051bf18u, 0.0f);
    detail::writeGuest<f32>(0x1051bf24u, 0.5f);
    detail::writeGuest<f32>(0x1051bee4u, 0.5f);
    detail::writeGuest<f32>(0x1051bed8u, 1.0f);
    detail::writeGuest<f32>(0x1051bedcu, 1.0f);
    detail::writeGuest<f32>(0x1051bee0u, 0.0f);
    detail::writeGuest<f32>(0x1051bf10u, 1.0f);
    detail::writeGuest<f32>(0x1051bf0cu, 1.0f);
    detail::writeGuest<f32>(0x1051bf08u, 0.0f);
    detail::writeGuest<f32>(0x1051bef4u, 1.0f);
    detail::writeGuest<f32>(0x1051bee8u, 1.0f);
    detail::writeGuest<f32>(0x1051bef0u, 1.0f);
    detail::writeGuest<f32>(0x1051beecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cb6050, &action_helper_02cb6050);

ksys::act::ai::ActionBase* action_helper_02cb6740(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051bf68u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffbf68u);
    detail::writeGuest<f32>(0x1051bf5cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051bf64u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051bf58u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051bf60u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051bf88u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffbf88u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051bf65u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1051bfa4u, 0.5f);
    detail::writeGuest<f32>(0x1051bf78u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffbf78u);
    detail::writeGuest<f32>(0x1051bfb4u, 1.0f);
    detail::writeGuest<f32>(0x1051bfdcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1051bfc4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051bfd8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x1051bf44u, 0x0u);
    detail::writeGuest<f32>(0x1051bfb8u, 1.0f);
    detail::writeGuest<f32>(0x1051bff8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffbff8u);
    detail::writeGuest<f32>(0x1051bfecu, 1.0f);
    detail::writeGuest<f32>(0x1051bff0u, 0.0f);
    detail::writeGuest<f32>(0x1051bff4u, 1.0f);
    detail::writeGuest<f32>(0x1051bfe0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051c008u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffc008u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051bfbcu, 1.0f);
    detail::writeGuest<f32>(0x1051bfc0u, 1.0f);
    detail::writeGuest<f32>(0x1051c018u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffc018u);
    detail::writeGuest<f32>(0x1051bfb0u, 1.0f);
    detail::writeGuest<f32>(0x1051bfe4u, 0.5f);
    detail::writeGuest<f32>(0x1051bfa8u, 1.0f);
    detail::writeGuest<f32>(0x1051bfacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051bfe8u, 0.0f);
    detail::writeGuest<f32>(0x1051bfa0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051bfd4u, 1.0f);
    detail::writeGuest<f32>(0x1051c028u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffc028u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051bf9cu, 0.5f);
    detail::writeGuest<f32>(0x1051bfc8u, 1.0f);
    detail::writeGuest<f32>(0x1051bfd0u, 0.0f);
    detail::writeGuest<f32>(0x1051bfccu, 0.0f);
    detail::writeGuest<f32>(0x1051c044u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051c074u, 1.0f);
    detail::writeGuest<f32>(0x1051bf98u, 0.5f);
    detail::writeGuest<f32>(0x1051c064u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c088u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffc088u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051c054u, 1.0f);
    detail::writeGuest<f32>(0x1051c080u, 1.0f);
    detail::writeGuest<u32>(0x1051bf50u, 0x0u);
    detail::writeGuest<f32>(0x1051c0a0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x1051bf4cu, 0x0u);
    detail::writeGuest<f32>(0x1051c09cu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x1051bf48u, 0x0u);
    detail::writeGuest<f32>(0x1051c070u, 1.0f);
    detail::writeGuest<f32>(0x1051c07cu, 1.0f);
    detail::writeGuest<f32>(0x1051c084u, 0.5f);
    detail::writeGuest<f32>(0x1051c050u, 1.0f);
    detail::writeGuest<f32>(0x1051c04cu, 0.0f);
    detail::writeGuest<f32>(0x1051c058u, 1.0f);
    detail::writeGuest<f32>(0x1051c05cu, 0.0f);
    detail::writeGuest<f32>(0x1051c060u, 1.0f);
    detail::writeGuest<f32>(0x1051c06cu, 1.0f);
    detail::writeGuest<f32>(0x1051c068u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051c038u, 1.0f);
    detail::writeGuest<f32>(0x1051c03cu, 1.0f);
    detail::writeGuest<f32>(0x1051c040u, 0.0f);
    detail::writeGuest<f32>(0x1051c098u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c078u, 0.0f);
    detail::writeGuest<u32>(0x1051bf54u, 0x0u);
    detail::writeGuest<f32>(0x1051c048u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cb6740, &action_helper_02cb6740);

ksys::act::ai::ActionBase* action_helper_02cb7558(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051c0b8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffc0b8u);
    detail::writeGuest<f32>(0x1051c0acu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051c0b4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051c0a8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051c0b0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c0d8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffc0d8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051c0b5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051c0c8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffc0c8u);
    detail::writeGuest<f32>(0x1051c0f4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c104u, 1.0f);
    detail::writeGuest<f32>(0x1051c12cu, 0.0f);
    detail::writeGuest<f32>(0x1051c128u, 1.0f);
    detail::writeGuest<f32>(0x1051c114u, 0.5f);
    detail::writeGuest<u32>(0x1051c0a4u, 0x0u);
    detail::writeGuest<f32>(0x1051c130u, 0.0f);
    detail::writeGuest<f32>(0x1051c134u, 0.5f);
    detail::writeGuest<f32>(0x1051c158u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffc158u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c108u, 1.0f);
    detail::writeGuest<f32>(0x1051c100u, 1.0f);
    detail::writeGuest<f32>(0x1051c168u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffc168u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c13cu, 1.0f);
    detail::writeGuest<f32>(0x1051c140u, 0.0f);
    detail::writeGuest<f32>(0x1051c10cu, 1.0f);
    detail::writeGuest<f32>(0x1051c110u, 1.0f);
    detail::writeGuest<f32>(0x1051c0f8u, 1.0f);
    detail::writeGuest<f32>(0x1051c0fcu, 1.0f);
    detail::writeGuest<f32>(0x1051c0f0u, 0.5f);
    detail::writeGuest<f32>(0x1051c144u, 1.0f);
    detail::writeGuest<f32>(0x1051c0ecu, 0.5f);
    detail::writeGuest<f32>(0x1051c124u, 1.0f);
    detail::writeGuest<f32>(0x1051c118u, 1.0f);
    detail::writeGuest<f32>(0x1051c120u, 0.0f);
    detail::writeGuest<f32>(0x1051c138u, 0.0f);
    detail::writeGuest<f32>(0x1051c11cu, 0.0f);
    detail::writeGuest<f32>(0x1051c148u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffc148u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051c178u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffc178u);
    detail::writeGuest<f32>(0x1051c0e8u, 0.5f);
    detail::writeGuest<f32>(0x1051c1c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c1d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c1d8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffc1d8u);
    detail::writeGuest<f32>(0x1051c1b4u, 0.5f);
    detail::writeGuest<f32>(0x1051c1f0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051c1a8u, 1.0f);
    detail::writeGuest<f32>(0x1051c1acu, 0.0f);
    detail::writeGuest<f32>(0x1051c1b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051c1ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051c1e8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051c1ccu, 1.0f);
    detail::writeGuest<f32>(0x1051c1c8u, 0.0f);
    detail::writeGuest<f32>(0x1051c1d4u, 0.5f);
    detail::writeGuest<f32>(0x1051c194u, 0.5f);
    detail::writeGuest<f32>(0x1051c188u, 1.0f);
    detail::writeGuest<f32>(0x1051c18cu, 1.0f);
    detail::writeGuest<f32>(0x1051c190u, 0.0f);
    detail::writeGuest<f32>(0x1051c1c0u, 1.0f);
    detail::writeGuest<f32>(0x1051c1bcu, 1.0f);
    detail::writeGuest<f32>(0x1051c1b8u, 0.0f);
    detail::writeGuest<f32>(0x1051c1a4u, 1.0f);
    detail::writeGuest<f32>(0x1051c198u, 1.0f);
    detail::writeGuest<f32>(0x1051c1a0u, 1.0f);
    detail::writeGuest<f32>(0x1051c19cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cb7558, &action_helper_02cb7558);

ksys::act::ai::ActionBase* action_helper_02cb8bfc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051c208u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffc208u);
    detail::writeGuest<f32>(0x1051c1fcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051c204u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051c1f8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051c200u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c228u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffc228u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051c205u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051c218u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffc218u);
    detail::writeGuest<f32>(0x1051c244u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c254u, 1.0f);
    detail::writeGuest<f32>(0x1051c27cu, 0.0f);
    detail::writeGuest<f32>(0x1051c278u, 1.0f);
    detail::writeGuest<f32>(0x1051c264u, 0.5f);
    detail::writeGuest<u32>(0x1051c1f4u, 0x0u);
    detail::writeGuest<f32>(0x1051c280u, 0.0f);
    detail::writeGuest<f32>(0x1051c284u, 0.5f);
    detail::writeGuest<f32>(0x1051c2a8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffc2a8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c258u, 1.0f);
    detail::writeGuest<f32>(0x1051c250u, 1.0f);
    detail::writeGuest<f32>(0x1051c2b8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffc2b8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c28cu, 1.0f);
    detail::writeGuest<f32>(0x1051c290u, 0.0f);
    detail::writeGuest<f32>(0x1051c25cu, 1.0f);
    detail::writeGuest<f32>(0x1051c260u, 1.0f);
    detail::writeGuest<f32>(0x1051c248u, 1.0f);
    detail::writeGuest<f32>(0x1051c24cu, 1.0f);
    detail::writeGuest<f32>(0x1051c240u, 0.5f);
    detail::writeGuest<f32>(0x1051c294u, 1.0f);
    detail::writeGuest<f32>(0x1051c23cu, 0.5f);
    detail::writeGuest<f32>(0x1051c274u, 1.0f);
    detail::writeGuest<f32>(0x1051c268u, 1.0f);
    detail::writeGuest<f32>(0x1051c270u, 0.0f);
    detail::writeGuest<f32>(0x1051c288u, 0.0f);
    detail::writeGuest<f32>(0x1051c26cu, 0.0f);
    detail::writeGuest<f32>(0x1051c298u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffc298u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051c2c8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffc2c8u);
    detail::writeGuest<f32>(0x1051c238u, 0.5f);
    detail::writeGuest<f32>(0x1051c314u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c320u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c328u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffc328u);
    detail::writeGuest<f32>(0x1051c304u, 0.5f);
    detail::writeGuest<f32>(0x1051c340u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051c2f8u, 1.0f);
    detail::writeGuest<f32>(0x1051c2fcu, 0.0f);
    detail::writeGuest<f32>(0x1051c300u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051c33cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051c338u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051c31cu, 1.0f);
    detail::writeGuest<f32>(0x1051c318u, 0.0f);
    detail::writeGuest<f32>(0x1051c324u, 0.5f);
    detail::writeGuest<f32>(0x1051c2e4u, 0.5f);
    detail::writeGuest<f32>(0x1051c2d8u, 1.0f);
    detail::writeGuest<f32>(0x1051c2dcu, 1.0f);
    detail::writeGuest<f32>(0x1051c2e0u, 0.0f);
    detail::writeGuest<f32>(0x1051c310u, 1.0f);
    detail::writeGuest<f32>(0x1051c30cu, 1.0f);
    detail::writeGuest<f32>(0x1051c308u, 0.0f);
    detail::writeGuest<f32>(0x1051c2f4u, 1.0f);
    detail::writeGuest<f32>(0x1051c2e8u, 1.0f);
    detail::writeGuest<f32>(0x1051c2f0u, 1.0f);
    detail::writeGuest<f32>(0x1051c2ecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cb8bfc, &action_helper_02cb8bfc);

ksys::act::ai::ActionBase* action_helper_02cb9d6c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051c358u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffc358u);
    detail::writeGuest<f32>(0x1051c34cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051c354u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051c348u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051c350u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c378u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffc378u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051c355u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051c368u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffc368u);
    detail::writeGuest<f32>(0x1051c394u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c3a4u, 1.0f);
    detail::writeGuest<f32>(0x1051c3ccu, 0.0f);
    detail::writeGuest<f32>(0x1051c3c8u, 1.0f);
    detail::writeGuest<f32>(0x1051c3b4u, 0.5f);
    detail::writeGuest<u32>(0x1051c344u, 0x0u);
    detail::writeGuest<f32>(0x1051c3d0u, 0.0f);
    detail::writeGuest<f32>(0x1051c3d4u, 0.5f);
    detail::writeGuest<f32>(0x1051c3f8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffc3f8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c3a8u, 1.0f);
    detail::writeGuest<f32>(0x1051c3a0u, 1.0f);
    detail::writeGuest<f32>(0x1051c408u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffc408u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c3dcu, 1.0f);
    detail::writeGuest<f32>(0x1051c3e0u, 0.0f);
    detail::writeGuest<f32>(0x1051c3acu, 1.0f);
    detail::writeGuest<f32>(0x1051c3b0u, 1.0f);
    detail::writeGuest<f32>(0x1051c398u, 1.0f);
    detail::writeGuest<f32>(0x1051c39cu, 1.0f);
    detail::writeGuest<f32>(0x1051c390u, 0.5f);
    detail::writeGuest<f32>(0x1051c3e4u, 1.0f);
    detail::writeGuest<f32>(0x1051c38cu, 0.5f);
    detail::writeGuest<f32>(0x1051c3c4u, 1.0f);
    detail::writeGuest<f32>(0x1051c3b8u, 1.0f);
    detail::writeGuest<f32>(0x1051c3c0u, 0.0f);
    detail::writeGuest<f32>(0x1051c3d8u, 0.0f);
    detail::writeGuest<f32>(0x1051c3bcu, 0.0f);
    detail::writeGuest<f32>(0x1051c3e8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffc3e8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051c418u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffc418u);
    detail::writeGuest<f32>(0x1051c388u, 0.5f);
    detail::writeGuest<f32>(0x1051c464u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c470u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c478u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffc478u);
    detail::writeGuest<f32>(0x1051c454u, 0.5f);
    detail::writeGuest<f32>(0x1051c490u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051c448u, 1.0f);
    detail::writeGuest<f32>(0x1051c44cu, 0.0f);
    detail::writeGuest<f32>(0x1051c450u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051c48cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051c488u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051c46cu, 1.0f);
    detail::writeGuest<f32>(0x1051c468u, 0.0f);
    detail::writeGuest<f32>(0x1051c474u, 0.5f);
    detail::writeGuest<f32>(0x1051c434u, 0.5f);
    detail::writeGuest<f32>(0x1051c428u, 1.0f);
    detail::writeGuest<f32>(0x1051c42cu, 1.0f);
    detail::writeGuest<f32>(0x1051c430u, 0.0f);
    detail::writeGuest<f32>(0x1051c460u, 1.0f);
    detail::writeGuest<f32>(0x1051c45cu, 1.0f);
    detail::writeGuest<f32>(0x1051c458u, 0.0f);
    detail::writeGuest<f32>(0x1051c444u, 1.0f);
    detail::writeGuest<f32>(0x1051c438u, 1.0f);
    detail::writeGuest<f32>(0x1051c440u, 1.0f);
    detail::writeGuest<f32>(0x1051c43cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cb9d6c, &action_helper_02cb9d6c);

ksys::act::ai::ActionBase* action_helper_02cbe1c0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cbe1c0, &action_helper_02cbe1c0);

ksys::act::ai::ActionBase* action_helper_02cbe1d0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02cbe1d0, &action_helper_02cbe1d0);

ksys::act::ai::ActionBase* action_helper_02cc0148(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051c750u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffc750u);
    detail::writeGuest<f32>(0x1051c744u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051c74cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051c740u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051c748u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c770u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffc770u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051c74du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051c760u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffc760u);
    detail::writeGuest<f32>(0x1051c78cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c79cu, 1.0f);
    detail::writeGuest<f32>(0x1051c7c4u, 0.0f);
    detail::writeGuest<f32>(0x1051c7c0u, 1.0f);
    detail::writeGuest<f32>(0x1051c7acu, 0.5f);
    detail::writeGuest<u32>(0x1051c73cu, 0x0u);
    detail::writeGuest<f32>(0x1051c7c8u, 0.0f);
    detail::writeGuest<f32>(0x1051c7ccu, 0.5f);
    detail::writeGuest<f32>(0x1051c7f0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffc7f0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c7a0u, 1.0f);
    detail::writeGuest<f32>(0x1051c798u, 1.0f);
    detail::writeGuest<f32>(0x1051c800u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffc800u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c7d4u, 1.0f);
    detail::writeGuest<f32>(0x1051c7d8u, 0.0f);
    detail::writeGuest<f32>(0x1051c7a4u, 1.0f);
    detail::writeGuest<f32>(0x1051c7a8u, 1.0f);
    detail::writeGuest<f32>(0x1051c790u, 1.0f);
    detail::writeGuest<f32>(0x1051c794u, 1.0f);
    detail::writeGuest<f32>(0x1051c788u, 0.5f);
    detail::writeGuest<f32>(0x1051c7dcu, 1.0f);
    detail::writeGuest<f32>(0x1051c784u, 0.5f);
    detail::writeGuest<f32>(0x1051c7bcu, 1.0f);
    detail::writeGuest<f32>(0x1051c7b0u, 1.0f);
    detail::writeGuest<f32>(0x1051c7b8u, 0.0f);
    detail::writeGuest<f32>(0x1051c7d0u, 0.0f);
    detail::writeGuest<f32>(0x1051c7b4u, 0.0f);
    detail::writeGuest<f32>(0x1051c7e0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffc7e0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051c810u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffc810u);
    detail::writeGuest<f32>(0x1051c780u, 0.5f);
    detail::writeGuest<f32>(0x1051c85cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c868u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c870u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffc870u);
    detail::writeGuest<f32>(0x1051c84cu, 0.5f);
    detail::writeGuest<f32>(0x1051c888u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051c840u, 1.0f);
    detail::writeGuest<f32>(0x1051c844u, 0.0f);
    detail::writeGuest<f32>(0x1051c848u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051c884u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051c880u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051c864u, 1.0f);
    detail::writeGuest<f32>(0x1051c860u, 0.0f);
    detail::writeGuest<f32>(0x1051c86cu, 0.5f);
    detail::writeGuest<f32>(0x1051c82cu, 0.5f);
    detail::writeGuest<f32>(0x1051c820u, 1.0f);
    detail::writeGuest<f32>(0x1051c824u, 1.0f);
    detail::writeGuest<f32>(0x1051c828u, 0.0f);
    detail::writeGuest<f32>(0x1051c858u, 1.0f);
    detail::writeGuest<f32>(0x1051c854u, 1.0f);
    detail::writeGuest<f32>(0x1051c850u, 0.0f);
    detail::writeGuest<f32>(0x1051c83cu, 1.0f);
    detail::writeGuest<f32>(0x1051c830u, 1.0f);
    detail::writeGuest<f32>(0x1051c838u, 1.0f);
    detail::writeGuest<f32>(0x1051c834u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cc0148, &action_helper_02cc0148);

ksys::act::ai::ActionBase* action_helper_02cc0b68(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051c8b0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffc8b0u);
    detail::writeGuest<f32>(0x1051c8a4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051c8acu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051c8a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051c8a8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c8d0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffc8d0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051c8adu, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1051c8ecu, 0.5f);
    detail::writeGuest<f32>(0x1051c8c0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffc8c0u);
    detail::writeGuest<f32>(0x1051c8fcu, 1.0f);
    detail::writeGuest<f32>(0x1051c924u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1051c90cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051c920u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x1051c88cu, 0x0u);
    detail::writeGuest<f32>(0x1051c900u, 1.0f);
    detail::writeGuest<f32>(0x1051c940u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffc940u);
    detail::writeGuest<f32>(0x1051c934u, 1.0f);
    detail::writeGuest<f32>(0x1051c938u, 0.0f);
    detail::writeGuest<f32>(0x1051c93cu, 1.0f);
    detail::writeGuest<f32>(0x1051c928u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051c950u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffc950u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051c904u, 1.0f);
    detail::writeGuest<f32>(0x1051c908u, 1.0f);
    detail::writeGuest<f32>(0x1051c960u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffc960u);
    detail::writeGuest<f32>(0x1051c8f8u, 1.0f);
    detail::writeGuest<f32>(0x1051c92cu, 0.5f);
    detail::writeGuest<f32>(0x1051c8f0u, 1.0f);
    detail::writeGuest<f32>(0x1051c8f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c930u, 0.0f);
    detail::writeGuest<f32>(0x1051c8e8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c91cu, 1.0f);
    detail::writeGuest<f32>(0x1051c970u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffc970u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051c8e4u, 0.5f);
    detail::writeGuest<f32>(0x1051c910u, 1.0f);
    detail::writeGuest<f32>(0x1051c918u, 0.0f);
    detail::writeGuest<f32>(0x1051c914u, 0.0f);
    detail::writeGuest<f32>(0x1051c98cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051c9bcu, 1.0f);
    detail::writeGuest<f32>(0x1051c8e0u, 0.5f);
    detail::writeGuest<f32>(0x1051c9acu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c9d0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffc9d0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051c99cu, 1.0f);
    detail::writeGuest<f32>(0x1051c9c8u, 1.0f);
    detail::writeGuest<u32>(0x1051c898u, 0x0u);
    detail::writeGuest<f32>(0x1051c9e8u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x1051c894u, 0x0u);
    detail::writeGuest<f32>(0x1051c9e4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x1051c890u, 0x0u);
    detail::writeGuest<f32>(0x1051c9b8u, 1.0f);
    detail::writeGuest<f32>(0x1051c9c4u, 1.0f);
    detail::writeGuest<f32>(0x1051c9ccu, 0.5f);
    detail::writeGuest<f32>(0x1051c998u, 1.0f);
    detail::writeGuest<f32>(0x1051c994u, 0.0f);
    detail::writeGuest<f32>(0x1051c9a0u, 1.0f);
    detail::writeGuest<f32>(0x1051c9a4u, 0.0f);
    detail::writeGuest<f32>(0x1051c9a8u, 1.0f);
    detail::writeGuest<f32>(0x1051c9b4u, 1.0f);
    detail::writeGuest<f32>(0x1051c9b0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051c980u, 1.0f);
    detail::writeGuest<f32>(0x1051c984u, 1.0f);
    detail::writeGuest<f32>(0x1051c988u, 0.0f);
    detail::writeGuest<f32>(0x1051c9e0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051c9c0u, 0.0f);
    detail::writeGuest<u32>(0x1051c89cu, 0x0u);
    detail::writeGuest<f32>(0x1051c990u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cc0b68, &action_helper_02cc0b68);

ksys::act::ai::ActionBase* action_helper_02cc132c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ca00u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffca00u);
    detail::writeGuest<f32>(0x1051c9f4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051c9fcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051c9f0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051c9f8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ca20u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffca20u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051c9fdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ca10u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffca10u);
    detail::writeGuest<f32>(0x1051ca3cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ca4cu, 1.0f);
    detail::writeGuest<f32>(0x1051ca74u, 0.0f);
    detail::writeGuest<f32>(0x1051ca70u, 1.0f);
    detail::writeGuest<f32>(0x1051ca5cu, 0.5f);
    detail::writeGuest<u32>(0x1051c9ecu, 0x0u);
    detail::writeGuest<f32>(0x1051ca78u, 0.0f);
    detail::writeGuest<f32>(0x1051ca7cu, 0.5f);
    detail::writeGuest<f32>(0x1051caa0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffcaa0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ca50u, 1.0f);
    detail::writeGuest<f32>(0x1051ca48u, 1.0f);
    detail::writeGuest<f32>(0x1051cab0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffcab0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ca84u, 1.0f);
    detail::writeGuest<f32>(0x1051ca88u, 0.0f);
    detail::writeGuest<f32>(0x1051ca54u, 1.0f);
    detail::writeGuest<f32>(0x1051ca58u, 1.0f);
    detail::writeGuest<f32>(0x1051ca40u, 1.0f);
    detail::writeGuest<f32>(0x1051ca44u, 1.0f);
    detail::writeGuest<f32>(0x1051ca38u, 0.5f);
    detail::writeGuest<f32>(0x1051ca8cu, 1.0f);
    detail::writeGuest<f32>(0x1051ca34u, 0.5f);
    detail::writeGuest<f32>(0x1051ca6cu, 1.0f);
    detail::writeGuest<f32>(0x1051ca60u, 1.0f);
    detail::writeGuest<f32>(0x1051ca68u, 0.0f);
    detail::writeGuest<f32>(0x1051ca80u, 0.0f);
    detail::writeGuest<f32>(0x1051ca64u, 0.0f);
    detail::writeGuest<f32>(0x1051ca90u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffca90u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051cac0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffcac0u);
    detail::writeGuest<f32>(0x1051ca30u, 0.5f);
    detail::writeGuest<f32>(0x1051cb0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051cb18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051cb20u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffcb20u);
    detail::writeGuest<f32>(0x1051cafcu, 0.5f);
    detail::writeGuest<f32>(0x1051cb38u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051caf0u, 1.0f);
    detail::writeGuest<f32>(0x1051caf4u, 0.0f);
    detail::writeGuest<f32>(0x1051caf8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051cb34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051cb30u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051cb14u, 1.0f);
    detail::writeGuest<f32>(0x1051cb10u, 0.0f);
    detail::writeGuest<f32>(0x1051cb1cu, 0.5f);
    detail::writeGuest<f32>(0x1051cadcu, 0.5f);
    detail::writeGuest<f32>(0x1051cad0u, 1.0f);
    detail::writeGuest<f32>(0x1051cad4u, 1.0f);
    detail::writeGuest<f32>(0x1051cad8u, 0.0f);
    detail::writeGuest<f32>(0x1051cb08u, 1.0f);
    detail::writeGuest<f32>(0x1051cb04u, 1.0f);
    detail::writeGuest<f32>(0x1051cb00u, 0.0f);
    detail::writeGuest<f32>(0x1051caecu, 1.0f);
    detail::writeGuest<f32>(0x1051cae0u, 1.0f);
    detail::writeGuest<f32>(0x1051cae8u, 1.0f);
    detail::writeGuest<f32>(0x1051cae4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cc132c, &action_helper_02cc132c);

ksys::act::ai::ActionBase* action_helper_02cc1c40(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051cb50u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffcb50u);
    detail::writeGuest<f32>(0x1051cb44u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051cb4cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051cb40u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051cb48u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051cb70u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffcb70u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051cb4du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051cb60u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffcb60u);
    detail::writeGuest<f32>(0x1051cb8cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051cb9cu, 1.0f);
    detail::writeGuest<f32>(0x1051cbc4u, 0.0f);
    detail::writeGuest<f32>(0x1051cbc0u, 1.0f);
    detail::writeGuest<f32>(0x1051cbacu, 0.5f);
    detail::writeGuest<u32>(0x1051cb3cu, 0x0u);
    detail::writeGuest<f32>(0x1051cbc8u, 0.0f);
    detail::writeGuest<f32>(0x1051cbccu, 0.5f);
    detail::writeGuest<f32>(0x1051cbf0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffcbf0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051cba0u, 1.0f);
    detail::writeGuest<f32>(0x1051cb98u, 1.0f);
    detail::writeGuest<f32>(0x1051cc00u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffcc00u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051cbd4u, 1.0f);
    detail::writeGuest<f32>(0x1051cbd8u, 0.0f);
    detail::writeGuest<f32>(0x1051cba4u, 1.0f);
    detail::writeGuest<f32>(0x1051cba8u, 1.0f);
    detail::writeGuest<f32>(0x1051cb90u, 1.0f);
    detail::writeGuest<f32>(0x1051cb94u, 1.0f);
    detail::writeGuest<f32>(0x1051cb88u, 0.5f);
    detail::writeGuest<f32>(0x1051cbdcu, 1.0f);
    detail::writeGuest<f32>(0x1051cb84u, 0.5f);
    detail::writeGuest<f32>(0x1051cbbcu, 1.0f);
    detail::writeGuest<f32>(0x1051cbb0u, 1.0f);
    detail::writeGuest<f32>(0x1051cbb8u, 0.0f);
    detail::writeGuest<f32>(0x1051cbd0u, 0.0f);
    detail::writeGuest<f32>(0x1051cbb4u, 0.0f);
    detail::writeGuest<f32>(0x1051cbe0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffcbe0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051cc10u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffcc10u);
    detail::writeGuest<f32>(0x1051cb80u, 0.5f);
    detail::writeGuest<f32>(0x1051cc5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051cc68u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051cc70u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffcc70u);
    detail::writeGuest<f32>(0x1051cc4cu, 0.5f);
    detail::writeGuest<f32>(0x1051cc88u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051cc40u, 1.0f);
    detail::writeGuest<f32>(0x1051cc44u, 0.0f);
    detail::writeGuest<f32>(0x1051cc48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051cc84u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051cc80u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051cc64u, 1.0f);
    detail::writeGuest<f32>(0x1051cc60u, 0.0f);
    detail::writeGuest<f32>(0x1051cc6cu, 0.5f);
    detail::writeGuest<f32>(0x1051cc2cu, 0.5f);
    detail::writeGuest<f32>(0x1051cc20u, 1.0f);
    detail::writeGuest<f32>(0x1051cc24u, 1.0f);
    detail::writeGuest<f32>(0x1051cc28u, 0.0f);
    detail::writeGuest<f32>(0x1051cc58u, 1.0f);
    detail::writeGuest<f32>(0x1051cc54u, 1.0f);
    detail::writeGuest<f32>(0x1051cc50u, 0.0f);
    detail::writeGuest<f32>(0x1051cc3cu, 1.0f);
    detail::writeGuest<f32>(0x1051cc30u, 1.0f);
    detail::writeGuest<f32>(0x1051cc38u, 1.0f);
    detail::writeGuest<f32>(0x1051cc34u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cc1c40, &action_helper_02cc1c40);

ksys::act::ai::ActionBase* action_helper_02cc229c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051cca0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffcca0u);
    detail::writeGuest<f32>(0x1051cc94u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051cc9cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051cc90u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051cc98u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ccc0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffccc0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051cc9du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ccb0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffccb0u);
    detail::writeGuest<f32>(0x1051ccdcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ccecu, 1.0f);
    detail::writeGuest<f32>(0x1051cd14u, 0.0f);
    detail::writeGuest<f32>(0x1051cd10u, 1.0f);
    detail::writeGuest<f32>(0x1051ccfcu, 0.5f);
    detail::writeGuest<u32>(0x1051cc8cu, 0x0u);
    detail::writeGuest<f32>(0x1051cd18u, 0.0f);
    detail::writeGuest<f32>(0x1051cd1cu, 0.5f);
    detail::writeGuest<f32>(0x1051cd40u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffcd40u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ccf0u, 1.0f);
    detail::writeGuest<f32>(0x1051cce8u, 1.0f);
    detail::writeGuest<f32>(0x1051cd50u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffcd50u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051cd24u, 1.0f);
    detail::writeGuest<f32>(0x1051cd28u, 0.0f);
    detail::writeGuest<f32>(0x1051ccf4u, 1.0f);
    detail::writeGuest<f32>(0x1051ccf8u, 1.0f);
    detail::writeGuest<f32>(0x1051cce0u, 1.0f);
    detail::writeGuest<f32>(0x1051cce4u, 1.0f);
    detail::writeGuest<f32>(0x1051ccd8u, 0.5f);
    detail::writeGuest<f32>(0x1051cd2cu, 1.0f);
    detail::writeGuest<f32>(0x1051ccd4u, 0.5f);
    detail::writeGuest<f32>(0x1051cd0cu, 1.0f);
    detail::writeGuest<f32>(0x1051cd00u, 1.0f);
    detail::writeGuest<f32>(0x1051cd08u, 0.0f);
    detail::writeGuest<f32>(0x1051cd20u, 0.0f);
    detail::writeGuest<f32>(0x1051cd04u, 0.0f);
    detail::writeGuest<f32>(0x1051cd30u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffcd30u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051cd60u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffcd60u);
    detail::writeGuest<f32>(0x1051ccd0u, 0.5f);
    detail::writeGuest<f32>(0x1051cdacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051cdb8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051cdc0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffcdc0u);
    detail::writeGuest<f32>(0x1051cd9cu, 0.5f);
    detail::writeGuest<f32>(0x1051cdd8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051cd90u, 1.0f);
    detail::writeGuest<f32>(0x1051cd94u, 0.0f);
    detail::writeGuest<f32>(0x1051cd98u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051cdd4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051cdd0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051cdb4u, 1.0f);
    detail::writeGuest<f32>(0x1051cdb0u, 0.0f);
    detail::writeGuest<f32>(0x1051cdbcu, 0.5f);
    detail::writeGuest<f32>(0x1051cd7cu, 0.5f);
    detail::writeGuest<f32>(0x1051cd70u, 1.0f);
    detail::writeGuest<f32>(0x1051cd74u, 1.0f);
    detail::writeGuest<f32>(0x1051cd78u, 0.0f);
    detail::writeGuest<f32>(0x1051cda8u, 1.0f);
    detail::writeGuest<f32>(0x1051cda4u, 1.0f);
    detail::writeGuest<f32>(0x1051cda0u, 0.0f);
    detail::writeGuest<f32>(0x1051cd8cu, 1.0f);
    detail::writeGuest<f32>(0x1051cd80u, 1.0f);
    detail::writeGuest<f32>(0x1051cd88u, 1.0f);
    detail::writeGuest<f32>(0x1051cd84u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cc229c, &action_helper_02cc229c);

ksys::act::ai::ActionBase* action_helper_02cc76c4(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ce40u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffce40u);
    detail::writeGuest<f32>(0x1051cde4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051cdecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051cde0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051cde8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051ce60u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffce60u);
    detail::writeGuest<u8>(0x1051cdedu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051ceb4u, 0.0f);
    detail::writeGuest<f32>(0x1051ceb0u, 1.0f);
    detail::writeGuest<f32>(0x1051ce50u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffce50u);
    detail::writeGuest<f32>(0x1051ce9cu, 0.5f);
    detail::writeGuest<f32>(0x1051ce7cu, 0.5f);
    detail::writeGuest<f32>(0x1051ce8cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<u32>(0x1051cddcu, 0x0u);
    detail::writeGuest<f32>(0x1051cee0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffcee0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051ce78u, 0.5f);
    detail::writeGuest<f32>(0x1051ce74u, 0.5f);
    detail::writeGuest<f32>(0x1051ce90u, 1.0f);
    detail::writeGuest<f32>(0x1051ce94u, 1.0f);
    detail::writeGuest<f32>(0x1051ce88u, 1.0f);
    detail::writeGuest<f32>(0x1051ceb8u, 0.0f);
    detail::writeGuest<f32>(0x1051ce80u, 1.0f);
    detail::writeGuest<f32>(0x1051ce84u, 1.0f);
    detail::writeGuest<f32>(0x1051ceacu, 1.0f);
    detail::writeGuest<f32>(0x1051cea0u, 1.0f);
    detail::writeGuest<f32>(0x1051cea8u, 0.0f);
    detail::writeGuest<f32>(0x1051cea4u, 0.0f);
    detail::writeGuest<f32>(0x1051ce70u, 0.5f);
    detail::writeGuest<f32>(0x1051ce98u, 1.0f);
    detail::writeGuest<f32>(0x1051cec4u, 1.0f);
    detail::writeGuest<f32>(0x1051cec8u, 0.0f);
    detail::writeGuest<f32>(0x1051ceccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ced0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffced0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051cef0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffcef0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051cf00u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffcf00u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051cec0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1051cf2cu, 1.0f);
    detail::writeGuest<f32>(0x1051cf1cu, 0.5f);
    detail::writeGuest<f32>(0x1051cf18u, 0.0f);
    detail::writeGuest<f32>(0x1051cf70u, 3.4028235e+38f);
    u32 val_8 = (0x10520000u + 0xffffcf70u);
    detail::writeGuest<f32>(0x1051cf4cu, 1.0f);
    detail::writeGuest<f32>(0x1051cf3cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051cf40u, 0.0f);
    detail::writeGuest<f32>(0x1051cf48u, 1.0f);
    detail::writeGuest<f32>(0x1051cf10u, 1.0f);
    detail::writeGuest<f32>(0x1051cf30u, 1.0f);
    detail::writeGuest<f32>(0x1051cf58u, 1.0f);
    detail::writeGuest<f32>(0x1051cf50u, 0.0f);
    detail::writeGuest<f32>(0x1051cf5cu, 0.5f);
    detail::writeGuest<f32>(0x1051cebcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051cf54u, 1.0f);
    detail::writeGuest<f32>(0x1051cf44u, 1.0f);
    detail::writeGuest<f32>(0x1051cf28u, 1.0f);
    detail::writeGuest<u32>(0x1051cf7cu, 0x1054d620u);
    u32 val_9 = (0x10520000u + 0xffffcf7cu);
    detail::writeField<u8>(detail::globalPtr(val_9), 0x8, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051cf14u, 1.0f);
    detail::writeGuest<f32>(0x1051cf20u, 1.0f);
    detail::writeField<u32>(detail::globalPtr(val_9), 0x4, 0x101d6accu);
    u32 val_10 = (val_9 + 0xcu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051cf34u, 0.0f);
    detail::writeGuest<f32>(0x1051cf38u, 1.0f);
    detail::writeGuest<f32>(0x1051cf60u, 0.0f);
    u32 val_11 = (0x10520000u + 0xffffcf60u);
    detail::writeField<f32>(detail::globalPtr(val_11), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_11), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_11), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051cf24u, 0.0f);
    if (!((static_cast<s32>(val_10) == 0))) {
        detail::writeField<u8>(detail::globalPtr(val_10), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u32>(detail::globalPtr(val_10), 0x4, 0x101d6aecu);
        detail::writeField<u32>(detail::globalPtr(val_10), 0x0, 0x1054d638u);
    } else {
        u32 res_35 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!((static_cast<s32>(res_35) == 0))) {
            detail::writeField<u8>(detail::globalPtr(res_35), 0x8, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(res_35), 0x4, 0x101d6aecu);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x0, 0x1054d638u);
        }
    }
    u32 val_36 = (val_9 + 0x18u);
    if (!((static_cast<s32>(val_36) == 0))) {
        detail::writeField<u32>(detail::globalPtr(val_36), 0x0, 0x1054d730u);
        detail::writeField<u32>(detail::globalPtr(val_36), 0x4, 0x101d6af8u);
        detail::writeField<u8>(detail::globalPtr(val_36), 0x8, static_cast<u8>(0x1u));
    } else {
        u32 res_60 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!((static_cast<s32>(res_60) == 0))) {
            detail::writeField<u32>(detail::globalPtr(res_60), 0x0, 0x1054d730u);
            detail::writeField<u32>(detail::globalPtr(res_60), 0x4, 0x101d6af8u);
            detail::writeField<u8>(detail::globalPtr(res_60), 0x8, static_cast<u8>(0x1u));
        }
    }
    u32 val_61 = (val_9 + 0x24u);
    if (!((static_cast<s32>(val_61) == 0))) {
        u32 val_85 = (0x101d0000u + 0x6b20u);
        detail::writeField<u32>(detail::globalPtr(val_61), 0x0, 0x1054d758u);
        detail::writeField<u32>(detail::globalPtr(val_61), 0x4, val_85);
        detail::writeField<u8>(detail::globalPtr(val_61), 0x8, static_cast<u8>(0x1u));
    } else {
        u32 res_86 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!((static_cast<s32>(res_86) == 0))) {
            u32 val_87 = (0x101d0000u + 0x6b20u);
            detail::writeField<u32>(detail::globalPtr(res_86), 0x0, 0x1054d758u);
            detail::writeField<u32>(detail::globalPtr(res_86), 0x4, val_87);
            detail::writeField<u8>(detail::globalPtr(res_86), 0x8, static_cast<u8>(0x1u));
        }
    }
    u32 val_88 = (val_9 + 0x30u);
    if (!((static_cast<s32>(val_88) == 0))) {
        detail::writeField<u32>(detail::globalPtr(val_88), 0x0, 0x1054d738u);
        detail::writeField<u32>(detail::globalPtr(val_88), 0x4, 0x101d6b34u);
        detail::writeField<u8>(detail::globalPtr(val_88), 0x8, static_cast<u8>(0x1u));
    } else {
        u32 res_112 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!((static_cast<s32>(res_112) == 0))) {
            detail::writeField<u32>(detail::globalPtr(res_112), 0x0, 0x1054d738u);
            detail::writeField<u32>(detail::globalPtr(res_112), 0x4, 0x101d6b34u);
            detail::writeField<u8>(detail::globalPtr(res_112), 0x8, static_cast<u8>(0x1u));
        }
    }
    u32 val_113 = (val_9 + 0x3cu);
    if (!((static_cast<s32>(val_113) == 0))) {
        detail::writeField<u32>(detail::globalPtr(val_113), 0x0, 0x1054d760u);
        detail::writeField<u32>(detail::globalPtr(val_113), 0x4, 0x101d6b0cu);
        detail::writeField<u8>(detail::globalPtr(val_113), 0x8, static_cast<u8>(0x1u));
    } else {
        u32 res_137 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!((static_cast<s32>(res_137) == 0))) {
            detail::writeField<u32>(detail::globalPtr(res_137), 0x0, 0x1054d760u);
            detail::writeField<u32>(detail::globalPtr(res_137), 0x4, 0x101d6b0cu);
            detail::writeField<u8>(detail::globalPtr(res_137), 0x8, static_cast<u8>(0x1u));
        }
    }
    u32 val_138 = (val_9 + 0x48u);
    if (!((static_cast<s32>(val_138) == 0))) {
        detail::writeField<u8>(detail::globalPtr(val_138), 0x8, static_cast<u8>(0x0u));
        u32 val_158 = (0x101d0000u + 0x6adcu);
        detail::writeField<u32>(detail::globalPtr(val_138), 0x4, val_158);
        detail::writeField<u32>(detail::globalPtr(val_138), 0x0, 0x1054d698u);
    } else {
        u32 res_159 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!((static_cast<s32>(res_159) == 0))) {
            detail::writeField<u8>(detail::globalPtr(res_159), 0x8, static_cast<u8>(0x0u));
            u32 val_160 = (0x101d0000u + 0x6adcu);
            detail::writeField<u32>(detail::globalPtr(res_159), 0x4, val_160);
            detail::writeField<u32>(detail::globalPtr(res_159), 0x0, 0x1054d698u);
        }
    }
    detail::writeGuest<u32>(0x1051cdf4u, 0x10263910u);
    detail::writeGuest<u32>(0x1051cdf0u, 0x101d6b4cu);
    detail::writeGuest<u32>(0x1051cdfcu, 0x10263910u);
    detail::writeGuest<u32>(0x1051cdf8u, 0x101d6b58u);
    detail::writeGuest<u32>(0x1051ce04u, 0x10263910u);
    detail::writeGuest<u32>(0x1051ce00u, 0x101d6b68u);
    detail::writeGuest<u32>(0x1051ce0cu, 0x10263910u);
    detail::writeGuest<u32>(0x1051ce08u, 0x101d6b78u);
    u32 val_161 = (0x101d0000u + 0x6b88u);
    detail::writeGuest<u32>(0x1051ce14u, 0x10263910u);
    detail::writeGuest<u32>(0x1051ce10u, val_161);
    botw::abi::call<void>(0x0420ce6cu, 0x10463f10u);
    detail::writeGuest<u32>(0x1051ce1cu, 0x10263910u);
    detail::writeGuest<u32>(0x1051ce18u, 0x101d6b98u);
    u32 val_163 = (0x101d0000u + 0x6bb0u);
    detail::writeGuest<u32>(0x1051ce24u, 0x10263910u);
    detail::writeGuest<u32>(0x1051ce20u, val_163);
    detail::writeGuest<u32>(0x1051ce2cu, 0x10263910u);
    u32 val_164 = (0x101d0000u + 0x6bc8u);
    detail::writeGuest<u32>(0x1051ce28u, val_164);
    detail::writeGuest<u32>(0x1051ce34u, 0x10263910u);
    detail::writeGuest<u32>(0x1051ce30u, 0x101d6be0u);
    u32 val_165 = (0x101d0000u + 0x6bf8u);
    detail::writeGuest<u32>(0x1051ce3cu, 0x10263910u);
    detail::writeGuest<u32>(0x1051ce38u, val_165);
    u32 res_166 = botw::abi::call<u32>(0x0420ce6cu, 0x10463f1cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_166);
}
BOTW_EXPORT(0x02cc76c4, &action_helper_02cc76c4);

ksys::act::ai::ActionBase* action_helper_02cc7c54(void* param_p0, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x4);
    if (!((param_u1 < val_1))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_2);
    }
    u32 val_3 = (param_u1 << 2u);
    u32 val_4 = (val_2 + val_3);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x02cc7c54, &action_helper_02cc7c54);

ksys::act::ai::ActionBase* action_helper_02cc7ce4(void* param_p0) {
    f32 fval_1 = detail::readField<f32>(param_p0, 0x0);
    u32 mval_2 = 0x0u;
    if (!(!((static_cast<f64>(fval_1) == static_cast<f64>(0.0f))))) {
        f32 fval_3 = detail::readField<f32>(param_p0, 0x4);
        u32 mval_4 = 0x0u;
        if (!(!((static_cast<f64>(fval_3) == static_cast<f64>(0.0f))))) {
            mval_4 = 0x1u;
        }
        mval_2 = mval_4;
    }
    u32 val_5 = (mval_2 & 0xffu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x02cc7ce4, &action_helper_02cc7ce4);

ksys::act::ai::ActionBase* action_helper_02cc7d14(void* param_p0) {
    f32 fval_1 = detail::readField<f32>(param_p0, 0x8);
    f32 fval_2 = detail::readField<f32>(param_p0, 0x0);
    f32 fval_3 = static_cast<f32>(static_cast<f64>(fval_1) * static_cast<f64>(fval_1));
    f32 fval_4 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2), static_cast<f64>(fval_3)));
    if (!(!((static_cast<f64>(fval_4) > static_cast<f64>(0.0f))))) {
    }
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02cc7d14, &action_helper_02cc7d14);

ksys::act::ai::ActionBase* action_helper_02cc7da4(void* param_p0, u32 param_u1) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x0);
    u32 val_2 = (static_cast<u32>(flag_1) & param_u1);
    u32 val_3 = (val_2 + 0xffffffffu);
    u32 val_4 =
        (~(val_3) + val_2 + static_cast<u32>(((static_cast<u64>(val_2) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x02cc7da4, &action_helper_02cc7da4);

ksys::act::ai::ActionBase* action_helper_02cc7db8(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02cc7db8, &action_helper_02cc7db8);

ksys::act::ai::ActionBase* action_helper_02cc809c(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x25cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02cc809c, &action_helper_02cc809c);

ksys::act::ai::ActionBase* action_helper_02cc86c0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cc86c0, &action_helper_02cc86c0);

ksys::act::ai::ActionBase* action_helper_02cc878c(void* param_p0, void* param_p1) {
    (void)param_p1;
    u32 gval_1 = detail::readGlobal<u32>(0x10487000u);
    u32 val_2 = (0x10480000u + 0x7000u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x101d0000u + 0x6738u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10487e94u, val_3);
    }
    u32 mval_4 = 0x0u;
    if (!((static_cast<s32>(detail::guestAddrOf(param_p0)) == 0))) {
        u32 val_5 = detail::readField<u32>(param_p0, 0x1c);
        (void)detail::readField<u32>(detail::globalPtr(val_5), 0xc);
        u32 res_7 = detail::vcallAt<u32>(param_p0, 0x1c, 0xc, 0x10487e94u);
        u32 mval_8 = 0x0u;
        if (!((static_cast<s32>(res_7) == 0))) {
            mval_8 = 0x1u;
        }
        mval_4 = mval_8;
    }
    u32 val_9 = (mval_4 & 0xffu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_9);
}
BOTW_EXPORT(0x02cc878c, &action_helper_02cc878c);

ksys::act::ai::ActionBase* action_helper_02cc89e4(u32 param_u0, u32 param_u1) {
    if (!((param_u1 < 0x5u))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    u32 val_1 = (param_u1 << 2u);
    u32 val_2 = (param_u0 + val_1);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_2);
}
BOTW_EXPORT(0x02cc89e4, &action_helper_02cc89e4);

ksys::act::ai::ActionBase* action_helper_02cc9ac8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051cfe4u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffcfe4u);
    detail::writeGuest<f32>(0x1051cfd8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051cfe0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051cfd4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051cfdcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d004u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffd004u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051cfe1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051cff4u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffcff4u);
    detail::writeGuest<f32>(0x1051d020u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d030u, 1.0f);
    detail::writeGuest<f32>(0x1051d058u, 0.0f);
    detail::writeGuest<f32>(0x1051d054u, 1.0f);
    detail::writeGuest<f32>(0x1051d040u, 0.5f);
    detail::writeGuest<u32>(0x1051cfd0u, 0x0u);
    detail::writeGuest<f32>(0x1051d05cu, 0.0f);
    detail::writeGuest<f32>(0x1051d060u, 0.5f);
    detail::writeGuest<f32>(0x1051d084u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffd084u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d034u, 1.0f);
    detail::writeGuest<f32>(0x1051d02cu, 1.0f);
    detail::writeGuest<f32>(0x1051d094u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffd094u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d068u, 1.0f);
    detail::writeGuest<f32>(0x1051d06cu, 0.0f);
    detail::writeGuest<f32>(0x1051d038u, 1.0f);
    detail::writeGuest<f32>(0x1051d03cu, 1.0f);
    detail::writeGuest<f32>(0x1051d024u, 1.0f);
    detail::writeGuest<f32>(0x1051d028u, 1.0f);
    detail::writeGuest<f32>(0x1051d01cu, 0.5f);
    detail::writeGuest<f32>(0x1051d070u, 1.0f);
    detail::writeGuest<f32>(0x1051d018u, 0.5f);
    detail::writeGuest<f32>(0x1051d050u, 1.0f);
    detail::writeGuest<f32>(0x1051d044u, 1.0f);
    detail::writeGuest<f32>(0x1051d04cu, 0.0f);
    detail::writeGuest<f32>(0x1051d064u, 0.0f);
    detail::writeGuest<f32>(0x1051d048u, 0.0f);
    detail::writeGuest<f32>(0x1051d074u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffd074u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051d0a4u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffd0a4u);
    detail::writeGuest<f32>(0x1051d014u, 0.5f);
    detail::writeGuest<f32>(0x1051d0f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d0fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d104u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffd104u);
    detail::writeGuest<f32>(0x1051d0e0u, 0.5f);
    detail::writeGuest<f32>(0x1051d11cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d0d4u, 1.0f);
    detail::writeGuest<f32>(0x1051d0d8u, 0.0f);
    detail::writeGuest<f32>(0x1051d0dcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051d118u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d114u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051d0f8u, 1.0f);
    detail::writeGuest<f32>(0x1051d0f4u, 0.0f);
    detail::writeGuest<f32>(0x1051d100u, 0.5f);
    detail::writeGuest<f32>(0x1051d0c0u, 0.5f);
    detail::writeGuest<f32>(0x1051d0b4u, 1.0f);
    detail::writeGuest<f32>(0x1051d0b8u, 1.0f);
    detail::writeGuest<f32>(0x1051d0bcu, 0.0f);
    detail::writeGuest<f32>(0x1051d0ecu, 1.0f);
    detail::writeGuest<f32>(0x1051d0e8u, 1.0f);
    detail::writeGuest<f32>(0x1051d0e4u, 0.0f);
    detail::writeGuest<f32>(0x1051d0d0u, 1.0f);
    detail::writeGuest<f32>(0x1051d0c4u, 1.0f);
    detail::writeGuest<f32>(0x1051d0ccu, 1.0f);
    detail::writeGuest<f32>(0x1051d0c8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cc9ac8, &action_helper_02cc9ac8);

ksys::act::ai::ActionBase* action_helper_02ccac38(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051d134u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffd134u);
    detail::writeGuest<f32>(0x1051d128u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051d130u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051d124u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051d12cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d154u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffd154u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051d131u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051d144u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffd144u);
    detail::writeGuest<f32>(0x1051d170u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d180u, 1.0f);
    detail::writeGuest<f32>(0x1051d1a8u, 0.0f);
    detail::writeGuest<f32>(0x1051d1a4u, 1.0f);
    detail::writeGuest<f32>(0x1051d190u, 0.5f);
    detail::writeGuest<u32>(0x1051d120u, 0x0u);
    detail::writeGuest<f32>(0x1051d1acu, 0.0f);
    detail::writeGuest<f32>(0x1051d1b0u, 0.5f);
    detail::writeGuest<f32>(0x1051d1d4u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffd1d4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d184u, 1.0f);
    detail::writeGuest<f32>(0x1051d17cu, 1.0f);
    detail::writeGuest<f32>(0x1051d1e4u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffd1e4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d1b8u, 1.0f);
    detail::writeGuest<f32>(0x1051d1bcu, 0.0f);
    detail::writeGuest<f32>(0x1051d188u, 1.0f);
    detail::writeGuest<f32>(0x1051d18cu, 1.0f);
    detail::writeGuest<f32>(0x1051d174u, 1.0f);
    detail::writeGuest<f32>(0x1051d178u, 1.0f);
    detail::writeGuest<f32>(0x1051d16cu, 0.5f);
    detail::writeGuest<f32>(0x1051d1c0u, 1.0f);
    detail::writeGuest<f32>(0x1051d168u, 0.5f);
    detail::writeGuest<f32>(0x1051d1a0u, 1.0f);
    detail::writeGuest<f32>(0x1051d194u, 1.0f);
    detail::writeGuest<f32>(0x1051d19cu, 0.0f);
    detail::writeGuest<f32>(0x1051d1b4u, 0.0f);
    detail::writeGuest<f32>(0x1051d198u, 0.0f);
    detail::writeGuest<f32>(0x1051d1c4u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffd1c4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051d1f4u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffd1f4u);
    detail::writeGuest<f32>(0x1051d164u, 0.5f);
    detail::writeGuest<f32>(0x1051d240u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d24cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d254u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffd254u);
    detail::writeGuest<f32>(0x1051d230u, 0.5f);
    detail::writeGuest<f32>(0x1051d26cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d224u, 1.0f);
    detail::writeGuest<f32>(0x1051d228u, 0.0f);
    detail::writeGuest<f32>(0x1051d22cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051d268u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d264u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051d248u, 1.0f);
    detail::writeGuest<f32>(0x1051d244u, 0.0f);
    detail::writeGuest<f32>(0x1051d250u, 0.5f);
    detail::writeGuest<f32>(0x1051d210u, 0.5f);
    detail::writeGuest<f32>(0x1051d204u, 1.0f);
    detail::writeGuest<f32>(0x1051d208u, 1.0f);
    detail::writeGuest<f32>(0x1051d20cu, 0.0f);
    detail::writeGuest<f32>(0x1051d23cu, 1.0f);
    detail::writeGuest<f32>(0x1051d238u, 1.0f);
    detail::writeGuest<f32>(0x1051d234u, 0.0f);
    detail::writeGuest<f32>(0x1051d220u, 1.0f);
    detail::writeGuest<f32>(0x1051d214u, 1.0f);
    detail::writeGuest<f32>(0x1051d21cu, 1.0f);
    detail::writeGuest<f32>(0x1051d218u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ccac38, &action_helper_02ccac38);

ksys::act::ai::ActionBase* action_helper_02ccb510(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051d284u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffd284u);
    detail::writeGuest<f32>(0x1051d278u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051d280u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051d274u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051d27cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d2a4u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffd2a4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051d281u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051d294u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffd294u);
    detail::writeGuest<f32>(0x1051d2c0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d2d0u, 1.0f);
    detail::writeGuest<f32>(0x1051d2f8u, 0.0f);
    detail::writeGuest<f32>(0x1051d2f4u, 1.0f);
    detail::writeGuest<f32>(0x1051d2e0u, 0.5f);
    detail::writeGuest<u32>(0x1051d270u, 0x0u);
    detail::writeGuest<f32>(0x1051d2fcu, 0.0f);
    detail::writeGuest<f32>(0x1051d300u, 0.5f);
    detail::writeGuest<f32>(0x1051d324u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffd324u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d2d4u, 1.0f);
    detail::writeGuest<f32>(0x1051d2ccu, 1.0f);
    detail::writeGuest<f32>(0x1051d334u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffd334u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d308u, 1.0f);
    detail::writeGuest<f32>(0x1051d30cu, 0.0f);
    detail::writeGuest<f32>(0x1051d2d8u, 1.0f);
    detail::writeGuest<f32>(0x1051d2dcu, 1.0f);
    detail::writeGuest<f32>(0x1051d2c4u, 1.0f);
    detail::writeGuest<f32>(0x1051d2c8u, 1.0f);
    detail::writeGuest<f32>(0x1051d2bcu, 0.5f);
    detail::writeGuest<f32>(0x1051d310u, 1.0f);
    detail::writeGuest<f32>(0x1051d2b8u, 0.5f);
    detail::writeGuest<f32>(0x1051d2f0u, 1.0f);
    detail::writeGuest<f32>(0x1051d2e4u, 1.0f);
    detail::writeGuest<f32>(0x1051d2ecu, 0.0f);
    detail::writeGuest<f32>(0x1051d304u, 0.0f);
    detail::writeGuest<f32>(0x1051d2e8u, 0.0f);
    detail::writeGuest<f32>(0x1051d314u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffd314u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051d344u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffd344u);
    detail::writeGuest<f32>(0x1051d2b4u, 0.5f);
    detail::writeGuest<f32>(0x1051d390u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d39cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d3a4u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffd3a4u);
    detail::writeGuest<f32>(0x1051d380u, 0.5f);
    detail::writeGuest<f32>(0x1051d3bcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d374u, 1.0f);
    detail::writeGuest<f32>(0x1051d378u, 0.0f);
    detail::writeGuest<f32>(0x1051d37cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051d3b8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d3b4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051d398u, 1.0f);
    detail::writeGuest<f32>(0x1051d394u, 0.0f);
    detail::writeGuest<f32>(0x1051d3a0u, 0.5f);
    detail::writeGuest<f32>(0x1051d360u, 0.5f);
    detail::writeGuest<f32>(0x1051d354u, 1.0f);
    detail::writeGuest<f32>(0x1051d358u, 1.0f);
    detail::writeGuest<f32>(0x1051d35cu, 0.0f);
    detail::writeGuest<f32>(0x1051d38cu, 1.0f);
    detail::writeGuest<f32>(0x1051d388u, 1.0f);
    detail::writeGuest<f32>(0x1051d384u, 0.0f);
    detail::writeGuest<f32>(0x1051d370u, 1.0f);
    detail::writeGuest<f32>(0x1051d364u, 1.0f);
    detail::writeGuest<f32>(0x1051d36cu, 1.0f);
    detail::writeGuest<f32>(0x1051d368u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ccb510, &action_helper_02ccb510);

ksys::act::ai::ActionBase* action_helper_02ccf894(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051d3e4u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffd3e4u);
    detail::writeGuest<f32>(0x1051d3d8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051d3e0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051d3d4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051d3dcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d404u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffd404u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051d3e1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051d3f4u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffd3f4u);
    detail::writeGuest<f32>(0x1051d420u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d430u, 1.0f);
    detail::writeGuest<f32>(0x1051d458u, 0.0f);
    detail::writeGuest<f32>(0x1051d454u, 1.0f);
    detail::writeGuest<f32>(0x1051d440u, 0.5f);
    detail::writeGuest<u32>(0x1051d3d0u, 0x0u);
    detail::writeGuest<f32>(0x1051d45cu, 0.0f);
    detail::writeGuest<f32>(0x1051d460u, 0.5f);
    detail::writeGuest<f32>(0x1051d484u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffd484u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d434u, 1.0f);
    detail::writeGuest<f32>(0x1051d42cu, 1.0f);
    detail::writeGuest<f32>(0x1051d494u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffd494u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d468u, 1.0f);
    detail::writeGuest<f32>(0x1051d46cu, 0.0f);
    detail::writeGuest<f32>(0x1051d438u, 1.0f);
    detail::writeGuest<f32>(0x1051d43cu, 1.0f);
    detail::writeGuest<f32>(0x1051d424u, 1.0f);
    detail::writeGuest<f32>(0x1051d428u, 1.0f);
    detail::writeGuest<f32>(0x1051d41cu, 0.5f);
    detail::writeGuest<f32>(0x1051d470u, 1.0f);
    detail::writeGuest<f32>(0x1051d418u, 0.5f);
    detail::writeGuest<f32>(0x1051d450u, 1.0f);
    detail::writeGuest<f32>(0x1051d444u, 1.0f);
    detail::writeGuest<f32>(0x1051d44cu, 0.0f);
    detail::writeGuest<f32>(0x1051d464u, 0.0f);
    detail::writeGuest<f32>(0x1051d448u, 0.0f);
    detail::writeGuest<f32>(0x1051d474u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffd474u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051d4a4u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffd4a4u);
    detail::writeGuest<f32>(0x1051d414u, 0.5f);
    detail::writeGuest<f32>(0x1051d4f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d4fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d504u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffd504u);
    detail::writeGuest<f32>(0x1051d4e0u, 0.5f);
    detail::writeGuest<f32>(0x1051d51cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d4d4u, 1.0f);
    detail::writeGuest<f32>(0x1051d4d8u, 0.0f);
    detail::writeGuest<f32>(0x1051d4dcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051d518u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d514u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051d4f8u, 1.0f);
    detail::writeGuest<f32>(0x1051d4f4u, 0.0f);
    detail::writeGuest<f32>(0x1051d500u, 0.5f);
    detail::writeGuest<f32>(0x1051d4c0u, 0.5f);
    detail::writeGuest<f32>(0x1051d4b4u, 1.0f);
    detail::writeGuest<f32>(0x1051d4b8u, 1.0f);
    detail::writeGuest<f32>(0x1051d4bcu, 0.0f);
    detail::writeGuest<f32>(0x1051d4ecu, 1.0f);
    detail::writeGuest<f32>(0x1051d4e8u, 1.0f);
    detail::writeGuest<f32>(0x1051d4e4u, 0.0f);
    detail::writeGuest<f32>(0x1051d4d0u, 1.0f);
    detail::writeGuest<f32>(0x1051d4c4u, 1.0f);
    detail::writeGuest<f32>(0x1051d4ccu, 1.0f);
    detail::writeGuest<f32>(0x1051d4c8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ccf894, &action_helper_02ccf894);

ksys::act::ai::ActionBase* action_helper_02ccfb58(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02ccfb58, &action_helper_02ccfb58);

ksys::act::ai::ActionBase* action_helper_02ccfe30(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051d534u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffd534u);
    detail::writeGuest<f32>(0x1051d528u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051d530u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051d524u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051d52cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d554u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffd554u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051d531u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051d544u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffd544u);
    detail::writeGuest<f32>(0x1051d570u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d580u, 1.0f);
    detail::writeGuest<f32>(0x1051d5a8u, 0.0f);
    detail::writeGuest<f32>(0x1051d5a4u, 1.0f);
    detail::writeGuest<f32>(0x1051d590u, 0.5f);
    detail::writeGuest<u32>(0x1051d520u, 0x0u);
    detail::writeGuest<f32>(0x1051d5acu, 0.0f);
    detail::writeGuest<f32>(0x1051d5b0u, 0.5f);
    detail::writeGuest<f32>(0x1051d5d4u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffd5d4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d584u, 1.0f);
    detail::writeGuest<f32>(0x1051d57cu, 1.0f);
    detail::writeGuest<f32>(0x1051d5e4u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffd5e4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d5b8u, 1.0f);
    detail::writeGuest<f32>(0x1051d5bcu, 0.0f);
    detail::writeGuest<f32>(0x1051d588u, 1.0f);
    detail::writeGuest<f32>(0x1051d58cu, 1.0f);
    detail::writeGuest<f32>(0x1051d574u, 1.0f);
    detail::writeGuest<f32>(0x1051d578u, 1.0f);
    detail::writeGuest<f32>(0x1051d56cu, 0.5f);
    detail::writeGuest<f32>(0x1051d5c0u, 1.0f);
    detail::writeGuest<f32>(0x1051d568u, 0.5f);
    detail::writeGuest<f32>(0x1051d5a0u, 1.0f);
    detail::writeGuest<f32>(0x1051d594u, 1.0f);
    detail::writeGuest<f32>(0x1051d59cu, 0.0f);
    detail::writeGuest<f32>(0x1051d5b4u, 0.0f);
    detail::writeGuest<f32>(0x1051d598u, 0.0f);
    detail::writeGuest<f32>(0x1051d5c4u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffd5c4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051d5f4u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffd5f4u);
    detail::writeGuest<f32>(0x1051d564u, 0.5f);
    detail::writeGuest<f32>(0x1051d640u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d64cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d654u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffd654u);
    detail::writeGuest<f32>(0x1051d630u, 0.5f);
    detail::writeGuest<f32>(0x1051d66cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d624u, 1.0f);
    detail::writeGuest<f32>(0x1051d628u, 0.0f);
    detail::writeGuest<f32>(0x1051d62cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051d668u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d664u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051d648u, 1.0f);
    detail::writeGuest<f32>(0x1051d644u, 0.0f);
    detail::writeGuest<f32>(0x1051d650u, 0.5f);
    detail::writeGuest<f32>(0x1051d610u, 0.5f);
    detail::writeGuest<f32>(0x1051d604u, 1.0f);
    detail::writeGuest<f32>(0x1051d608u, 1.0f);
    detail::writeGuest<f32>(0x1051d60cu, 0.0f);
    detail::writeGuest<f32>(0x1051d63cu, 1.0f);
    detail::writeGuest<f32>(0x1051d638u, 1.0f);
    detail::writeGuest<f32>(0x1051d634u, 0.0f);
    detail::writeGuest<f32>(0x1051d620u, 1.0f);
    detail::writeGuest<f32>(0x1051d614u, 1.0f);
    detail::writeGuest<f32>(0x1051d61cu, 1.0f);
    detail::writeGuest<f32>(0x1051d618u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ccfe30, &action_helper_02ccfe30);

ksys::act::ai::ActionBase* action_helper_02cd17a0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051d684u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffd684u);
    detail::writeGuest<f32>(0x1051d678u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051d680u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051d674u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051d67cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d6a4u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffd6a4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051d681u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051d694u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffd694u);
    detail::writeGuest<f32>(0x1051d6c0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d6d0u, 1.0f);
    detail::writeGuest<f32>(0x1051d6f8u, 0.0f);
    detail::writeGuest<f32>(0x1051d6f4u, 1.0f);
    detail::writeGuest<f32>(0x1051d6e0u, 0.5f);
    detail::writeGuest<u32>(0x1051d670u, 0x0u);
    detail::writeGuest<f32>(0x1051d6fcu, 0.0f);
    detail::writeGuest<f32>(0x1051d700u, 0.5f);
    detail::writeGuest<f32>(0x1051d724u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffd724u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d6d4u, 1.0f);
    detail::writeGuest<f32>(0x1051d6ccu, 1.0f);
    detail::writeGuest<f32>(0x1051d734u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffd734u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d708u, 1.0f);
    detail::writeGuest<f32>(0x1051d70cu, 0.0f);
    detail::writeGuest<f32>(0x1051d6d8u, 1.0f);
    detail::writeGuest<f32>(0x1051d6dcu, 1.0f);
    detail::writeGuest<f32>(0x1051d6c4u, 1.0f);
    detail::writeGuest<f32>(0x1051d6c8u, 1.0f);
    detail::writeGuest<f32>(0x1051d6bcu, 0.5f);
    detail::writeGuest<f32>(0x1051d710u, 1.0f);
    detail::writeGuest<f32>(0x1051d6b8u, 0.5f);
    detail::writeGuest<f32>(0x1051d6f0u, 1.0f);
    detail::writeGuest<f32>(0x1051d6e4u, 1.0f);
    detail::writeGuest<f32>(0x1051d6ecu, 0.0f);
    detail::writeGuest<f32>(0x1051d704u, 0.0f);
    detail::writeGuest<f32>(0x1051d6e8u, 0.0f);
    detail::writeGuest<f32>(0x1051d714u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffd714u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051d744u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffd744u);
    detail::writeGuest<f32>(0x1051d6b4u, 0.5f);
    detail::writeGuest<f32>(0x1051d790u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d79cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d7a4u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffd7a4u);
    detail::writeGuest<f32>(0x1051d780u, 0.5f);
    detail::writeGuest<f32>(0x1051d7bcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d774u, 1.0f);
    detail::writeGuest<f32>(0x1051d778u, 0.0f);
    detail::writeGuest<f32>(0x1051d77cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051d7b8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d7b4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051d798u, 1.0f);
    detail::writeGuest<f32>(0x1051d794u, 0.0f);
    detail::writeGuest<f32>(0x1051d7a0u, 0.5f);
    detail::writeGuest<f32>(0x1051d760u, 0.5f);
    detail::writeGuest<f32>(0x1051d754u, 1.0f);
    detail::writeGuest<f32>(0x1051d758u, 1.0f);
    detail::writeGuest<f32>(0x1051d75cu, 0.0f);
    detail::writeGuest<f32>(0x1051d78cu, 1.0f);
    detail::writeGuest<f32>(0x1051d788u, 1.0f);
    detail::writeGuest<f32>(0x1051d784u, 0.0f);
    detail::writeGuest<f32>(0x1051d770u, 1.0f);
    detail::writeGuest<f32>(0x1051d764u, 1.0f);
    detail::writeGuest<f32>(0x1051d76cu, 1.0f);
    detail::writeGuest<f32>(0x1051d768u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd17a0, &action_helper_02cd17a0);

ksys::act::ai::ActionBase* action_helper_02cd22c4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051d7d4u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffd7d4u);
    detail::writeGuest<f32>(0x1051d7c8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051d7d0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051d7c4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051d7ccu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d7f4u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffd7f4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051d7d1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051d7e4u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffd7e4u);
    detail::writeGuest<f32>(0x1051d810u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d820u, 1.0f);
    detail::writeGuest<f32>(0x1051d848u, 0.0f);
    detail::writeGuest<f32>(0x1051d844u, 1.0f);
    detail::writeGuest<f32>(0x1051d830u, 0.5f);
    detail::writeGuest<u32>(0x1051d7c0u, 0x0u);
    detail::writeGuest<f32>(0x1051d84cu, 0.0f);
    detail::writeGuest<f32>(0x1051d850u, 0.5f);
    detail::writeGuest<f32>(0x1051d874u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffd874u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d824u, 1.0f);
    detail::writeGuest<f32>(0x1051d81cu, 1.0f);
    detail::writeGuest<f32>(0x1051d884u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffd884u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d858u, 1.0f);
    detail::writeGuest<f32>(0x1051d85cu, 0.0f);
    detail::writeGuest<f32>(0x1051d828u, 1.0f);
    detail::writeGuest<f32>(0x1051d82cu, 1.0f);
    detail::writeGuest<f32>(0x1051d814u, 1.0f);
    detail::writeGuest<f32>(0x1051d818u, 1.0f);
    detail::writeGuest<f32>(0x1051d80cu, 0.5f);
    detail::writeGuest<f32>(0x1051d860u, 1.0f);
    detail::writeGuest<f32>(0x1051d808u, 0.5f);
    detail::writeGuest<f32>(0x1051d840u, 1.0f);
    detail::writeGuest<f32>(0x1051d834u, 1.0f);
    detail::writeGuest<f32>(0x1051d83cu, 0.0f);
    detail::writeGuest<f32>(0x1051d854u, 0.0f);
    detail::writeGuest<f32>(0x1051d838u, 0.0f);
    detail::writeGuest<f32>(0x1051d864u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffd864u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051d894u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffd894u);
    detail::writeGuest<f32>(0x1051d804u, 0.5f);
    detail::writeGuest<f32>(0x1051d8e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d8ecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d8f4u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffd8f4u);
    detail::writeGuest<f32>(0x1051d8d0u, 0.5f);
    detail::writeGuest<f32>(0x1051d90cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d8c4u, 1.0f);
    detail::writeGuest<f32>(0x1051d8c8u, 0.0f);
    detail::writeGuest<f32>(0x1051d8ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051d908u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051d904u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051d8e8u, 1.0f);
    detail::writeGuest<f32>(0x1051d8e4u, 0.0f);
    detail::writeGuest<f32>(0x1051d8f0u, 0.5f);
    detail::writeGuest<f32>(0x1051d8b0u, 0.5f);
    detail::writeGuest<f32>(0x1051d8a4u, 1.0f);
    detail::writeGuest<f32>(0x1051d8a8u, 1.0f);
    detail::writeGuest<f32>(0x1051d8acu, 0.0f);
    detail::writeGuest<f32>(0x1051d8dcu, 1.0f);
    detail::writeGuest<f32>(0x1051d8d8u, 1.0f);
    detail::writeGuest<f32>(0x1051d8d4u, 0.0f);
    detail::writeGuest<f32>(0x1051d8c0u, 1.0f);
    detail::writeGuest<f32>(0x1051d8b4u, 1.0f);
    detail::writeGuest<f32>(0x1051d8bcu, 1.0f);
    detail::writeGuest<f32>(0x1051d8b8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd22c4, &action_helper_02cd22c4);

ksys::act::ai::ActionBase* action_helper_02cd2884(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051d924u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffd924u);
    detail::writeGuest<f32>(0x1051d918u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051d920u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051d914u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051d91cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d944u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffd944u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051d921u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051d934u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffd934u);
    detail::writeGuest<f32>(0x1051d960u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051d970u, 1.0f);
    detail::writeGuest<f32>(0x1051d998u, 0.0f);
    detail::writeGuest<f32>(0x1051d994u, 1.0f);
    detail::writeGuest<f32>(0x1051d980u, 0.5f);
    detail::writeGuest<u32>(0x1051d910u, 0x0u);
    detail::writeGuest<f32>(0x1051d99cu, 0.0f);
    detail::writeGuest<f32>(0x1051d9a0u, 0.5f);
    detail::writeGuest<f32>(0x1051d9c4u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffd9c4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d974u, 1.0f);
    detail::writeGuest<f32>(0x1051d96cu, 1.0f);
    detail::writeGuest<f32>(0x1051d9d4u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffd9d4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051d9a8u, 1.0f);
    detail::writeGuest<f32>(0x1051d9acu, 0.0f);
    detail::writeGuest<f32>(0x1051d978u, 1.0f);
    detail::writeGuest<f32>(0x1051d97cu, 1.0f);
    detail::writeGuest<f32>(0x1051d964u, 1.0f);
    detail::writeGuest<f32>(0x1051d968u, 1.0f);
    detail::writeGuest<f32>(0x1051d95cu, 0.5f);
    detail::writeGuest<f32>(0x1051d9b0u, 1.0f);
    detail::writeGuest<f32>(0x1051d958u, 0.5f);
    detail::writeGuest<f32>(0x1051d990u, 1.0f);
    detail::writeGuest<f32>(0x1051d984u, 1.0f);
    detail::writeGuest<f32>(0x1051d98cu, 0.0f);
    detail::writeGuest<f32>(0x1051d9a4u, 0.0f);
    detail::writeGuest<f32>(0x1051d988u, 0.0f);
    detail::writeGuest<f32>(0x1051d9b4u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffd9b4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051d9e4u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffd9e4u);
    detail::writeGuest<f32>(0x1051d954u, 0.5f);
    detail::writeGuest<f32>(0x1051da30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051da3cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051da44u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffda44u);
    detail::writeGuest<f32>(0x1051da20u, 0.5f);
    detail::writeGuest<f32>(0x1051da5cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051da14u, 1.0f);
    detail::writeGuest<f32>(0x1051da18u, 0.0f);
    detail::writeGuest<f32>(0x1051da1cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051da58u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051da54u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051da38u, 1.0f);
    detail::writeGuest<f32>(0x1051da34u, 0.0f);
    detail::writeGuest<f32>(0x1051da40u, 0.5f);
    detail::writeGuest<f32>(0x1051da00u, 0.5f);
    detail::writeGuest<f32>(0x1051d9f4u, 1.0f);
    detail::writeGuest<f32>(0x1051d9f8u, 1.0f);
    detail::writeGuest<f32>(0x1051d9fcu, 0.0f);
    detail::writeGuest<f32>(0x1051da2cu, 1.0f);
    detail::writeGuest<f32>(0x1051da28u, 1.0f);
    detail::writeGuest<f32>(0x1051da24u, 0.0f);
    detail::writeGuest<f32>(0x1051da10u, 1.0f);
    detail::writeGuest<f32>(0x1051da04u, 1.0f);
    detail::writeGuest<f32>(0x1051da0cu, 1.0f);
    detail::writeGuest<f32>(0x1051da08u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd2884, &action_helper_02cd2884);

ksys::act::ai::ActionBase* action_helper_02cd32d4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051da74u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffda74u);
    detail::writeGuest<f32>(0x1051da68u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051da70u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051da64u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051da6cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051da94u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffda94u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051da71u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051da84u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffda84u);
    detail::writeGuest<f32>(0x1051dab0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051dac0u, 1.0f);
    detail::writeGuest<f32>(0x1051dae8u, 0.0f);
    detail::writeGuest<f32>(0x1051dae4u, 1.0f);
    detail::writeGuest<f32>(0x1051dad0u, 0.5f);
    detail::writeGuest<u32>(0x1051da60u, 0x0u);
    detail::writeGuest<f32>(0x1051daecu, 0.0f);
    detail::writeGuest<f32>(0x1051daf0u, 0.5f);
    detail::writeGuest<f32>(0x1051db14u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffdb14u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051dac4u, 1.0f);
    detail::writeGuest<f32>(0x1051dabcu, 1.0f);
    detail::writeGuest<f32>(0x1051db24u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffdb24u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051daf8u, 1.0f);
    detail::writeGuest<f32>(0x1051dafcu, 0.0f);
    detail::writeGuest<f32>(0x1051dac8u, 1.0f);
    detail::writeGuest<f32>(0x1051daccu, 1.0f);
    detail::writeGuest<f32>(0x1051dab4u, 1.0f);
    detail::writeGuest<f32>(0x1051dab8u, 1.0f);
    detail::writeGuest<f32>(0x1051daacu, 0.5f);
    detail::writeGuest<f32>(0x1051db00u, 1.0f);
    detail::writeGuest<f32>(0x1051daa8u, 0.5f);
    detail::writeGuest<f32>(0x1051dae0u, 1.0f);
    detail::writeGuest<f32>(0x1051dad4u, 1.0f);
    detail::writeGuest<f32>(0x1051dadcu, 0.0f);
    detail::writeGuest<f32>(0x1051daf4u, 0.0f);
    detail::writeGuest<f32>(0x1051dad8u, 0.0f);
    detail::writeGuest<f32>(0x1051db04u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffdb04u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051db34u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffdb34u);
    detail::writeGuest<f32>(0x1051daa4u, 0.5f);
    detail::writeGuest<f32>(0x1051db80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051db8cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051db94u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffdb94u);
    detail::writeGuest<f32>(0x1051db70u, 0.5f);
    detail::writeGuest<f32>(0x1051dbacu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051db64u, 1.0f);
    detail::writeGuest<f32>(0x1051db68u, 0.0f);
    detail::writeGuest<f32>(0x1051db6cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051dba8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051dba4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051db88u, 1.0f);
    detail::writeGuest<f32>(0x1051db84u, 0.0f);
    detail::writeGuest<f32>(0x1051db90u, 0.5f);
    detail::writeGuest<f32>(0x1051db50u, 0.5f);
    detail::writeGuest<f32>(0x1051db44u, 1.0f);
    detail::writeGuest<f32>(0x1051db48u, 1.0f);
    detail::writeGuest<f32>(0x1051db4cu, 0.0f);
    detail::writeGuest<f32>(0x1051db7cu, 1.0f);
    detail::writeGuest<f32>(0x1051db78u, 1.0f);
    detail::writeGuest<f32>(0x1051db74u, 0.0f);
    detail::writeGuest<f32>(0x1051db60u, 1.0f);
    detail::writeGuest<f32>(0x1051db54u, 1.0f);
    detail::writeGuest<f32>(0x1051db5cu, 1.0f);
    detail::writeGuest<f32>(0x1051db58u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd32d4, &action_helper_02cd32d4);

ksys::act::ai::ActionBase* action_helper_02cd39a0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051dbc4u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffdbc4u);
    detail::writeGuest<f32>(0x1051dbb8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051dbc0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051dbb4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051dbbcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051dbe4u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffdbe4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051dbc1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051dbd4u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffdbd4u);
    detail::writeGuest<f32>(0x1051dc00u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051dc10u, 1.0f);
    detail::writeGuest<f32>(0x1051dc38u, 0.0f);
    detail::writeGuest<f32>(0x1051dc34u, 1.0f);
    detail::writeGuest<f32>(0x1051dc20u, 0.5f);
    detail::writeGuest<u32>(0x1051dbb0u, 0x0u);
    detail::writeGuest<f32>(0x1051dc3cu, 0.0f);
    detail::writeGuest<f32>(0x1051dc40u, 0.5f);
    detail::writeGuest<f32>(0x1051dc64u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffdc64u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051dc14u, 1.0f);
    detail::writeGuest<f32>(0x1051dc0cu, 1.0f);
    detail::writeGuest<f32>(0x1051dc74u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffdc74u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051dc48u, 1.0f);
    detail::writeGuest<f32>(0x1051dc4cu, 0.0f);
    detail::writeGuest<f32>(0x1051dc18u, 1.0f);
    detail::writeGuest<f32>(0x1051dc1cu, 1.0f);
    detail::writeGuest<f32>(0x1051dc04u, 1.0f);
    detail::writeGuest<f32>(0x1051dc08u, 1.0f);
    detail::writeGuest<f32>(0x1051dbfcu, 0.5f);
    detail::writeGuest<f32>(0x1051dc50u, 1.0f);
    detail::writeGuest<f32>(0x1051dbf8u, 0.5f);
    detail::writeGuest<f32>(0x1051dc30u, 1.0f);
    detail::writeGuest<f32>(0x1051dc24u, 1.0f);
    detail::writeGuest<f32>(0x1051dc2cu, 0.0f);
    detail::writeGuest<f32>(0x1051dc44u, 0.0f);
    detail::writeGuest<f32>(0x1051dc28u, 0.0f);
    detail::writeGuest<f32>(0x1051dc54u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffdc54u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051dc84u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffdc84u);
    detail::writeGuest<f32>(0x1051dbf4u, 0.5f);
    detail::writeGuest<f32>(0x1051dcd0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051dcdcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051dce4u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffdce4u);
    detail::writeGuest<f32>(0x1051dcc0u, 0.5f);
    detail::writeGuest<f32>(0x1051dcfcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051dcb4u, 1.0f);
    detail::writeGuest<f32>(0x1051dcb8u, 0.0f);
    detail::writeGuest<f32>(0x1051dcbcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051dcf8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051dcf4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051dcd8u, 1.0f);
    detail::writeGuest<f32>(0x1051dcd4u, 0.0f);
    detail::writeGuest<f32>(0x1051dce0u, 0.5f);
    detail::writeGuest<f32>(0x1051dca0u, 0.5f);
    detail::writeGuest<f32>(0x1051dc94u, 1.0f);
    detail::writeGuest<f32>(0x1051dc98u, 1.0f);
    detail::writeGuest<f32>(0x1051dc9cu, 0.0f);
    detail::writeGuest<f32>(0x1051dcccu, 1.0f);
    detail::writeGuest<f32>(0x1051dcc8u, 1.0f);
    detail::writeGuest<f32>(0x1051dcc4u, 0.0f);
    detail::writeGuest<f32>(0x1051dcb0u, 1.0f);
    detail::writeGuest<f32>(0x1051dca4u, 1.0f);
    detail::writeGuest<f32>(0x1051dcacu, 1.0f);
    detail::writeGuest<f32>(0x1051dca8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd39a0, &action_helper_02cd39a0);

ksys::act::ai::ActionBase* action_helper_02cd4108(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051dd14u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffdd14u);
    detail::writeGuest<f32>(0x1051dd08u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051dd10u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051dd04u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051dd0cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051dd34u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffdd34u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051dd11u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051dd24u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffdd24u);
    detail::writeGuest<f32>(0x1051dd50u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051dd60u, 1.0f);
    detail::writeGuest<f32>(0x1051dd88u, 0.0f);
    detail::writeGuest<f32>(0x1051dd84u, 1.0f);
    detail::writeGuest<f32>(0x1051dd70u, 0.5f);
    detail::writeGuest<u32>(0x1051dd00u, 0x0u);
    detail::writeGuest<f32>(0x1051dd8cu, 0.0f);
    detail::writeGuest<f32>(0x1051dd90u, 0.5f);
    detail::writeGuest<f32>(0x1051ddb4u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffddb4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051dd64u, 1.0f);
    detail::writeGuest<f32>(0x1051dd5cu, 1.0f);
    detail::writeGuest<f32>(0x1051ddc4u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffddc4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051dd98u, 1.0f);
    detail::writeGuest<f32>(0x1051dd9cu, 0.0f);
    detail::writeGuest<f32>(0x1051dd68u, 1.0f);
    detail::writeGuest<f32>(0x1051dd6cu, 1.0f);
    detail::writeGuest<f32>(0x1051dd54u, 1.0f);
    detail::writeGuest<f32>(0x1051dd58u, 1.0f);
    detail::writeGuest<f32>(0x1051dd4cu, 0.5f);
    detail::writeGuest<f32>(0x1051dda0u, 1.0f);
    detail::writeGuest<f32>(0x1051dd48u, 0.5f);
    detail::writeGuest<f32>(0x1051dd80u, 1.0f);
    detail::writeGuest<f32>(0x1051dd74u, 1.0f);
    detail::writeGuest<f32>(0x1051dd7cu, 0.0f);
    detail::writeGuest<f32>(0x1051dd94u, 0.0f);
    detail::writeGuest<f32>(0x1051dd78u, 0.0f);
    detail::writeGuest<f32>(0x1051dda4u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffdda4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051ddd4u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffddd4u);
    detail::writeGuest<f32>(0x1051dd44u, 0.5f);
    detail::writeGuest<f32>(0x1051de20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051de2cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051de34u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffde34u);
    detail::writeGuest<f32>(0x1051de10u, 0.5f);
    detail::writeGuest<f32>(0x1051de4cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051de04u, 1.0f);
    detail::writeGuest<f32>(0x1051de08u, 0.0f);
    detail::writeGuest<f32>(0x1051de0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051de48u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051de44u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051de28u, 1.0f);
    detail::writeGuest<f32>(0x1051de24u, 0.0f);
    detail::writeGuest<f32>(0x1051de30u, 0.5f);
    detail::writeGuest<f32>(0x1051ddf0u, 0.5f);
    detail::writeGuest<f32>(0x1051dde4u, 1.0f);
    detail::writeGuest<f32>(0x1051dde8u, 1.0f);
    detail::writeGuest<f32>(0x1051ddecu, 0.0f);
    detail::writeGuest<f32>(0x1051de1cu, 1.0f);
    detail::writeGuest<f32>(0x1051de18u, 1.0f);
    detail::writeGuest<f32>(0x1051de14u, 0.0f);
    detail::writeGuest<f32>(0x1051de00u, 1.0f);
    detail::writeGuest<f32>(0x1051ddf4u, 1.0f);
    detail::writeGuest<f32>(0x1051ddfcu, 1.0f);
    detail::writeGuest<f32>(0x1051ddf8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd4108, &action_helper_02cd4108);

ksys::act::ai::ActionBase* action_helper_02cd4658(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051de64u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffde64u);
    detail::writeGuest<f32>(0x1051de58u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051de60u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051de54u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051de5cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051de84u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffde84u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051de61u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051de74u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffde74u);
    detail::writeGuest<f32>(0x1051dea0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051deb0u, 1.0f);
    detail::writeGuest<f32>(0x1051ded8u, 0.0f);
    detail::writeGuest<f32>(0x1051ded4u, 1.0f);
    detail::writeGuest<f32>(0x1051dec0u, 0.5f);
    detail::writeGuest<u32>(0x1051de50u, 0x0u);
    detail::writeGuest<f32>(0x1051dedcu, 0.0f);
    detail::writeGuest<f32>(0x1051dee0u, 0.5f);
    detail::writeGuest<f32>(0x1051df04u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffdf04u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051deb4u, 1.0f);
    detail::writeGuest<f32>(0x1051deacu, 1.0f);
    detail::writeGuest<f32>(0x1051df14u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffdf14u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051dee8u, 1.0f);
    detail::writeGuest<f32>(0x1051deecu, 0.0f);
    detail::writeGuest<f32>(0x1051deb8u, 1.0f);
    detail::writeGuest<f32>(0x1051debcu, 1.0f);
    detail::writeGuest<f32>(0x1051dea4u, 1.0f);
    detail::writeGuest<f32>(0x1051dea8u, 1.0f);
    detail::writeGuest<f32>(0x1051de9cu, 0.5f);
    detail::writeGuest<f32>(0x1051def0u, 1.0f);
    detail::writeGuest<f32>(0x1051de98u, 0.5f);
    detail::writeGuest<f32>(0x1051ded0u, 1.0f);
    detail::writeGuest<f32>(0x1051dec4u, 1.0f);
    detail::writeGuest<f32>(0x1051deccu, 0.0f);
    detail::writeGuest<f32>(0x1051dee4u, 0.0f);
    detail::writeGuest<f32>(0x1051dec8u, 0.0f);
    detail::writeGuest<f32>(0x1051def4u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffdef4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051df24u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffdf24u);
    detail::writeGuest<f32>(0x1051de94u, 0.5f);
    detail::writeGuest<f32>(0x1051df70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051df7cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051df84u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffdf84u);
    detail::writeGuest<f32>(0x1051df60u, 0.5f);
    detail::writeGuest<f32>(0x1051df9cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051df54u, 1.0f);
    detail::writeGuest<f32>(0x1051df58u, 0.0f);
    detail::writeGuest<f32>(0x1051df5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051df98u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051df94u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051df78u, 1.0f);
    detail::writeGuest<f32>(0x1051df74u, 0.0f);
    detail::writeGuest<f32>(0x1051df80u, 0.5f);
    detail::writeGuest<f32>(0x1051df40u, 0.5f);
    detail::writeGuest<f32>(0x1051df34u, 1.0f);
    detail::writeGuest<f32>(0x1051df38u, 1.0f);
    detail::writeGuest<f32>(0x1051df3cu, 0.0f);
    detail::writeGuest<f32>(0x1051df6cu, 1.0f);
    detail::writeGuest<f32>(0x1051df68u, 1.0f);
    detail::writeGuest<f32>(0x1051df64u, 0.0f);
    detail::writeGuest<f32>(0x1051df50u, 1.0f);
    detail::writeGuest<f32>(0x1051df44u, 1.0f);
    detail::writeGuest<f32>(0x1051df4cu, 1.0f);
    detail::writeGuest<f32>(0x1051df48u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd4658, &action_helper_02cd4658);

ksys::act::ai::ActionBase* action_helper_02cd5900(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051dfb4u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffdfb4u);
    detail::writeGuest<f32>(0x1051dfa8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051dfb0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051dfa4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051dfacu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051dfd4u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffdfd4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051dfb1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051dfc4u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffdfc4u);
    detail::writeGuest<f32>(0x1051dff0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e000u, 1.0f);
    detail::writeGuest<f32>(0x1051e028u, 0.0f);
    detail::writeGuest<f32>(0x1051e024u, 1.0f);
    detail::writeGuest<f32>(0x1051e010u, 0.5f);
    detail::writeGuest<u32>(0x1051dfa0u, 0x0u);
    detail::writeGuest<f32>(0x1051e02cu, 0.0f);
    detail::writeGuest<f32>(0x1051e030u, 0.5f);
    detail::writeGuest<f32>(0x1051e054u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffe054u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e004u, 1.0f);
    detail::writeGuest<f32>(0x1051dffcu, 1.0f);
    detail::writeGuest<f32>(0x1051e064u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffe064u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e038u, 1.0f);
    detail::writeGuest<f32>(0x1051e03cu, 0.0f);
    detail::writeGuest<f32>(0x1051e008u, 1.0f);
    detail::writeGuest<f32>(0x1051e00cu, 1.0f);
    detail::writeGuest<f32>(0x1051dff4u, 1.0f);
    detail::writeGuest<f32>(0x1051dff8u, 1.0f);
    detail::writeGuest<f32>(0x1051dfecu, 0.5f);
    detail::writeGuest<f32>(0x1051e040u, 1.0f);
    detail::writeGuest<f32>(0x1051dfe8u, 0.5f);
    detail::writeGuest<f32>(0x1051e020u, 1.0f);
    detail::writeGuest<f32>(0x1051e014u, 1.0f);
    detail::writeGuest<f32>(0x1051e01cu, 0.0f);
    detail::writeGuest<f32>(0x1051e034u, 0.0f);
    detail::writeGuest<f32>(0x1051e018u, 0.0f);
    detail::writeGuest<f32>(0x1051e044u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffe044u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051e074u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffe074u);
    detail::writeGuest<f32>(0x1051dfe4u, 0.5f);
    detail::writeGuest<f32>(0x1051e0c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e0ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e0d4u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffe0d4u);
    detail::writeGuest<f32>(0x1051e0b0u, 0.5f);
    detail::writeGuest<f32>(0x1051e0ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e0a4u, 1.0f);
    detail::writeGuest<f32>(0x1051e0a8u, 0.0f);
    detail::writeGuest<f32>(0x1051e0acu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051e0e8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e0e4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051e0c8u, 1.0f);
    detail::writeGuest<f32>(0x1051e0c4u, 0.0f);
    detail::writeGuest<f32>(0x1051e0d0u, 0.5f);
    detail::writeGuest<f32>(0x1051e090u, 0.5f);
    detail::writeGuest<f32>(0x1051e084u, 1.0f);
    detail::writeGuest<f32>(0x1051e088u, 1.0f);
    detail::writeGuest<f32>(0x1051e08cu, 0.0f);
    detail::writeGuest<f32>(0x1051e0bcu, 1.0f);
    detail::writeGuest<f32>(0x1051e0b8u, 1.0f);
    detail::writeGuest<f32>(0x1051e0b4u, 0.0f);
    detail::writeGuest<f32>(0x1051e0a0u, 1.0f);
    detail::writeGuest<f32>(0x1051e094u, 1.0f);
    detail::writeGuest<f32>(0x1051e09cu, 1.0f);
    detail::writeGuest<f32>(0x1051e098u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd5900, &action_helper_02cd5900);

ksys::act::ai::ActionBase* action_helper_02cd5f64(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051e104u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffe104u);
    detail::writeGuest<f32>(0x1051e0f8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051e100u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051e0f4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051e0fcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e124u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffe124u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051e101u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051e114u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffe114u);
    detail::writeGuest<f32>(0x1051e140u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e150u, 1.0f);
    detail::writeGuest<f32>(0x1051e178u, 0.0f);
    detail::writeGuest<f32>(0x1051e174u, 1.0f);
    detail::writeGuest<f32>(0x1051e160u, 0.5f);
    detail::writeGuest<u32>(0x1051e0f0u, 0x0u);
    detail::writeGuest<f32>(0x1051e17cu, 0.0f);
    detail::writeGuest<f32>(0x1051e180u, 0.5f);
    detail::writeGuest<f32>(0x1051e1a4u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffe1a4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e13cu, 0.5f);
    detail::writeGuest<f32>(0x1051e138u, 0.5f);
    detail::writeGuest<f32>(0x1051e134u, 0.5f);
    detail::writeGuest<f32>(0x1051e1b4u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffe1b4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e194u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffe194u);
    detail::writeGuest<f32>(0x1051e1c4u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffe1c4u);
    detail::writeGuest<f32>(0x1051e14cu, 1.0f);
    detail::writeGuest<f32>(0x1051e144u, 1.0f);
    detail::writeGuest<f32>(0x1051e148u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e154u, 1.0f);
    detail::writeGuest<f32>(0x1051e158u, 1.0f);
    detail::writeGuest<f32>(0x1051e15cu, 1.0f);
    detail::writeGuest<f32>(0x1051e188u, 1.0f);
    detail::writeGuest<f32>(0x1051e18cu, 0.0f);
    detail::writeGuest<f32>(0x1051e190u, 1.0f);
    detail::writeGuest<f32>(0x1051e184u, 0.0f);
    detail::writeGuest<f32>(0x1051e170u, 1.0f);
    detail::writeGuest<f32>(0x1051e164u, 1.0f);
    detail::writeGuest<f32>(0x1051e16cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051e168u, 0.0f);
    detail::writeGuest<f32>(0x1051e1e0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e1f0u, 1.0f);
    detail::writeGuest<f32>(0x1051e1ecu, 1.0f);
    detail::writeGuest<f32>(0x1051e1e8u, 0.0f);
    detail::writeGuest<f32>(0x1051e210u, 1.0f);
    detail::writeGuest<f32>(0x1051e204u, 0.0f);
    detail::writeGuest<f32>(0x1051e244u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e1e4u, 1.0f);
    detail::writeGuest<f32>(0x1051e21cu, 1.0f);
    detail::writeGuest<f32>(0x1051e248u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e200u, 0.5f);
    detail::writeGuest<f32>(0x1051e1f4u, 1.0f);
    detail::writeGuest<f32>(0x1051e1f8u, 0.0f);
    detail::writeGuest<f32>(0x1051e1fcu, 1.0f);
    detail::writeGuest<f32>(0x1051e1dcu, 0.0f);
    detail::writeGuest<f32>(0x1051e1d8u, 1.0f);
    detail::writeGuest<f32>(0x1051e208u, 1.0f);
    detail::writeGuest<f32>(0x1051e20cu, 1.0f);
    detail::writeGuest<f32>(0x1051e240u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e238u, 1.0200055f);
    detail::writeGuest<f32>(0x1051e23cu, 0.05f);
    detail::writeGuest<f32>(0x1051e1d4u, 1.0f);
    detail::writeGuest<f32>(0x1051e234u, -0.0124279f);
    detail::writeGuest<f32>(0x1051e224u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffe224u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e220u, 0.5f);
    detail::writeGuest<f32>(0x1051e214u, 0.0f);
    detail::writeGuest<f32>(0x1051e218u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd5f64, &action_helper_02cd5f64);

ksys::act::ai::ActionBase* action_helper_02cd71f4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051e260u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffe260u);
    detail::writeGuest<f32>(0x1051e254u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051e25cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051e250u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051e258u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e280u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffe280u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051e25du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051e270u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffe270u);
    detail::writeGuest<f32>(0x1051e29cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e2acu, 1.0f);
    detail::writeGuest<f32>(0x1051e2d4u, 0.0f);
    detail::writeGuest<f32>(0x1051e2d0u, 1.0f);
    detail::writeGuest<f32>(0x1051e2bcu, 0.5f);
    detail::writeGuest<u32>(0x1051e24cu, 0x0u);
    detail::writeGuest<f32>(0x1051e2d8u, 0.0f);
    detail::writeGuest<f32>(0x1051e2dcu, 0.5f);
    detail::writeGuest<f32>(0x1051e300u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffe300u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e2b0u, 1.0f);
    detail::writeGuest<f32>(0x1051e2a8u, 1.0f);
    detail::writeGuest<f32>(0x1051e310u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffe310u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e2e4u, 1.0f);
    detail::writeGuest<f32>(0x1051e2e8u, 0.0f);
    detail::writeGuest<f32>(0x1051e2b4u, 1.0f);
    detail::writeGuest<f32>(0x1051e2b8u, 1.0f);
    detail::writeGuest<f32>(0x1051e2a0u, 1.0f);
    detail::writeGuest<f32>(0x1051e2a4u, 1.0f);
    detail::writeGuest<f32>(0x1051e298u, 0.5f);
    detail::writeGuest<f32>(0x1051e2ecu, 1.0f);
    detail::writeGuest<f32>(0x1051e294u, 0.5f);
    detail::writeGuest<f32>(0x1051e2ccu, 1.0f);
    detail::writeGuest<f32>(0x1051e2c0u, 1.0f);
    detail::writeGuest<f32>(0x1051e2c8u, 0.0f);
    detail::writeGuest<f32>(0x1051e2e0u, 0.0f);
    detail::writeGuest<f32>(0x1051e2c4u, 0.0f);
    detail::writeGuest<f32>(0x1051e2f0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffe2f0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051e320u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffe320u);
    detail::writeGuest<f32>(0x1051e290u, 0.5f);
    detail::writeGuest<f32>(0x1051e36cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e378u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e380u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffe380u);
    detail::writeGuest<f32>(0x1051e35cu, 0.5f);
    detail::writeGuest<f32>(0x1051e398u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e350u, 1.0f);
    detail::writeGuest<f32>(0x1051e354u, 0.0f);
    detail::writeGuest<f32>(0x1051e358u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051e394u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e390u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051e374u, 1.0f);
    detail::writeGuest<f32>(0x1051e370u, 0.0f);
    detail::writeGuest<f32>(0x1051e37cu, 0.5f);
    detail::writeGuest<f32>(0x1051e33cu, 0.5f);
    detail::writeGuest<f32>(0x1051e330u, 1.0f);
    detail::writeGuest<f32>(0x1051e334u, 1.0f);
    detail::writeGuest<f32>(0x1051e338u, 0.0f);
    detail::writeGuest<f32>(0x1051e368u, 1.0f);
    detail::writeGuest<f32>(0x1051e364u, 1.0f);
    detail::writeGuest<f32>(0x1051e360u, 0.0f);
    detail::writeGuest<f32>(0x1051e34cu, 1.0f);
    detail::writeGuest<f32>(0x1051e340u, 1.0f);
    detail::writeGuest<f32>(0x1051e348u, 1.0f);
    detail::writeGuest<f32>(0x1051e344u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd71f4, &action_helper_02cd71f4);

ksys::act::ai::ActionBase* action_helper_02cd7840(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051e3b0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffe3b0u);
    detail::writeGuest<f32>(0x1051e3a4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051e3acu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051e3a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051e3a8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e3d0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffe3d0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051e3adu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051e3c0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffe3c0u);
    detail::writeGuest<f32>(0x1051e3ecu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e3fcu, 1.0f);
    detail::writeGuest<f32>(0x1051e424u, 0.0f);
    detail::writeGuest<f32>(0x1051e420u, 1.0f);
    detail::writeGuest<f32>(0x1051e40cu, 0.5f);
    detail::writeGuest<u32>(0x1051e39cu, 0x0u);
    detail::writeGuest<f32>(0x1051e428u, 0.0f);
    detail::writeGuest<f32>(0x1051e42cu, 0.5f);
    detail::writeGuest<f32>(0x1051e450u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffe450u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e400u, 1.0f);
    detail::writeGuest<f32>(0x1051e3f8u, 1.0f);
    detail::writeGuest<f32>(0x1051e460u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffe460u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e434u, 1.0f);
    detail::writeGuest<f32>(0x1051e438u, 0.0f);
    detail::writeGuest<f32>(0x1051e404u, 1.0f);
    detail::writeGuest<f32>(0x1051e408u, 1.0f);
    detail::writeGuest<f32>(0x1051e3f0u, 1.0f);
    detail::writeGuest<f32>(0x1051e3f4u, 1.0f);
    detail::writeGuest<f32>(0x1051e3e8u, 0.5f);
    detail::writeGuest<f32>(0x1051e43cu, 1.0f);
    detail::writeGuest<f32>(0x1051e3e4u, 0.5f);
    detail::writeGuest<f32>(0x1051e41cu, 1.0f);
    detail::writeGuest<f32>(0x1051e410u, 1.0f);
    detail::writeGuest<f32>(0x1051e418u, 0.0f);
    detail::writeGuest<f32>(0x1051e430u, 0.0f);
    detail::writeGuest<f32>(0x1051e414u, 0.0f);
    detail::writeGuest<f32>(0x1051e440u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffe440u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051e470u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffe470u);
    detail::writeGuest<f32>(0x1051e3e0u, 0.5f);
    detail::writeGuest<f32>(0x1051e4bcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e4c8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e4d0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffe4d0u);
    detail::writeGuest<f32>(0x1051e4acu, 0.5f);
    detail::writeGuest<f32>(0x1051e4e8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e4a0u, 1.0f);
    detail::writeGuest<f32>(0x1051e4a4u, 0.0f);
    detail::writeGuest<f32>(0x1051e4a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051e4e4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e4e0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051e4c4u, 1.0f);
    detail::writeGuest<f32>(0x1051e4c0u, 0.0f);
    detail::writeGuest<f32>(0x1051e4ccu, 0.5f);
    detail::writeGuest<f32>(0x1051e48cu, 0.5f);
    detail::writeGuest<f32>(0x1051e480u, 1.0f);
    detail::writeGuest<f32>(0x1051e484u, 1.0f);
    detail::writeGuest<f32>(0x1051e488u, 0.0f);
    detail::writeGuest<f32>(0x1051e4b8u, 1.0f);
    detail::writeGuest<f32>(0x1051e4b4u, 1.0f);
    detail::writeGuest<f32>(0x1051e4b0u, 0.0f);
    detail::writeGuest<f32>(0x1051e49cu, 1.0f);
    detail::writeGuest<f32>(0x1051e490u, 1.0f);
    detail::writeGuest<f32>(0x1051e498u, 1.0f);
    detail::writeGuest<f32>(0x1051e494u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd7840, &action_helper_02cd7840);

ksys::act::ai::ActionBase* action_helper_02cd8f4c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051e500u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffe500u);
    detail::writeGuest<f32>(0x1051e4f4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051e4fcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051e4f0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051e4f8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e520u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffe520u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051e4fdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051e510u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffe510u);
    detail::writeGuest<f32>(0x1051e53cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e54cu, 1.0f);
    detail::writeGuest<f32>(0x1051e574u, 0.0f);
    detail::writeGuest<f32>(0x1051e570u, 1.0f);
    detail::writeGuest<f32>(0x1051e55cu, 0.5f);
    detail::writeGuest<u32>(0x1051e4ecu, 0x0u);
    detail::writeGuest<f32>(0x1051e578u, 0.0f);
    detail::writeGuest<f32>(0x1051e57cu, 0.5f);
    detail::writeGuest<f32>(0x1051e5a0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffe5a0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e550u, 1.0f);
    detail::writeGuest<f32>(0x1051e548u, 1.0f);
    detail::writeGuest<f32>(0x1051e5b0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffe5b0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e584u, 1.0f);
    detail::writeGuest<f32>(0x1051e588u, 0.0f);
    detail::writeGuest<f32>(0x1051e554u, 1.0f);
    detail::writeGuest<f32>(0x1051e558u, 1.0f);
    detail::writeGuest<f32>(0x1051e540u, 1.0f);
    detail::writeGuest<f32>(0x1051e544u, 1.0f);
    detail::writeGuest<f32>(0x1051e538u, 0.5f);
    detail::writeGuest<f32>(0x1051e58cu, 1.0f);
    detail::writeGuest<f32>(0x1051e534u, 0.5f);
    detail::writeGuest<f32>(0x1051e56cu, 1.0f);
    detail::writeGuest<f32>(0x1051e560u, 1.0f);
    detail::writeGuest<f32>(0x1051e568u, 0.0f);
    detail::writeGuest<f32>(0x1051e580u, 0.0f);
    detail::writeGuest<f32>(0x1051e564u, 0.0f);
    detail::writeGuest<f32>(0x1051e590u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffe590u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051e5c0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffe5c0u);
    detail::writeGuest<f32>(0x1051e530u, 0.5f);
    detail::writeGuest<f32>(0x1051e60cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e618u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e620u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffe620u);
    detail::writeGuest<f32>(0x1051e5fcu, 0.5f);
    detail::writeGuest<f32>(0x1051e638u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e5f0u, 1.0f);
    detail::writeGuest<f32>(0x1051e5f4u, 0.0f);
    detail::writeGuest<f32>(0x1051e5f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051e634u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e630u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051e614u, 1.0f);
    detail::writeGuest<f32>(0x1051e610u, 0.0f);
    detail::writeGuest<f32>(0x1051e61cu, 0.5f);
    detail::writeGuest<f32>(0x1051e5dcu, 0.5f);
    detail::writeGuest<f32>(0x1051e5d0u, 1.0f);
    detail::writeGuest<f32>(0x1051e5d4u, 1.0f);
    detail::writeGuest<f32>(0x1051e5d8u, 0.0f);
    detail::writeGuest<f32>(0x1051e608u, 1.0f);
    detail::writeGuest<f32>(0x1051e604u, 1.0f);
    detail::writeGuest<f32>(0x1051e600u, 0.0f);
    detail::writeGuest<f32>(0x1051e5ecu, 1.0f);
    detail::writeGuest<f32>(0x1051e5e0u, 1.0f);
    detail::writeGuest<f32>(0x1051e5e8u, 1.0f);
    detail::writeGuest<f32>(0x1051e5e4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cd8f4c, &action_helper_02cd8f4c);

ksys::act::ai::ActionBase* action_helper_02cda7dc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051e650u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffe650u);
    detail::writeGuest<f32>(0x1051e644u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051e64cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051e640u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051e648u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e670u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffe670u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051e64du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051e660u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffe660u);
    detail::writeGuest<f32>(0x1051e68cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e69cu, 1.0f);
    detail::writeGuest<f32>(0x1051e6c4u, 0.0f);
    detail::writeGuest<f32>(0x1051e6c0u, 1.0f);
    detail::writeGuest<f32>(0x1051e6acu, 0.5f);
    detail::writeGuest<u32>(0x1051e63cu, 0x0u);
    detail::writeGuest<f32>(0x1051e6c8u, 0.0f);
    detail::writeGuest<f32>(0x1051e6ccu, 0.5f);
    detail::writeGuest<f32>(0x1051e6f0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffe6f0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e6a0u, 1.0f);
    detail::writeGuest<f32>(0x1051e698u, 1.0f);
    detail::writeGuest<f32>(0x1051e700u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffe700u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e6d4u, 1.0f);
    detail::writeGuest<f32>(0x1051e6d8u, 0.0f);
    detail::writeGuest<f32>(0x1051e6a4u, 1.0f);
    detail::writeGuest<f32>(0x1051e6a8u, 1.0f);
    detail::writeGuest<f32>(0x1051e690u, 1.0f);
    detail::writeGuest<f32>(0x1051e694u, 1.0f);
    detail::writeGuest<f32>(0x1051e688u, 0.5f);
    detail::writeGuest<f32>(0x1051e6dcu, 1.0f);
    detail::writeGuest<f32>(0x1051e684u, 0.5f);
    detail::writeGuest<f32>(0x1051e6bcu, 1.0f);
    detail::writeGuest<f32>(0x1051e6b0u, 1.0f);
    detail::writeGuest<f32>(0x1051e6b8u, 0.0f);
    detail::writeGuest<f32>(0x1051e6d0u, 0.0f);
    detail::writeGuest<f32>(0x1051e6b4u, 0.0f);
    detail::writeGuest<f32>(0x1051e6e0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffe6e0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051e710u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffe710u);
    detail::writeGuest<f32>(0x1051e680u, 0.5f);
    detail::writeGuest<f32>(0x1051e75cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e768u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e770u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffe770u);
    detail::writeGuest<f32>(0x1051e74cu, 0.5f);
    detail::writeGuest<f32>(0x1051e788u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e740u, 1.0f);
    detail::writeGuest<f32>(0x1051e744u, 0.0f);
    detail::writeGuest<f32>(0x1051e748u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051e784u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e780u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051e764u, 1.0f);
    detail::writeGuest<f32>(0x1051e760u, 0.0f);
    detail::writeGuest<f32>(0x1051e76cu, 0.5f);
    detail::writeGuest<f32>(0x1051e72cu, 0.5f);
    detail::writeGuest<f32>(0x1051e720u, 1.0f);
    detail::writeGuest<f32>(0x1051e724u, 1.0f);
    detail::writeGuest<f32>(0x1051e728u, 0.0f);
    detail::writeGuest<f32>(0x1051e758u, 1.0f);
    detail::writeGuest<f32>(0x1051e754u, 1.0f);
    detail::writeGuest<f32>(0x1051e750u, 0.0f);
    detail::writeGuest<f32>(0x1051e73cu, 1.0f);
    detail::writeGuest<f32>(0x1051e730u, 1.0f);
    detail::writeGuest<f32>(0x1051e738u, 1.0f);
    detail::writeGuest<f32>(0x1051e734u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cda7dc, &action_helper_02cda7dc);

ksys::act::ai::ActionBase* action_helper_02cdafe8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051e7a0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffe7a0u);
    detail::writeGuest<f32>(0x1051e794u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051e79cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051e790u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051e798u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e7c0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffe7c0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051e79du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051e7b0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffe7b0u);
    detail::writeGuest<f32>(0x1051e7dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e7ecu, 1.0f);
    detail::writeGuest<f32>(0x1051e814u, 0.0f);
    detail::writeGuest<f32>(0x1051e810u, 1.0f);
    detail::writeGuest<f32>(0x1051e7fcu, 0.5f);
    detail::writeGuest<u32>(0x1051e78cu, 0x0u);
    detail::writeGuest<f32>(0x1051e818u, 0.0f);
    detail::writeGuest<f32>(0x1051e81cu, 0.5f);
    detail::writeGuest<f32>(0x1051e840u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffe840u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e7f0u, 1.0f);
    detail::writeGuest<f32>(0x1051e7e8u, 1.0f);
    detail::writeGuest<f32>(0x1051e850u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffe850u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e824u, 1.0f);
    detail::writeGuest<f32>(0x1051e828u, 0.0f);
    detail::writeGuest<f32>(0x1051e7f4u, 1.0f);
    detail::writeGuest<f32>(0x1051e7f8u, 1.0f);
    detail::writeGuest<f32>(0x1051e7e0u, 1.0f);
    detail::writeGuest<f32>(0x1051e7e4u, 1.0f);
    detail::writeGuest<f32>(0x1051e7d8u, 0.5f);
    detail::writeGuest<f32>(0x1051e82cu, 1.0f);
    detail::writeGuest<f32>(0x1051e7d4u, 0.5f);
    detail::writeGuest<f32>(0x1051e80cu, 1.0f);
    detail::writeGuest<f32>(0x1051e800u, 1.0f);
    detail::writeGuest<f32>(0x1051e808u, 0.0f);
    detail::writeGuest<f32>(0x1051e820u, 0.0f);
    detail::writeGuest<f32>(0x1051e804u, 0.0f);
    detail::writeGuest<f32>(0x1051e830u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffe830u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051e860u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffe860u);
    detail::writeGuest<f32>(0x1051e7d0u, 0.5f);
    detail::writeGuest<f32>(0x1051e8acu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e8b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e8c0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffe8c0u);
    detail::writeGuest<f32>(0x1051e89cu, 0.5f);
    detail::writeGuest<f32>(0x1051e8d8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e890u, 1.0f);
    detail::writeGuest<f32>(0x1051e894u, 0.0f);
    detail::writeGuest<f32>(0x1051e898u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051e8d4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e8d0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051e8b4u, 1.0f);
    detail::writeGuest<f32>(0x1051e8b0u, 0.0f);
    detail::writeGuest<f32>(0x1051e8bcu, 0.5f);
    detail::writeGuest<f32>(0x1051e87cu, 0.5f);
    detail::writeGuest<f32>(0x1051e870u, 1.0f);
    detail::writeGuest<f32>(0x1051e874u, 1.0f);
    detail::writeGuest<f32>(0x1051e878u, 0.0f);
    detail::writeGuest<f32>(0x1051e8a8u, 1.0f);
    detail::writeGuest<f32>(0x1051e8a4u, 1.0f);
    detail::writeGuest<f32>(0x1051e8a0u, 0.0f);
    detail::writeGuest<f32>(0x1051e88cu, 1.0f);
    detail::writeGuest<f32>(0x1051e880u, 1.0f);
    detail::writeGuest<f32>(0x1051e888u, 1.0f);
    detail::writeGuest<f32>(0x1051e884u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cdafe8, &action_helper_02cdafe8);

ksys::act::ai::ActionBase* action_helper_02cdba4c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051e8f0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffe8f0u);
    detail::writeGuest<f32>(0x1051e8e4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051e8ecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051e8e0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051e8e8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e910u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffe910u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051e8edu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051e900u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffe900u);
    detail::writeGuest<f32>(0x1051e92cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051e93cu, 1.0f);
    detail::writeGuest<f32>(0x1051e964u, 0.0f);
    detail::writeGuest<f32>(0x1051e960u, 1.0f);
    detail::writeGuest<f32>(0x1051e94cu, 0.5f);
    detail::writeGuest<u32>(0x1051e8dcu, 0x0u);
    detail::writeGuest<f32>(0x1051e968u, 0.0f);
    detail::writeGuest<f32>(0x1051e96cu, 0.5f);
    detail::writeGuest<f32>(0x1051e990u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffe990u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e940u, 1.0f);
    detail::writeGuest<f32>(0x1051e938u, 1.0f);
    detail::writeGuest<f32>(0x1051e9a0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffe9a0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051e974u, 1.0f);
    detail::writeGuest<f32>(0x1051e978u, 0.0f);
    detail::writeGuest<f32>(0x1051e944u, 1.0f);
    detail::writeGuest<f32>(0x1051e948u, 1.0f);
    detail::writeGuest<f32>(0x1051e930u, 1.0f);
    detail::writeGuest<f32>(0x1051e934u, 1.0f);
    detail::writeGuest<f32>(0x1051e928u, 0.5f);
    detail::writeGuest<f32>(0x1051e97cu, 1.0f);
    detail::writeGuest<f32>(0x1051e924u, 0.5f);
    detail::writeGuest<f32>(0x1051e95cu, 1.0f);
    detail::writeGuest<f32>(0x1051e950u, 1.0f);
    detail::writeGuest<f32>(0x1051e958u, 0.0f);
    detail::writeGuest<f32>(0x1051e970u, 0.0f);
    detail::writeGuest<f32>(0x1051e954u, 0.0f);
    detail::writeGuest<f32>(0x1051e980u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffe980u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051e9b0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffe9b0u);
    detail::writeGuest<f32>(0x1051e920u, 0.5f);
    detail::writeGuest<f32>(0x1051e9fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ea08u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ea10u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffea10u);
    detail::writeGuest<f32>(0x1051e9ecu, 0.5f);
    detail::writeGuest<f32>(0x1051ea28u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051e9e0u, 1.0f);
    detail::writeGuest<f32>(0x1051e9e4u, 0.0f);
    detail::writeGuest<f32>(0x1051e9e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051ea24u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ea20u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051ea04u, 1.0f);
    detail::writeGuest<f32>(0x1051ea00u, 0.0f);
    detail::writeGuest<f32>(0x1051ea0cu, 0.5f);
    detail::writeGuest<f32>(0x1051e9ccu, 0.5f);
    detail::writeGuest<f32>(0x1051e9c0u, 1.0f);
    detail::writeGuest<f32>(0x1051e9c4u, 1.0f);
    detail::writeGuest<f32>(0x1051e9c8u, 0.0f);
    detail::writeGuest<f32>(0x1051e9f8u, 1.0f);
    detail::writeGuest<f32>(0x1051e9f4u, 1.0f);
    detail::writeGuest<f32>(0x1051e9f0u, 0.0f);
    detail::writeGuest<f32>(0x1051e9dcu, 1.0f);
    detail::writeGuest<f32>(0x1051e9d0u, 1.0f);
    detail::writeGuest<f32>(0x1051e9d8u, 1.0f);
    detail::writeGuest<f32>(0x1051e9d4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cdba4c, &action_helper_02cdba4c);

ksys::act::ai::ActionBase* action_helper_02cdc5c0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ea40u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffea40u);
    detail::writeGuest<f32>(0x1051ea34u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051ea3cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ea30u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051ea38u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ea60u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffea60u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051ea3du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ea50u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffea50u);
    detail::writeGuest<f32>(0x1051ea7cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ea8cu, 1.0f);
    detail::writeGuest<f32>(0x1051eab4u, 0.0f);
    detail::writeGuest<f32>(0x1051eab0u, 1.0f);
    detail::writeGuest<f32>(0x1051ea9cu, 0.5f);
    detail::writeGuest<u32>(0x1051ea2cu, 0x0u);
    detail::writeGuest<f32>(0x1051eab8u, 0.0f);
    detail::writeGuest<f32>(0x1051eabcu, 0.5f);
    detail::writeGuest<f32>(0x1051eae0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffeae0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ea90u, 1.0f);
    detail::writeGuest<f32>(0x1051ea88u, 1.0f);
    detail::writeGuest<f32>(0x1051eaf0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffeaf0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051eac4u, 1.0f);
    detail::writeGuest<f32>(0x1051eac8u, 0.0f);
    detail::writeGuest<f32>(0x1051ea94u, 1.0f);
    detail::writeGuest<f32>(0x1051ea98u, 1.0f);
    detail::writeGuest<f32>(0x1051ea80u, 1.0f);
    detail::writeGuest<f32>(0x1051ea84u, 1.0f);
    detail::writeGuest<f32>(0x1051ea78u, 0.5f);
    detail::writeGuest<f32>(0x1051eaccu, 1.0f);
    detail::writeGuest<f32>(0x1051ea74u, 0.5f);
    detail::writeGuest<f32>(0x1051eaacu, 1.0f);
    detail::writeGuest<f32>(0x1051eaa0u, 1.0f);
    detail::writeGuest<f32>(0x1051eaa8u, 0.0f);
    detail::writeGuest<f32>(0x1051eac0u, 0.0f);
    detail::writeGuest<f32>(0x1051eaa4u, 0.0f);
    detail::writeGuest<f32>(0x1051ead0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffead0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051eb00u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffeb00u);
    detail::writeGuest<f32>(0x1051ea70u, 0.5f);
    detail::writeGuest<f32>(0x1051eb4cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051eb58u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051eb60u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffeb60u);
    detail::writeGuest<f32>(0x1051eb3cu, 0.5f);
    detail::writeGuest<f32>(0x1051eb78u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051eb30u, 1.0f);
    detail::writeGuest<f32>(0x1051eb34u, 0.0f);
    detail::writeGuest<f32>(0x1051eb38u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051eb74u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051eb70u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051eb54u, 1.0f);
    detail::writeGuest<f32>(0x1051eb50u, 0.0f);
    detail::writeGuest<f32>(0x1051eb5cu, 0.5f);
    detail::writeGuest<f32>(0x1051eb1cu, 0.5f);
    detail::writeGuest<f32>(0x1051eb10u, 1.0f);
    detail::writeGuest<f32>(0x1051eb14u, 1.0f);
    detail::writeGuest<f32>(0x1051eb18u, 0.0f);
    detail::writeGuest<f32>(0x1051eb48u, 1.0f);
    detail::writeGuest<f32>(0x1051eb44u, 1.0f);
    detail::writeGuest<f32>(0x1051eb40u, 0.0f);
    detail::writeGuest<f32>(0x1051eb2cu, 1.0f);
    detail::writeGuest<f32>(0x1051eb20u, 1.0f);
    detail::writeGuest<f32>(0x1051eb28u, 1.0f);
    detail::writeGuest<f32>(0x1051eb24u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cdc5c0, &action_helper_02cdc5c0);

ksys::act::ai::ActionBase* action_helper_02cdcbbc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051eb90u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffeb90u);
    detail::writeGuest<f32>(0x1051eb84u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051eb8cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051eb80u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051eb88u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ebb0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffebb0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051eb8du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051eba0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffeba0u);
    detail::writeGuest<f32>(0x1051ebccu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ebdcu, 1.0f);
    detail::writeGuest<f32>(0x1051ec04u, 0.0f);
    detail::writeGuest<f32>(0x1051ec00u, 1.0f);
    detail::writeGuest<f32>(0x1051ebecu, 0.5f);
    detail::writeGuest<u32>(0x1051eb7cu, 0x0u);
    detail::writeGuest<f32>(0x1051ec08u, 0.0f);
    detail::writeGuest<f32>(0x1051ec0cu, 0.5f);
    detail::writeGuest<f32>(0x1051ec30u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffec30u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ebe0u, 1.0f);
    detail::writeGuest<f32>(0x1051ebd8u, 1.0f);
    detail::writeGuest<f32>(0x1051ec40u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffec40u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ec14u, 1.0f);
    detail::writeGuest<f32>(0x1051ec18u, 0.0f);
    detail::writeGuest<f32>(0x1051ebe4u, 1.0f);
    detail::writeGuest<f32>(0x1051ebe8u, 1.0f);
    detail::writeGuest<f32>(0x1051ebd0u, 1.0f);
    detail::writeGuest<f32>(0x1051ebd4u, 1.0f);
    detail::writeGuest<f32>(0x1051ebc8u, 0.5f);
    detail::writeGuest<f32>(0x1051ec1cu, 1.0f);
    detail::writeGuest<f32>(0x1051ebc4u, 0.5f);
    detail::writeGuest<f32>(0x1051ebfcu, 1.0f);
    detail::writeGuest<f32>(0x1051ebf0u, 1.0f);
    detail::writeGuest<f32>(0x1051ebf8u, 0.0f);
    detail::writeGuest<f32>(0x1051ec10u, 0.0f);
    detail::writeGuest<f32>(0x1051ebf4u, 0.0f);
    detail::writeGuest<f32>(0x1051ec20u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffec20u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051ec50u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffec50u);
    detail::writeGuest<f32>(0x1051ebc0u, 0.5f);
    detail::writeGuest<f32>(0x1051ec9cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051eca8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ecb0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffecb0u);
    detail::writeGuest<f32>(0x1051ec8cu, 0.5f);
    detail::writeGuest<f32>(0x1051ecc8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ec80u, 1.0f);
    detail::writeGuest<f32>(0x1051ec84u, 0.0f);
    detail::writeGuest<f32>(0x1051ec88u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051ecc4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ecc0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051eca4u, 1.0f);
    detail::writeGuest<f32>(0x1051eca0u, 0.0f);
    detail::writeGuest<f32>(0x1051ecacu, 0.5f);
    detail::writeGuest<f32>(0x1051ec6cu, 0.5f);
    detail::writeGuest<f32>(0x1051ec60u, 1.0f);
    detail::writeGuest<f32>(0x1051ec64u, 1.0f);
    detail::writeGuest<f32>(0x1051ec68u, 0.0f);
    detail::writeGuest<f32>(0x1051ec98u, 1.0f);
    detail::writeGuest<f32>(0x1051ec94u, 1.0f);
    detail::writeGuest<f32>(0x1051ec90u, 0.0f);
    detail::writeGuest<f32>(0x1051ec7cu, 1.0f);
    detail::writeGuest<f32>(0x1051ec70u, 1.0f);
    detail::writeGuest<f32>(0x1051ec78u, 1.0f);
    detail::writeGuest<f32>(0x1051ec74u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cdcbbc, &action_helper_02cdcbbc);

ksys::act::ai::ActionBase* action_helper_02cdd7ec(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ece0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffece0u);
    detail::writeGuest<f32>(0x1051ecd4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051ecdcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ecd0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051ecd8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ed00u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffed00u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051ecddu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ecf0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffecf0u);
    detail::writeGuest<f32>(0x1051ed1cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ed2cu, 1.0f);
    detail::writeGuest<f32>(0x1051ed54u, 0.0f);
    detail::writeGuest<f32>(0x1051ed50u, 1.0f);
    detail::writeGuest<f32>(0x1051ed3cu, 0.5f);
    detail::writeGuest<u32>(0x1051ecccu, 0x0u);
    detail::writeGuest<f32>(0x1051ed58u, 0.0f);
    detail::writeGuest<f32>(0x1051ed5cu, 0.5f);
    detail::writeGuest<f32>(0x1051ed80u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffed80u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ed30u, 1.0f);
    detail::writeGuest<f32>(0x1051ed28u, 1.0f);
    detail::writeGuest<f32>(0x1051ed90u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffed90u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ed64u, 1.0f);
    detail::writeGuest<f32>(0x1051ed68u, 0.0f);
    detail::writeGuest<f32>(0x1051ed34u, 1.0f);
    detail::writeGuest<f32>(0x1051ed38u, 1.0f);
    detail::writeGuest<f32>(0x1051ed20u, 1.0f);
    detail::writeGuest<f32>(0x1051ed24u, 1.0f);
    detail::writeGuest<f32>(0x1051ed18u, 0.5f);
    detail::writeGuest<f32>(0x1051ed6cu, 1.0f);
    detail::writeGuest<f32>(0x1051ed14u, 0.5f);
    detail::writeGuest<f32>(0x1051ed4cu, 1.0f);
    detail::writeGuest<f32>(0x1051ed40u, 1.0f);
    detail::writeGuest<f32>(0x1051ed48u, 0.0f);
    detail::writeGuest<f32>(0x1051ed60u, 0.0f);
    detail::writeGuest<f32>(0x1051ed44u, 0.0f);
    detail::writeGuest<f32>(0x1051ed70u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffed70u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051eda0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffeda0u);
    detail::writeGuest<f32>(0x1051ed10u, 0.5f);
    detail::writeGuest<f32>(0x1051edecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051edf8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ee00u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffee00u);
    detail::writeGuest<f32>(0x1051eddcu, 0.5f);
    detail::writeGuest<f32>(0x1051ee18u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051edd0u, 1.0f);
    detail::writeGuest<f32>(0x1051edd4u, 0.0f);
    detail::writeGuest<f32>(0x1051edd8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051ee14u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ee10u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051edf4u, 1.0f);
    detail::writeGuest<f32>(0x1051edf0u, 0.0f);
    detail::writeGuest<f32>(0x1051edfcu, 0.5f);
    detail::writeGuest<f32>(0x1051edbcu, 0.5f);
    detail::writeGuest<f32>(0x1051edb0u, 1.0f);
    detail::writeGuest<f32>(0x1051edb4u, 1.0f);
    detail::writeGuest<f32>(0x1051edb8u, 0.0f);
    detail::writeGuest<f32>(0x1051ede8u, 1.0f);
    detail::writeGuest<f32>(0x1051ede4u, 1.0f);
    detail::writeGuest<f32>(0x1051ede0u, 0.0f);
    detail::writeGuest<f32>(0x1051edccu, 1.0f);
    detail::writeGuest<f32>(0x1051edc0u, 1.0f);
    detail::writeGuest<f32>(0x1051edc8u, 1.0f);
    detail::writeGuest<f32>(0x1051edc4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cdd7ec, &action_helper_02cdd7ec);

ksys::act::ai::ActionBase* action_helper_02cde608(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ee30u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffee30u);
    detail::writeGuest<f32>(0x1051ee24u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051ee2cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ee20u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051ee28u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ee50u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffee50u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051ee2du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ee40u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffee40u);
    detail::writeGuest<f32>(0x1051ee6cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ee7cu, 1.0f);
    detail::writeGuest<f32>(0x1051eea4u, 0.0f);
    detail::writeGuest<f32>(0x1051eea0u, 1.0f);
    detail::writeGuest<f32>(0x1051ee8cu, 0.5f);
    detail::writeGuest<u32>(0x1051ee1cu, 0x0u);
    detail::writeGuest<f32>(0x1051eea8u, 0.0f);
    detail::writeGuest<f32>(0x1051eeacu, 0.5f);
    detail::writeGuest<f32>(0x1051eed0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffeed0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ee80u, 1.0f);
    detail::writeGuest<f32>(0x1051ee78u, 1.0f);
    detail::writeGuest<f32>(0x1051eee0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffeee0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051eeb4u, 1.0f);
    detail::writeGuest<f32>(0x1051eeb8u, 0.0f);
    detail::writeGuest<f32>(0x1051ee84u, 1.0f);
    detail::writeGuest<f32>(0x1051ee88u, 1.0f);
    detail::writeGuest<f32>(0x1051ee70u, 1.0f);
    detail::writeGuest<f32>(0x1051ee74u, 1.0f);
    detail::writeGuest<f32>(0x1051ee68u, 0.5f);
    detail::writeGuest<f32>(0x1051eebcu, 1.0f);
    detail::writeGuest<f32>(0x1051ee64u, 0.5f);
    detail::writeGuest<f32>(0x1051ee9cu, 1.0f);
    detail::writeGuest<f32>(0x1051ee90u, 1.0f);
    detail::writeGuest<f32>(0x1051ee98u, 0.0f);
    detail::writeGuest<f32>(0x1051eeb0u, 0.0f);
    detail::writeGuest<f32>(0x1051ee94u, 0.0f);
    detail::writeGuest<f32>(0x1051eec0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffeec0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051eef0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffeef0u);
    detail::writeGuest<f32>(0x1051ee60u, 0.5f);
    detail::writeGuest<f32>(0x1051ef3cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ef48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ef50u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffef50u);
    detail::writeGuest<f32>(0x1051ef2cu, 0.5f);
    detail::writeGuest<f32>(0x1051ef68u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ef20u, 1.0f);
    detail::writeGuest<f32>(0x1051ef24u, 0.0f);
    detail::writeGuest<f32>(0x1051ef28u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051ef64u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ef60u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051ef44u, 1.0f);
    detail::writeGuest<f32>(0x1051ef40u, 0.0f);
    detail::writeGuest<f32>(0x1051ef4cu, 0.5f);
    detail::writeGuest<f32>(0x1051ef0cu, 0.5f);
    detail::writeGuest<f32>(0x1051ef00u, 1.0f);
    detail::writeGuest<f32>(0x1051ef04u, 1.0f);
    detail::writeGuest<f32>(0x1051ef08u, 0.0f);
    detail::writeGuest<f32>(0x1051ef38u, 1.0f);
    detail::writeGuest<f32>(0x1051ef34u, 1.0f);
    detail::writeGuest<f32>(0x1051ef30u, 0.0f);
    detail::writeGuest<f32>(0x1051ef1cu, 1.0f);
    detail::writeGuest<f32>(0x1051ef10u, 1.0f);
    detail::writeGuest<f32>(0x1051ef18u, 1.0f);
    detail::writeGuest<f32>(0x1051ef14u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cde608, &action_helper_02cde608);

ksys::act::ai::ActionBase* action_helper_02cdeaa0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cdeaa0, &action_helper_02cdeaa0);

ksys::act::ai::ActionBase* action_helper_02cdf238(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ef80u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffef80u);
    detail::writeGuest<f32>(0x1051ef74u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051ef7cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ef70u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051ef78u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051efa0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffefa0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051ef7du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ef90u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffef90u);
    detail::writeGuest<f32>(0x1051efbcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051efccu, 1.0f);
    detail::writeGuest<f32>(0x1051eff4u, 0.0f);
    detail::writeGuest<f32>(0x1051eff0u, 1.0f);
    detail::writeGuest<f32>(0x1051efdcu, 0.5f);
    detail::writeGuest<u32>(0x1051ef6cu, 0x0u);
    detail::writeGuest<f32>(0x1051eff8u, 0.0f);
    detail::writeGuest<f32>(0x1051effcu, 0.5f);
    detail::writeGuest<f32>(0x1051f020u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffff020u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051efd0u, 1.0f);
    detail::writeGuest<f32>(0x1051efc8u, 1.0f);
    detail::writeGuest<f32>(0x1051f030u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffff030u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f004u, 1.0f);
    detail::writeGuest<f32>(0x1051f008u, 0.0f);
    detail::writeGuest<f32>(0x1051efd4u, 1.0f);
    detail::writeGuest<f32>(0x1051efd8u, 1.0f);
    detail::writeGuest<f32>(0x1051efc0u, 1.0f);
    detail::writeGuest<f32>(0x1051efc4u, 1.0f);
    detail::writeGuest<f32>(0x1051efb8u, 0.5f);
    detail::writeGuest<f32>(0x1051f00cu, 1.0f);
    detail::writeGuest<f32>(0x1051efb4u, 0.5f);
    detail::writeGuest<f32>(0x1051efecu, 1.0f);
    detail::writeGuest<f32>(0x1051efe0u, 1.0f);
    detail::writeGuest<f32>(0x1051efe8u, 0.0f);
    detail::writeGuest<f32>(0x1051f000u, 0.0f);
    detail::writeGuest<f32>(0x1051efe4u, 0.0f);
    detail::writeGuest<f32>(0x1051f010u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffff010u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051f040u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffff040u);
    detail::writeGuest<f32>(0x1051efb0u, 0.5f);
    detail::writeGuest<f32>(0x1051f08cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f098u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f0a0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffff0a0u);
    detail::writeGuest<f32>(0x1051f07cu, 0.5f);
    detail::writeGuest<f32>(0x1051f0b8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f070u, 1.0f);
    detail::writeGuest<f32>(0x1051f074u, 0.0f);
    detail::writeGuest<f32>(0x1051f078u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051f0b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f0b0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051f094u, 1.0f);
    detail::writeGuest<f32>(0x1051f090u, 0.0f);
    detail::writeGuest<f32>(0x1051f09cu, 0.5f);
    detail::writeGuest<f32>(0x1051f05cu, 0.5f);
    detail::writeGuest<f32>(0x1051f050u, 1.0f);
    detail::writeGuest<f32>(0x1051f054u, 1.0f);
    detail::writeGuest<f32>(0x1051f058u, 0.0f);
    detail::writeGuest<f32>(0x1051f088u, 1.0f);
    detail::writeGuest<f32>(0x1051f084u, 1.0f);
    detail::writeGuest<f32>(0x1051f080u, 0.0f);
    detail::writeGuest<f32>(0x1051f06cu, 1.0f);
    detail::writeGuest<f32>(0x1051f060u, 1.0f);
    detail::writeGuest<f32>(0x1051f068u, 1.0f);
    detail::writeGuest<f32>(0x1051f064u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cdf238, &action_helper_02cdf238);

ksys::act::ai::ActionBase* action_helper_02cdfcb4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051f0d0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffff0d0u);
    detail::writeGuest<f32>(0x1051f0c4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051f0ccu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051f0c0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051f0c8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f0f0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffff0f0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051f0cdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051f0e0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffff0e0u);
    detail::writeGuest<f32>(0x1051f10cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f11cu, 1.0f);
    detail::writeGuest<f32>(0x1051f144u, 0.0f);
    detail::writeGuest<f32>(0x1051f140u, 1.0f);
    detail::writeGuest<f32>(0x1051f12cu, 0.5f);
    detail::writeGuest<u32>(0x1051f0bcu, 0x0u);
    detail::writeGuest<f32>(0x1051f148u, 0.0f);
    detail::writeGuest<f32>(0x1051f14cu, 0.5f);
    detail::writeGuest<f32>(0x1051f170u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffff170u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f120u, 1.0f);
    detail::writeGuest<f32>(0x1051f118u, 1.0f);
    detail::writeGuest<f32>(0x1051f180u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffff180u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f154u, 1.0f);
    detail::writeGuest<f32>(0x1051f158u, 0.0f);
    detail::writeGuest<f32>(0x1051f124u, 1.0f);
    detail::writeGuest<f32>(0x1051f128u, 1.0f);
    detail::writeGuest<f32>(0x1051f110u, 1.0f);
    detail::writeGuest<f32>(0x1051f114u, 1.0f);
    detail::writeGuest<f32>(0x1051f108u, 0.5f);
    detail::writeGuest<f32>(0x1051f15cu, 1.0f);
    detail::writeGuest<f32>(0x1051f104u, 0.5f);
    detail::writeGuest<f32>(0x1051f13cu, 1.0f);
    detail::writeGuest<f32>(0x1051f130u, 1.0f);
    detail::writeGuest<f32>(0x1051f138u, 0.0f);
    detail::writeGuest<f32>(0x1051f150u, 0.0f);
    detail::writeGuest<f32>(0x1051f134u, 0.0f);
    detail::writeGuest<f32>(0x1051f160u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffff160u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051f190u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffff190u);
    detail::writeGuest<f32>(0x1051f100u, 0.5f);
    detail::writeGuest<f32>(0x1051f1dcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f1e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f1f0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffff1f0u);
    detail::writeGuest<f32>(0x1051f1ccu, 0.5f);
    detail::writeGuest<f32>(0x1051f208u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f1c0u, 1.0f);
    detail::writeGuest<f32>(0x1051f1c4u, 0.0f);
    detail::writeGuest<f32>(0x1051f1c8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051f204u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f200u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051f1e4u, 1.0f);
    detail::writeGuest<f32>(0x1051f1e0u, 0.0f);
    detail::writeGuest<f32>(0x1051f1ecu, 0.5f);
    detail::writeGuest<f32>(0x1051f1acu, 0.5f);
    detail::writeGuest<f32>(0x1051f1a0u, 1.0f);
    detail::writeGuest<f32>(0x1051f1a4u, 1.0f);
    detail::writeGuest<f32>(0x1051f1a8u, 0.0f);
    detail::writeGuest<f32>(0x1051f1d8u, 1.0f);
    detail::writeGuest<f32>(0x1051f1d4u, 1.0f);
    detail::writeGuest<f32>(0x1051f1d0u, 0.0f);
    detail::writeGuest<f32>(0x1051f1bcu, 1.0f);
    detail::writeGuest<f32>(0x1051f1b0u, 1.0f);
    detail::writeGuest<f32>(0x1051f1b8u, 1.0f);
    detail::writeGuest<f32>(0x1051f1b4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cdfcb4, &action_helper_02cdfcb4);

ksys::act::ai::ActionBase* action_helper_02ce069c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051f220u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffff220u);
    detail::writeGuest<f32>(0x1051f214u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051f21cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051f210u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051f218u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f240u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffff240u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051f21du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051f230u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffff230u);
    detail::writeGuest<f32>(0x1051f25cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f26cu, 1.0f);
    detail::writeGuest<f32>(0x1051f294u, 0.0f);
    detail::writeGuest<f32>(0x1051f290u, 1.0f);
    detail::writeGuest<f32>(0x1051f27cu, 0.5f);
    detail::writeGuest<u32>(0x1051f20cu, 0x0u);
    detail::writeGuest<f32>(0x1051f298u, 0.0f);
    detail::writeGuest<f32>(0x1051f29cu, 0.5f);
    detail::writeGuest<f32>(0x1051f2c0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffff2c0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f270u, 1.0f);
    detail::writeGuest<f32>(0x1051f268u, 1.0f);
    detail::writeGuest<f32>(0x1051f2d0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffff2d0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f2a4u, 1.0f);
    detail::writeGuest<f32>(0x1051f2a8u, 0.0f);
    detail::writeGuest<f32>(0x1051f274u, 1.0f);
    detail::writeGuest<f32>(0x1051f278u, 1.0f);
    detail::writeGuest<f32>(0x1051f260u, 1.0f);
    detail::writeGuest<f32>(0x1051f264u, 1.0f);
    detail::writeGuest<f32>(0x1051f258u, 0.5f);
    detail::writeGuest<f32>(0x1051f2acu, 1.0f);
    detail::writeGuest<f32>(0x1051f254u, 0.5f);
    detail::writeGuest<f32>(0x1051f28cu, 1.0f);
    detail::writeGuest<f32>(0x1051f280u, 1.0f);
    detail::writeGuest<f32>(0x1051f288u, 0.0f);
    detail::writeGuest<f32>(0x1051f2a0u, 0.0f);
    detail::writeGuest<f32>(0x1051f284u, 0.0f);
    detail::writeGuest<f32>(0x1051f2b0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffff2b0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051f2e0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffff2e0u);
    detail::writeGuest<f32>(0x1051f250u, 0.5f);
    detail::writeGuest<f32>(0x1051f32cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f338u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f340u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffff340u);
    detail::writeGuest<f32>(0x1051f31cu, 0.5f);
    detail::writeGuest<f32>(0x1051f358u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f310u, 1.0f);
    detail::writeGuest<f32>(0x1051f314u, 0.0f);
    detail::writeGuest<f32>(0x1051f318u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051f354u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f350u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051f334u, 1.0f);
    detail::writeGuest<f32>(0x1051f330u, 0.0f);
    detail::writeGuest<f32>(0x1051f33cu, 0.5f);
    detail::writeGuest<f32>(0x1051f2fcu, 0.5f);
    detail::writeGuest<f32>(0x1051f2f0u, 1.0f);
    detail::writeGuest<f32>(0x1051f2f4u, 1.0f);
    detail::writeGuest<f32>(0x1051f2f8u, 0.0f);
    detail::writeGuest<f32>(0x1051f328u, 1.0f);
    detail::writeGuest<f32>(0x1051f324u, 1.0f);
    detail::writeGuest<f32>(0x1051f320u, 0.0f);
    detail::writeGuest<f32>(0x1051f30cu, 1.0f);
    detail::writeGuest<f32>(0x1051f300u, 1.0f);
    detail::writeGuest<f32>(0x1051f308u, 1.0f);
    detail::writeGuest<f32>(0x1051f304u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce069c, &action_helper_02ce069c);

ksys::act::ai::ActionBase* action_helper_02ce11c0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051f370u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffff370u);
    detail::writeGuest<f32>(0x1051f364u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051f36cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051f360u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051f368u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f390u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffff390u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051f36du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051f380u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffff380u);
    detail::writeGuest<f32>(0x1051f3acu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f3bcu, 1.0f);
    detail::writeGuest<f32>(0x1051f3e4u, 0.0f);
    detail::writeGuest<f32>(0x1051f3e0u, 1.0f);
    detail::writeGuest<f32>(0x1051f3ccu, 0.5f);
    detail::writeGuest<u32>(0x1051f35cu, 0x0u);
    detail::writeGuest<f32>(0x1051f3e8u, 0.0f);
    detail::writeGuest<f32>(0x1051f3ecu, 0.5f);
    detail::writeGuest<f32>(0x1051f410u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffff410u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f3c0u, 1.0f);
    detail::writeGuest<f32>(0x1051f3b8u, 1.0f);
    detail::writeGuest<f32>(0x1051f420u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffff420u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f3f4u, 1.0f);
    detail::writeGuest<f32>(0x1051f3f8u, 0.0f);
    detail::writeGuest<f32>(0x1051f3c4u, 1.0f);
    detail::writeGuest<f32>(0x1051f3c8u, 1.0f);
    detail::writeGuest<f32>(0x1051f3b0u, 1.0f);
    detail::writeGuest<f32>(0x1051f3b4u, 1.0f);
    detail::writeGuest<f32>(0x1051f3a8u, 0.5f);
    detail::writeGuest<f32>(0x1051f3fcu, 1.0f);
    detail::writeGuest<f32>(0x1051f3a4u, 0.5f);
    detail::writeGuest<f32>(0x1051f3dcu, 1.0f);
    detail::writeGuest<f32>(0x1051f3d0u, 1.0f);
    detail::writeGuest<f32>(0x1051f3d8u, 0.0f);
    detail::writeGuest<f32>(0x1051f3f0u, 0.0f);
    detail::writeGuest<f32>(0x1051f3d4u, 0.0f);
    detail::writeGuest<f32>(0x1051f400u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffff400u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051f430u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffff430u);
    detail::writeGuest<f32>(0x1051f3a0u, 0.5f);
    detail::writeGuest<f32>(0x1051f47cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f488u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f490u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffff490u);
    detail::writeGuest<f32>(0x1051f46cu, 0.5f);
    detail::writeGuest<f32>(0x1051f4a8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f460u, 1.0f);
    detail::writeGuest<f32>(0x1051f464u, 0.0f);
    detail::writeGuest<f32>(0x1051f468u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051f4a4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f4a0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051f484u, 1.0f);
    detail::writeGuest<f32>(0x1051f480u, 0.0f);
    detail::writeGuest<f32>(0x1051f48cu, 0.5f);
    detail::writeGuest<f32>(0x1051f44cu, 0.5f);
    detail::writeGuest<f32>(0x1051f440u, 1.0f);
    detail::writeGuest<f32>(0x1051f444u, 1.0f);
    detail::writeGuest<f32>(0x1051f448u, 0.0f);
    detail::writeGuest<f32>(0x1051f478u, 1.0f);
    detail::writeGuest<f32>(0x1051f474u, 1.0f);
    detail::writeGuest<f32>(0x1051f470u, 0.0f);
    detail::writeGuest<f32>(0x1051f45cu, 1.0f);
    detail::writeGuest<f32>(0x1051f450u, 1.0f);
    detail::writeGuest<f32>(0x1051f458u, 1.0f);
    detail::writeGuest<f32>(0x1051f454u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce11c0, &action_helper_02ce11c0);

ksys::act::ai::ActionBase* action_helper_02ce1748(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051f4c0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffff4c0u);
    detail::writeGuest<f32>(0x1051f4b4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051f4bcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051f4b0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051f4b8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f4e0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffff4e0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051f4bdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051f4d0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffff4d0u);
    detail::writeGuest<f32>(0x1051f4fcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f50cu, 1.0f);
    detail::writeGuest<f32>(0x1051f534u, 0.0f);
    detail::writeGuest<f32>(0x1051f530u, 1.0f);
    detail::writeGuest<f32>(0x1051f51cu, 0.5f);
    detail::writeGuest<u32>(0x1051f4acu, 0x0u);
    detail::writeGuest<f32>(0x1051f538u, 0.0f);
    detail::writeGuest<f32>(0x1051f53cu, 0.5f);
    detail::writeGuest<f32>(0x1051f560u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffff560u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f510u, 1.0f);
    detail::writeGuest<f32>(0x1051f508u, 1.0f);
    detail::writeGuest<f32>(0x1051f570u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffff570u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f544u, 1.0f);
    detail::writeGuest<f32>(0x1051f548u, 0.0f);
    detail::writeGuest<f32>(0x1051f514u, 1.0f);
    detail::writeGuest<f32>(0x1051f518u, 1.0f);
    detail::writeGuest<f32>(0x1051f500u, 1.0f);
    detail::writeGuest<f32>(0x1051f504u, 1.0f);
    detail::writeGuest<f32>(0x1051f4f8u, 0.5f);
    detail::writeGuest<f32>(0x1051f54cu, 1.0f);
    detail::writeGuest<f32>(0x1051f4f4u, 0.5f);
    detail::writeGuest<f32>(0x1051f52cu, 1.0f);
    detail::writeGuest<f32>(0x1051f520u, 1.0f);
    detail::writeGuest<f32>(0x1051f528u, 0.0f);
    detail::writeGuest<f32>(0x1051f540u, 0.0f);
    detail::writeGuest<f32>(0x1051f524u, 0.0f);
    detail::writeGuest<f32>(0x1051f550u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffff550u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051f580u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffff580u);
    detail::writeGuest<f32>(0x1051f4f0u, 0.5f);
    detail::writeGuest<f32>(0x1051f5ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f5d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f5e0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffff5e0u);
    detail::writeGuest<f32>(0x1051f5bcu, 0.5f);
    detail::writeGuest<f32>(0x1051f5f8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f5b0u, 1.0f);
    detail::writeGuest<f32>(0x1051f5b4u, 0.0f);
    detail::writeGuest<f32>(0x1051f5b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051f5f4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f5f0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051f5d4u, 1.0f);
    detail::writeGuest<f32>(0x1051f5d0u, 0.0f);
    detail::writeGuest<f32>(0x1051f5dcu, 0.5f);
    detail::writeGuest<f32>(0x1051f59cu, 0.5f);
    detail::writeGuest<f32>(0x1051f590u, 1.0f);
    detail::writeGuest<f32>(0x1051f594u, 1.0f);
    detail::writeGuest<f32>(0x1051f598u, 0.0f);
    detail::writeGuest<f32>(0x1051f5c8u, 1.0f);
    detail::writeGuest<f32>(0x1051f5c4u, 1.0f);
    detail::writeGuest<f32>(0x1051f5c0u, 0.0f);
    detail::writeGuest<f32>(0x1051f5acu, 1.0f);
    detail::writeGuest<f32>(0x1051f5a0u, 1.0f);
    detail::writeGuest<f32>(0x1051f5a8u, 1.0f);
    detail::writeGuest<f32>(0x1051f5a4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce1748, &action_helper_02ce1748);

ksys::act::ai::ActionBase* action_helper_02ce1fc8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051f610u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffff610u);
    detail::writeGuest<f32>(0x1051f604u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051f60cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051f600u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051f608u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f630u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffff630u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051f60du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051f620u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffff620u);
    detail::writeGuest<f32>(0x1051f64cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f65cu, 1.0f);
    detail::writeGuest<f32>(0x1051f684u, 0.0f);
    detail::writeGuest<f32>(0x1051f680u, 1.0f);
    detail::writeGuest<f32>(0x1051f66cu, 0.5f);
    detail::writeGuest<u32>(0x1051f5fcu, 0x0u);
    detail::writeGuest<f32>(0x1051f688u, 0.0f);
    detail::writeGuest<f32>(0x1051f68cu, 0.5f);
    detail::writeGuest<f32>(0x1051f6b0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffff6b0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f660u, 1.0f);
    detail::writeGuest<f32>(0x1051f658u, 1.0f);
    detail::writeGuest<f32>(0x1051f6c0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffff6c0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f694u, 1.0f);
    detail::writeGuest<f32>(0x1051f698u, 0.0f);
    detail::writeGuest<f32>(0x1051f664u, 1.0f);
    detail::writeGuest<f32>(0x1051f668u, 1.0f);
    detail::writeGuest<f32>(0x1051f650u, 1.0f);
    detail::writeGuest<f32>(0x1051f654u, 1.0f);
    detail::writeGuest<f32>(0x1051f648u, 0.5f);
    detail::writeGuest<f32>(0x1051f69cu, 1.0f);
    detail::writeGuest<f32>(0x1051f644u, 0.5f);
    detail::writeGuest<f32>(0x1051f67cu, 1.0f);
    detail::writeGuest<f32>(0x1051f670u, 1.0f);
    detail::writeGuest<f32>(0x1051f678u, 0.0f);
    detail::writeGuest<f32>(0x1051f690u, 0.0f);
    detail::writeGuest<f32>(0x1051f674u, 0.0f);
    detail::writeGuest<f32>(0x1051f6a0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffff6a0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051f6d0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffff6d0u);
    detail::writeGuest<f32>(0x1051f640u, 0.5f);
    detail::writeGuest<f32>(0x1051f71cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f728u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f730u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffff730u);
    detail::writeGuest<f32>(0x1051f70cu, 0.5f);
    detail::writeGuest<f32>(0x1051f748u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f700u, 1.0f);
    detail::writeGuest<f32>(0x1051f704u, 0.0f);
    detail::writeGuest<f32>(0x1051f708u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051f744u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f740u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051f724u, 1.0f);
    detail::writeGuest<f32>(0x1051f720u, 0.0f);
    detail::writeGuest<f32>(0x1051f72cu, 0.5f);
    detail::writeGuest<f32>(0x1051f6ecu, 0.5f);
    detail::writeGuest<f32>(0x1051f6e0u, 1.0f);
    detail::writeGuest<f32>(0x1051f6e4u, 1.0f);
    detail::writeGuest<f32>(0x1051f6e8u, 0.0f);
    detail::writeGuest<f32>(0x1051f718u, 1.0f);
    detail::writeGuest<f32>(0x1051f714u, 1.0f);
    detail::writeGuest<f32>(0x1051f710u, 0.0f);
    detail::writeGuest<f32>(0x1051f6fcu, 1.0f);
    detail::writeGuest<f32>(0x1051f6f0u, 1.0f);
    detail::writeGuest<f32>(0x1051f6f8u, 1.0f);
    detail::writeGuest<f32>(0x1051f6f4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce1fc8, &action_helper_02ce1fc8);

ksys::act::ai::ActionBase* action_helper_02ce2918(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051f760u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffff760u);
    detail::writeGuest<f32>(0x1051f754u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051f75cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051f750u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051f758u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f780u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffff780u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051f75du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051f770u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffff770u);
    detail::writeGuest<f32>(0x1051f79cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f7acu, 1.0f);
    detail::writeGuest<f32>(0x1051f7d4u, 0.0f);
    detail::writeGuest<f32>(0x1051f7d0u, 1.0f);
    detail::writeGuest<f32>(0x1051f7bcu, 0.5f);
    detail::writeGuest<u32>(0x1051f74cu, 0x0u);
    detail::writeGuest<f32>(0x1051f7d8u, 0.0f);
    detail::writeGuest<f32>(0x1051f7dcu, 0.5f);
    detail::writeGuest<f32>(0x1051f800u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffff800u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f7b0u, 1.0f);
    detail::writeGuest<f32>(0x1051f7a8u, 1.0f);
    detail::writeGuest<f32>(0x1051f810u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffff810u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f7e4u, 1.0f);
    detail::writeGuest<f32>(0x1051f7e8u, 0.0f);
    detail::writeGuest<f32>(0x1051f7b4u, 1.0f);
    detail::writeGuest<f32>(0x1051f7b8u, 1.0f);
    detail::writeGuest<f32>(0x1051f7a0u, 1.0f);
    detail::writeGuest<f32>(0x1051f7a4u, 1.0f);
    detail::writeGuest<f32>(0x1051f798u, 0.5f);
    detail::writeGuest<f32>(0x1051f7ecu, 1.0f);
    detail::writeGuest<f32>(0x1051f794u, 0.5f);
    detail::writeGuest<f32>(0x1051f7ccu, 1.0f);
    detail::writeGuest<f32>(0x1051f7c0u, 1.0f);
    detail::writeGuest<f32>(0x1051f7c8u, 0.0f);
    detail::writeGuest<f32>(0x1051f7e0u, 0.0f);
    detail::writeGuest<f32>(0x1051f7c4u, 0.0f);
    detail::writeGuest<f32>(0x1051f7f0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffff7f0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051f820u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffff820u);
    detail::writeGuest<f32>(0x1051f790u, 0.5f);
    detail::writeGuest<f32>(0x1051f86cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f878u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f880u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffff880u);
    detail::writeGuest<f32>(0x1051f85cu, 0.5f);
    detail::writeGuest<f32>(0x1051f898u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f850u, 1.0f);
    detail::writeGuest<f32>(0x1051f854u, 0.0f);
    detail::writeGuest<f32>(0x1051f858u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051f894u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f890u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051f874u, 1.0f);
    detail::writeGuest<f32>(0x1051f870u, 0.0f);
    detail::writeGuest<f32>(0x1051f87cu, 0.5f);
    detail::writeGuest<f32>(0x1051f83cu, 0.5f);
    detail::writeGuest<f32>(0x1051f830u, 1.0f);
    detail::writeGuest<f32>(0x1051f834u, 1.0f);
    detail::writeGuest<f32>(0x1051f838u, 0.0f);
    detail::writeGuest<f32>(0x1051f868u, 1.0f);
    detail::writeGuest<f32>(0x1051f864u, 1.0f);
    detail::writeGuest<f32>(0x1051f860u, 0.0f);
    detail::writeGuest<f32>(0x1051f84cu, 1.0f);
    detail::writeGuest<f32>(0x1051f840u, 1.0f);
    detail::writeGuest<f32>(0x1051f848u, 1.0f);
    detail::writeGuest<f32>(0x1051f844u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce2918, &action_helper_02ce2918);

ksys::act::ai::ActionBase* action_helper_02ce3004(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051f8b0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffff8b0u);
    detail::writeGuest<f32>(0x1051f8a4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051f8acu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051f8a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051f8a8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f8d0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffff8d0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051f8adu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051f8c0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffff8c0u);
    detail::writeGuest<f32>(0x1051f8ecu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f8fcu, 1.0f);
    detail::writeGuest<f32>(0x1051f924u, 0.0f);
    detail::writeGuest<f32>(0x1051f920u, 1.0f);
    detail::writeGuest<f32>(0x1051f90cu, 0.5f);
    detail::writeGuest<u32>(0x1051f89cu, 0x0u);
    detail::writeGuest<f32>(0x1051f928u, 0.0f);
    detail::writeGuest<f32>(0x1051f92cu, 0.5f);
    detail::writeGuest<f32>(0x1051f950u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffff950u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f900u, 1.0f);
    detail::writeGuest<f32>(0x1051f8f8u, 1.0f);
    detail::writeGuest<f32>(0x1051f960u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffff960u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f934u, 1.0f);
    detail::writeGuest<f32>(0x1051f938u, 0.0f);
    detail::writeGuest<f32>(0x1051f904u, 1.0f);
    detail::writeGuest<f32>(0x1051f908u, 1.0f);
    detail::writeGuest<f32>(0x1051f8f0u, 1.0f);
    detail::writeGuest<f32>(0x1051f8f4u, 1.0f);
    detail::writeGuest<f32>(0x1051f8e8u, 0.5f);
    detail::writeGuest<f32>(0x1051f93cu, 1.0f);
    detail::writeGuest<f32>(0x1051f8e4u, 0.5f);
    detail::writeGuest<f32>(0x1051f91cu, 1.0f);
    detail::writeGuest<f32>(0x1051f910u, 1.0f);
    detail::writeGuest<f32>(0x1051f918u, 0.0f);
    detail::writeGuest<f32>(0x1051f930u, 0.0f);
    detail::writeGuest<f32>(0x1051f914u, 0.0f);
    detail::writeGuest<f32>(0x1051f940u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffff940u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051f970u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffff970u);
    detail::writeGuest<f32>(0x1051f8e0u, 0.5f);
    detail::writeGuest<f32>(0x1051f9bcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051f9c8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051f9d0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffff9d0u);
    detail::writeGuest<f32>(0x1051f9acu, 0.5f);
    detail::writeGuest<f32>(0x1051f9e8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f9a0u, 1.0f);
    detail::writeGuest<f32>(0x1051f9a4u, 0.0f);
    detail::writeGuest<f32>(0x1051f9a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051f9e4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051f9e0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051f9c4u, 1.0f);
    detail::writeGuest<f32>(0x1051f9c0u, 0.0f);
    detail::writeGuest<f32>(0x1051f9ccu, 0.5f);
    detail::writeGuest<f32>(0x1051f98cu, 0.5f);
    detail::writeGuest<f32>(0x1051f980u, 1.0f);
    detail::writeGuest<f32>(0x1051f984u, 1.0f);
    detail::writeGuest<f32>(0x1051f988u, 0.0f);
    detail::writeGuest<f32>(0x1051f9b8u, 1.0f);
    detail::writeGuest<f32>(0x1051f9b4u, 1.0f);
    detail::writeGuest<f32>(0x1051f9b0u, 0.0f);
    detail::writeGuest<f32>(0x1051f99cu, 1.0f);
    detail::writeGuest<f32>(0x1051f990u, 1.0f);
    detail::writeGuest<f32>(0x1051f998u, 1.0f);
    detail::writeGuest<f32>(0x1051f994u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce3004, &action_helper_02ce3004);

ksys::act::ai::ActionBase* action_helper_02ce4ba0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051fa00u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffffa00u);
    detail::writeGuest<f32>(0x1051f9f4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051f9fcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051f9f0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051f9f8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fa20u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffffa20u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051f9fdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051fa10u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffffa10u);
    detail::writeGuest<f32>(0x1051fa3cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fa4cu, 1.0f);
    detail::writeGuest<f32>(0x1051fa74u, 0.0f);
    detail::writeGuest<f32>(0x1051fa70u, 1.0f);
    detail::writeGuest<f32>(0x1051fa5cu, 0.5f);
    detail::writeGuest<u32>(0x1051f9ecu, 0x0u);
    detail::writeGuest<f32>(0x1051fa78u, 0.0f);
    detail::writeGuest<f32>(0x1051fa7cu, 0.5f);
    detail::writeGuest<f32>(0x1051faa0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffffaa0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fa50u, 1.0f);
    detail::writeGuest<f32>(0x1051fa48u, 1.0f);
    detail::writeGuest<f32>(0x1051fab0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffffab0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fa84u, 1.0f);
    detail::writeGuest<f32>(0x1051fa88u, 0.0f);
    detail::writeGuest<f32>(0x1051fa54u, 1.0f);
    detail::writeGuest<f32>(0x1051fa58u, 1.0f);
    detail::writeGuest<f32>(0x1051fa40u, 1.0f);
    detail::writeGuest<f32>(0x1051fa44u, 1.0f);
    detail::writeGuest<f32>(0x1051fa38u, 0.5f);
    detail::writeGuest<f32>(0x1051fa8cu, 1.0f);
    detail::writeGuest<f32>(0x1051fa34u, 0.5f);
    detail::writeGuest<f32>(0x1051fa6cu, 1.0f);
    detail::writeGuest<f32>(0x1051fa60u, 1.0f);
    detail::writeGuest<f32>(0x1051fa68u, 0.0f);
    detail::writeGuest<f32>(0x1051fa80u, 0.0f);
    detail::writeGuest<f32>(0x1051fa64u, 0.0f);
    detail::writeGuest<f32>(0x1051fa90u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffffa90u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051fac0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffffac0u);
    detail::writeGuest<f32>(0x1051fa30u, 0.5f);
    detail::writeGuest<f32>(0x1051fb0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fb18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fb20u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffffb20u);
    detail::writeGuest<f32>(0x1051fafcu, 0.5f);
    detail::writeGuest<f32>(0x1051fb38u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051faf0u, 1.0f);
    detail::writeGuest<f32>(0x1051faf4u, 0.0f);
    detail::writeGuest<f32>(0x1051faf8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051fb34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051fb30u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051fb14u, 1.0f);
    detail::writeGuest<f32>(0x1051fb10u, 0.0f);
    detail::writeGuest<f32>(0x1051fb1cu, 0.5f);
    detail::writeGuest<f32>(0x1051fadcu, 0.5f);
    detail::writeGuest<f32>(0x1051fad0u, 1.0f);
    detail::writeGuest<f32>(0x1051fad4u, 1.0f);
    detail::writeGuest<f32>(0x1051fad8u, 0.0f);
    detail::writeGuest<f32>(0x1051fb08u, 1.0f);
    detail::writeGuest<f32>(0x1051fb04u, 1.0f);
    detail::writeGuest<f32>(0x1051fb00u, 0.0f);
    detail::writeGuest<f32>(0x1051faecu, 1.0f);
    detail::writeGuest<f32>(0x1051fae0u, 1.0f);
    detail::writeGuest<f32>(0x1051fae8u, 1.0f);
    detail::writeGuest<f32>(0x1051fae4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce4ba0, &action_helper_02ce4ba0);

ksys::act::ai::ActionBase* action_helper_02ce54e0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051fb50u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffffb50u);
    detail::writeGuest<f32>(0x1051fb44u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051fb4cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051fb40u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051fb48u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fb70u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffffb70u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051fb4du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051fb60u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffffb60u);
    detail::writeGuest<f32>(0x1051fb8cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fb9cu, 1.0f);
    detail::writeGuest<f32>(0x1051fbc4u, 0.0f);
    detail::writeGuest<f32>(0x1051fbc0u, 1.0f);
    detail::writeGuest<f32>(0x1051fbacu, 0.5f);
    detail::writeGuest<u32>(0x1051fb3cu, 0x0u);
    detail::writeGuest<f32>(0x1051fbc8u, 0.0f);
    detail::writeGuest<f32>(0x1051fbccu, 0.5f);
    detail::writeGuest<f32>(0x1051fbf0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffffbf0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fba0u, 1.0f);
    detail::writeGuest<f32>(0x1051fb98u, 1.0f);
    detail::writeGuest<f32>(0x1051fc00u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffffc00u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fbd4u, 1.0f);
    detail::writeGuest<f32>(0x1051fbd8u, 0.0f);
    detail::writeGuest<f32>(0x1051fba4u, 1.0f);
    detail::writeGuest<f32>(0x1051fba8u, 1.0f);
    detail::writeGuest<f32>(0x1051fb90u, 1.0f);
    detail::writeGuest<f32>(0x1051fb94u, 1.0f);
    detail::writeGuest<f32>(0x1051fb88u, 0.5f);
    detail::writeGuest<f32>(0x1051fbdcu, 1.0f);
    detail::writeGuest<f32>(0x1051fb84u, 0.5f);
    detail::writeGuest<f32>(0x1051fbbcu, 1.0f);
    detail::writeGuest<f32>(0x1051fbb0u, 1.0f);
    detail::writeGuest<f32>(0x1051fbb8u, 0.0f);
    detail::writeGuest<f32>(0x1051fbd0u, 0.0f);
    detail::writeGuest<f32>(0x1051fbb4u, 0.0f);
    detail::writeGuest<f32>(0x1051fbe0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffffbe0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051fc10u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffffc10u);
    detail::writeGuest<f32>(0x1051fb80u, 0.5f);
    detail::writeGuest<f32>(0x1051fc5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fc68u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fc70u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffffc70u);
    detail::writeGuest<f32>(0x1051fc4cu, 0.5f);
    detail::writeGuest<f32>(0x1051fc88u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051fc40u, 1.0f);
    detail::writeGuest<f32>(0x1051fc44u, 0.0f);
    detail::writeGuest<f32>(0x1051fc48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051fc84u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051fc80u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051fc64u, 1.0f);
    detail::writeGuest<f32>(0x1051fc60u, 0.0f);
    detail::writeGuest<f32>(0x1051fc6cu, 0.5f);
    detail::writeGuest<f32>(0x1051fc2cu, 0.5f);
    detail::writeGuest<f32>(0x1051fc20u, 1.0f);
    detail::writeGuest<f32>(0x1051fc24u, 1.0f);
    detail::writeGuest<f32>(0x1051fc28u, 0.0f);
    detail::writeGuest<f32>(0x1051fc58u, 1.0f);
    detail::writeGuest<f32>(0x1051fc54u, 1.0f);
    detail::writeGuest<f32>(0x1051fc50u, 0.0f);
    detail::writeGuest<f32>(0x1051fc3cu, 1.0f);
    detail::writeGuest<f32>(0x1051fc30u, 1.0f);
    detail::writeGuest<f32>(0x1051fc38u, 1.0f);
    detail::writeGuest<f32>(0x1051fc34u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce54e0, &action_helper_02ce54e0);

ksys::act::ai::ActionBase* action_helper_02ce680c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051fca0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffffca0u);
    detail::writeGuest<f32>(0x1051fc94u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051fc9cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051fc90u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051fc98u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fcc0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffffcc0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051fc9du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051fcb0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffffcb0u);
    detail::writeGuest<f32>(0x1051fcdcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fcecu, 1.0f);
    detail::writeGuest<f32>(0x1051fd14u, 0.0f);
    detail::writeGuest<f32>(0x1051fd10u, 1.0f);
    detail::writeGuest<f32>(0x1051fcfcu, 0.5f);
    detail::writeGuest<u32>(0x1051fc8cu, 0x0u);
    detail::writeGuest<f32>(0x1051fd18u, 0.0f);
    detail::writeGuest<f32>(0x1051fd1cu, 0.5f);
    detail::writeGuest<f32>(0x1051fd40u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffffd40u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fcf0u, 1.0f);
    detail::writeGuest<f32>(0x1051fce8u, 1.0f);
    detail::writeGuest<f32>(0x1051fd50u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffffd50u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fd24u, 1.0f);
    detail::writeGuest<f32>(0x1051fd28u, 0.0f);
    detail::writeGuest<f32>(0x1051fcf4u, 1.0f);
    detail::writeGuest<f32>(0x1051fcf8u, 1.0f);
    detail::writeGuest<f32>(0x1051fce0u, 1.0f);
    detail::writeGuest<f32>(0x1051fce4u, 1.0f);
    detail::writeGuest<f32>(0x1051fcd8u, 0.5f);
    detail::writeGuest<f32>(0x1051fd2cu, 1.0f);
    detail::writeGuest<f32>(0x1051fcd4u, 0.5f);
    detail::writeGuest<f32>(0x1051fd0cu, 1.0f);
    detail::writeGuest<f32>(0x1051fd00u, 1.0f);
    detail::writeGuest<f32>(0x1051fd08u, 0.0f);
    detail::writeGuest<f32>(0x1051fd20u, 0.0f);
    detail::writeGuest<f32>(0x1051fd04u, 0.0f);
    detail::writeGuest<f32>(0x1051fd30u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffffd30u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051fd60u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffffd60u);
    detail::writeGuest<f32>(0x1051fcd0u, 0.5f);
    detail::writeGuest<f32>(0x1051fdacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fdb8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fdc0u, 0.0f);
    u32 val_8 = (0x10520000u + 0xfffffdc0u);
    detail::writeGuest<f32>(0x1051fd9cu, 0.5f);
    detail::writeGuest<f32>(0x1051fdd8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051fd90u, 1.0f);
    detail::writeGuest<f32>(0x1051fd94u, 0.0f);
    detail::writeGuest<f32>(0x1051fd98u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051fdd4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051fdd0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051fdb4u, 1.0f);
    detail::writeGuest<f32>(0x1051fdb0u, 0.0f);
    detail::writeGuest<f32>(0x1051fdbcu, 0.5f);
    detail::writeGuest<f32>(0x1051fd7cu, 0.5f);
    detail::writeGuest<f32>(0x1051fd70u, 1.0f);
    detail::writeGuest<f32>(0x1051fd74u, 1.0f);
    detail::writeGuest<f32>(0x1051fd78u, 0.0f);
    detail::writeGuest<f32>(0x1051fda8u, 1.0f);
    detail::writeGuest<f32>(0x1051fda4u, 1.0f);
    detail::writeGuest<f32>(0x1051fda0u, 0.0f);
    detail::writeGuest<f32>(0x1051fd8cu, 1.0f);
    detail::writeGuest<f32>(0x1051fd80u, 1.0f);
    detail::writeGuest<f32>(0x1051fd88u, 1.0f);
    detail::writeGuest<f32>(0x1051fd84u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce680c, &action_helper_02ce680c);

ksys::act::ai::ActionBase* action_helper_02ce6c64(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051fdf0u, 0.0f);
    u32 val_1 = (0x10520000u + 0xfffffdf0u);
    detail::writeGuest<f32>(0x1051fde4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051fdecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051fde0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051fde8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fe10u, 0.5f);
    u32 val_2 = (0x10520000u + 0xfffffe10u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051fdedu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051fe00u, 0.0f);
    u32 val_3 = (0x10520000u + 0xfffffe00u);
    detail::writeGuest<f32>(0x1051fe2cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051fe3cu, 1.0f);
    detail::writeGuest<f32>(0x1051fe64u, 0.0f);
    detail::writeGuest<f32>(0x1051fe60u, 1.0f);
    detail::writeGuest<f32>(0x1051fe4cu, 0.5f);
    detail::writeGuest<u32>(0x1051fddcu, 0x0u);
    detail::writeGuest<f32>(0x1051fe68u, 0.0f);
    detail::writeGuest<f32>(0x1051fe6cu, 0.5f);
    detail::writeGuest<f32>(0x1051fe90u, 0.0f);
    u32 val_4 = (0x10520000u + 0xfffffe90u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fe40u, 1.0f);
    detail::writeGuest<f32>(0x1051fe38u, 1.0f);
    detail::writeGuest<f32>(0x1051fea0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffffea0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051fe74u, 1.0f);
    detail::writeGuest<f32>(0x1051fe78u, 0.0f);
    detail::writeGuest<f32>(0x1051fe44u, 1.0f);
    detail::writeGuest<f32>(0x1051fe48u, 1.0f);
    detail::writeGuest<f32>(0x1051fe30u, 1.0f);
    detail::writeGuest<f32>(0x1051fe34u, 1.0f);
    detail::writeGuest<f32>(0x1051fe28u, 0.5f);
    detail::writeGuest<f32>(0x1051fe7cu, 1.0f);
    detail::writeGuest<f32>(0x1051fe24u, 0.5f);
    detail::writeGuest<f32>(0x1051fe5cu, 1.0f);
    detail::writeGuest<f32>(0x1051fe50u, 1.0f);
    detail::writeGuest<f32>(0x1051fe58u, 0.0f);
    detail::writeGuest<f32>(0x1051fe70u, 0.0f);
    detail::writeGuest<f32>(0x1051fe54u, 0.0f);
    detail::writeGuest<f32>(0x1051fe80u, 0.0f);
    u32 val_6 = (0x10520000u + 0xfffffe80u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051feb0u, 1.0f);
    u32 val_7 = (0x10520000u + 0xfffffeb0u);
    detail::writeGuest<f32>(0x1051fe20u, 0.5f);
    detail::writeGuest<f32>(0x1051fefcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ff08u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ff10u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffff10u);
    detail::writeGuest<f32>(0x1051feecu, 0.5f);
    detail::writeGuest<f32>(0x1051ff28u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051fee0u, 1.0f);
    detail::writeGuest<f32>(0x1051fee4u, 0.0f);
    detail::writeGuest<f32>(0x1051fee8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051ff24u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051ff20u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051ff04u, 1.0f);
    detail::writeGuest<f32>(0x1051ff00u, 0.0f);
    detail::writeGuest<f32>(0x1051ff0cu, 0.5f);
    detail::writeGuest<f32>(0x1051feccu, 0.5f);
    detail::writeGuest<f32>(0x1051fec0u, 1.0f);
    detail::writeGuest<f32>(0x1051fec4u, 1.0f);
    detail::writeGuest<f32>(0x1051fec8u, 0.0f);
    detail::writeGuest<f32>(0x1051fef8u, 1.0f);
    detail::writeGuest<f32>(0x1051fef4u, 1.0f);
    detail::writeGuest<f32>(0x1051fef0u, 0.0f);
    detail::writeGuest<f32>(0x1051fedcu, 1.0f);
    detail::writeGuest<f32>(0x1051fed0u, 1.0f);
    detail::writeGuest<f32>(0x1051fed8u, 1.0f);
    detail::writeGuest<f32>(0x1051fed4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce6c64, &action_helper_02ce6c64);

ksys::act::ai::ActionBase* action_helper_02ce7820(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051ff40u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffff40u);
    detail::writeGuest<f32>(0x1051ff34u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051ff3cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051ff30u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051ff38u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ff60u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffff60u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051ff3du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051ff50u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffff50u);
    detail::writeGuest<f32>(0x1051ff7cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051ff8cu, 1.0f);
    detail::writeGuest<f32>(0x1051ffb4u, 0.0f);
    detail::writeGuest<f32>(0x1051ffb0u, 1.0f);
    detail::writeGuest<f32>(0x1051ff9cu, 0.5f);
    detail::writeGuest<u32>(0x1051ff2cu, 0x0u);
    detail::writeGuest<f32>(0x1051ffb8u, 0.0f);
    detail::writeGuest<f32>(0x1051ffbcu, 0.5f);
    detail::writeGuest<f32>(0x1051ffe0u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffffe0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ff90u, 1.0f);
    detail::writeGuest<f32>(0x1051ff88u, 1.0f);
    detail::writeGuest<f32>(0x1051fff0u, 0.0f);
    u32 val_5 = (0x10520000u + 0xfffffff0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051ffc4u, 1.0f);
    detail::writeGuest<f32>(0x1051ffc8u, 0.0f);
    detail::writeGuest<f32>(0x1051ff94u, 1.0f);
    detail::writeGuest<f32>(0x1051ff98u, 1.0f);
    detail::writeGuest<f32>(0x1051ff80u, 1.0f);
    detail::writeGuest<f32>(0x1051ff84u, 1.0f);
    detail::writeGuest<f32>(0x1051ff78u, 0.5f);
    detail::writeGuest<f32>(0x1051ffccu, 1.0f);
    detail::writeGuest<f32>(0x1051ff74u, 0.5f);
    detail::writeGuest<f32>(0x1051ffacu, 1.0f);
    detail::writeGuest<f32>(0x1051ffa0u, 1.0f);
    detail::writeGuest<f32>(0x1051ffa8u, 0.0f);
    detail::writeGuest<f32>(0x1051ffc0u, 0.0f);
    detail::writeGuest<f32>(0x1051ffa4u, 0.0f);
    detail::writeGuest<f32>(0x1051ffd0u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffffd0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10520000u, 1.0f);
    u32 val_7 = (0x10520000u + 0x0u);
    detail::writeGuest<f32>(0x1051ff70u, 0.5f);
    detail::writeGuest<f32>(0x1052004cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520058u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520060u, 0.0f);
    u32 val_8 = (0x10520000u + 0x60u);
    detail::writeGuest<f32>(0x1052003cu, 0.5f);
    detail::writeGuest<f32>(0x10520078u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520030u, 1.0f);
    detail::writeGuest<f32>(0x10520034u, 0.0f);
    detail::writeGuest<f32>(0x10520038u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10520074u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520070u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10520054u, 1.0f);
    detail::writeGuest<f32>(0x10520050u, 0.0f);
    detail::writeGuest<f32>(0x1052005cu, 0.5f);
    detail::writeGuest<f32>(0x1052001cu, 0.5f);
    detail::writeGuest<f32>(0x10520010u, 1.0f);
    detail::writeGuest<f32>(0x10520014u, 1.0f);
    detail::writeGuest<f32>(0x10520018u, 0.0f);
    detail::writeGuest<f32>(0x10520048u, 1.0f);
    detail::writeGuest<f32>(0x10520044u, 1.0f);
    detail::writeGuest<f32>(0x10520040u, 0.0f);
    detail::writeGuest<f32>(0x1052002cu, 1.0f);
    detail::writeGuest<f32>(0x10520020u, 1.0f);
    detail::writeGuest<f32>(0x10520028u, 1.0f);
    detail::writeGuest<f32>(0x10520024u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce7820, &action_helper_02ce7820);

ksys::act::ai::ActionBase* action_helper_02ce9430(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10520090u, 0.0f);
    u32 val_1 = (0x10520000u + 0x90u);
    detail::writeGuest<f32>(0x10520084u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1052008cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10520080u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10520088u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105200b0u, 0.5f);
    u32 val_2 = (0x10520000u + 0xb0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1052008du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105200a0u, 0.0f);
    u32 val_3 = (0x10520000u + 0xa0u);
    detail::writeGuest<f32>(0x105200ccu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105200dcu, 1.0f);
    detail::writeGuest<f32>(0x10520104u, 0.0f);
    detail::writeGuest<f32>(0x10520100u, 1.0f);
    detail::writeGuest<f32>(0x105200ecu, 0.5f);
    detail::writeGuest<u32>(0x1052007cu, 0x0u);
    detail::writeGuest<f32>(0x10520108u, 0.0f);
    detail::writeGuest<f32>(0x1052010cu, 0.5f);
    detail::writeGuest<f32>(0x10520130u, 0.0f);
    u32 val_4 = (0x10520000u + 0x130u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105200e0u, 1.0f);
    detail::writeGuest<f32>(0x105200d8u, 1.0f);
    detail::writeGuest<f32>(0x10520140u, 0.0f);
    u32 val_5 = (0x10520000u + 0x140u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520114u, 1.0f);
    detail::writeGuest<f32>(0x10520118u, 0.0f);
    detail::writeGuest<f32>(0x105200e4u, 1.0f);
    detail::writeGuest<f32>(0x105200e8u, 1.0f);
    detail::writeGuest<f32>(0x105200d0u, 1.0f);
    detail::writeGuest<f32>(0x105200d4u, 1.0f);
    detail::writeGuest<f32>(0x105200c8u, 0.5f);
    detail::writeGuest<f32>(0x1052011cu, 1.0f);
    detail::writeGuest<f32>(0x105200c4u, 0.5f);
    detail::writeGuest<f32>(0x105200fcu, 1.0f);
    detail::writeGuest<f32>(0x105200f0u, 1.0f);
    detail::writeGuest<f32>(0x105200f8u, 0.0f);
    detail::writeGuest<f32>(0x10520110u, 0.0f);
    detail::writeGuest<f32>(0x105200f4u, 0.0f);
    detail::writeGuest<f32>(0x10520120u, 0.0f);
    u32 val_6 = (0x10520000u + 0x120u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10520150u, 1.0f);
    u32 val_7 = (0x10520000u + 0x150u);
    detail::writeGuest<f32>(0x105200c0u, 0.5f);
    detail::writeGuest<f32>(0x1052019cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105201a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105201b0u, 0.0f);
    u32 val_8 = (0x10520000u + 0x1b0u);
    detail::writeGuest<f32>(0x1052018cu, 0.5f);
    detail::writeGuest<f32>(0x105201c8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520180u, 1.0f);
    detail::writeGuest<f32>(0x10520184u, 0.0f);
    detail::writeGuest<f32>(0x10520188u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105201c4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105201c0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105201a4u, 1.0f);
    detail::writeGuest<f32>(0x105201a0u, 0.0f);
    detail::writeGuest<f32>(0x105201acu, 0.5f);
    detail::writeGuest<f32>(0x1052016cu, 0.5f);
    detail::writeGuest<f32>(0x10520160u, 1.0f);
    detail::writeGuest<f32>(0x10520164u, 1.0f);
    detail::writeGuest<f32>(0x10520168u, 0.0f);
    detail::writeGuest<f32>(0x10520198u, 1.0f);
    detail::writeGuest<f32>(0x10520194u, 1.0f);
    detail::writeGuest<f32>(0x10520190u, 0.0f);
    detail::writeGuest<f32>(0x1052017cu, 1.0f);
    detail::writeGuest<f32>(0x10520170u, 1.0f);
    detail::writeGuest<f32>(0x10520178u, 1.0f);
    detail::writeGuest<f32>(0x10520174u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ce9430, &action_helper_02ce9430);

ksys::act::ai::ActionBase* action_helper_02cea400(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105201e0u, 0.0f);
    u32 val_1 = (0x10520000u + 0x1e0u);
    detail::writeGuest<f32>(0x105201d4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105201dcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105201d0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105201d8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520200u, 0.5f);
    u32 val_2 = (0x10520000u + 0x200u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105201ddu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105201f0u, 0.0f);
    u32 val_3 = (0x10520000u + 0x1f0u);
    detail::writeGuest<f32>(0x1052021cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052022cu, 1.0f);
    detail::writeGuest<f32>(0x10520254u, 0.0f);
    detail::writeGuest<f32>(0x10520250u, 1.0f);
    detail::writeGuest<f32>(0x1052023cu, 0.5f);
    detail::writeGuest<u32>(0x105201ccu, 0x0u);
    detail::writeGuest<f32>(0x10520258u, 0.0f);
    detail::writeGuest<f32>(0x1052025cu, 0.5f);
    detail::writeGuest<f32>(0x10520280u, 0.0f);
    u32 val_4 = (0x10520000u + 0x280u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520230u, 1.0f);
    detail::writeGuest<f32>(0x10520228u, 1.0f);
    detail::writeGuest<f32>(0x10520290u, 0.0f);
    u32 val_5 = (0x10520000u + 0x290u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520264u, 1.0f);
    detail::writeGuest<f32>(0x10520268u, 0.0f);
    detail::writeGuest<f32>(0x10520234u, 1.0f);
    detail::writeGuest<f32>(0x10520238u, 1.0f);
    detail::writeGuest<f32>(0x10520220u, 1.0f);
    detail::writeGuest<f32>(0x10520224u, 1.0f);
    detail::writeGuest<f32>(0x10520218u, 0.5f);
    detail::writeGuest<f32>(0x1052026cu, 1.0f);
    detail::writeGuest<f32>(0x10520214u, 0.5f);
    detail::writeGuest<f32>(0x1052024cu, 1.0f);
    detail::writeGuest<f32>(0x10520240u, 1.0f);
    detail::writeGuest<f32>(0x10520248u, 0.0f);
    detail::writeGuest<f32>(0x10520260u, 0.0f);
    detail::writeGuest<f32>(0x10520244u, 0.0f);
    detail::writeGuest<f32>(0x10520270u, 0.0f);
    u32 val_6 = (0x10520000u + 0x270u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105202a0u, 1.0f);
    u32 val_7 = (0x10520000u + 0x2a0u);
    detail::writeGuest<f32>(0x10520210u, 0.5f);
    detail::writeGuest<f32>(0x105202ecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105202f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520300u, 0.0f);
    u32 val_8 = (0x10520000u + 0x300u);
    detail::writeGuest<f32>(0x105202dcu, 0.5f);
    detail::writeGuest<f32>(0x10520318u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105202d0u, 1.0f);
    detail::writeGuest<f32>(0x105202d4u, 0.0f);
    detail::writeGuest<f32>(0x105202d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10520314u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520310u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105202f4u, 1.0f);
    detail::writeGuest<f32>(0x105202f0u, 0.0f);
    detail::writeGuest<f32>(0x105202fcu, 0.5f);
    detail::writeGuest<f32>(0x105202bcu, 0.5f);
    detail::writeGuest<f32>(0x105202b0u, 1.0f);
    detail::writeGuest<f32>(0x105202b4u, 1.0f);
    detail::writeGuest<f32>(0x105202b8u, 0.0f);
    detail::writeGuest<f32>(0x105202e8u, 1.0f);
    detail::writeGuest<f32>(0x105202e4u, 1.0f);
    detail::writeGuest<f32>(0x105202e0u, 0.0f);
    detail::writeGuest<f32>(0x105202ccu, 1.0f);
    detail::writeGuest<f32>(0x105202c0u, 1.0f);
    detail::writeGuest<f32>(0x105202c8u, 1.0f);
    detail::writeGuest<f32>(0x105202c4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cea400, &action_helper_02cea400);

ksys::act::ai::ActionBase* action_helper_02ceba28(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10520338u, 0.0f);
    u32 val_1 = (0x10520000u + 0x338u);
    detail::writeGuest<f32>(0x1052032cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10520334u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10520328u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10520330u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<f32>(0x10520358u, 0.5f);
    u32 val_2 = (0x10520000u + 0x358u);
    detail::writeGuest<u8>(0x10520335u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10520374u, 0.5f);
    detail::writeGuest<f32>(0x10520384u, 1.0f);
    detail::writeGuest<f32>(0x10520348u, 0.0f);
    u32 val_3 = (0x10520000u + 0x348u);
    detail::writeGuest<f32>(0x105203acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520394u, 0.5f);
    detail::writeGuest<f32>(0x105203a8u, 1.0f);
    detail::writeGuest<u32>(0x1052031cu, 0x0u);
    detail::writeGuest<f32>(0x105203b0u, 0.0f);
    detail::writeGuest<f32>(0x105203b4u, 0.5f);
    detail::writeGuest<f32>(0x105203d8u, 0.0f);
    u32 val_4 = (0x10520000u + 0x3d8u);
    detail::writeGuest<f32>(0x105203a4u, 1.0f);
    detail::writeGuest<f32>(0x10520398u, 1.0f);
    detail::writeGuest<f32>(0x105203c8u, 0.0f);
    u32 val_5 = (0x10520000u + 0x3c8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105203a0u, 0.0f);
    detail::writeGuest<f32>(0x1052039cu, 0.0f);
    detail::writeGuest<f32>(0x105203bcu, 1.0f);
    detail::writeGuest<f32>(0x105203c0u, 0.0f);
    detail::writeGuest<f32>(0x105203c4u, 1.0f);
    detail::writeGuest<f32>(0x105203b8u, 0.0f);
    detail::writeGuest<f32>(0x10520370u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1052036cu, 0.5f);
    detail::writeGuest<f32>(0x10520368u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeGuest<f32>(0x10520380u, 1.0f);
    detail::writeGuest<f32>(0x10520378u, 1.0f);
    detail::writeGuest<f32>(0x10520388u, 1.0f);
    detail::writeGuest<f32>(0x1052038cu, 1.0f);
    detail::writeGuest<f32>(0x10520390u, 1.0f);
    detail::writeGuest<f32>(0x105203f8u, 1.0f);
    u32 val_6 = (0x10520000u + 0x3f8u);
    detail::writeGuest<f32>(0x1052037cu, 1.0f);
    detail::writeGuest<f32>(0x105203e8u, 0.0f);
    u32 val_7 = (0x10520000u + 0x3e8u);
    detail::writeGuest<f32>(0x10520414u, 0.5f);
    detail::writeGuest<f32>(0x10520424u, 1.0f);
    detail::writeGuest<f32>(0x10520434u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520444u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10520458u, 0.0f);
    u32 val_8 = (0x10520000u + 0x458u);
    detail::writeGuest<f32>(0x10520450u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1052044cu, 1.0f);
    detail::writeGuest<f32>(0x1052043cu, 1.0f);
    detail::writeGuest<f32>(0x10520410u, 0.0f);
    detail::writeGuest<f32>(0x10520320u, 0.008726646f);
    detail::writeGuest<f32>(0x10520474u, 1.0f);
    u32 val_9 = (0x10520000u + 0x474u);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x10, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x14, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x18, 0.0f);
    detail::writeGuest<f32>(0x1052040cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x44, -1.0f);
    detail::writeGuest<f32>(0x10520448u, 0.0f);
    detail::writeGuest<f32>(0x10520454u, 0.5f);
    detail::writeGuest<f32>(0x10520470u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520430u, 1.0f);
    detail::writeGuest<f32>(0x10520428u, 1.0f);
    detail::writeGuest<f32>(0x10520440u, 1.0f);
    detail::writeGuest<f32>(0x10520438u, 0.0f);
    detail::writeGuest<f32>(0x1052046cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520468u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052042cu, 0.0f);
    detail::writeGuest<f32>(0x10520408u, 1.0f);
    detail::writeGuest<f32>(0x10520324u, 2.7925267f);
    detail::writeGuest<f32>(0x10520418u, 1.0f);
    detail::writeGuest<f32>(0x1052041cu, 0.0f);
    detail::writeGuest<f32>(0x10520420u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x24, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x30, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x38, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x3c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x40, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x20, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x1c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_9);
}
BOTW_EXPORT(0x02ceba28, &action_helper_02ceba28);

ksys::act::ai::ActionBase* action_helper_02cec0f4(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x7c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02cec0f4, &action_helper_02cec0f4);

ksys::act::ai::ActionBase* action_helper_02cec550(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    u32 res_3 = botw::abi::call<u32>(0x02e65bb8u, res_2);
    f32 ps0_4 = detail::readField<f32>(detail::globalPtr(res_3), 0x40);
    f32 ps1_5 = detail::readField<f32>(detail::globalPtr(res_3), 0x44);
    f32 ps0_6 = detail::readField<f32>(detail::globalPtr(res_3), 0x34);
    f32 ps1_7 = detail::readField<f32>(detail::globalPtr(res_3), 0x38);
    f32 ps0_8 = static_cast<f32>(static_cast<f64>(ps0_4) - static_cast<f64>(ps0_6));
    f32 ps1_9 = static_cast<f32>(static_cast<f64>(ps1_5) - static_cast<f64>(ps1_7));
    detail::writeField<f32>(stack_buf.ptr(), 0x24, ps0_8);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, ps1_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(res_3), 0x48);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_3), 0x3c);
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_10) - static_cast<f64>(fval_11));
    detail::writeField<f32>(param_p0, 0x18, 0.0f);
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_13);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_14);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_15);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_12);
    f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_16) * static_cast<f64>(fval_16));
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_19 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18), static_cast<f64>(fval_17)));
    detail::writeField<f32>(param_p0, 0x1c, fval_16);
    detail::writeField<f32>(param_p0, 0x14, fval_18);
    if (!(!((static_cast<f64>(fval_19) > static_cast<f64>(0.0f))))) {
        f64 dval_22 = (1.0 / std::sqrt(static_cast<f64>(fval_19)));
        f32 fval_23 = static_cast<f32>(dval_22 * dval_22);
        f32 fval_24 = static_cast<f32>(dval_22 * static_cast<f64>(0.5f));
        f32 fval_25 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_23), static_cast<f64>(fval_19), -(static_cast<f64>(3.0f))));
        f32 fval_26 = static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(fval_24));
        f32 fval_27 = detail::readField<f32>(param_p0, 0x1c);
        f32 ps0_28 = detail::readField<f32>(param_p0, 0x14);
        f32 ps1_29 = detail::readField<f32>(param_p0, 0x18);
        f32 fval_30 = static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(fval_26));
        f32 ps0_31 = static_cast<f32>(static_cast<f64>(ps0_28) * static_cast<f64>(fval_26));
        f32 ps1_32 = static_cast<f32>(static_cast<f64>(ps1_29) * static_cast<f64>(fval_26));
        detail::writeField<f32>(param_p0, 0x1c, fval_30);
        detail::writeField<f32>(param_p0, 0x14, ps0_31);
        detail::writeField<f32>(param_p0, 0x18, ps1_32);
    }
    u32 val_33 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_33), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_34);
    f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_33), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_35);
    f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_33), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_36);
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_37);
    f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_38);
    f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_41 = static_cast<f32>(static_cast<f64>(fval_39) * static_cast<f64>(fval_39));
    f32 fval_42 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_40), static_cast<f64>(fval_40), static_cast<f64>(fval_41)));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    if (!(!((static_cast<f64>(fval_42) > static_cast<f64>(0.0f))))) {
        f64 dval_45 = (1.0 / std::sqrt(static_cast<f64>(fval_42)));
        f32 fval_46 = static_cast<f32>(dval_45 * dval_45);
        f32 fval_47 = static_cast<f32>(dval_45 * static_cast<f64>(0.5f));
        f32 fval_48 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_46), static_cast<f64>(fval_42), -(static_cast<f64>(3.0f))));
        f32 fval_49 = static_cast<f32>(static_cast<f64>(fval_48) * static_cast<f64>(fval_47));
        f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_51 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_52 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_53 = static_cast<f32>(static_cast<f64>(fval_50) * static_cast<f64>(fval_49));
        f32 ps0_54 = static_cast<f32>(static_cast<f64>(ps0_51) * static_cast<f64>(fval_49));
        f32 ps1_55 = static_cast<f32>(static_cast<f64>(ps1_52) * static_cast<f64>(fval_49));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_53);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_54);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_55);
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(param_p0, 0x14), 0x10549de8u);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x40);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x20);
    u32 val_60 = detail::readField<u32>(param_p0, 0x0);
    u32 val_62 = detail::readField<u32>(detail::globalPtr(val_60), 0x394);
    botw::abi::call<void>(0x03713060u, val_62, 0x6u);
    u32 val_64 = detail::readField<u32>(param_p0, 0x0);
    botw::abi::call<void>(0x02d4ad40u, val_64, 0x101db9b8u, 0x1u, -1.0f);
    u32 val_66 = detail::readField<u32>(param_p0, 0x0);
    u32 val_67 = detail::readField<u32>(detail::globalPtr(val_66), 0x394);
    u32 res_68 = botw::abi::call<u32>(0x037130a8u, val_67, 0x0u, 0x1u);
    u32 mval_69 = res_68;
    if (!((static_cast<s32>(res_2) == 0))) {
        botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
        u32 res_71 = botw::abi::call<u32>(0x0344afc8u, res_2, 0x10549dd0u);
        mval_69 = res_71;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_69);
}
BOTW_EXPORT(0x02cec550, &action_helper_02cec550);

ksys::act::ai::ActionBase* action_helper_02ced8c8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1052062cu, 0.0f);
    u32 val_1 = (0x10520000u + 0x62cu);
    detail::writeGuest<f32>(0x10520620u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10520628u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1052061cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10520624u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052064cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x64cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10520629u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1052063cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x63cu);
    detail::writeGuest<f32>(0x10520668u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520678u, 1.0f);
    detail::writeGuest<f32>(0x105206a0u, 0.0f);
    detail::writeGuest<f32>(0x1052069cu, 1.0f);
    detail::writeGuest<f32>(0x10520688u, 0.5f);
    detail::writeGuest<u32>(0x10520618u, 0x0u);
    detail::writeGuest<f32>(0x105206a4u, 0.0f);
    detail::writeGuest<f32>(0x105206a8u, 0.5f);
    detail::writeGuest<f32>(0x105206ccu, 0.0f);
    u32 val_4 = (0x10520000u + 0x6ccu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1052067cu, 1.0f);
    detail::writeGuest<f32>(0x10520674u, 1.0f);
    detail::writeGuest<f32>(0x105206dcu, 0.0f);
    u32 val_5 = (0x10520000u + 0x6dcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105206b0u, 1.0f);
    detail::writeGuest<f32>(0x105206b4u, 0.0f);
    detail::writeGuest<f32>(0x10520680u, 1.0f);
    detail::writeGuest<f32>(0x10520684u, 1.0f);
    detail::writeGuest<f32>(0x1052066cu, 1.0f);
    detail::writeGuest<f32>(0x10520670u, 1.0f);
    detail::writeGuest<f32>(0x10520664u, 0.5f);
    detail::writeGuest<f32>(0x105206b8u, 1.0f);
    detail::writeGuest<f32>(0x10520660u, 0.5f);
    detail::writeGuest<f32>(0x10520698u, 1.0f);
    detail::writeGuest<f32>(0x1052068cu, 1.0f);
    detail::writeGuest<f32>(0x10520694u, 0.0f);
    detail::writeGuest<f32>(0x105206acu, 0.0f);
    detail::writeGuest<f32>(0x10520690u, 0.0f);
    detail::writeGuest<f32>(0x105206bcu, 0.0f);
    u32 val_6 = (0x10520000u + 0x6bcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105206ecu, 1.0f);
    u32 val_7 = (0x10520000u + 0x6ecu);
    detail::writeGuest<f32>(0x1052065cu, 0.5f);
    detail::writeGuest<f32>(0x10520738u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520744u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052074cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x74cu);
    detail::writeGuest<f32>(0x10520728u, 0.5f);
    detail::writeGuest<f32>(0x10520764u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052071cu, 1.0f);
    detail::writeGuest<f32>(0x10520720u, 0.0f);
    detail::writeGuest<f32>(0x10520724u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10520760u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052075cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10520740u, 1.0f);
    detail::writeGuest<f32>(0x1052073cu, 0.0f);
    detail::writeGuest<f32>(0x10520748u, 0.5f);
    detail::writeGuest<f32>(0x10520708u, 0.5f);
    detail::writeGuest<f32>(0x105206fcu, 1.0f);
    detail::writeGuest<f32>(0x10520700u, 1.0f);
    detail::writeGuest<f32>(0x10520704u, 0.0f);
    detail::writeGuest<f32>(0x10520734u, 1.0f);
    detail::writeGuest<f32>(0x10520730u, 1.0f);
    detail::writeGuest<f32>(0x1052072cu, 0.0f);
    detail::writeGuest<f32>(0x10520718u, 1.0f);
    detail::writeGuest<f32>(0x1052070cu, 1.0f);
    detail::writeGuest<f32>(0x10520714u, 1.0f);
    detail::writeGuest<f32>(0x10520710u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ced8c8, &action_helper_02ced8c8);

ksys::act::ai::ActionBase* action_helper_02cede3c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1052077cu, 0.0f);
    u32 val_1 = (0x10520000u + 0x77cu);
    detail::writeGuest<f32>(0x10520770u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10520778u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1052076cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10520774u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052079cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x79cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10520779u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1052078cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x78cu);
    detail::writeGuest<f32>(0x105207b8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105207c8u, 1.0f);
    detail::writeGuest<f32>(0x105207f0u, 0.0f);
    detail::writeGuest<f32>(0x105207ecu, 1.0f);
    detail::writeGuest<f32>(0x105207d8u, 0.5f);
    detail::writeGuest<u32>(0x10520768u, 0x0u);
    detail::writeGuest<f32>(0x105207f4u, 0.0f);
    detail::writeGuest<f32>(0x105207f8u, 0.5f);
    detail::writeGuest<f32>(0x1052081cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x81cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105207ccu, 1.0f);
    detail::writeGuest<f32>(0x105207c4u, 1.0f);
    detail::writeGuest<f32>(0x1052082cu, 0.0f);
    u32 val_5 = (0x10520000u + 0x82cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520800u, 1.0f);
    detail::writeGuest<f32>(0x10520804u, 0.0f);
    detail::writeGuest<f32>(0x105207d0u, 1.0f);
    detail::writeGuest<f32>(0x105207d4u, 1.0f);
    detail::writeGuest<f32>(0x105207bcu, 1.0f);
    detail::writeGuest<f32>(0x105207c0u, 1.0f);
    detail::writeGuest<f32>(0x105207b4u, 0.5f);
    detail::writeGuest<f32>(0x10520808u, 1.0f);
    detail::writeGuest<f32>(0x105207b0u, 0.5f);
    detail::writeGuest<f32>(0x105207e8u, 1.0f);
    detail::writeGuest<f32>(0x105207dcu, 1.0f);
    detail::writeGuest<f32>(0x105207e4u, 0.0f);
    detail::writeGuest<f32>(0x105207fcu, 0.0f);
    detail::writeGuest<f32>(0x105207e0u, 0.0f);
    detail::writeGuest<f32>(0x1052080cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x80cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1052083cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x83cu);
    detail::writeGuest<f32>(0x105207acu, 0.5f);
    detail::writeGuest<f32>(0x10520888u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520894u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052089cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x89cu);
    detail::writeGuest<f32>(0x10520878u, 0.5f);
    detail::writeGuest<f32>(0x105208b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052086cu, 1.0f);
    detail::writeGuest<f32>(0x10520870u, 0.0f);
    detail::writeGuest<f32>(0x10520874u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105208b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105208acu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10520890u, 1.0f);
    detail::writeGuest<f32>(0x1052088cu, 0.0f);
    detail::writeGuest<f32>(0x10520898u, 0.5f);
    detail::writeGuest<f32>(0x10520858u, 0.5f);
    detail::writeGuest<f32>(0x1052084cu, 1.0f);
    detail::writeGuest<f32>(0x10520850u, 1.0f);
    detail::writeGuest<f32>(0x10520854u, 0.0f);
    detail::writeGuest<f32>(0x10520884u, 1.0f);
    detail::writeGuest<f32>(0x10520880u, 1.0f);
    detail::writeGuest<f32>(0x1052087cu, 0.0f);
    detail::writeGuest<f32>(0x10520868u, 1.0f);
    detail::writeGuest<f32>(0x1052085cu, 1.0f);
    detail::writeGuest<f32>(0x10520864u, 1.0f);
    detail::writeGuest<f32>(0x10520860u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cede3c, &action_helper_02cede3c);

ksys::act::ai::ActionBase* action_helper_02cef768(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10520a1cu, 0.0f);
    u32 val_1 = (0x10520000u + 0xa1cu);
    detail::writeGuest<f32>(0x10520a10u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10520a18u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10520a0cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10520a14u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520a3cu, 0.5f);
    u32 val_2 = (0x10520000u + 0xa3cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10520a19u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10520a2cu, 0.0f);
    u32 val_3 = (0x10520000u + 0xa2cu);
    detail::writeGuest<f32>(0x10520a58u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520a68u, 1.0f);
    detail::writeGuest<f32>(0x10520a90u, 0.0f);
    detail::writeGuest<f32>(0x10520a8cu, 1.0f);
    detail::writeGuest<f32>(0x10520a78u, 0.5f);
    detail::writeGuest<u32>(0x10520a08u, 0x0u);
    detail::writeGuest<f32>(0x10520a94u, 0.0f);
    detail::writeGuest<f32>(0x10520a98u, 0.5f);
    detail::writeGuest<f32>(0x10520abcu, 0.0f);
    u32 val_4 = (0x10520000u + 0xabcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520a6cu, 1.0f);
    detail::writeGuest<f32>(0x10520a64u, 1.0f);
    detail::writeGuest<f32>(0x10520accu, 0.0f);
    u32 val_5 = (0x10520000u + 0xaccu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520aa0u, 1.0f);
    detail::writeGuest<f32>(0x10520aa4u, 0.0f);
    detail::writeGuest<f32>(0x10520a70u, 1.0f);
    detail::writeGuest<f32>(0x10520a74u, 1.0f);
    detail::writeGuest<f32>(0x10520a5cu, 1.0f);
    detail::writeGuest<f32>(0x10520a60u, 1.0f);
    detail::writeGuest<f32>(0x10520a54u, 0.5f);
    detail::writeGuest<f32>(0x10520aa8u, 1.0f);
    detail::writeGuest<f32>(0x10520a50u, 0.5f);
    detail::writeGuest<f32>(0x10520a88u, 1.0f);
    detail::writeGuest<f32>(0x10520a7cu, 1.0f);
    detail::writeGuest<f32>(0x10520a84u, 0.0f);
    detail::writeGuest<f32>(0x10520a9cu, 0.0f);
    detail::writeGuest<f32>(0x10520a80u, 0.0f);
    detail::writeGuest<f32>(0x10520aacu, 0.0f);
    u32 val_6 = (0x10520000u + 0xaacu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10520adcu, 1.0f);
    u32 val_7 = (0x10520000u + 0xadcu);
    detail::writeGuest<f32>(0x10520a4cu, 0.5f);
    detail::writeGuest<f32>(0x10520b28u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520b34u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520b3cu, 0.0f);
    u32 val_8 = (0x10520000u + 0xb3cu);
    detail::writeGuest<f32>(0x10520b18u, 0.5f);
    detail::writeGuest<f32>(0x10520b54u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520b0cu, 1.0f);
    detail::writeGuest<f32>(0x10520b10u, 0.0f);
    detail::writeGuest<f32>(0x10520b14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10520b50u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520b4cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10520b30u, 1.0f);
    detail::writeGuest<f32>(0x10520b2cu, 0.0f);
    detail::writeGuest<f32>(0x10520b38u, 0.5f);
    detail::writeGuest<f32>(0x10520af8u, 0.5f);
    detail::writeGuest<f32>(0x10520aecu, 1.0f);
    detail::writeGuest<f32>(0x10520af0u, 1.0f);
    detail::writeGuest<f32>(0x10520af4u, 0.0f);
    detail::writeGuest<f32>(0x10520b24u, 1.0f);
    detail::writeGuest<f32>(0x10520b20u, 1.0f);
    detail::writeGuest<f32>(0x10520b1cu, 0.0f);
    detail::writeGuest<f32>(0x10520b08u, 1.0f);
    detail::writeGuest<f32>(0x10520afcu, 1.0f);
    detail::writeGuest<f32>(0x10520b04u, 1.0f);
    detail::writeGuest<f32>(0x10520b00u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cef768, &action_helper_02cef768);

ksys::act::ai::ActionBase* action_helper_02cf0830(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10520b6cu, 0.0f);
    u32 val_1 = (0x10520000u + 0xb6cu);
    detail::writeGuest<f32>(0x10520b60u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10520b68u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10520b5cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10520b64u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520b8cu, 0.5f);
    u32 val_2 = (0x10520000u + 0xb8cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10520b69u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10520b7cu, 0.0f);
    u32 val_3 = (0x10520000u + 0xb7cu);
    detail::writeGuest<f32>(0x10520ba8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520bb8u, 1.0f);
    detail::writeGuest<f32>(0x10520be0u, 0.0f);
    detail::writeGuest<f32>(0x10520bdcu, 1.0f);
    detail::writeGuest<f32>(0x10520bc8u, 0.5f);
    detail::writeGuest<u32>(0x10520b58u, 0x0u);
    detail::writeGuest<f32>(0x10520be4u, 0.0f);
    detail::writeGuest<f32>(0x10520be8u, 0.5f);
    detail::writeGuest<f32>(0x10520c0cu, 0.0f);
    u32 val_4 = (0x10520000u + 0xc0cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520bbcu, 1.0f);
    detail::writeGuest<f32>(0x10520bb4u, 1.0f);
    detail::writeGuest<f32>(0x10520c1cu, 0.0f);
    u32 val_5 = (0x10520000u + 0xc1cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520bf0u, 1.0f);
    detail::writeGuest<f32>(0x10520bf4u, 0.0f);
    detail::writeGuest<f32>(0x10520bc0u, 1.0f);
    detail::writeGuest<f32>(0x10520bc4u, 1.0f);
    detail::writeGuest<f32>(0x10520bacu, 1.0f);
    detail::writeGuest<f32>(0x10520bb0u, 1.0f);
    detail::writeGuest<f32>(0x10520ba4u, 0.5f);
    detail::writeGuest<f32>(0x10520bf8u, 1.0f);
    detail::writeGuest<f32>(0x10520ba0u, 0.5f);
    detail::writeGuest<f32>(0x10520bd8u, 1.0f);
    detail::writeGuest<f32>(0x10520bccu, 1.0f);
    detail::writeGuest<f32>(0x10520bd4u, 0.0f);
    detail::writeGuest<f32>(0x10520becu, 0.0f);
    detail::writeGuest<f32>(0x10520bd0u, 0.0f);
    detail::writeGuest<f32>(0x10520bfcu, 0.0f);
    u32 val_6 = (0x10520000u + 0xbfcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10520c2cu, 1.0f);
    u32 val_7 = (0x10520000u + 0xc2cu);
    detail::writeGuest<f32>(0x10520b9cu, 0.5f);
    detail::writeGuest<f32>(0x10520c78u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520c84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520c8cu, 0.0f);
    u32 val_8 = (0x10520000u + 0xc8cu);
    detail::writeGuest<f32>(0x10520c68u, 0.5f);
    detail::writeGuest<f32>(0x10520ca4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520c5cu, 1.0f);
    detail::writeGuest<f32>(0x10520c60u, 0.0f);
    detail::writeGuest<f32>(0x10520c64u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10520ca0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520c9cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10520c80u, 1.0f);
    detail::writeGuest<f32>(0x10520c7cu, 0.0f);
    detail::writeGuest<f32>(0x10520c88u, 0.5f);
    detail::writeGuest<f32>(0x10520c48u, 0.5f);
    detail::writeGuest<f32>(0x10520c3cu, 1.0f);
    detail::writeGuest<f32>(0x10520c40u, 1.0f);
    detail::writeGuest<f32>(0x10520c44u, 0.0f);
    detail::writeGuest<f32>(0x10520c74u, 1.0f);
    detail::writeGuest<f32>(0x10520c70u, 1.0f);
    detail::writeGuest<f32>(0x10520c6cu, 0.0f);
    detail::writeGuest<f32>(0x10520c58u, 1.0f);
    detail::writeGuest<f32>(0x10520c4cu, 1.0f);
    detail::writeGuest<f32>(0x10520c54u, 1.0f);
    detail::writeGuest<f32>(0x10520c50u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf0830, &action_helper_02cf0830);

ksys::act::ai::ActionBase* action_helper_02cf3878(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cf3878, &action_helper_02cf3878);

ksys::act::ai::ActionBase* action_helper_02cf3b8c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10520e1cu, 0.0f);
    u32 val_1 = (0x10520000u + 0xe1cu);
    detail::writeGuest<f32>(0x10520e10u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10520e18u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10520e0cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10520e14u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520e3cu, 0.5f);
    u32 val_2 = (0x10520000u + 0xe3cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10520e19u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10520e2cu, 0.0f);
    u32 val_3 = (0x10520000u + 0xe2cu);
    detail::writeGuest<f32>(0x10520e58u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520e68u, 1.0f);
    detail::writeGuest<f32>(0x10520e90u, 0.0f);
    detail::writeGuest<f32>(0x10520e8cu, 1.0f);
    detail::writeGuest<f32>(0x10520e78u, 0.5f);
    detail::writeGuest<u32>(0x10520e08u, 0x0u);
    detail::writeGuest<f32>(0x10520e94u, 0.0f);
    detail::writeGuest<f32>(0x10520e98u, 0.5f);
    detail::writeGuest<f32>(0x10520ebcu, 0.0f);
    u32 val_4 = (0x10520000u + 0xebcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520e6cu, 1.0f);
    detail::writeGuest<f32>(0x10520e64u, 1.0f);
    detail::writeGuest<f32>(0x10520eccu, 0.0f);
    u32 val_5 = (0x10520000u + 0xeccu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520ea0u, 1.0f);
    detail::writeGuest<f32>(0x10520ea4u, 0.0f);
    detail::writeGuest<f32>(0x10520e70u, 1.0f);
    detail::writeGuest<f32>(0x10520e74u, 1.0f);
    detail::writeGuest<f32>(0x10520e5cu, 1.0f);
    detail::writeGuest<f32>(0x10520e60u, 1.0f);
    detail::writeGuest<f32>(0x10520e54u, 0.5f);
    detail::writeGuest<f32>(0x10520ea8u, 1.0f);
    detail::writeGuest<f32>(0x10520e50u, 0.5f);
    detail::writeGuest<f32>(0x10520e88u, 1.0f);
    detail::writeGuest<f32>(0x10520e7cu, 1.0f);
    detail::writeGuest<f32>(0x10520e84u, 0.0f);
    detail::writeGuest<f32>(0x10520e9cu, 0.0f);
    detail::writeGuest<f32>(0x10520e80u, 0.0f);
    detail::writeGuest<f32>(0x10520eacu, 0.0f);
    u32 val_6 = (0x10520000u + 0xeacu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10520edcu, 1.0f);
    u32 val_7 = (0x10520000u + 0xedcu);
    detail::writeGuest<f32>(0x10520e4cu, 0.5f);
    detail::writeGuest<f32>(0x10520f28u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520f34u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520f3cu, 0.0f);
    u32 val_8 = (0x10520000u + 0xf3cu);
    detail::writeGuest<f32>(0x10520f18u, 0.5f);
    detail::writeGuest<f32>(0x10520f54u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520f0cu, 1.0f);
    detail::writeGuest<f32>(0x10520f10u, 0.0f);
    detail::writeGuest<f32>(0x10520f14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10520f50u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10520f4cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10520f30u, 1.0f);
    detail::writeGuest<f32>(0x10520f2cu, 0.0f);
    detail::writeGuest<f32>(0x10520f38u, 0.5f);
    detail::writeGuest<f32>(0x10520ef8u, 0.5f);
    detail::writeGuest<f32>(0x10520eecu, 1.0f);
    detail::writeGuest<f32>(0x10520ef0u, 1.0f);
    detail::writeGuest<f32>(0x10520ef4u, 0.0f);
    detail::writeGuest<f32>(0x10520f24u, 1.0f);
    detail::writeGuest<f32>(0x10520f20u, 1.0f);
    detail::writeGuest<f32>(0x10520f1cu, 0.0f);
    detail::writeGuest<f32>(0x10520f08u, 1.0f);
    detail::writeGuest<f32>(0x10520efcu, 1.0f);
    detail::writeGuest<f32>(0x10520f04u, 1.0f);
    detail::writeGuest<f32>(0x10520f00u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf3b8c, &action_helper_02cf3b8c);

ksys::act::ai::ActionBase* action_helper_02cf4598(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10520f6cu, 0.0f);
    u32 val_1 = (0x10520000u + 0xf6cu);
    detail::writeGuest<f32>(0x10520f60u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10520f68u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10520f5cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10520f64u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520f8cu, 0.5f);
    u32 val_2 = (0x10520000u + 0xf8cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10520f69u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10520f7cu, 0.0f);
    u32 val_3 = (0x10520000u + 0xf7cu);
    detail::writeGuest<f32>(0x10520fa8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10520fb8u, 1.0f);
    detail::writeGuest<f32>(0x10520fe0u, 0.0f);
    detail::writeGuest<f32>(0x10520fdcu, 1.0f);
    detail::writeGuest<f32>(0x10520fc8u, 0.5f);
    detail::writeGuest<u32>(0x10520f58u, 0x0u);
    detail::writeGuest<f32>(0x10520fe4u, 0.0f);
    detail::writeGuest<f32>(0x10520fe8u, 0.5f);
    detail::writeGuest<f32>(0x1052100cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x100cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520fbcu, 1.0f);
    detail::writeGuest<f32>(0x10520fb4u, 1.0f);
    detail::writeGuest<f32>(0x1052101cu, 0.0f);
    u32 val_5 = (0x10520000u + 0x101cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10520ff0u, 1.0f);
    detail::writeGuest<f32>(0x10520ff4u, 0.0f);
    detail::writeGuest<f32>(0x10520fc0u, 1.0f);
    detail::writeGuest<f32>(0x10520fc4u, 1.0f);
    detail::writeGuest<f32>(0x10520facu, 1.0f);
    detail::writeGuest<f32>(0x10520fb0u, 1.0f);
    detail::writeGuest<f32>(0x10520fa4u, 0.5f);
    detail::writeGuest<f32>(0x10520ff8u, 1.0f);
    detail::writeGuest<f32>(0x10520fa0u, 0.5f);
    detail::writeGuest<f32>(0x10520fd8u, 1.0f);
    detail::writeGuest<f32>(0x10520fccu, 1.0f);
    detail::writeGuest<f32>(0x10520fd4u, 0.0f);
    detail::writeGuest<f32>(0x10520fecu, 0.0f);
    detail::writeGuest<f32>(0x10520fd0u, 0.0f);
    detail::writeGuest<f32>(0x10520ffcu, 0.0f);
    u32 val_6 = (0x10520000u + 0xffcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1052102cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x102cu);
    detail::writeGuest<f32>(0x10520f9cu, 0.5f);
    detail::writeGuest<f32>(0x10521078u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521084u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052108cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x108cu);
    detail::writeGuest<f32>(0x10521068u, 0.5f);
    detail::writeGuest<f32>(0x105210a4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052105cu, 1.0f);
    detail::writeGuest<f32>(0x10521060u, 0.0f);
    detail::writeGuest<f32>(0x10521064u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105210a0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052109cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521080u, 1.0f);
    detail::writeGuest<f32>(0x1052107cu, 0.0f);
    detail::writeGuest<f32>(0x10521088u, 0.5f);
    detail::writeGuest<f32>(0x10521048u, 0.5f);
    detail::writeGuest<f32>(0x1052103cu, 1.0f);
    detail::writeGuest<f32>(0x10521040u, 1.0f);
    detail::writeGuest<f32>(0x10521044u, 0.0f);
    detail::writeGuest<f32>(0x10521074u, 1.0f);
    detail::writeGuest<f32>(0x10521070u, 1.0f);
    detail::writeGuest<f32>(0x1052106cu, 0.0f);
    detail::writeGuest<f32>(0x10521058u, 1.0f);
    detail::writeGuest<f32>(0x1052104cu, 1.0f);
    detail::writeGuest<f32>(0x10521054u, 1.0f);
    detail::writeGuest<f32>(0x10521050u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf4598, &action_helper_02cf4598);

ksys::act::ai::ActionBase* action_helper_02cf5a64(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105210bcu, 0.0f);
    u32 val_1 = (0x10520000u + 0x10bcu);
    detail::writeGuest<f32>(0x105210b0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105210b8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105210acu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105210b4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105210dcu, 0.5f);
    u32 val_2 = (0x10520000u + 0x10dcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105210b9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105210ccu, 0.0f);
    u32 val_3 = (0x10520000u + 0x10ccu);
    detail::writeGuest<f32>(0x105210f8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521108u, 1.0f);
    detail::writeGuest<f32>(0x10521130u, 0.0f);
    detail::writeGuest<f32>(0x1052112cu, 1.0f);
    detail::writeGuest<f32>(0x10521118u, 0.5f);
    detail::writeGuest<u32>(0x105210a8u, 0x0u);
    detail::writeGuest<f32>(0x10521134u, 0.0f);
    detail::writeGuest<f32>(0x10521138u, 0.5f);
    detail::writeGuest<f32>(0x1052115cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x115cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1052110cu, 1.0f);
    detail::writeGuest<f32>(0x10521104u, 1.0f);
    detail::writeGuest<f32>(0x1052116cu, 0.0f);
    u32 val_5 = (0x10520000u + 0x116cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521140u, 1.0f);
    detail::writeGuest<f32>(0x10521144u, 0.0f);
    detail::writeGuest<f32>(0x10521110u, 1.0f);
    detail::writeGuest<f32>(0x10521114u, 1.0f);
    detail::writeGuest<f32>(0x105210fcu, 1.0f);
    detail::writeGuest<f32>(0x10521100u, 1.0f);
    detail::writeGuest<f32>(0x105210f4u, 0.5f);
    detail::writeGuest<f32>(0x10521148u, 1.0f);
    detail::writeGuest<f32>(0x105210f0u, 0.5f);
    detail::writeGuest<f32>(0x10521128u, 1.0f);
    detail::writeGuest<f32>(0x1052111cu, 1.0f);
    detail::writeGuest<f32>(0x10521124u, 0.0f);
    detail::writeGuest<f32>(0x1052113cu, 0.0f);
    detail::writeGuest<f32>(0x10521120u, 0.0f);
    detail::writeGuest<f32>(0x1052114cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x114cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1052117cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x117cu);
    detail::writeGuest<f32>(0x105210ecu, 0.5f);
    detail::writeGuest<f32>(0x105211c8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105211d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105211dcu, 0.0f);
    u32 val_8 = (0x10520000u + 0x11dcu);
    detail::writeGuest<f32>(0x105211b8u, 0.5f);
    detail::writeGuest<f32>(0x105211f4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105211acu, 1.0f);
    detail::writeGuest<f32>(0x105211b0u, 0.0f);
    detail::writeGuest<f32>(0x105211b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105211f0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105211ecu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105211d0u, 1.0f);
    detail::writeGuest<f32>(0x105211ccu, 0.0f);
    detail::writeGuest<f32>(0x105211d8u, 0.5f);
    detail::writeGuest<f32>(0x10521198u, 0.5f);
    detail::writeGuest<f32>(0x1052118cu, 1.0f);
    detail::writeGuest<f32>(0x10521190u, 1.0f);
    detail::writeGuest<f32>(0x10521194u, 0.0f);
    detail::writeGuest<f32>(0x105211c4u, 1.0f);
    detail::writeGuest<f32>(0x105211c0u, 1.0f);
    detail::writeGuest<f32>(0x105211bcu, 0.0f);
    detail::writeGuest<f32>(0x105211a8u, 1.0f);
    detail::writeGuest<f32>(0x1052119cu, 1.0f);
    detail::writeGuest<f32>(0x105211a4u, 1.0f);
    detail::writeGuest<f32>(0x105211a0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf5a64, &action_helper_02cf5a64);

ksys::act::ai::ActionBase* action_helper_02cf6724(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1052120cu, 0.0f);
    u32 val_1 = (0x10520000u + 0x120cu);
    detail::writeGuest<f32>(0x10521200u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10521208u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105211fcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10521204u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052122cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x122cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10521209u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1052121cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x121cu);
    detail::writeGuest<f32>(0x10521248u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521258u, 1.0f);
    detail::writeGuest<f32>(0x10521280u, 0.0f);
    detail::writeGuest<f32>(0x1052127cu, 1.0f);
    detail::writeGuest<f32>(0x10521268u, 0.5f);
    detail::writeGuest<u32>(0x105211f8u, 0x0u);
    detail::writeGuest<f32>(0x10521284u, 0.0f);
    detail::writeGuest<f32>(0x10521288u, 0.5f);
    detail::writeGuest<f32>(0x105212acu, 0.0f);
    u32 val_4 = (0x10520000u + 0x12acu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1052125cu, 1.0f);
    detail::writeGuest<f32>(0x10521254u, 1.0f);
    detail::writeGuest<f32>(0x105212bcu, 0.0f);
    u32 val_5 = (0x10520000u + 0x12bcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521290u, 1.0f);
    detail::writeGuest<f32>(0x10521294u, 0.0f);
    detail::writeGuest<f32>(0x10521260u, 1.0f);
    detail::writeGuest<f32>(0x10521264u, 1.0f);
    detail::writeGuest<f32>(0x1052124cu, 1.0f);
    detail::writeGuest<f32>(0x10521250u, 1.0f);
    detail::writeGuest<f32>(0x10521244u, 0.5f);
    detail::writeGuest<f32>(0x10521298u, 1.0f);
    detail::writeGuest<f32>(0x10521240u, 0.5f);
    detail::writeGuest<f32>(0x10521278u, 1.0f);
    detail::writeGuest<f32>(0x1052126cu, 1.0f);
    detail::writeGuest<f32>(0x10521274u, 0.0f);
    detail::writeGuest<f32>(0x1052128cu, 0.0f);
    detail::writeGuest<f32>(0x10521270u, 0.0f);
    detail::writeGuest<f32>(0x1052129cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x129cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105212ccu, 1.0f);
    u32 val_7 = (0x10520000u + 0x12ccu);
    detail::writeGuest<f32>(0x1052123cu, 0.5f);
    detail::writeGuest<f32>(0x10521318u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521324u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052132cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x132cu);
    detail::writeGuest<f32>(0x10521308u, 0.5f);
    detail::writeGuest<f32>(0x10521344u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105212fcu, 1.0f);
    detail::writeGuest<f32>(0x10521300u, 0.0f);
    detail::writeGuest<f32>(0x10521304u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521340u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052133cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521320u, 1.0f);
    detail::writeGuest<f32>(0x1052131cu, 0.0f);
    detail::writeGuest<f32>(0x10521328u, 0.5f);
    detail::writeGuest<f32>(0x105212e8u, 0.5f);
    detail::writeGuest<f32>(0x105212dcu, 1.0f);
    detail::writeGuest<f32>(0x105212e0u, 1.0f);
    detail::writeGuest<f32>(0x105212e4u, 0.0f);
    detail::writeGuest<f32>(0x10521314u, 1.0f);
    detail::writeGuest<f32>(0x10521310u, 1.0f);
    detail::writeGuest<f32>(0x1052130cu, 0.0f);
    detail::writeGuest<f32>(0x105212f8u, 1.0f);
    detail::writeGuest<f32>(0x105212ecu, 1.0f);
    detail::writeGuest<f32>(0x105212f4u, 1.0f);
    detail::writeGuest<f32>(0x105212f0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf6724, &action_helper_02cf6724);

ksys::act::ai::ActionBase* action_helper_02cf711c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1052135cu, 0.0f);
    u32 val_1 = (0x10520000u + 0x135cu);
    detail::writeGuest<f32>(0x10521350u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10521358u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1052134cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10521354u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052137cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x137cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10521359u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1052136cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x136cu);
    detail::writeGuest<f32>(0x10521398u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105213a8u, 1.0f);
    detail::writeGuest<f32>(0x105213d0u, 0.0f);
    detail::writeGuest<f32>(0x105213ccu, 1.0f);
    detail::writeGuest<f32>(0x105213b8u, 0.5f);
    detail::writeGuest<u32>(0x10521348u, 0x0u);
    detail::writeGuest<f32>(0x105213d4u, 0.0f);
    detail::writeGuest<f32>(0x105213d8u, 0.5f);
    detail::writeGuest<f32>(0x105213fcu, 0.0f);
    u32 val_4 = (0x10520000u + 0x13fcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105213acu, 1.0f);
    detail::writeGuest<f32>(0x105213a4u, 1.0f);
    detail::writeGuest<f32>(0x1052140cu, 0.0f);
    u32 val_5 = (0x10520000u + 0x140cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105213e0u, 1.0f);
    detail::writeGuest<f32>(0x105213e4u, 0.0f);
    detail::writeGuest<f32>(0x105213b0u, 1.0f);
    detail::writeGuest<f32>(0x105213b4u, 1.0f);
    detail::writeGuest<f32>(0x1052139cu, 1.0f);
    detail::writeGuest<f32>(0x105213a0u, 1.0f);
    detail::writeGuest<f32>(0x10521394u, 0.5f);
    detail::writeGuest<f32>(0x105213e8u, 1.0f);
    detail::writeGuest<f32>(0x10521390u, 0.5f);
    detail::writeGuest<f32>(0x105213c8u, 1.0f);
    detail::writeGuest<f32>(0x105213bcu, 1.0f);
    detail::writeGuest<f32>(0x105213c4u, 0.0f);
    detail::writeGuest<f32>(0x105213dcu, 0.0f);
    detail::writeGuest<f32>(0x105213c0u, 0.0f);
    detail::writeGuest<f32>(0x105213ecu, 0.0f);
    u32 val_6 = (0x10520000u + 0x13ecu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1052141cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x141cu);
    detail::writeGuest<f32>(0x1052138cu, 0.5f);
    detail::writeGuest<f32>(0x10521468u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521474u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052147cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x147cu);
    detail::writeGuest<f32>(0x10521458u, 0.5f);
    detail::writeGuest<f32>(0x10521494u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052144cu, 1.0f);
    detail::writeGuest<f32>(0x10521450u, 0.0f);
    detail::writeGuest<f32>(0x10521454u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521490u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052148cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521470u, 1.0f);
    detail::writeGuest<f32>(0x1052146cu, 0.0f);
    detail::writeGuest<f32>(0x10521478u, 0.5f);
    detail::writeGuest<f32>(0x10521438u, 0.5f);
    detail::writeGuest<f32>(0x1052142cu, 1.0f);
    detail::writeGuest<f32>(0x10521430u, 1.0f);
    detail::writeGuest<f32>(0x10521434u, 0.0f);
    detail::writeGuest<f32>(0x10521464u, 1.0f);
    detail::writeGuest<f32>(0x10521460u, 1.0f);
    detail::writeGuest<f32>(0x1052145cu, 0.0f);
    detail::writeGuest<f32>(0x10521448u, 1.0f);
    detail::writeGuest<f32>(0x1052143cu, 1.0f);
    detail::writeGuest<f32>(0x10521444u, 1.0f);
    detail::writeGuest<f32>(0x10521440u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf711c, &action_helper_02cf711c);

ksys::act::ai::ActionBase* action_helper_02cf79d8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105214acu, 0.0f);
    u32 val_1 = (0x10520000u + 0x14acu);
    detail::writeGuest<f32>(0x105214a0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105214a8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1052149cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105214a4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105214ccu, 0.5f);
    u32 val_2 = (0x10520000u + 0x14ccu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105214a9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105214bcu, 0.0f);
    u32 val_3 = (0x10520000u + 0x14bcu);
    detail::writeGuest<f32>(0x105214e8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105214f8u, 1.0f);
    detail::writeGuest<f32>(0x10521520u, 0.0f);
    detail::writeGuest<f32>(0x1052151cu, 1.0f);
    detail::writeGuest<f32>(0x10521508u, 0.5f);
    detail::writeGuest<u32>(0x10521498u, 0x0u);
    detail::writeGuest<f32>(0x10521524u, 0.0f);
    detail::writeGuest<f32>(0x10521528u, 0.5f);
    detail::writeGuest<f32>(0x1052154cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x154cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105214fcu, 1.0f);
    detail::writeGuest<f32>(0x105214f4u, 1.0f);
    detail::writeGuest<f32>(0x1052155cu, 0.0f);
    u32 val_5 = (0x10520000u + 0x155cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521530u, 1.0f);
    detail::writeGuest<f32>(0x10521534u, 0.0f);
    detail::writeGuest<f32>(0x10521500u, 1.0f);
    detail::writeGuest<f32>(0x10521504u, 1.0f);
    detail::writeGuest<f32>(0x105214ecu, 1.0f);
    detail::writeGuest<f32>(0x105214f0u, 1.0f);
    detail::writeGuest<f32>(0x105214e4u, 0.5f);
    detail::writeGuest<f32>(0x10521538u, 1.0f);
    detail::writeGuest<f32>(0x105214e0u, 0.5f);
    detail::writeGuest<f32>(0x10521518u, 1.0f);
    detail::writeGuest<f32>(0x1052150cu, 1.0f);
    detail::writeGuest<f32>(0x10521514u, 0.0f);
    detail::writeGuest<f32>(0x1052152cu, 0.0f);
    detail::writeGuest<f32>(0x10521510u, 0.0f);
    detail::writeGuest<f32>(0x1052153cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x153cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1052156cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x156cu);
    detail::writeGuest<f32>(0x105214dcu, 0.5f);
    detail::writeGuest<f32>(0x105215b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105215c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105215ccu, 0.0f);
    u32 val_8 = (0x10520000u + 0x15ccu);
    detail::writeGuest<f32>(0x105215a8u, 0.5f);
    detail::writeGuest<f32>(0x105215e4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052159cu, 1.0f);
    detail::writeGuest<f32>(0x105215a0u, 0.0f);
    detail::writeGuest<f32>(0x105215a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105215e0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105215dcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105215c0u, 1.0f);
    detail::writeGuest<f32>(0x105215bcu, 0.0f);
    detail::writeGuest<f32>(0x105215c8u, 0.5f);
    detail::writeGuest<f32>(0x10521588u, 0.5f);
    detail::writeGuest<f32>(0x1052157cu, 1.0f);
    detail::writeGuest<f32>(0x10521580u, 1.0f);
    detail::writeGuest<f32>(0x10521584u, 0.0f);
    detail::writeGuest<f32>(0x105215b4u, 1.0f);
    detail::writeGuest<f32>(0x105215b0u, 1.0f);
    detail::writeGuest<f32>(0x105215acu, 0.0f);
    detail::writeGuest<f32>(0x10521598u, 1.0f);
    detail::writeGuest<f32>(0x1052158cu, 1.0f);
    detail::writeGuest<f32>(0x10521594u, 1.0f);
    detail::writeGuest<f32>(0x10521590u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf79d8, &action_helper_02cf79d8);

ksys::act::ai::ActionBase* action_helper_02cf7f58(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105215fcu, 0.0f);
    u32 val_1 = (0x10520000u + 0x15fcu);
    detail::writeGuest<f32>(0x105215f0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105215f8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105215ecu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105215f4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052161cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x161cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105215f9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1052160cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x160cu);
    detail::writeGuest<f32>(0x10521638u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521648u, 1.0f);
    detail::writeGuest<f32>(0x10521670u, 0.0f);
    detail::writeGuest<f32>(0x1052166cu, 1.0f);
    detail::writeGuest<f32>(0x10521658u, 0.5f);
    detail::writeGuest<u32>(0x105215e8u, 0x0u);
    detail::writeGuest<f32>(0x10521674u, 0.0f);
    detail::writeGuest<f32>(0x10521678u, 0.5f);
    detail::writeGuest<f32>(0x1052169cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x169cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1052164cu, 1.0f);
    detail::writeGuest<f32>(0x10521644u, 1.0f);
    detail::writeGuest<f32>(0x105216acu, 0.0f);
    u32 val_5 = (0x10520000u + 0x16acu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521680u, 1.0f);
    detail::writeGuest<f32>(0x10521684u, 0.0f);
    detail::writeGuest<f32>(0x10521650u, 1.0f);
    detail::writeGuest<f32>(0x10521654u, 1.0f);
    detail::writeGuest<f32>(0x1052163cu, 1.0f);
    detail::writeGuest<f32>(0x10521640u, 1.0f);
    detail::writeGuest<f32>(0x10521634u, 0.5f);
    detail::writeGuest<f32>(0x10521688u, 1.0f);
    detail::writeGuest<f32>(0x10521630u, 0.5f);
    detail::writeGuest<f32>(0x10521668u, 1.0f);
    detail::writeGuest<f32>(0x1052165cu, 1.0f);
    detail::writeGuest<f32>(0x10521664u, 0.0f);
    detail::writeGuest<f32>(0x1052167cu, 0.0f);
    detail::writeGuest<f32>(0x10521660u, 0.0f);
    detail::writeGuest<f32>(0x1052168cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x168cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105216bcu, 1.0f);
    u32 val_7 = (0x10520000u + 0x16bcu);
    detail::writeGuest<f32>(0x1052162cu, 0.5f);
    detail::writeGuest<f32>(0x10521708u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521714u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052171cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x171cu);
    detail::writeGuest<f32>(0x105216f8u, 0.5f);
    detail::writeGuest<f32>(0x10521734u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105216ecu, 1.0f);
    detail::writeGuest<f32>(0x105216f0u, 0.0f);
    detail::writeGuest<f32>(0x105216f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521730u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052172cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521710u, 1.0f);
    detail::writeGuest<f32>(0x1052170cu, 0.0f);
    detail::writeGuest<f32>(0x10521718u, 0.5f);
    detail::writeGuest<f32>(0x105216d8u, 0.5f);
    detail::writeGuest<f32>(0x105216ccu, 1.0f);
    detail::writeGuest<f32>(0x105216d0u, 1.0f);
    detail::writeGuest<f32>(0x105216d4u, 0.0f);
    detail::writeGuest<f32>(0x10521704u, 1.0f);
    detail::writeGuest<f32>(0x10521700u, 1.0f);
    detail::writeGuest<f32>(0x105216fcu, 0.0f);
    detail::writeGuest<f32>(0x105216e8u, 1.0f);
    detail::writeGuest<f32>(0x105216dcu, 1.0f);
    detail::writeGuest<f32>(0x105216e4u, 1.0f);
    detail::writeGuest<f32>(0x105216e0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf7f58, &action_helper_02cf7f58);

ksys::act::ai::ActionBase* action_helper_02cf889c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1052174cu, 0.0f);
    u32 val_1 = (0x10520000u + 0x174cu);
    detail::writeGuest<f32>(0x10521740u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10521748u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1052173cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10521744u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052176cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x176cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10521749u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1052175cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x175cu);
    detail::writeGuest<f32>(0x10521788u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521798u, 1.0f);
    detail::writeGuest<f32>(0x105217c0u, 0.0f);
    detail::writeGuest<f32>(0x105217bcu, 1.0f);
    detail::writeGuest<f32>(0x105217a8u, 0.5f);
    detail::writeGuest<u32>(0x10521738u, 0x0u);
    detail::writeGuest<f32>(0x105217c4u, 0.0f);
    detail::writeGuest<f32>(0x105217c8u, 0.5f);
    detail::writeGuest<f32>(0x105217ecu, 0.0f);
    u32 val_4 = (0x10520000u + 0x17ecu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1052179cu, 1.0f);
    detail::writeGuest<f32>(0x10521794u, 1.0f);
    detail::writeGuest<f32>(0x105217fcu, 0.0f);
    u32 val_5 = (0x10520000u + 0x17fcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105217d0u, 1.0f);
    detail::writeGuest<f32>(0x105217d4u, 0.0f);
    detail::writeGuest<f32>(0x105217a0u, 1.0f);
    detail::writeGuest<f32>(0x105217a4u, 1.0f);
    detail::writeGuest<f32>(0x1052178cu, 1.0f);
    detail::writeGuest<f32>(0x10521790u, 1.0f);
    detail::writeGuest<f32>(0x10521784u, 0.5f);
    detail::writeGuest<f32>(0x105217d8u, 1.0f);
    detail::writeGuest<f32>(0x10521780u, 0.5f);
    detail::writeGuest<f32>(0x105217b8u, 1.0f);
    detail::writeGuest<f32>(0x105217acu, 1.0f);
    detail::writeGuest<f32>(0x105217b4u, 0.0f);
    detail::writeGuest<f32>(0x105217ccu, 0.0f);
    detail::writeGuest<f32>(0x105217b0u, 0.0f);
    detail::writeGuest<f32>(0x105217dcu, 0.0f);
    u32 val_6 = (0x10520000u + 0x17dcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1052180cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x180cu);
    detail::writeGuest<f32>(0x1052177cu, 0.5f);
    detail::writeGuest<f32>(0x10521858u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521864u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052186cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x186cu);
    detail::writeGuest<f32>(0x10521848u, 0.5f);
    detail::writeGuest<f32>(0x10521884u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052183cu, 1.0f);
    detail::writeGuest<f32>(0x10521840u, 0.0f);
    detail::writeGuest<f32>(0x10521844u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521880u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052187cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521860u, 1.0f);
    detail::writeGuest<f32>(0x1052185cu, 0.0f);
    detail::writeGuest<f32>(0x10521868u, 0.5f);
    detail::writeGuest<f32>(0x10521828u, 0.5f);
    detail::writeGuest<f32>(0x1052181cu, 1.0f);
    detail::writeGuest<f32>(0x10521820u, 1.0f);
    detail::writeGuest<f32>(0x10521824u, 0.0f);
    detail::writeGuest<f32>(0x10521854u, 1.0f);
    detail::writeGuest<f32>(0x10521850u, 1.0f);
    detail::writeGuest<f32>(0x1052184cu, 0.0f);
    detail::writeGuest<f32>(0x10521838u, 1.0f);
    detail::writeGuest<f32>(0x1052182cu, 1.0f);
    detail::writeGuest<f32>(0x10521834u, 1.0f);
    detail::writeGuest<f32>(0x10521830u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cf889c, &action_helper_02cf889c);

ksys::act::ai::ActionBase* action_helper_02cf959c(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105218acu, 0.0f);
    u32 val_1 = (0x10520000u + 0x18acu);
    detail::writeGuest<f32>(0x105218a0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105218a8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1052189cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105218a4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105218ccu, 0.5f);
    u32 val_2 = (0x10520000u + 0x18ccu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105218a9u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x105218e8u, 0.5f);
    detail::writeGuest<f32>(0x105218bcu, 0.0f);
    u32 val_3 = (0x10520000u + 0x18bcu);
    detail::writeGuest<f32>(0x105218f8u, 1.0f);
    detail::writeGuest<f32>(0x10521920u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x10521908u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1052191cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x10521888u, 0x0u);
    detail::writeGuest<f32>(0x105218fcu, 1.0f);
    detail::writeGuest<f32>(0x1052193cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x193cu);
    detail::writeGuest<f32>(0x10521930u, 1.0f);
    detail::writeGuest<f32>(0x10521934u, 0.0f);
    detail::writeGuest<f32>(0x10521938u, 1.0f);
    detail::writeGuest<f32>(0x10521924u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1052194cu, 0.0f);
    u32 val_5 = (0x10520000u + 0x194cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x10521900u, 1.0f);
    detail::writeGuest<f32>(0x10521904u, 1.0f);
    detail::writeGuest<f32>(0x1052195cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x195cu);
    detail::writeGuest<f32>(0x105218f4u, 1.0f);
    detail::writeGuest<f32>(0x10521928u, 0.5f);
    detail::writeGuest<f32>(0x105218ecu, 1.0f);
    detail::writeGuest<f32>(0x105218f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1052192cu, 0.0f);
    detail::writeGuest<f32>(0x105218e4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521918u, 1.0f);
    detail::writeGuest<f32>(0x1052196cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x196cu);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105218e0u, 0.5f);
    detail::writeGuest<f32>(0x1052190cu, 1.0f);
    detail::writeGuest<f32>(0x10521914u, 0.0f);
    detail::writeGuest<f32>(0x10521910u, 0.0f);
    detail::writeGuest<f32>(0x10521988u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x105219b8u, 1.0f);
    detail::writeGuest<f32>(0x105218dcu, 0.5f);
    detail::writeGuest<f32>(0x105219a8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105219ccu, 0.0f);
    u32 val_8 = (0x10520000u + 0x19ccu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521998u, 1.0f);
    detail::writeGuest<f32>(0x105219c4u, 1.0f);
    detail::writeGuest<u32>(0x10521894u, 0x0u);
    detail::writeGuest<f32>(0x105219e4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x10521890u, 0x0u);
    detail::writeGuest<f32>(0x105219e0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x1052188cu, 0x0u);
    detail::writeGuest<f32>(0x105219b4u, 1.0f);
    detail::writeGuest<f32>(0x105219c0u, 1.0f);
    detail::writeGuest<f32>(0x105219c8u, 0.5f);
    detail::writeGuest<f32>(0x10521994u, 1.0f);
    detail::writeGuest<f32>(0x10521990u, 0.0f);
    detail::writeGuest<f32>(0x1052199cu, 1.0f);
    detail::writeGuest<f32>(0x105219a0u, 0.0f);
    detail::writeGuest<f32>(0x105219a4u, 1.0f);
    detail::writeGuest<f32>(0x105219b0u, 1.0f);
    detail::writeGuest<f32>(0x105219acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1052197cu, 1.0f);
    detail::writeGuest<f32>(0x10521980u, 1.0f);
    detail::writeGuest<f32>(0x10521984u, 0.0f);
    detail::writeGuest<f32>(0x105219dcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105219bcu, 0.0f);
    detail::writeGuest<u32>(0x10521898u, 0x0u);
    detail::writeGuest<f32>(0x1052198cu, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cf959c, &action_helper_02cf959c);

ksys::act::ai::ActionBase* action_helper_02cfa060(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105219fcu, 0.0f);
    u32 val_1 = (0x10520000u + 0x19fcu);
    detail::writeGuest<f32>(0x105219f0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105219f8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105219ecu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105219f4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521a1cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x1a1cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105219f9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10521a0cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x1a0cu);
    detail::writeGuest<f32>(0x10521a38u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521a48u, 1.0f);
    detail::writeGuest<f32>(0x10521a70u, 0.0f);
    detail::writeGuest<f32>(0x10521a6cu, 1.0f);
    detail::writeGuest<f32>(0x10521a58u, 0.5f);
    detail::writeGuest<u32>(0x105219e8u, 0x0u);
    detail::writeGuest<f32>(0x10521a74u, 0.0f);
    detail::writeGuest<f32>(0x10521a78u, 0.5f);
    detail::writeGuest<f32>(0x10521a9cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x1a9cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521a4cu, 1.0f);
    detail::writeGuest<f32>(0x10521a44u, 1.0f);
    detail::writeGuest<f32>(0x10521aacu, 0.0f);
    u32 val_5 = (0x10520000u + 0x1aacu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521a80u, 1.0f);
    detail::writeGuest<f32>(0x10521a84u, 0.0f);
    detail::writeGuest<f32>(0x10521a50u, 1.0f);
    detail::writeGuest<f32>(0x10521a54u, 1.0f);
    detail::writeGuest<f32>(0x10521a3cu, 1.0f);
    detail::writeGuest<f32>(0x10521a40u, 1.0f);
    detail::writeGuest<f32>(0x10521a34u, 0.5f);
    detail::writeGuest<f32>(0x10521a88u, 1.0f);
    detail::writeGuest<f32>(0x10521a30u, 0.5f);
    detail::writeGuest<f32>(0x10521a68u, 1.0f);
    detail::writeGuest<f32>(0x10521a5cu, 1.0f);
    detail::writeGuest<f32>(0x10521a64u, 0.0f);
    detail::writeGuest<f32>(0x10521a7cu, 0.0f);
    detail::writeGuest<f32>(0x10521a60u, 0.0f);
    detail::writeGuest<f32>(0x10521a8cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x1a8cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10521abcu, 1.0f);
    u32 val_7 = (0x10520000u + 0x1abcu);
    detail::writeGuest<f32>(0x10521a2cu, 0.5f);
    detail::writeGuest<f32>(0x10521b08u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521b14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521b1cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x1b1cu);
    detail::writeGuest<f32>(0x10521af8u, 0.5f);
    detail::writeGuest<f32>(0x10521b34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10521aecu, 1.0f);
    detail::writeGuest<f32>(0x10521af0u, 0.0f);
    detail::writeGuest<f32>(0x10521af4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521b30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10521b2cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521b10u, 1.0f);
    detail::writeGuest<f32>(0x10521b0cu, 0.0f);
    detail::writeGuest<f32>(0x10521b18u, 0.5f);
    detail::writeGuest<f32>(0x10521ad8u, 0.5f);
    detail::writeGuest<f32>(0x10521accu, 1.0f);
    detail::writeGuest<f32>(0x10521ad0u, 1.0f);
    detail::writeGuest<f32>(0x10521ad4u, 0.0f);
    detail::writeGuest<f32>(0x10521b04u, 1.0f);
    detail::writeGuest<f32>(0x10521b00u, 1.0f);
    detail::writeGuest<f32>(0x10521afcu, 0.0f);
    detail::writeGuest<f32>(0x10521ae8u, 1.0f);
    detail::writeGuest<f32>(0x10521adcu, 1.0f);
    detail::writeGuest<f32>(0x10521ae4u, 1.0f);
    detail::writeGuest<f32>(0x10521ae0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cfa060, &action_helper_02cfa060);

ksys::act::ai::ActionBase* action_helper_02cfb398(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10521b5cu, 0.0f);
    u32 val_1 = (0x10520000u + 0x1b5cu);
    detail::writeGuest<f32>(0x10521b50u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10521b58u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10521b4cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10521b54u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521b7cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x1b7cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10521b59u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x10521b98u, 0.5f);
    detail::writeGuest<f32>(0x10521b6cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x1b6cu);
    detail::writeGuest<f32>(0x10521ba8u, 1.0f);
    detail::writeGuest<f32>(0x10521bd0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x10521bb8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10521bccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x10521b38u, 0x0u);
    detail::writeGuest<f32>(0x10521bacu, 1.0f);
    detail::writeGuest<f32>(0x10521becu, 0.0f);
    u32 val_4 = (0x10520000u + 0x1becu);
    detail::writeGuest<f32>(0x10521be0u, 1.0f);
    detail::writeGuest<f32>(0x10521be4u, 0.0f);
    detail::writeGuest<f32>(0x10521be8u, 1.0f);
    detail::writeGuest<f32>(0x10521bd4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10521bfcu, 0.0f);
    u32 val_5 = (0x10520000u + 0x1bfcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x10521bb0u, 1.0f);
    detail::writeGuest<f32>(0x10521bb4u, 1.0f);
    detail::writeGuest<f32>(0x10521c0cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x1c0cu);
    detail::writeGuest<f32>(0x10521ba4u, 1.0f);
    detail::writeGuest<f32>(0x10521bd8u, 0.5f);
    detail::writeGuest<f32>(0x10521b9cu, 1.0f);
    detail::writeGuest<f32>(0x10521ba0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521bdcu, 0.0f);
    detail::writeGuest<f32>(0x10521b94u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521bc8u, 1.0f);
    detail::writeGuest<f32>(0x10521c1cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x1c1cu);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521b90u, 0.5f);
    detail::writeGuest<f32>(0x10521bbcu, 1.0f);
    detail::writeGuest<f32>(0x10521bc4u, 0.0f);
    detail::writeGuest<f32>(0x10521bc0u, 0.0f);
    detail::writeGuest<f32>(0x10521c38u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x10521c68u, 1.0f);
    detail::writeGuest<f32>(0x10521b8cu, 0.5f);
    detail::writeGuest<f32>(0x10521c58u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521c7cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x1c7cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521c48u, 1.0f);
    detail::writeGuest<f32>(0x10521c74u, 1.0f);
    detail::writeGuest<u32>(0x10521b44u, 0x0u);
    detail::writeGuest<f32>(0x10521c94u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x10521b40u, 0x0u);
    detail::writeGuest<f32>(0x10521c90u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x10521b3cu, 0x0u);
    detail::writeGuest<f32>(0x10521c64u, 1.0f);
    detail::writeGuest<f32>(0x10521c70u, 1.0f);
    detail::writeGuest<f32>(0x10521c78u, 0.5f);
    detail::writeGuest<f32>(0x10521c44u, 1.0f);
    detail::writeGuest<f32>(0x10521c40u, 0.0f);
    detail::writeGuest<f32>(0x10521c4cu, 1.0f);
    detail::writeGuest<f32>(0x10521c50u, 0.0f);
    detail::writeGuest<f32>(0x10521c54u, 1.0f);
    detail::writeGuest<f32>(0x10521c60u, 1.0f);
    detail::writeGuest<f32>(0x10521c5cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521c2cu, 1.0f);
    detail::writeGuest<f32>(0x10521c30u, 1.0f);
    detail::writeGuest<f32>(0x10521c34u, 0.0f);
    detail::writeGuest<f32>(0x10521c8cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521c6cu, 0.0f);
    detail::writeGuest<u32>(0x10521b48u, 0x0u);
    detail::writeGuest<f32>(0x10521c3cu, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cfb398, &action_helper_02cfb398);

ksys::act::ai::ActionBase* action_helper_02cfb67c(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cfb67c, &action_helper_02cfb67c);

ksys::act::ai::ActionBase* action_helper_02cfbf18(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10521cacu, 0.0f);
    u32 val_1 = (0x10520000u + 0x1cacu);
    detail::writeGuest<f32>(0x10521ca0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10521ca8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10521c9cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10521ca4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521cccu, 0.5f);
    u32 val_2 = (0x10520000u + 0x1cccu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10521ca9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10521cbcu, 0.0f);
    u32 val_3 = (0x10520000u + 0x1cbcu);
    detail::writeGuest<f32>(0x10521ce8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521cf8u, 1.0f);
    detail::writeGuest<f32>(0x10521d20u, 0.0f);
    detail::writeGuest<f32>(0x10521d1cu, 1.0f);
    detail::writeGuest<f32>(0x10521d08u, 0.5f);
    detail::writeGuest<u32>(0x10521c98u, 0x0u);
    detail::writeGuest<f32>(0x10521d24u, 0.0f);
    detail::writeGuest<f32>(0x10521d28u, 0.5f);
    detail::writeGuest<f32>(0x10521d4cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x1d4cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521cfcu, 1.0f);
    detail::writeGuest<f32>(0x10521cf4u, 1.0f);
    detail::writeGuest<f32>(0x10521d5cu, 0.0f);
    u32 val_5 = (0x10520000u + 0x1d5cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521d30u, 1.0f);
    detail::writeGuest<f32>(0x10521d34u, 0.0f);
    detail::writeGuest<f32>(0x10521d00u, 1.0f);
    detail::writeGuest<f32>(0x10521d04u, 1.0f);
    detail::writeGuest<f32>(0x10521cecu, 1.0f);
    detail::writeGuest<f32>(0x10521cf0u, 1.0f);
    detail::writeGuest<f32>(0x10521ce4u, 0.5f);
    detail::writeGuest<f32>(0x10521d38u, 1.0f);
    detail::writeGuest<f32>(0x10521ce0u, 0.5f);
    detail::writeGuest<f32>(0x10521d18u, 1.0f);
    detail::writeGuest<f32>(0x10521d0cu, 1.0f);
    detail::writeGuest<f32>(0x10521d14u, 0.0f);
    detail::writeGuest<f32>(0x10521d2cu, 0.0f);
    detail::writeGuest<f32>(0x10521d10u, 0.0f);
    detail::writeGuest<f32>(0x10521d3cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x1d3cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10521d6cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x1d6cu);
    detail::writeGuest<f32>(0x10521cdcu, 0.5f);
    detail::writeGuest<f32>(0x10521db8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521dc4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521dccu, 0.0f);
    u32 val_8 = (0x10520000u + 0x1dccu);
    detail::writeGuest<f32>(0x10521da8u, 0.5f);
    detail::writeGuest<f32>(0x10521de4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10521d9cu, 1.0f);
    detail::writeGuest<f32>(0x10521da0u, 0.0f);
    detail::writeGuest<f32>(0x10521da4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521de0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10521ddcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521dc0u, 1.0f);
    detail::writeGuest<f32>(0x10521dbcu, 0.0f);
    detail::writeGuest<f32>(0x10521dc8u, 0.5f);
    detail::writeGuest<f32>(0x10521d88u, 0.5f);
    detail::writeGuest<f32>(0x10521d7cu, 1.0f);
    detail::writeGuest<f32>(0x10521d80u, 1.0f);
    detail::writeGuest<f32>(0x10521d84u, 0.0f);
    detail::writeGuest<f32>(0x10521db4u, 1.0f);
    detail::writeGuest<f32>(0x10521db0u, 1.0f);
    detail::writeGuest<f32>(0x10521dacu, 0.0f);
    detail::writeGuest<f32>(0x10521d98u, 1.0f);
    detail::writeGuest<f32>(0x10521d8cu, 1.0f);
    detail::writeGuest<f32>(0x10521d94u, 1.0f);
    detail::writeGuest<f32>(0x10521d90u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cfbf18, &action_helper_02cfbf18);

ksys::act::ai::ActionBase* action_helper_02cfe468(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10521dfcu, 0.0f);
    u32 val_1 = (0x10520000u + 0x1dfcu);
    detail::writeGuest<f32>(0x10521df0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10521df8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10521decu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10521df4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521e1cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x1e1cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10521df9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10521e0cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x1e0cu);
    detail::writeGuest<f32>(0x10521e38u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521e48u, 1.0f);
    detail::writeGuest<f32>(0x10521e70u, 0.0f);
    detail::writeGuest<f32>(0x10521e6cu, 1.0f);
    detail::writeGuest<f32>(0x10521e58u, 0.5f);
    detail::writeGuest<u32>(0x10521de8u, 0x0u);
    detail::writeGuest<f32>(0x10521e74u, 0.0f);
    detail::writeGuest<f32>(0x10521e78u, 0.5f);
    detail::writeGuest<f32>(0x10521e9cu, 0.0f);
    u32 val_4 = (0x10520000u + 0x1e9cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521e4cu, 1.0f);
    detail::writeGuest<f32>(0x10521e44u, 1.0f);
    detail::writeGuest<f32>(0x10521eacu, 0.0f);
    u32 val_5 = (0x10520000u + 0x1eacu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521e80u, 1.0f);
    detail::writeGuest<f32>(0x10521e84u, 0.0f);
    detail::writeGuest<f32>(0x10521e50u, 1.0f);
    detail::writeGuest<f32>(0x10521e54u, 1.0f);
    detail::writeGuest<f32>(0x10521e3cu, 1.0f);
    detail::writeGuest<f32>(0x10521e40u, 1.0f);
    detail::writeGuest<f32>(0x10521e34u, 0.5f);
    detail::writeGuest<f32>(0x10521e88u, 1.0f);
    detail::writeGuest<f32>(0x10521e30u, 0.5f);
    detail::writeGuest<f32>(0x10521e68u, 1.0f);
    detail::writeGuest<f32>(0x10521e5cu, 1.0f);
    detail::writeGuest<f32>(0x10521e64u, 0.0f);
    detail::writeGuest<f32>(0x10521e7cu, 0.0f);
    detail::writeGuest<f32>(0x10521e60u, 0.0f);
    detail::writeGuest<f32>(0x10521e8cu, 0.0f);
    u32 val_6 = (0x10520000u + 0x1e8cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10521ebcu, 1.0f);
    u32 val_7 = (0x10520000u + 0x1ebcu);
    detail::writeGuest<f32>(0x10521e2cu, 0.5f);
    detail::writeGuest<f32>(0x10521f08u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521f14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521f1cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x1f1cu);
    detail::writeGuest<f32>(0x10521ef8u, 0.5f);
    detail::writeGuest<f32>(0x10521f34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10521eecu, 1.0f);
    detail::writeGuest<f32>(0x10521ef0u, 0.0f);
    detail::writeGuest<f32>(0x10521ef4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10521f30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10521f2cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10521f10u, 1.0f);
    detail::writeGuest<f32>(0x10521f0cu, 0.0f);
    detail::writeGuest<f32>(0x10521f18u, 0.5f);
    detail::writeGuest<f32>(0x10521ed8u, 0.5f);
    detail::writeGuest<f32>(0x10521eccu, 1.0f);
    detail::writeGuest<f32>(0x10521ed0u, 1.0f);
    detail::writeGuest<f32>(0x10521ed4u, 0.0f);
    detail::writeGuest<f32>(0x10521f04u, 1.0f);
    detail::writeGuest<f32>(0x10521f00u, 1.0f);
    detail::writeGuest<f32>(0x10521efcu, 0.0f);
    detail::writeGuest<f32>(0x10521ee8u, 1.0f);
    detail::writeGuest<f32>(0x10521edcu, 1.0f);
    detail::writeGuest<f32>(0x10521ee4u, 1.0f);
    detail::writeGuest<f32>(0x10521ee0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cfe468, &action_helper_02cfe468);

ksys::act::ai::ActionBase* action_helper_02cfe878(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02cfe878, &action_helper_02cfe878);

ksys::act::ai::ActionBase* action_helper_02cfeb90(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10521f4cu, 0.0f);
    u32 val_1 = (0x10520000u + 0x1f4cu);
    detail::writeGuest<f32>(0x10521f40u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10521f48u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10521f3cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10521f44u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521f6cu, 0.5f);
    u32 val_2 = (0x10520000u + 0x1f6cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10521f49u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10521f5cu, 0.0f);
    u32 val_3 = (0x10520000u + 0x1f5cu);
    detail::writeGuest<f32>(0x10521f88u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10521f98u, 1.0f);
    detail::writeGuest<f32>(0x10521fc0u, 0.0f);
    detail::writeGuest<f32>(0x10521fbcu, 1.0f);
    detail::writeGuest<f32>(0x10521fa8u, 0.5f);
    detail::writeGuest<u32>(0x10521f38u, 0x0u);
    detail::writeGuest<f32>(0x10521fc4u, 0.0f);
    detail::writeGuest<f32>(0x10521fc8u, 0.5f);
    detail::writeGuest<f32>(0x10521fecu, 0.0f);
    u32 val_4 = (0x10520000u + 0x1fecu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521f9cu, 1.0f);
    detail::writeGuest<f32>(0x10521f94u, 1.0f);
    detail::writeGuest<f32>(0x10521ffcu, 0.0f);
    u32 val_5 = (0x10520000u + 0x1ffcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10521fd0u, 1.0f);
    detail::writeGuest<f32>(0x10521fd4u, 0.0f);
    detail::writeGuest<f32>(0x10521fa0u, 1.0f);
    detail::writeGuest<f32>(0x10521fa4u, 1.0f);
    detail::writeGuest<f32>(0x10521f8cu, 1.0f);
    detail::writeGuest<f32>(0x10521f90u, 1.0f);
    detail::writeGuest<f32>(0x10521f84u, 0.5f);
    detail::writeGuest<f32>(0x10521fd8u, 1.0f);
    detail::writeGuest<f32>(0x10521f80u, 0.5f);
    detail::writeGuest<f32>(0x10521fb8u, 1.0f);
    detail::writeGuest<f32>(0x10521facu, 1.0f);
    detail::writeGuest<f32>(0x10521fb4u, 0.0f);
    detail::writeGuest<f32>(0x10521fccu, 0.0f);
    detail::writeGuest<f32>(0x10521fb0u, 0.0f);
    detail::writeGuest<f32>(0x10521fdcu, 0.0f);
    u32 val_6 = (0x10520000u + 0x1fdcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1052200cu, 1.0f);
    u32 val_7 = (0x10520000u + 0x200cu);
    detail::writeGuest<f32>(0x10521f7cu, 0.5f);
    detail::writeGuest<f32>(0x10522058u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10522064u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1052206cu, 0.0f);
    u32 val_8 = (0x10520000u + 0x206cu);
    detail::writeGuest<f32>(0x10522048u, 0.5f);
    detail::writeGuest<f32>(0x10522084u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052203cu, 1.0f);
    detail::writeGuest<f32>(0x10522040u, 0.0f);
    detail::writeGuest<f32>(0x10522044u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10522080u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1052207cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10522060u, 1.0f);
    detail::writeGuest<f32>(0x1052205cu, 0.0f);
    detail::writeGuest<f32>(0x10522068u, 0.5f);
    detail::writeGuest<f32>(0x10522028u, 0.5f);
    detail::writeGuest<f32>(0x1052201cu, 1.0f);
    detail::writeGuest<f32>(0x10522020u, 1.0f);
    detail::writeGuest<f32>(0x10522024u, 0.0f);
    detail::writeGuest<f32>(0x10522054u, 1.0f);
    detail::writeGuest<f32>(0x10522050u, 1.0f);
    detail::writeGuest<f32>(0x1052204cu, 0.0f);
    detail::writeGuest<f32>(0x10522038u, 1.0f);
    detail::writeGuest<f32>(0x1052202cu, 1.0f);
    detail::writeGuest<f32>(0x10522034u, 1.0f);
    detail::writeGuest<f32>(0x10522030u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02cfeb90, &action_helper_02cfeb90);

ksys::act::ai::ActionBase* action_helper_03113084(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1054b0e8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1054b0f0u, 1.0f);
    u32 val_1 = (0x10550000u + 0xffffb0f0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x20, 1.0f);
    detail::writeGuest<u32>(0x1054b0d8u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x14, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x18, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x30, 0.0f);
    detail::writeGuest<f32>(0x1054b0dcu, 0.008726646f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x40, 0.0f);
    detail::writeGuest<f32>(0x1054b0e4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1054b0ecu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x10, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x24, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x3c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x44, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x38, 0.0f);
    detail::writeGuest<f32>(0x1054b0e0u, 2.7925267f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x03113084, &action_helper_03113084);

ksys::act::ai::ActionBase* action_helper_03116ccc(u32 param_u0, u32 param_u1, u32 param_u2) {
    (void)param_u0;
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03467dd8u, param_u2, param_u1, param_u2);
}
BOTW_EXPORT(0x03116ccc, &action_helper_03116ccc);

ksys::act::ai::ActionBase* action_helper_03116e8c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03116e8c, &action_helper_03116e8c);

ksys::act::ai::ActionBase* action_helper_03117ff4() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x031197a4u);
}
BOTW_EXPORT(0x03117ff4, &action_helper_03117ff4);

ksys::act::ai::ActionBase* action_helper_031196d4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x031196d4, &action_helper_031196d4);

ksys::act::ai::ActionBase* action_helper_03119b88() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03119b88, &action_helper_03119b88);

ksys::act::ai::ActionBase* action_helper_03119b90() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03119b90, &action_helper_03119b90);

ksys::act::ai::ActionBase* action_helper_03119b98() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03119b98, &action_helper_03119b98);

ksys::act::ai::ActionBase* action_helper_03119ba0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03119ba0, &action_helper_03119ba0);

ksys::act::ai::ActionBase* action_helper_03119ba8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03119ba8, &action_helper_03119ba8);

ksys::act::ai::ActionBase* action_helper_03119bb0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03119bb0, &action_helper_03119bb0);

ksys::act::ai::ActionBase* action_helper_03119bbc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03119bbc, &action_helper_03119bbc);

ksys::act::ai::ActionBase* action_helper_03119bc4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03119bc4, &action_helper_03119bc4);

ksys::act::ai::ActionBase* action_helper_03119bcc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03119bcc, &action_helper_03119bcc);

ksys::act::ai::ActionBase* action_helper_03119bd4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03119bd4, &action_helper_03119bd4);

ksys::act::ai::ActionBase* action_helper_03119bf4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03119bf4, &action_helper_03119bf4);

ksys::act::ai::ActionBase* action_helper_03119bfc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03119bfc, &action_helper_03119bfc);

ksys::act::ai::ActionBase* action_helper_03119c04(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487e78u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10280000u + 0x2724u);
        detail::writeGuest<u32>(0x10487e78u, 0x1u);
        detail::writeGuest<u32>(0x10487e74u, val_2);
    }
    if (!((param_u1 == 0x10487e74u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x10282714u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x10282704u);
            }
            u32 val_8 = (param_u1 ^ 0x10486d38u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x03119c04, &action_helper_03119c04);

ksys::act::ai::ActionBase* action_helper_0311c598() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xffffffffu);
}
BOTW_EXPORT(0x0311c598, &action_helper_0311c598);

ksys::act::ai::ActionBase* action_helper_0311c5a0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0311c5a0, &action_helper_0311c5a0);

ksys::act::ai::ActionBase* action_helper_0311c5a8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0311c5a8, &action_helper_0311c5a8);

ksys::act::ai::ActionBase* action_helper_03261e30() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03261e30, &action_helper_03261e30);

ksys::act::ai::ActionBase* action_helper_03261e38() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03261e38, &action_helper_03261e38);

ksys::act::ai::ActionBase* action_helper_03261e40() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03261e40, &action_helper_03261e40);

ksys::act::ai::ActionBase* action_helper_03261e48() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03261e48, &action_helper_03261e48);

ksys::act::ai::ActionBase* action_helper_03261e50() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03261e50, &action_helper_03261e50);

ksys::act::ai::ActionBase* action_helper_03261e58() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03261e58, &action_helper_03261e58);

ksys::act::ai::ActionBase* action_helper_03261e60() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03261e60, &action_helper_03261e60);

ksys::act::ai::ActionBase* action_helper_03261e6c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03261e6c, &action_helper_03261e6c);

ksys::act::ai::ActionBase* action_helper_03261e74() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03261e74, &action_helper_03261e74);

ksys::act::ai::ActionBase* action_helper_03261e7c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03261e7c, &action_helper_03261e7c);

ksys::act::ai::ActionBase* action_helper_03261e84() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03261e84, &action_helper_03261e84);

ksys::act::ai::ActionBase* action_helper_03261ea4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03261ea4, &action_helper_03261ea4);

ksys::act::ai::ActionBase* action_helper_03261eac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03261eac, &action_helper_03261eac);

ksys::act::ai::ActionBase* action_helper_03261f30(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) > 0) {
        u32 mval_3 = val_2;
        if (!(!((static_cast<s32>(val_2) > 255)))) {
            mval_3 = 0xffu;
        }
        detail::writeField<u8>(param_p0, 0x1c, static_cast<u8>(mval_3));
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    } else {
        detail::writeField<u8>(param_p0, 0x1c, static_cast<u8>(0x1u));
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
}
BOTW_EXPORT(0x03261f30, &action_helper_03261f30);

ksys::act::ai::ActionBase* action_helper_03263668(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) == -1) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    detail::writeField<u32>(detail::globalPtr(val_1), 0x0, 0xffffffffu);
    u32 gval_3 = detail::readGlobal<u32>(0x1047b444u);
    if (static_cast<s32>(gval_3) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(gval_3);
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0361f468u, gval_3, val_2);
}
BOTW_EXPORT(0x03263668, &action_helper_03263668);

ksys::act::ai::ActionBase* action_helper_03267eb4(void* param_p0) {
    botw::abi::call<void>(0x03267614u, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x0379884cu, val_2);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x03267eb4, &action_helper_03267eb4);

ksys::act::ai::ActionBase* action_helper_0326c308() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xffffffffu);
}
BOTW_EXPORT(0x0326c308, &action_helper_0326c308);

ksys::act::ai::ActionBase* action_helper_0326c310() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0326c310, &action_helper_0326c310);

ksys::act::ai::ActionBase* action_helper_0326c318() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0326c318, &action_helper_0326c318);

ksys::act::ai::ActionBase* action_helper_0327ee40() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0327ee40, &action_helper_0327ee40);

ksys::act::ai::ActionBase* action_helper_0327eed4(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x032876d4u, val_1);
}
BOTW_EXPORT(0x0327eed4, &action_helper_0327eed4);

ksys::act::ai::ActionBase* action_helper_0327ef68() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327ef68, &action_helper_0327ef68);

ksys::act::ai::ActionBase* action_helper_0327ef70() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327ef70, &action_helper_0327ef70);

ksys::act::ai::ActionBase* action_helper_0327ef78() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0327ef78, &action_helper_0327ef78);

ksys::act::ai::ActionBase* action_helper_0327ef80() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0327ef80, &action_helper_0327ef80);

ksys::act::ai::ActionBase* action_helper_0327ef90() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327ef90, &action_helper_0327ef90);

ksys::act::ai::ActionBase* action_helper_0327ef98() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0327ef98, &action_helper_0327ef98);

ksys::act::ai::ActionBase* action_helper_0327efa4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327efa4, &action_helper_0327efa4);

ksys::act::ai::ActionBase* action_helper_0327efac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327efac, &action_helper_0327efac);

ksys::act::ai::ActionBase* action_helper_0327efb4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0327efb4, &action_helper_0327efb4);

ksys::act::ai::ActionBase* action_helper_0327efbc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327efbc, &action_helper_0327efbc);

ksys::act::ai::ActionBase* action_helper_0327efdc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327efdc, &action_helper_0327efdc);

ksys::act::ai::ActionBase* action_helper_0327efe4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0327efe4, &action_helper_0327efe4);

ksys::act::ai::ActionBase* action_helper_0327eff4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327eff4, &action_helper_0327eff4);

ksys::act::ai::ActionBase* action_helper_0327effc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327effc, &action_helper_0327effc);

ksys::act::ai::ActionBase* action_helper_0327f004(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10486d78u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x102a0000u + 0xffffe804u);
        detail::writeGuest<u32>(0x10486d78u, 0x1u);
        detail::writeGuest<u32>(0x10486e2cu, val_2);
    }
    if (!((param_u1 == 0x10486e2cu))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x1029e7f4u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x1029e7e4u);
            }
            u32 val_8 = (param_u1 ^ 0x10486d38u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0327f004, &action_helper_0327f004);

ksys::act::ai::ActionBase* action_helper_0327f180(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0327f3e0u, val_1);
}
BOTW_EXPORT(0x0327f180, &action_helper_0327f180);

ksys::act::ai::ActionBase* action_helper_0327f188(u32 param_u0, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x030dffc0u, detail::addOffset(stack_buf.ptr(), 0x8), param_u1);
    u32 res_2 = botw::abi::call<u32>(0x032eee7cu, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!((static_cast<s32>(res_2) == 0))) {
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3800014u);
        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x030e9a28u, param_u0);
    }
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0327f188, &action_helper_0327f188);

ksys::act::ai::ActionBase* action_helper_0327f3e0(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x1cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x0327f3e0, &action_helper_0327f3e0);

ksys::act::ai::ActionBase* action_helper_0327f5f4(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0327fdf4u, val_1);
}
BOTW_EXPORT(0x0327f5f4, &action_helper_0327f5f4);

ksys::act::ai::ActionBase* action_helper_0327f5fc(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0327faa0u, val_1);
}
BOTW_EXPORT(0x0327f5fc, &action_helper_0327f5fc);

ksys::act::ai::ActionBase* action_helper_0327f604(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0327fe90u, val_1);
}
BOTW_EXPORT(0x0327f604, &action_helper_0327f604);

ksys::act::ai::ActionBase* action_helper_0327faa0(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x2cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x0327faa0, &action_helper_0327faa0);

ksys::act::ai::ActionBase* action_helper_0327fe88(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03280290u, val_1);
}
BOTW_EXPORT(0x0327fe88, &action_helper_0327fe88);

ksys::act::ai::ActionBase* action_helper_0327ff7c(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0327fe90u, val_1);
}
BOTW_EXPORT(0x0327ff7c, &action_helper_0327ff7c);

ksys::act::ai::ActionBase* action_helper_03280290(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x2cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03280290, &action_helper_03280290);

ksys::act::ai::ActionBase* action_helper_032802bc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x032802bc, &action_helper_032802bc);

ksys::act::ai::ActionBase* action_helper_032802c4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x032802c4, &action_helper_032802c4);

ksys::act::ai::ActionBase* action_helper_032802cc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x032802cc, &action_helper_032802cc);

ksys::act::ai::ActionBase* action_helper_032802d8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x032802d8, &action_helper_032802d8);

ksys::act::ai::ActionBase* action_helper_032802e0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x032802e0, &action_helper_032802e0);

ksys::act::ai::ActionBase* action_helper_032802ec() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x032802ec, &action_helper_032802ec);

ksys::act::ai::ActionBase* action_helper_032802f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x032802f4, &action_helper_032802f4);

ksys::act::ai::ActionBase* action_helper_032802fc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x032802fc, &action_helper_032802fc);

ksys::act::ai::ActionBase* action_helper_03280304() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03280304, &action_helper_03280304);

ksys::act::ai::ActionBase* action_helper_03280324() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03280324, &action_helper_03280324);

ksys::act::ai::ActionBase* action_helper_0328032c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0328032c, &action_helper_0328032c);

ksys::act::ai::ActionBase* action_helper_03280334(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487614u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10487614u, 0x1u);
        detail::writeGuest<u32>(0x10487618u, 0x1029ee14u);
    }
    if (!((param_u1 == 0x10487618u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10486d78u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10486d78u, 0x1u);
            detail::writeGuest<u32>(0x10486e2cu, 0x1029ee04u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10486e2cu))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x1029edf4u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x102a0000u + 0xffffede4u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x03280334, &action_helper_03280334);

ksys::act::ai::ActionBase* action_helper_03280434() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03280434, &action_helper_03280434);

ksys::act::ai::ActionBase* action_helper_03280640(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03280930u, val_1);
}
BOTW_EXPORT(0x03280640, &action_helper_03280640);

ksys::act::ai::ActionBase* action_helper_03280750(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03280648u, val_1);
}
BOTW_EXPORT(0x03280750, &action_helper_03280750);

ksys::act::ai::ActionBase* action_helper_03280930(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x1cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03280930, &action_helper_03280930);

ksys::act::ai::ActionBase* action_helper_03280b94(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03280db0u, val_1);
}
BOTW_EXPORT(0x03280b94, &action_helper_03280b94);

ksys::act::ai::ActionBase* action_helper_03280db0(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x1cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03280db0, &action_helper_03280db0);

ksys::act::ai::ActionBase* action_helper_032812ac(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0328177cu, val_1);
}
BOTW_EXPORT(0x032812ac, &action_helper_032812ac);

ksys::act::ai::ActionBase* action_helper_03281320(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x032812b4u, val_1);
}
BOTW_EXPORT(0x03281320, &action_helper_03281320);

ksys::act::ai::ActionBase* action_helper_0328177c(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x24u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x0328177c, &action_helper_0328177c);

ksys::act::ai::ActionBase* action_helper_032bd908(void* param_p0, u32 param_u1) {
    if (!((static_cast<s32>(param_u1) < 0))) {
        u32 mval_1 = param_u1;
        if (!(!((static_cast<s32>(param_u1) > static_cast<s32>(0x5b8d7fu))))) {
            mval_1 = 0x5b8d7fu;
        }
        detail::writeField<u32>(param_p0, 0xc, mval_1);
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    } else {
        detail::writeField<u32>(param_p0, 0xc, 0x0u);
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
}
BOTW_EXPORT(0x032bd908, &action_helper_032bd908);

ksys::act::ai::ActionBase* action_helper_032c03c4() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03116cccu);
}
BOTW_EXPORT(0x032c03c4, &action_helper_032c03c4);

ksys::act::ai::ActionBase* action_helper_032c9f2c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x10486898u);
    u32 val_2 = (0x10480000u + 0x6898u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10492ce8u, 0x102a8024u);
    }
    if (!((param_u1 == 0x10492ce8u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ce8u);
        u32 val_4 = (0x10480000u + 0x5ce8u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x102a0000u + 0x7ff4u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10485cecu, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x10485cecu);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x032c9f2c, &action_helper_032c9f2c);

ksys::act::ai::ActionBase* action_helper_032cd5d0(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x10486898u);
    u32 val_2 = (0x10480000u + 0x6898u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10492ce8u, 0x102a8794u);
    }
    if (!((param_u1 == 0x10492ce8u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ce8u);
        u32 val_4 = (0x10480000u + 0x5ce8u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x102b0000u + 0xffff8764u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10485cecu, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x10485cecu);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x032cd5d0, &action_helper_032cd5d0);

ksys::act::ai::ActionBase* action_helper_032ce4c8(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1054d340u, 0.0f);
    u32 val_1 = (0x10550000u + 0xffffd340u);
    detail::writeGuest<f32>(0x1054d34cu, 0.44f);
    u32 val_2 = (0x10550000u + 0xffffd34cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1054d334u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1054d33cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1054d338u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.15f);
    detail::writeGuest<u32>(0x1054d330u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, -0.25f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x032ce4c8, &action_helper_032ce4c8);

ksys::act::ai::ActionBase* action_helper_032ce86c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x032ce86c, &action_helper_032ce86c);

ksys::act::ai::ActionBase* action_helper_032ce920(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x10486898u);
    u32 val_2 = (0x10480000u + 0x6898u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10492ce8u, 0x102a8990u);
    }
    if (!((param_u1 == 0x10492ce8u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ce8u);
        u32 val_4 = (0x10480000u + 0x5ce8u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x102b0000u + 0xffff8960u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10485cecu, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x10485cecu);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x032ce920, &action_helper_032ce920);

ksys::act::ai::ActionBase* action_helper_032cf460(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1054d374u, -0.055f);
    u32 val_1 = (0x10550000u + 0xffffd374u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.14f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1054d35cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1054d364u, 0x8004efu);
    detail::writeGuest<f32>(0x1054d360u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1054d368u, 0.0f);
    u32 val_2 = (0x10550000u + 0xffffd368u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u32>(0x1054d358u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, -1.134464f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x032cf460, &action_helper_032cf460);

ksys::act::ai::ActionBase* action_helper_032cf8fc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x123c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(static_cast<u32>(flag_2)) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1054d390u);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1054d368u);
}
BOTW_EXPORT(0x032cf8fc, &action_helper_032cf8fc);

ksys::act::ai::ActionBase* action_helper_032cf920(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x123c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(static_cast<u32>(flag_2)) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1054d39cu);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1054d374u);
}
BOTW_EXPORT(0x032cf920, &action_helper_032cf920);

ksys::act::ai::ActionBase* action_helper_032d0294(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1054d39cu, -0.01f);
    u32 val_1 = (0x10550000u + 0xffffd39cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.14f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1054d384u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1054d38cu, 0x8004efu);
    detail::writeGuest<f32>(0x1054d388u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1054d390u, 0.0f);
    u32 val_2 = (0x10550000u + 0xffffd390u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u32>(0x1054d380u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, -1.012291f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x032d0294, &action_helper_032d0294);

ksys::act::ai::ActionBase* action_helper_032d0580(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x10486898u);
    u32 val_2 = (0x10480000u + 0x6898u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10492ce8u, 0x102a8dd8u);
    }
    if (!((param_u1 == 0x10492ce8u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ce8u);
        u32 val_4 = (0x10480000u + 0x5ce8u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x102b0000u + 0xffff8da8u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10485cecu, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x10485cecu);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x032d0580, &action_helper_032d0580);

ksys::act::ai::ActionBase* action_helper_032d0724(u32 param_u0) {
    u32 val_1 = (param_u0 - 0xcu);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x032d05f8u, val_1);
}
BOTW_EXPORT(0x032d0724, &action_helper_032d0724);

ksys::act::ai::ActionBase* action_helper_032d1550(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048fdf4u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x102b0000u + 0xffff90a0u);
        detail::writeGuest<u32>(0x1048fdf4u, 0x1u);
        detail::writeGuest<u32>(0x10492d08u, val_2);
    }
    if (!((param_u1 == 0x10492d08u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487140u);
        u32 val_4 = (0x10480000u + 0x7140u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10489444u, 0x102a9080u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10489444u))) {
            u32 gval_6 = detail::readGlobal<u32>(0x1048713cu);
            u32 val_7 = (0x10480000u + 0x713cu);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10489440u, 0x102a8fe0u);
            }
            u32 val_8 = (param_u1 ^ 0x10489440u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x032d1550, &action_helper_032d1550);

ksys::act::ai::ActionBase* action_helper_03324c7c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324c7c, &action_helper_03324c7c);

ksys::act::ai::ActionBase* action_helper_03324c84() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324c84, &action_helper_03324c84);

ksys::act::ai::ActionBase* action_helper_03324c94() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324c94, &action_helper_03324c94);

ksys::act::ai::ActionBase* action_helper_03324c9c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324c9c, &action_helper_03324c9c);

ksys::act::ai::ActionBase* action_helper_03324ca4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324ca4, &action_helper_03324ca4);

ksys::act::ai::ActionBase* action_helper_03324cac() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x037988c4u);
}
BOTW_EXPORT(0x03324cac, &action_helper_03324cac);

ksys::act::ai::ActionBase* action_helper_03324cc0() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0379c1c4u);
}
BOTW_EXPORT(0x03324cc0, &action_helper_03324cc0);

ksys::act::ai::ActionBase* action_helper_03324cd0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03324cd0, &action_helper_03324cd0);

ksys::act::ai::ActionBase* action_helper_03324cf4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324cf4, &action_helper_03324cf4);

ksys::act::ai::ActionBase* action_helper_03324cfc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324cfc, &action_helper_03324cfc);

ksys::act::ai::ActionBase* action_helper_03324d04() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d04, &action_helper_03324d04);

ksys::act::ai::ActionBase* action_helper_03324d0c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03324d0c, &action_helper_03324d0c);

ksys::act::ai::ActionBase* action_helper_03324d14() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d14, &action_helper_03324d14);

ksys::act::ai::ActionBase* action_helper_03324d20() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d20, &action_helper_03324d20);

ksys::act::ai::ActionBase* action_helper_03324d3c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d3c, &action_helper_03324d3c);

ksys::act::ai::ActionBase* action_helper_03324d44() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d44, &action_helper_03324d44);

ksys::act::ai::ActionBase* action_helper_03324d4c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d4c, &action_helper_03324d4c);

ksys::act::ai::ActionBase* action_helper_03324d54() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d54, &action_helper_03324d54);

ksys::act::ai::ActionBase* action_helper_03324d5c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d5c, &action_helper_03324d5c);

ksys::act::ai::ActionBase* action_helper_03324d64() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03324d64, &action_helper_03324d64);

ksys::act::ai::ActionBase* action_helper_03324d6c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x8u);
}
BOTW_EXPORT(0x03324d6c, &action_helper_03324d6c);

ksys::act::ai::ActionBase* action_helper_03324d84() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d84, &action_helper_03324d84);

ksys::act::ai::ActionBase* action_helper_03324d90() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d90, &action_helper_03324d90);

ksys::act::ai::ActionBase* action_helper_03324d98() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324d98, &action_helper_03324d98);

ksys::act::ai::ActionBase* action_helper_03324da0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324da0, &action_helper_03324da0);

ksys::act::ai::ActionBase* action_helper_03324da8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324da8, &action_helper_03324da8);

ksys::act::ai::ActionBase* action_helper_03324db0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324db0, &action_helper_03324db0);

ksys::act::ai::ActionBase* action_helper_03324db8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324db8, &action_helper_03324db8);

ksys::act::ai::ActionBase* action_helper_03324dc0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324dc0, &action_helper_03324dc0);

ksys::act::ai::ActionBase* action_helper_03324dc8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324dc8, &action_helper_03324dc8);

ksys::act::ai::ActionBase* action_helper_03324dd0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324dd0, &action_helper_03324dd0);

ksys::act::ai::ActionBase* action_helper_03324dd8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324dd8, &action_helper_03324dd8);

ksys::act::ai::ActionBase* action_helper_03324de0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324de0, &action_helper_03324de0);

ksys::act::ai::ActionBase* action_helper_03324de8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324de8, &action_helper_03324de8);

ksys::act::ai::ActionBase* action_helper_03324df0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324df0, &action_helper_03324df0);

ksys::act::ai::ActionBase* action_helper_03324df8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324df8, &action_helper_03324df8);

ksys::act::ai::ActionBase* action_helper_03324e00() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324e00, &action_helper_03324e00);

ksys::act::ai::ActionBase* action_helper_03324e08() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324e08, &action_helper_03324e08);

ksys::act::ai::ActionBase* action_helper_03324e14() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03324e14, &action_helper_03324e14);

ksys::act::ai::ActionBase* action_helper_03325c48(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x20);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x1c);
    detail::vcallWithThis<void>(param_p0, 0x20, 0x1c, detail::addOffset(param_p0, 0x1c));
    u32 val_4 = detail::readField<u32>(param_p0, 0x1c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x03325c48, &action_helper_03325c48);

ksys::act::ai::ActionBase* action_helper_0333fed8(void* param_p0, u32 param_u1) {
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(detail::guestAddrOf(param_p0)) == 0))) {
        u32 val_2 = (0x102b0000u + 0x3d30u);
        detail::writeField<u32>(param_p0, 0x18c, val_2);
        u32 res_3 = botw::abi::call<u32>(0x0420cd64u, detail::addOffset(param_p0, 0x190), 0x2u,
                                         0x1340u, 0x3340b5cu, 0x0u);
        u32 val_4 = (param_u1 & 0x1u);
        u32 mval_5 = res_3;
        if (!((static_cast<s32>(val_4) == 0))) {
            u32 res_6 = botw::abi::call<u32>(0x0308e6d0u, param_p0);
            mval_5 = res_6;
        }
        mval_1 = mval_5;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0333fed8, &action_helper_0333fed8);

ksys::act::ai::ActionBase* action_helper_0333ff4c(void* param_p0, u32 param_u1, u32 param_u2) {
    u32 val_1 = static_cast<u32>(static_cast<s32>(param_u1) * 4928);
    u32 val_2 = static_cast<u32>(static_cast<s32>(param_u2) * 1604);
    u32 val_3 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x190)) + val_1);
    u32 val_4 = (val_3 + 0x28u);
    u32 val_5 = (val_4 + val_2);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x0333ff4c, &action_helper_0333ff4c);

ksys::act::ai::ActionBase* action_helper_033404d0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x033404d0, &action_helper_033404d0);

ksys::act::ai::ActionBase* action_helper_033404d8(void* param_p0) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(param_p0)) == 0))) {
        botw::abi::call<void>(0x03acfe58u, param_p0);
        u32 val_3 = (0x102b0000u + 0x3494u);
        detail::writeField<u32>(param_p0, 0x8, val_3);
        mval_1 = detail::guestAddrOf(param_p0);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x10u);
        if (!((static_cast<s32>(res_4) == 0))) {
            botw::abi::call<void>(0x03acfe58u, res_4);
            u32 val_6 = (0x102b0000u + 0x3494u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0x8, val_6);
        }
        mval_1 = res_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x033404d8, &action_helper_033404d8);

ksys::act::ai::ActionBase* action_helper_03340540() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x03340540, &action_helper_03340540);

ksys::act::ai::ActionBase* action_helper_03340548(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03340548, &action_helper_03340548);

ksys::act::ai::ActionBase* action_helper_03340550(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03340550, &action_helper_03340550);

ksys::act::ai::ActionBase* action_helper_03340558(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03340558, &action_helper_03340558);

ksys::act::ai::ActionBase* action_helper_03340560(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03340560, &action_helper_03340560);

ksys::act::ai::ActionBase* action_helper_03340568() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03340568, &action_helper_03340568);

ksys::act::ai::ActionBase* action_helper_03340584() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03340584, &action_helper_03340584);

ksys::act::ai::ActionBase* action_helper_0334058c(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x0334058c, &action_helper_0334058c);

ksys::act::ai::ActionBase* action_helper_03340594(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03340594, &action_helper_03340594);

ksys::act::ai::ActionBase* action_helper_0334059c(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x0334059c, &action_helper_0334059c);

ksys::act::ai::ActionBase* action_helper_033405a4(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x033405a4, &action_helper_033405a4);

ksys::act::ai::ActionBase* action_helper_033405ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x4u);
}
BOTW_EXPORT(0x033405ac, &action_helper_033405ac);

ksys::act::ai::ActionBase* action_helper_033405c8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x4u);
}
BOTW_EXPORT(0x033405c8, &action_helper_033405c8);

ksys::act::ai::ActionBase* action_helper_033405d0(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x033405d0, &action_helper_033405d0);

ksys::act::ai::ActionBase* action_helper_033405d8(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x033405d8, &action_helper_033405d8);

ksys::act::ai::ActionBase* action_helper_033405e0(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x033405e0, &action_helper_033405e0);

ksys::act::ai::ActionBase* action_helper_033405e8(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x033405e8, &action_helper_033405e8);

ksys::act::ai::ActionBase* action_helper_033405f0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xcu);
}
BOTW_EXPORT(0x033405f0, &action_helper_033405f0);

ksys::act::ai::ActionBase* action_helper_033407dc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x8u);
}
BOTW_EXPORT(0x033407dc, &action_helper_033407dc);

ksys::act::ai::ActionBase* action_helper_033407e4(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x10);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x1c);
    detail::vcallWithThis<void>(param_p0, 0x10, 0x1c, detail::addOffset(param_p0, 0xc));
    u32 val_4 = detail::readField<u32>(param_p0, 0xc);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x033407e4, &action_helper_033407e4);

ksys::act::ai::ActionBase* action_helper_03340824(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x10);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x1c);
    detail::vcallWithThis<void>(param_p0, 0x10, 0x1c, detail::addOffset(param_p0, 0xc));
    u32 val_4 = detail::readField<u32>(param_p0, 0xc);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x03340824, &action_helper_03340824);

ksys::act::ai::ActionBase* action_helper_03340864(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x03340864, &action_helper_03340864);

ksys::act::ai::ActionBase* action_helper_0334086c(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x0334086c, &action_helper_0334086c);

ksys::act::ai::ActionBase* action_helper_03340874() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x40u);
}
BOTW_EXPORT(0x03340874, &action_helper_03340874);

ksys::act::ai::ActionBase* action_helper_03340a38() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03340a38, &action_helper_03340a38);

ksys::act::ai::ActionBase* action_helper_03340a44() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03340a44, &action_helper_03340a44);

ksys::act::ai::ActionBase* action_helper_03340a50(void* param_p0, void* param_p1) {
    u32 val_1 = detail::readField<u32>(param_p1, 0x0);
    u32 val_2 = detail::readField<u32>(param_p0, 0xc);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = (val_3 ^ val_2);
    u32 val_5 = detail::countLeadingZeros(val_4);
    u32 val_6 = (val_5 >> 5u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_6);
}
BOTW_EXPORT(0x03340a50, &action_helper_03340a50);

ksys::act::ai::ActionBase* action_helper_03340a6c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x03340a6c, &action_helper_03340a6c);

ksys::act::ai::ActionBase* action_helper_03340a78(void* param_p0, void* param_p1) {
    u32 val_1 = detail::readField<u32>(param_p1, 0x0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x10);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = (val_3 ^ val_2);
    u32 val_5 = detail::countLeadingZeros(val_4);
    u32 val_6 = (val_5 >> 5u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_6);
}
BOTW_EXPORT(0x03340a78, &action_helper_03340a78);

ksys::act::ai::ActionBase* action_helper_03340ac8(void* param_p0, u32 param_u1) {
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(detail::guestAddrOf(param_p0)) == 0))) {
        detail::writeField<u32>(param_p0, 0x24, 0x102b343cu);
        botw::abi::call<void>(0x0420cd64u, detail::addOffset(param_p0, 0x220), 0x5u, 0xc8u,
                              0x3340ab4u, 0x0u);
        u32 res_3 = botw::abi::call<u32>(0x0420cd64u, detail::addOffset(param_p0, 0x28), 0x3u,
                                         0xa8u, 0x3340aa0u, 0x0u);
        u32 val_4 = (param_u1 & 0x1u);
        u32 mval_5 = res_3;
        if (!((static_cast<s32>(val_4) == 0))) {
            u32 res_6 = botw::abi::call<u32>(0x0308e6d0u, param_p0);
            mval_5 = res_6;
        }
        mval_1 = mval_5;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x03340ac8, &action_helper_03340ac8);

ksys::act::ai::ActionBase* action_helper_03340b5c(void* param_p0, u32 param_u1) {
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(detail::guestAddrOf(param_p0)) == 0))) {
        detail::writeField<u32>(param_p0, 0x24, 0x102b3484u);
        botw::abi::call<void>(0x0420cd64u, detail::addOffset(param_p0, 0x1310), 0x3u, 0x10u,
                              0x334052cu, 0x0u);
        u32 res_3 = botw::abi::call<u32>(0x0420cd64u, detail::addOffset(param_p0, 0x28), 0x3u,
                                         0x644u, 0x3340ac8u, 0x0u);
        u32 val_4 = (param_u1 & 0x1u);
        u32 mval_5 = res_3;
        if (!((static_cast<s32>(val_4) == 0))) {
            u32 res_6 = botw::abi::call<u32>(0x0308e6d0u, param_p0);
            mval_5 = res_6;
        }
        mval_1 = mval_5;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x03340b5c, &action_helper_03340b5c);

ksys::act::ai::ActionBase* action_helper_033411f8(u32 param_u0, void* param_p1) {
    (void)param_u0;
    f32 fval_1 = detail::readField<f32>(param_p1, 0x0);
    u32 mval_2 = 0x1u;
    if (!(!((static_cast<f64>(fval_1) == static_cast<f64>(0.0f))))) {
        f32 fval_3 = detail::readField<f32>(param_p1, 0x4);
        u32 mval_4 = 0x1u;
        if (!(!((static_cast<f64>(fval_3) == static_cast<f64>(0.0f))))) {
            mval_4 = 0x0u;
        }
        mval_2 = mval_4;
    }
    u32 val_5 = (mval_2 & 0xffu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x033411f8, &action_helper_033411f8);

ksys::act::ai::ActionBase* action_helper_03341228(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(param_u1) == 3))) {
        detail::writeField<u32>(param_p0, 0x10, param_u1);
        detail::writeField<u32>(param_p0, 0x14, 0xffffffffu);
        mval_1 = 0x1u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x102b3fdcu);
        u32 val_3 = (0x102b0000u + 0x3fdcu);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        u32 val_5 = detail::readField<u32>(param_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_2);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x394);
        u32 res_7 = botw::abi::call<u32>(0x0370f324u, val_6, 0x16u, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        u32 mval_8 = 0u;
        if (static_cast<s32>(res_7) == 0) {
            detail::writeField<u32>(param_p0, 0x10, param_u1);
            detail::writeField<u32>(param_p0, 0x14, 0xffffffffu);
            mval_8 = 0x1u;
        } else {
            u32 mval_9 = 0x0u;
            if (!((static_cast<s32>(param_u2) == 0))) {
                detail::writeField<u32>(param_p0, 0x10, param_u1);
                detail::writeField<u32>(param_p0, 0x14, 0xffffffffu);
                mval_9 = 0x1u;
            }
            mval_8 = mval_9;
        }
        mval_1 = mval_8;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x03341228, &action_helper_03341228);

ksys::act::ai::ActionBase* action_helper_03341460(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
    u32 res_3 = botw::abi::call<u32>(0x0382c71cu, val_2);
    detail::writeField<u8>(param_p0, 0x1b8, static_cast<u8>(0x0u));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x03341460, &action_helper_03341460);

ksys::act::ai::ActionBase* action_helper_03344a50(void* param_p0, u32 param_u1) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x184);
    u32 mval_2 = 0u;
    if (static_cast<s32>(static_cast<u32>(flag_1)) == 0) {
        u32 res_3 = botw::abi::call<u32>(0x033445d8u, param_p0, param_u1);
        if (!((static_cast<s32>(res_3) == 0))) {
            detail::writeField<u8>(param_p0, 0x184, static_cast<u8>(0x1u));
        }
        mval_2 = res_3;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x03344560u, param_p0, param_u1);
        u32 mval_5 = 0u;
        if (!((static_cast<s32>(res_4) == 0))) {
            u32 res_6 = botw::abi::call<u32>(0x033445d8u, param_p0, param_u1);
            if (!((static_cast<s32>(res_6) == 0))) {
                detail::writeField<u8>(param_p0, 0x184, static_cast<u8>(0x1u));
            }
            mval_5 = res_6;
        } else {
            detail::writeField<u8>(param_p0, 0x184, static_cast<u8>(0x0u));
            mval_5 = res_4;
        }
        mval_2 = mval_5;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_2);
}
BOTW_EXPORT(0x03344a50, &action_helper_03344a50);

ksys::act::ai::ActionBase* action_helper_0334511c(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(param_p2, 0x28);
    f32 fval_2 = detail::readField<f32>(param_p2, 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_1);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(param_p2, 0x18);
    f32 fval_4 = detail::readField<f32>(param_p2, 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_4);
    f32 fval_5 = detail::readField<f32>(param_p2, 0x0);
    f32 fval_6 = detail::readField<f32>(param_p2, 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_6);
    botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x20), param_p3,
                          detail::addOffset(stack_buf.ptr(), 0x14));
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_10 = static_cast<f32>(static_cast<f64>(fval_8) * static_cast<f64>(fval_8));
    f32 fval_11 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9), static_cast<f64>(fval_10)));
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_13 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12), static_cast<f64>(fval_11)));
    f32 fmv_14 = fval_12;
    f32 fmv_15 = fval_8;
    if (!(!((static_cast<f64>(fval_13) > static_cast<f64>(0.0f))))) {
        f64 dval_16 = (1.0 / std::sqrt(static_cast<f64>(fval_13)));
        f32 fval_17 = static_cast<f32>(dval_16 * dval_16);
        f32 fval_18 = static_cast<f32>(dval_16 * static_cast<f64>(0.5f));
        f32 fval_19 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_17), static_cast<f64>(fval_13), -(static_cast<f64>(3.0f))));
        f32 fval_20 = static_cast<f32>(static_cast<f64>(fval_19) * static_cast<f64>(fval_18));
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 ps0_22 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 ps1_23 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_24 = static_cast<f32>(static_cast<f64>(fval_21) * static_cast<f64>(fval_20));
        f32 ps0_25 = static_cast<f32>(static_cast<f64>(ps0_22) * static_cast<f64>(fval_20));
        f32 ps1_26 = static_cast<f32>(static_cast<f64>(ps1_23) * static_cast<f64>(fval_20));
        detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_25);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_26);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_24);
        fmv_14 = fval_24;
        fmv_15 = fval_27;
    }
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_29 = static_cast<f32>(std::fabs(static_cast<f64>(fval_28)));
    f32 mfv_37 = 0.0f;
    u32 mval_38 = 0u;
    if (static_cast<f64>(fval_29) > static_cast<f64>(1.1920929e-07f)) {
        f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 mfv_54 = 0.0f;
        if (!((static_cast<f64>(fval_52) < static_cast<f64>(0.0f)))) {
            f32 mfv_59 = 0.0f;
            if (!((static_cast<f64>(fmv_15) < static_cast<f64>(0.0f)))) {
                f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_64 =
                    static_cast<f32>(static_cast<f64>(fval_63) * static_cast<f64>(fval_63));
                f32 fval_65 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                              static_cast<f64>(fval_64)));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                f32 fmv_67 = fval_65;
                if (!(!((static_cast<f64>(fval_65) > static_cast<f64>(0.0f))))) {
                    f64 dval_71 = (1.0 / std::sqrt(static_cast<f64>(fval_65)));
                    f32 fval_72 = static_cast<f32>(dval_71 * dval_71);
                    f32 fval_73 = static_cast<f32>(dval_71 * static_cast<f64>(0.5f));
                    f32 fval_74 = static_cast<f32>(-std::fma(static_cast<f64>(fval_72),
                                                             static_cast<f64>(fval_65),
                                                             -(static_cast<f64>(3.0f))));
                    f32 fval_75 =
                        static_cast<f32>(static_cast<f64>(fval_74) * static_cast<f64>(fval_73));
                    f32 ps0_76 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_77 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_78 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 ps0_79 =
                        static_cast<f32>(static_cast<f64>(ps0_76) * static_cast<f64>(fval_75));
                    f32 ps1_80 =
                        static_cast<f32>(static_cast<f64>(ps1_77) * static_cast<f64>(fval_75));
                    f32 fval_81 =
                        static_cast<f32>(static_cast<f64>(fval_78) * static_cast<f64>(fval_75));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_79);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_80);
                    f32 fval_82 =
                        static_cast<f32>(static_cast<f64>(fval_65) * static_cast<f64>(fval_75));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_81);
                    fmv_67 = fval_82;
                }
                mfv_59 = fmv_67;
            } else {
                f32 fval_83 = detail::readField<f32>(param_p2, 0x14);
                f32 mfv_85 = 0.0f;
                if (static_cast<f64>(fval_83) < static_cast<f64>(0.0f)) {
                    f32 fval_89 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fval_90 = (-(fval_28));
                    f32 fval_91 = (-(fval_89));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_90);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_91);
                    f32 fval_92 =
                        static_cast<f32>(static_cast<f64>(fval_91) * static_cast<f64>(fval_91));
                    f32 fval_93 = static_cast<f32>(std::fma(static_cast<f64>(fval_90),
                                                            static_cast<f64>(fval_90),
                                                            static_cast<f64>(fval_92)));
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                    f32 fmv_95 = fval_93;
                    if (!(!((static_cast<f64>(fval_93) > static_cast<f64>(0.0f))))) {
                        f64 dval_99 = (1.0 / std::sqrt(static_cast<f64>(fval_93)));
                        f32 fval_100 = static_cast<f32>(dval_99 * dval_99);
                        f32 fval_101 = static_cast<f32>(dval_99 * static_cast<f64>(0.5f));
                        f32 fval_102 = static_cast<f32>(-std::fma(static_cast<f64>(fval_100),
                                                                  static_cast<f64>(fval_93),
                                                                  -(static_cast<f64>(3.0f))));
                        f32 fval_103 = static_cast<f32>(static_cast<f64>(fval_102) *
                                                        static_cast<f64>(fval_101));
                        f32 ps0_104 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 ps1_105 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_106 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 ps0_107 = static_cast<f32>(static_cast<f64>(ps0_104) *
                                                       static_cast<f64>(fval_103));
                        f32 ps1_108 = static_cast<f32>(static_cast<f64>(ps1_105) *
                                                       static_cast<f64>(fval_103));
                        f32 fval_109 = static_cast<f32>(static_cast<f64>(fval_106) *
                                                        static_cast<f64>(fval_103));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_107);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_108);
                        f32 fval_110 = static_cast<f32>(static_cast<f64>(fval_93) *
                                                        static_cast<f64>(fval_103));
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_109);
                        fmv_95 = fval_110;
                    }
                    mfv_85 = fmv_95;
                } else {
                    f32 fval_111 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fval_112 =
                        static_cast<f32>(static_cast<f64>(fval_111) * static_cast<f64>(fval_111));
                    f32 fval_113 = static_cast<f32>(std::fma(static_cast<f64>(fval_28),
                                                             static_cast<f64>(fval_28),
                                                             static_cast<f64>(fval_112)));
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                    f32 fmv_115 = fval_113;
                    if (!(!((static_cast<f64>(fval_113) > static_cast<f64>(0.0f))))) {
                        f64 dval_119 = (1.0 / std::sqrt(static_cast<f64>(fval_113)));
                        f32 fval_120 = static_cast<f32>(dval_119 * dval_119);
                        f32 fval_121 = static_cast<f32>(dval_119 * static_cast<f64>(0.5f));
                        f32 fval_122 = static_cast<f32>(-std::fma(static_cast<f64>(fval_120),
                                                                  static_cast<f64>(fval_113),
                                                                  -(static_cast<f64>(3.0f))));
                        f32 fval_123 = static_cast<f32>(static_cast<f64>(fval_122) *
                                                        static_cast<f64>(fval_121));
                        f32 ps0_124 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 ps1_125 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_126 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 ps0_127 = static_cast<f32>(static_cast<f64>(ps0_124) *
                                                       static_cast<f64>(fval_123));
                        f32 ps1_128 = static_cast<f32>(static_cast<f64>(ps1_125) *
                                                       static_cast<f64>(fval_123));
                        f32 fval_129 = static_cast<f32>(static_cast<f64>(fval_126) *
                                                        static_cast<f64>(fval_123));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_127);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_128);
                        f32 fval_130 = static_cast<f32>(static_cast<f64>(fval_113) *
                                                        static_cast<f64>(fval_123));
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_129);
                        fmv_115 = fval_130;
                    }
                    mfv_85 = fmv_115;
                }
                mfv_59 = mfv_85;
            }
            mfv_54 = mfv_59;
        } else {
            f32 fval_131 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fmv_14);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_131);
            f32 fval_132 = static_cast<f32>(static_cast<f64>(fmv_14) * static_cast<f64>(fmv_14));
            f32 fval_133 =
                static_cast<f32>(std::fma(static_cast<f64>(fval_131), static_cast<f64>(fval_131),
                                          static_cast<f64>(fval_132)));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            f32 fmv_135 = fval_133;
            if (!(!((static_cast<f64>(fval_133) > static_cast<f64>(0.0f))))) {
                f64 dval_139 = (1.0 / std::sqrt(static_cast<f64>(fval_133)));
                f32 fval_140 = static_cast<f32>(dval_139 * dval_139);
                f32 fval_141 = static_cast<f32>(dval_139 * static_cast<f64>(0.5f));
                f32 fval_142 = static_cast<f32>(-std::fma(static_cast<f64>(fval_140),
                                                          static_cast<f64>(fval_133),
                                                          -(static_cast<f64>(3.0f))));
                f32 fval_143 =
                    static_cast<f32>(static_cast<f64>(fval_142) * static_cast<f64>(fval_141));
                f32 ps0_144 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_145 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_146 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 ps0_147 =
                    static_cast<f32>(static_cast<f64>(ps0_144) * static_cast<f64>(fval_143));
                f32 ps1_148 =
                    static_cast<f32>(static_cast<f64>(ps1_145) * static_cast<f64>(fval_143));
                f32 fval_149 =
                    static_cast<f32>(static_cast<f64>(fval_146) * static_cast<f64>(fval_143));
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_147);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_148);
                f32 fval_150 =
                    static_cast<f32>(static_cast<f64>(fval_133) * static_cast<f64>(fval_143));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_149);
                fmv_135 = fval_150;
            }
            mfv_54 = fmv_135;
        }
        f32 mfv_158 = 0.0f;
        u32 mval_159 = 0u;
        if (static_cast<f64>(mfv_54) > static_cast<f64>(1.1920929e-07f)) {
            (void)detail::readField<f32>(stack_buf.ptr(), 0x8);
            (void)detail::readField<f32>(stack_buf.ptr(), 0xc);
            (void)detail::readField<f32>(stack_buf.ptr(), 0x14);
            (void)detail::readField<f32>(stack_buf.ptr(), 0x18);
            (void)detail::readField<f32>(stack_buf.ptr(), 0x1c);
            botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x14),
                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0x38));
            u32 res_184 =
                botw::abi::call<u32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x38));
            f32 fres_185 = botw::abi::call<f32>(0x04210e90u, res_184);
            f32 fval_186 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_187 =
                static_cast<f32>(static_cast<f64>(fres_185) * static_cast<f64>(57.295776f));
            u32 val_188 = detail::readField<u32>(param_p0, 0x0);
            f32 fmv_189 = fval_187;
            if (!(!((static_cast<f64>(fval_186) > static_cast<f64>(0.0f))))) {
                f32 fval_190 = (-(fval_187));
                fmv_189 = fval_190;
            }
            mfv_158 = fmv_189;
            mval_159 = val_188;
        } else {
            (void)detail::readField<f32>(param_p3, 0x0);
            (void)detail::readField<f32>(param_p3, 0x4);
            (void)detail::readField<f32>(stack_buf.ptr(), 0x14);
            (void)detail::readField<f32>(stack_buf.ptr(), 0x18);
            (void)detail::readField<f32>(stack_buf.ptr(), 0x1c);
            (void)detail::readField<f32>(param_p3, 0x8);
            botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x14), param_p3,
                                  detail::addOffset(stack_buf.ptr(), 0x2c));
            u32 res_203 =
                botw::abi::call<u32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x2c));
            f32 fres_204 = botw::abi::call<f32>(0x04210e90u, res_203);
            f32 fval_205 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_206 =
                static_cast<f32>(static_cast<f64>(fres_204) * static_cast<f64>(57.295776f));
            u32 val_207 = detail::readField<u32>(param_p0, 0x0);
            f32 fmv_208 = fval_206;
            if (!(!((static_cast<f64>(fval_205) > static_cast<f64>(0.0f))))) {
                f32 fval_209 = (-(fval_206));
                fmv_208 = fval_209;
            }
            mfv_158 = fmv_208;
            mval_159 = val_207;
        }
        mfv_37 = mfv_158;
        mval_38 = mval_159;
    } else {
        f32 fval_210 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_211 = static_cast<f32>(std::fabs(static_cast<f64>(fval_210)));
        f32 mfv_219 = 0.0f;
        u32 mval_220 = 0u;
        if (static_cast<f64>(fval_211) > static_cast<f64>(1.1920929e-07f)) {
            f32 fval_234 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 mfv_236 = 0.0f;
            if (!((static_cast<f64>(fval_234) < static_cast<f64>(0.0f)))) {
                f32 mfv_241 = 0.0f;
                if (!((static_cast<f64>(fmv_15) < static_cast<f64>(0.0f)))) {
                    f32 fval_245 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fval_246 =
                        static_cast<f32>(static_cast<f64>(fval_245) * static_cast<f64>(fval_245));
                    f32 fval_247 = static_cast<f32>(std::fma(static_cast<f64>(fval_28),
                                                             static_cast<f64>(fval_28),
                                                             static_cast<f64>(fval_246)));
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                    f32 fmv_249 = fval_247;
                    if (!(!((static_cast<f64>(fval_247) > static_cast<f64>(0.0f))))) {
                        f64 dval_253 = (1.0 / std::sqrt(static_cast<f64>(fval_247)));
                        f32 fval_254 = static_cast<f32>(dval_253 * dval_253);
                        f32 fval_255 = static_cast<f32>(dval_253 * static_cast<f64>(0.5f));
                        f32 fval_256 = static_cast<f32>(-std::fma(static_cast<f64>(fval_254),
                                                                  static_cast<f64>(fval_247),
                                                                  -(static_cast<f64>(3.0f))));
                        f32 fval_257 = static_cast<f32>(static_cast<f64>(fval_256) *
                                                        static_cast<f64>(fval_255));
                        f32 ps0_258 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 ps1_259 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_260 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 ps0_261 = static_cast<f32>(static_cast<f64>(ps0_258) *
                                                       static_cast<f64>(fval_257));
                        f32 ps1_262 = static_cast<f32>(static_cast<f64>(ps1_259) *
                                                       static_cast<f64>(fval_257));
                        f32 fval_263 = static_cast<f32>(static_cast<f64>(fval_260) *
                                                        static_cast<f64>(fval_257));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_261);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_262);
                        f32 fval_264 = static_cast<f32>(static_cast<f64>(fval_247) *
                                                        static_cast<f64>(fval_257));
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_263);
                        fmv_249 = fval_264;
                    }
                    mfv_241 = fmv_249;
                } else {
                    f32 fval_265 = detail::readField<f32>(param_p2, 0x14);
                    f32 mfv_267 = 0.0f;
                    if (static_cast<f64>(fval_265) < static_cast<f64>(0.0f)) {
                        f32 fval_271 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 fval_272 = (-(fval_28));
                        f32 fval_273 = (-(fval_271));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_272);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_273);
                        f32 fval_274 = static_cast<f32>(static_cast<f64>(fval_273) *
                                                        static_cast<f64>(fval_273));
                        f32 fval_275 = static_cast<f32>(std::fma(static_cast<f64>(fval_272),
                                                                 static_cast<f64>(fval_272),
                                                                 static_cast<f64>(fval_274)));
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                        f32 fmv_277 = fval_275;
                        if (!(!((static_cast<f64>(fval_275) > static_cast<f64>(0.0f))))) {
                            f64 dval_281 = (1.0 / std::sqrt(static_cast<f64>(fval_275)));
                            f32 fval_282 = static_cast<f32>(dval_281 * dval_281);
                            f32 fval_283 = static_cast<f32>(dval_281 * static_cast<f64>(0.5f));
                            f32 fval_284 = static_cast<f32>(-std::fma(static_cast<f64>(fval_282),
                                                                      static_cast<f64>(fval_275),
                                                                      -(static_cast<f64>(3.0f))));
                            f32 fval_285 = static_cast<f32>(static_cast<f64>(fval_284) *
                                                            static_cast<f64>(fval_283));
                            f32 ps0_286 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                            f32 ps1_287 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                            f32 fval_288 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                            f32 ps0_289 = static_cast<f32>(static_cast<f64>(ps0_286) *
                                                           static_cast<f64>(fval_285));
                            f32 ps1_290 = static_cast<f32>(static_cast<f64>(ps1_287) *
                                                           static_cast<f64>(fval_285));
                            f32 fval_291 = static_cast<f32>(static_cast<f64>(fval_288) *
                                                            static_cast<f64>(fval_285));
                            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_289);
                            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_290);
                            f32 fval_292 = static_cast<f32>(static_cast<f64>(fval_275) *
                                                            static_cast<f64>(fval_285));
                            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_291);
                            fmv_277 = fval_292;
                        }
                        mfv_267 = fmv_277;
                    } else {
                        f32 fval_293 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 fval_294 = static_cast<f32>(static_cast<f64>(fval_293) *
                                                        static_cast<f64>(fval_293));
                        f32 fval_295 = static_cast<f32>(std::fma(static_cast<f64>(fval_28),
                                                                 static_cast<f64>(fval_28),
                                                                 static_cast<f64>(fval_294)));
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                        f32 fmv_297 = fval_295;
                        if (!(!((static_cast<f64>(fval_295) > static_cast<f64>(0.0f))))) {
                            f64 dval_301 = (1.0 / std::sqrt(static_cast<f64>(fval_295)));
                            f32 fval_302 = static_cast<f32>(dval_301 * dval_301);
                            f32 fval_303 = static_cast<f32>(dval_301 * static_cast<f64>(0.5f));
                            f32 fval_304 = static_cast<f32>(-std::fma(static_cast<f64>(fval_302),
                                                                      static_cast<f64>(fval_295),
                                                                      -(static_cast<f64>(3.0f))));
                            f32 fval_305 = static_cast<f32>(static_cast<f64>(fval_304) *
                                                            static_cast<f64>(fval_303));
                            f32 ps0_306 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                            f32 ps1_307 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                            f32 fval_308 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                            f32 ps0_309 = static_cast<f32>(static_cast<f64>(ps0_306) *
                                                           static_cast<f64>(fval_305));
                            f32 ps1_310 = static_cast<f32>(static_cast<f64>(ps1_307) *
                                                           static_cast<f64>(fval_305));
                            f32 fval_311 = static_cast<f32>(static_cast<f64>(fval_308) *
                                                            static_cast<f64>(fval_305));
                            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_309);
                            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_310);
                            f32 fval_312 = static_cast<f32>(static_cast<f64>(fval_295) *
                                                            static_cast<f64>(fval_305));
                            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_311);
                            fmv_297 = fval_312;
                        }
                        mfv_267 = fmv_297;
                    }
                    mfv_241 = mfv_267;
                }
                mfv_236 = mfv_241;
            } else {
                f32 fval_313 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fmv_14);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_313);
                f32 fval_314 =
                    static_cast<f32>(static_cast<f64>(fmv_14) * static_cast<f64>(fmv_14));
                f32 fval_315 = static_cast<f32>(std::fma(static_cast<f64>(fval_313),
                                                         static_cast<f64>(fval_313),
                                                         static_cast<f64>(fval_314)));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                f32 fmv_317 = fval_315;
                if (!(!((static_cast<f64>(fval_315) > static_cast<f64>(0.0f))))) {
                    f64 dval_321 = (1.0 / std::sqrt(static_cast<f64>(fval_315)));
                    f32 fval_322 = static_cast<f32>(dval_321 * dval_321);
                    f32 fval_323 = static_cast<f32>(dval_321 * static_cast<f64>(0.5f));
                    f32 fval_324 = static_cast<f32>(-std::fma(static_cast<f64>(fval_322),
                                                              static_cast<f64>(fval_315),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_325 =
                        static_cast<f32>(static_cast<f64>(fval_324) * static_cast<f64>(fval_323));
                    f32 ps0_326 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_327 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_328 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 ps0_329 =
                        static_cast<f32>(static_cast<f64>(ps0_326) * static_cast<f64>(fval_325));
                    f32 ps1_330 =
                        static_cast<f32>(static_cast<f64>(ps1_327) * static_cast<f64>(fval_325));
                    f32 fval_331 =
                        static_cast<f32>(static_cast<f64>(fval_328) * static_cast<f64>(fval_325));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_329);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_330);
                    f32 fval_332 =
                        static_cast<f32>(static_cast<f64>(fval_315) * static_cast<f64>(fval_325));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_331);
                    fmv_317 = fval_332;
                }
                mfv_236 = fmv_317;
            }
            f32 mfv_340 = 0.0f;
            u32 mval_341 = 0u;
            if (static_cast<f64>(mfv_236) > static_cast<f64>(1.1920929e-07f)) {
                (void)detail::readField<f32>(stack_buf.ptr(), 0x8);
                (void)detail::readField<f32>(stack_buf.ptr(), 0xc);
                (void)detail::readField<f32>(stack_buf.ptr(), 0x14);
                (void)detail::readField<f32>(stack_buf.ptr(), 0x18);
                (void)detail::readField<f32>(stack_buf.ptr(), 0x1c);
                botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x14),
                                      detail::addOffset(stack_buf.ptr(), 0x8),
                                      detail::addOffset(stack_buf.ptr(), 0x38));
                u32 res_366 =
                    botw::abi::call<u32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x38));
                f32 fres_367 = botw::abi::call<f32>(0x04210e90u, res_366);
                f32 fval_368 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_369 =
                    static_cast<f32>(static_cast<f64>(fres_367) * static_cast<f64>(57.295776f));
                u32 val_370 = detail::readField<u32>(param_p0, 0x0);
                f32 fmv_371 = fval_369;
                if (!(!((static_cast<f64>(fval_368) > static_cast<f64>(0.0f))))) {
                    f32 fval_372 = (-(fval_369));
                    fmv_371 = fval_372;
                }
                mfv_340 = fmv_371;
                mval_341 = val_370;
            } else {
                (void)detail::readField<f32>(param_p3, 0x0);
                (void)detail::readField<f32>(param_p3, 0x4);
                (void)detail::readField<f32>(stack_buf.ptr(), 0x14);
                (void)detail::readField<f32>(stack_buf.ptr(), 0x18);
                (void)detail::readField<f32>(stack_buf.ptr(), 0x1c);
                (void)detail::readField<f32>(param_p3, 0x8);
                botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x14),
                                      param_p3, detail::addOffset(stack_buf.ptr(), 0x2c));
                u32 res_385 =
                    botw::abi::call<u32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x2c));
                f32 fres_386 = botw::abi::call<f32>(0x04210e90u, res_385);
                f32 fval_387 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_388 =
                    static_cast<f32>(static_cast<f64>(fres_386) * static_cast<f64>(57.295776f));
                u32 val_389 = detail::readField<u32>(param_p0, 0x0);
                f32 fmv_390 = fval_388;
                if (!(!((static_cast<f64>(fval_387) > static_cast<f64>(0.0f))))) {
                    f32 fval_391 = (-(fval_388));
                    fmv_390 = fval_391;
                }
                mfv_340 = fmv_390;
                mval_341 = val_389;
            }
            mfv_219 = mfv_340;
            mval_220 = mval_341;
        } else {
            u32 val_392 = detail::readField<u32>(param_p0, 0x0);
            f32 fmv_393 = 180.0f;
            if (!(!((static_cast<f64>(fmv_15) > static_cast<f64>(0.0f))))) {
                f32 fval_394 = (-(180.0f));
                fmv_393 = fval_394;
            }
            mfv_219 = fmv_393;
            mval_220 = val_392;
        }
        mfv_37 = mfv_219;
        mval_38 = mval_220;
    }
    u32 val_395 = detail::readField<u32>(detail::globalPtr(mval_38), 0x394);
    u32 res_396 = botw::abi::call<u32>(0x03713060u, val_395, 0xfu);
    detail::writeField<f32>(param_p0, 0x128, mfv_37);
    u32 val_397 = detail::readField<u32>(param_p1, 0x8);
    detail::writeField<f32>(detail::globalPtr(val_397), 0x138, mfv_37);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_396);
}
BOTW_EXPORT(0x0334511c, &action_helper_0334511c);

ksys::act::ai::ActionBase* action_helper_033461bc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x14);
    u32 mval_2 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(val_1) < 3))) {
        u32 val_3 = detail::readField<u32>(param_p0, 0x0);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x398);
        u32 res_5 = botw::abi::call<u32>(0x0382c738u, val_4);
        detail::writeField<u8>(param_p0, 0x1b8, static_cast<u8>(0x1u));
        mval_2 = res_5;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_2);
}
BOTW_EXPORT(0x033461bc, &action_helper_033461bc);

ksys::act::ai::ActionBase* action_helper_033477dc(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(param_p0, 0x12d);
    if (static_cast<s32>(static_cast<u32>(flag_1)) == 0) {
        u32 val_2 = detail::readField<u32>(param_p0, 0x10);
        u8 flag_3 = detail::readField<u8>(param_p0, 0x12c);
        if (static_cast<s32>(val_2) == 4) {
            u32 mval_4 = 0x0u;
            if (!((static_cast<s32>(static_cast<u32>(flag_3)) == 0))) {
                u32 mval_5 = 0x0u;
                if (!((static_cast<s32>(val_2) == 4))) {
                    mval_5 = 0x1u;
                }
                mval_4 = mval_5;
            }
            u32 val_6 = (mval_4 & 0xffu);
            u32 res_7 = botw::abi::call<u32>(0x03346418u, param_p0, param_p1, val_6);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_7);
        } else {
            if (static_cast<s32>(static_cast<u32>(flag_3)) == 0) {
                f32 fval_8 = detail::readField<f32>(param_p1, 0x4c);
                f32 fval_9 = detail::readField<f32>(param_p1, 0x5c);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
                f32 fval_10 = detail::readField<f32>(param_p1, 0x6c);
                u32 val_11 = detail::readField<u32>(param_p1, 0x4);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
                botw::abi::call<void>(0x03448b44u, val_11, 0.0f);
                u32 val_13 = detail::readField<u32>(param_p1, 0x4);
                botw::abi::call<void>(0x0344b1dcu, val_13, detail::addOffset(param_p1, 0x40));
                u32 val_15 = detail::readField<u32>(param_p1, 0x4);
                botw::abi::call<void>(0x0344b128u, val_15);
                u32 val_17 = detail::readField<u32>(param_p1, 0x4);
                botw::abi::call<void>(0x0344ae90u, val_17,
                                      detail::addOffset(stack_buf.ptr(), 0x14));
                botw::abi::call<void>(0x03c6fcf0u, detail::addOffset(param_p1, 0x28));
                u32 val_20 = detail::readField<u32>(param_p1, 0x4);
                u32 res_21 = botw::abi::call<u32>(0x03448b44u, val_20);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_21);
            } else {
                u32 mval_22 = 0x0u;
                if (!((static_cast<s32>(static_cast<u32>(flag_3)) == 0))) {
                    u32 mval_23 = 0x0u;
                    if (!((static_cast<s32>(val_2) == 4))) {
                        mval_23 = 0x1u;
                    }
                    mval_22 = mval_23;
                }
                u32 val_24 = (mval_22 & 0xffu);
                u32 res_25 = botw::abi::call<u32>(0x03346418u, param_p0, param_p1, val_24);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_25);
            }
        }
    } else {
        u32 res_26 = botw::abi::call<u32>(0x03346418u, param_p0, param_p1, 0x1u);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_26);
    }
}
BOTW_EXPORT(0x033477dc, &action_helper_033477dc);

ksys::act::ai::ActionBase* action_helper_03347c28(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
    u32 res_3 = botw::abi::call<u32>(0x0382c738u, val_2);
    detail::writeField<u8>(param_p0, 0x1b8, static_cast<u8>(0x1u));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x03347c28, &action_helper_03347c28);

ksys::act::ai::ActionBase* action_helper_0338da04() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0338da04, &action_helper_0338da04);

ksys::act::ai::ActionBase* action_helper_0338dc74(u32 param_u0, u32 param_u1) {
    (void)param_u0;
    if (!((static_cast<s32>(param_u1) == 0))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x2u);
}
BOTW_EXPORT(0x0338dc74, &action_helper_0338dc74);

ksys::act::ai::ActionBase* action_helper_0338dc88(u32 param_u0, u32 param_u1, u32 param_u2) {
    if (!((static_cast<s32>(param_u2) == 0))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03c6fe5cu, 0x10549864u, param_u1);
}
BOTW_EXPORT(0x0338dc88, &action_helper_0338dc88);

ksys::act::ai::ActionBase* action_helper_0338dc9c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0338dc9c, &action_helper_0338dc9c);

ksys::act::ai::ActionBase* action_helper_0338dca4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0338dca4, &action_helper_0338dca4);

ksys::act::ai::ActionBase* action_helper_0338f8f4(u32 param_u0, u32 param_u1) {
    u32 res_1 = botw::abi::call<u32>(0x0308e5c8u, 0x53cu, param_u1);
    u32 mval_2 = res_1;
    if (!((static_cast<s32>(res_1) == 0))) {
        u32 res_3 = botw::abi::call<u32>(0x0338f864u, res_1, param_u0);
        mval_2 = res_3;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_2);
}
BOTW_EXPORT(0x0338f8f4, &action_helper_0338f8f4);

ksys::act::ai::ActionBase* action_helper_0338f9b4(u32 param_u0) {
    u32 val_1 = (param_u0 - 0xf0u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x037965c0u, val_1);
}
BOTW_EXPORT(0x0338f9b4, &action_helper_0338f9b4);

ksys::act::ai::ActionBase* action_helper_0338f9bc(u32 param_u0) {
    u32 val_1 = (param_u0 - 0xecu);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0379851cu, val_1);
}
BOTW_EXPORT(0x0338f9bc, &action_helper_0338f9bc);

ksys::act::ai::ActionBase* action_helper_0338fa08() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0338fa08, &action_helper_0338fa08);

ksys::act::ai::ActionBase* action_helper_0338fa14(void* param_p0, u32 param_u1) {
    u32 mval_1 = detail::guestAddrOf(detail::addOffset(param_p0, 0x78));
    if (!(!((param_u1 < 0x7u)))) {
        u32 val_2 = (param_u1 << 2u);
        u32 val_3 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x78)) + val_2);
        mval_1 = val_3;
    }
    u32 val_4 = detail::readField<u32>(detail::globalPtr(mval_1), 0x0);
    u32 val_5 = (val_4 + 0xffffffffu);
    u32 val_6 =
        (~(val_5) + val_4 + static_cast<u32>(((static_cast<u64>(val_4) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_6);
}
BOTW_EXPORT(0x0338fa14, &action_helper_0338fa14);

ksys::act::ai::ActionBase* action_helper_0338fa38(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10493a10u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x102c0000u + 0xffff84dcu);
        detail::writeGuest<u32>(0x10493a10u, 0x1u);
        detail::writeGuest<u32>(0x10493a14u, val_2);
    }
    if (!((param_u1 == 0x10493a14u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
        u32 val_4 = (0x10480000u + 0x5cd8u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10485cdcu, 0x102b84ccu);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10485cdcu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485cd0u);
            u32 val_7 = (0x10480000u + 0x5cd0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10485cd4u, 0x102b84bcu);
            }
            u32 val_8 = (param_u1 ^ 0x10485cd4u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0338fa38, &action_helper_0338fa38);

ksys::act::ai::ActionBase* action_helper_034fd098(u32 param_u0, u32 param_u1, u32 param_u2) {
    detail::writeGuest<u8>((param_u1 + param_u2), static_cast<u8>(0x0u));
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x034fd098, &action_helper_034fd098);

} // namespace uking::action
