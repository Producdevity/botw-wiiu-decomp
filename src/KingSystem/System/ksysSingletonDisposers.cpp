// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadRuntimeTypeInfo.h"

namespace ksys {

namespace {

constexpr u32 kIDisposerDtorAddr = 0x030a5ab4u;
constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;

template <u32 GuardAddr, u32 SlotAddr, u32 VtblAddr>
[[maybe_unused]] bool checkSingleRuntimeTypeInfo(const void* self,
                                                 const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    return type == sead::RuntimeTypeInfo::TypeNode<GuardAddr, SlotAddr, VtblAddr>::get();
}

template <u32 VtblAddr, u32 DisposerPtrAddr, u32 InstancePtrAddr, u32 DtorSlot>
[[maybe_unused]] void destroySingletonDisposer(void* self, s32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + 0x0c) = VtblAddr;
    auto* disp_slot = botw::guest_to_host<gptr<void>>(DisposerPtrAddr);
    if (static_cast<void*>(*disp_slot) == self) {
        *disp_slot = nullptr;
        auto* inst_slot = botw::guest_to_host<gptr<u8>>(InstancePtrAddr);
        u8* inst = *inst_slot;
        const u32 inst_vtbl = *reinterpret_cast<const be<u32>*>(inst);
        const u32 dtor_fn = *botw::guest_to_host<const be<u32>>(inst_vtbl + DtorSlot);
        botw::abi::call<void>(dtor_fn, inst, 2);
        *inst_slot = nullptr;
    }
#endif
    botw::abi::call<void>(kIDisposerDtorAddr, self, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
}

template <u32 Size, u32 Align, s32 HeapOff, u32 CtorAddr>
[[maybe_unused]] void* makeHeapObject3(void* owner, u32 a1, u32 a2) {
    void* heap = *reinterpret_cast<gptr<void>*>(static_cast<u8*>(owner) + HeapOff);
    void* obj = botw::abi::call<void*>(kOperatorNewHeapAddr, Size, heap, Align);
    if (obj != nullptr)
        obj = botw::abi::call<void*>(CtorAddr, obj, owner, a1, a2);
    return obj;
}

} // namespace

BOTW_EXPORT(0x03181dd0, (&checkSingleRuntimeTypeInfo<0x10486848u, 0x104927c8u, 0x1028b620u>));
BOTW_EXPORT(0x031949f0, (&checkSingleRuntimeTypeInfo<0x10486548u, 0x104927e4u, 0x1028c2d0u>));
BOTW_EXPORT(0x031c1834, (&checkSingleRuntimeTypeInfo<0x10487c1cu, 0x104913acu, 0x1028f880u>));
BOTW_EXPORT(0x031d7054, (&checkSingleRuntimeTypeInfo<0x10486ac0u, 0x104914b8u, 0x10291a2cu>));
BOTW_EXPORT(0x031ffc30, (&checkSingleRuntimeTypeInfo<0x10486274u, 0x10490d7cu, 0x10296618u>));
BOTW_EXPORT(0x0340bf7c, (&checkSingleRuntimeTypeInfo<0x1048620cu, 0x10490d28u, 0x102bfd88u>));
BOTW_EXPORT(0x0344ff00, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102c7c44u>));
BOTW_EXPORT(0x03457110, (&checkSingleRuntimeTypeInfo<0x104898a0u, 0x10492da0u, 0x102c8230u>));
BOTW_EXPORT(0x034596fc, (&checkSingleRuntimeTypeInfo<0x1048686cu, 0x10486f40u, 0x102c83fcu>));
BOTW_EXPORT(0x03490c50, (&checkSingleRuntimeTypeInfo<0x10485e94u, 0x10486bf8u, 0x102c9aecu>));
BOTW_EXPORT(0x03490c98, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102c9aecu>));
BOTW_EXPORT(0x0349337c, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102ca264u>));
BOTW_EXPORT(0x0349e2e4, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102ca434u>));
BOTW_EXPORT(0x0349ec90, (&checkSingleRuntimeTypeInfo<0x10493c34u, 0x10493c8cu, 0x102caf9cu>));
BOTW_EXPORT(0x034b5314, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102cbdbcu>));
BOTW_EXPORT(0x034c544c, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102cc314u>));
BOTW_EXPORT(0x034d1e9c, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102cd2a8u>));
BOTW_EXPORT(0x034d6290, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102cd7e0u>));
BOTW_EXPORT(0x034eeac4, (&checkSingleRuntimeTypeInfo<0x10486274u, 0x10490d7cu, 0x102cf848u>));
BOTW_EXPORT(0x034f9a90, (&checkSingleRuntimeTypeInfo<0x10486274u, 0x10490d7cu, 0x102d0238u>));
BOTW_EXPORT(0x035502c8, (&checkSingleRuntimeTypeInfo<0x10486c7cu, 0x104912b0u, 0x102e07f4u>));
BOTW_EXPORT(0x035517f4, (&checkSingleRuntimeTypeInfo<0x10486c7cu, 0x104912b0u, 0x102e0bd8u>));
BOTW_EXPORT(0x0355608c, (&checkSingleRuntimeTypeInfo<0x10486c7cu, 0x104912b0u, 0x102e14acu>));
BOTW_EXPORT(0x03557b38, (&checkSingleRuntimeTypeInfo<0x10486c7cu, 0x104912b0u, 0x102e167cu>));
BOTW_EXPORT(0x0355856c, (&checkSingleRuntimeTypeInfo<0x10486c7cu, 0x104912b0u, 0x102e1998u>));
BOTW_EXPORT(0x035651bc, (&checkSingleRuntimeTypeInfo<0x104876d4u, 0x104876d0u, 0x102e2c5cu>));
BOTW_EXPORT(0x0356a458, (&checkSingleRuntimeTypeInfo<0x104876d4u, 0x104876d0u, 0x102e303cu>));
BOTW_EXPORT(0x0356cb10, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102e3458u>));
BOTW_EXPORT(0x0358a1c0, (&checkSingleRuntimeTypeInfo<0x104940b4u, 0x104953e8u, 0x102e59f0u>));
BOTW_EXPORT(0x035902d8, (&checkSingleRuntimeTypeInfo<0x104876d4u, 0x104876d0u, 0x102e6530u>));
BOTW_EXPORT(0x03591aac, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102e66f0u>));
BOTW_EXPORT(0x0362e690, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102fd43cu>));
BOTW_EXPORT(0x03631830, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102fdef8u>));
BOTW_EXPORT(0x0363771c, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x102fe6f8u>));
BOTW_EXPORT(0x03664748, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x10301b84u>));
BOTW_EXPORT(0x036706fc, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x10302494u>));
BOTW_EXPORT(0x03719d04, (&checkSingleRuntimeTypeInfo<0x10486300u, 0x10495dacu, 0x1030b470u>));
BOTW_EXPORT(0x0378c1dc, (&checkSingleRuntimeTypeInfo<0x10485cd0u, 0x10485cd4u, 0x103196e8u>));
BOTW_EXPORT(0x037d8aa4, (&checkSingleRuntimeTypeInfo<0x1048627cu, 0x10492660u, 0x1031da64u>));
BOTW_EXPORT(0x037e7adc, (&checkSingleRuntimeTypeInfo<0x10485eb4u, 0x10496460u, 0x1031ef38u>));
BOTW_EXPORT(0x037f3e0c, (&checkSingleRuntimeTypeInfo<0x10486274u, 0x10490d7cu, 0x1031f524u>));
BOTW_EXPORT(0x037fb954, (&checkSingleRuntimeTypeInfo<0x10486274u, 0x10490d7cu, 0x1031ff58u>));
BOTW_EXPORT(0x03801f80, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x103208b8u>));
BOTW_EXPORT(0x03815b44, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x10321f74u>));
BOTW_EXPORT(0x03891760, (&checkSingleRuntimeTypeInfo<0x10486274u, 0x10490d7cu, 0x1032dcacu>));
BOTW_EXPORT(0x03892050, (&checkSingleRuntimeTypeInfo<0x10486274u, 0x10490d7cu, 0x1032dd80u>));
BOTW_EXPORT(0x038bdeb0, (&checkSingleRuntimeTypeInfo<0x10493a80u, 0x10493a7cu, 0x10331a54u>));
BOTW_EXPORT(0x038da24c, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x103332bcu>));
BOTW_EXPORT(0x038eb94c, (&checkSingleRuntimeTypeInfo<0x10486c7cu, 0x104912b0u, 0x10334c40u>));
BOTW_EXPORT(0x03905ac4, (&checkSingleRuntimeTypeInfo<0x104876d4u, 0x104876d0u, 0x10337058u>));
BOTW_EXPORT(0x03917470, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x10338da4u>));
BOTW_EXPORT(0x03929ab0, (&checkSingleRuntimeTypeInfo<0x10490490u, 0x104957dcu, 0x10339a80u>));
BOTW_EXPORT(0x0392d548, (&checkSingleRuntimeTypeInfo<0x10489e74u, 0x10495dbcu, 0x1033a0b4u>));
BOTW_EXPORT(0x03933520, (&checkSingleRuntimeTypeInfo<0x10489e48u, 0x10495db0u, 0x1033b014u>));
BOTW_EXPORT(0x0393fcdc, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x1033ec8cu>));
BOTW_EXPORT(0x03949b84, (&checkSingleRuntimeTypeInfo<0x10486274u, 0x10490d7cu, 0x1033fa50u>));
BOTW_EXPORT(0x0396b49c, (&checkSingleRuntimeTypeInfo<0x10485e94u, 0x10486bf8u, 0x10346328u>));
BOTW_EXPORT(0x0396b4d8, (&checkSingleRuntimeTypeInfo<0x1048657cu, 0x104896f0u, 0x10346328u>));
BOTW_EXPORT(0x03191bb0, (&destroySingletonDisposer<0x1028c040u, 0x1046cf8cu, 0x1046cf88u, 0x14u>));
BOTW_EXPORT(0x031a0408, (&destroySingletonDisposer<0x1028c8b0u, 0x1046d220u, 0x1046d21cu, 0xcu>));
BOTW_EXPORT(0x031a24f0, (&destroySingletonDisposer<0x1028d144u, 0x1046d228u, 0x1046d224u, 0x14u>));
BOTW_EXPORT(0x031a99b8, (&destroySingletonDisposer<0x1028d690u, 0x1046d2e4u, 0x1046d2dcu, 0x14u>));
BOTW_EXPORT(0x031c7b50, (&destroySingletonDisposer<0x10290b38u, 0x1046d38cu, 0x1046d388u, 0xcu>));
BOTW_EXPORT(0x031ccb30, (&destroySingletonDisposer<0x102913dcu, 0x1046d3b0u, 0x1046d3acu, 0xcu>));
BOTW_EXPORT(0x031fd3c4, (&destroySingletonDisposer<0x102965c8u, 0x1046d598u, 0x1046d594u, 0x14u>));
BOTW_EXPORT(0x03205068, (&destroySingletonDisposer<0x102974d8u, 0x1046d5b4u, 0x1046d5b0u, 0xcu>));
BOTW_EXPORT(0x0340b9c0, (&destroySingletonDisposer<0x102c0954u, 0x1046f42cu, 0x1046f428u, 0x5cu>));
BOTW_EXPORT(0x0340ec2c, (&destroySingletonDisposer<0x102c0e30u, 0x1046f48cu, 0x1046f488u, 0x14u>));
BOTW_EXPORT(0x034254a4, (&destroySingletonDisposer<0x102c35fcu, 0x1046f5ecu, 0x1046f5e8u, 0xcu>));
BOTW_EXPORT(0x03479be8, (&destroySingletonDisposer<0x102c96dcu, 0x1046fe54u, 0x1046fe50u, 0xcu>));
BOTW_EXPORT(0x034de2d8, (&destroySingletonDisposer<0x102ce0f8u, 0x1046ff00u, 0x1046fefcu, 0xcu>));
BOTW_EXPORT(0x034e3494, (&destroySingletonDisposer<0x102ceb2cu, 0x1046ff3cu, 0x1046ff38u, 0xcu>));
BOTW_EXPORT(0x034ee948, (&destroySingletonDisposer<0x102cf9ccu, 0x1046ff78u, 0x1046ff74u, 0xcu>));
BOTW_EXPORT(0x03572e24, (&destroySingletonDisposer<0x102e3c54u, 0x1047062cu, 0x10470628u, 0xcu>));
BOTW_EXPORT(0x03576e88, (&destroySingletonDisposer<0x102e4350u, 0x10470688u, 0x10470684u, 0xcu>));
BOTW_EXPORT(0x03587a64, (&destroySingletonDisposer<0x102e59a0u, 0x104722acu, 0x104722a8u, 0xcu>));
BOTW_EXPORT(0x035d6384, (&destroySingletonDisposer<0x102ed438u, 0x1047ae68u, 0x1047ae64u, 0xcu>));
BOTW_EXPORT(0x035eba6c, (&destroySingletonDisposer<0x102f28c4u, 0x1047b004u, 0x1047b000u, 0x14u>));
BOTW_EXPORT(0x035ee818, (&destroySingletonDisposer<0x102f3640u, 0x1047b018u, 0x1047b014u, 0xcu>));
BOTW_EXPORT(0x035ffb68, (&destroySingletonDisposer<0x102f79f8u, 0x1047b058u, 0x1047b054u, 0x14u>));
BOTW_EXPORT(0x0361a640, (&destroySingletonDisposer<0x102fc0fcu, 0x1047b40cu, 0x1047b408u, 0xcu>));
BOTW_EXPORT(0x0361ebf0, (&destroySingletonDisposer<0x102fc744u, 0x1047b440u, 0x1047b43cu, 0xcu>));
BOTW_EXPORT(0x036212e4, (&destroySingletonDisposer<0x102fc984u, 0x1047b448u, 0x1047b444u, 0xcu>));
BOTW_EXPORT(0x0367a2b4, (&destroySingletonDisposer<0x10303e4cu, 0x1047be8cu, 0x1047be88u, 0x14u>));
BOTW_EXPORT(0x036faa98, (&destroySingletonDisposer<0x1030a110u, 0x1047bf18u, 0x1047bf14u, 0xcu>));
BOTW_EXPORT(0x037178c4, (&destroySingletonDisposer<0x1030b284u, 0x1047c124u, 0x1047c120u, 0x14u>));
BOTW_EXPORT(0x03787a74, (&destroySingletonDisposer<0x10319344u, 0x1047c214u, 0x1047c210u, 0xcu>));
BOTW_EXPORT(0x03790a50, (&destroySingletonDisposer<0x10319cd0u, 0x1047c248u, 0x1047c244u, 0xcu>));
BOTW_EXPORT(0x03792374, (&destroySingletonDisposer<0x10319cf0u, 0x1047c254u, 0x1047c250u, 0xcu>));
BOTW_EXPORT(0x037935dc, (&destroySingletonDisposer<0x10319d4cu, 0x1047c25cu, 0x1047c258u, 0xcu>));
BOTW_EXPORT(0x037b76d0, (&destroySingletonDisposer<0x1031b560u, 0x1047c2bcu, 0x1047c2b8u, 0xcu>));
BOTW_EXPORT(0x037c9794, (&destroySingletonDisposer<0x1031c584u, 0x1047c31cu, 0x1047c318u, 0xcu>));
BOTW_EXPORT(0x037d5cec, (&destroySingletonDisposer<0x1031d5ccu, 0x1047c354u, 0x1047c350u, 0x1cu>));
BOTW_EXPORT(0x037da090, (&destroySingletonDisposer<0x1031e038u, 0x1047c374u, 0x1047c370u, 0x14u>));
BOTW_EXPORT(0x037da934, (&destroySingletonDisposer<0x1031e4d4u, 0x1047c38cu, 0x1047c388u, 0xcu>));
BOTW_EXPORT(0x037dd5e8, (&destroySingletonDisposer<0x1031e4f4u, 0x1047c394u, 0x1047c390u, 0xcu>));
BOTW_EXPORT(0x03800fd4, (&destroySingletonDisposer<0x10321018u, 0x1047c3dcu, 0x1047c3d8u, 0xcu>));
BOTW_EXPORT(0x03834e6c, (&destroySingletonDisposer<0x10324748u, 0x1047c694u, 0x1047c690u, 0xcu>));
BOTW_EXPORT(0x0383cf14, (&destroySingletonDisposer<0x10325654u, 0x1047c6e4u, 0x1047c6e0u, 0xcu>));
BOTW_EXPORT(0x0384028c, (&destroySingletonDisposer<0x10325ad4u, 0x1047c718u, 0x1047c714u, 0xcu>));
BOTW_EXPORT(0x0384b5fc, (&destroySingletonDisposer<0x103265d8u, 0x1047c724u, 0x1047c720u, 0xcu>));
BOTW_EXPORT(0x03858fb4, (&destroySingletonDisposer<0x10327f70u, 0x1047c72cu, 0x1047c728u, 0xcu>));
BOTW_EXPORT(0x03870b40, (&destroySingletonDisposer<0x1032a914u, 0x1047c7e0u, 0x1047c7dcu, 0xcu>));
BOTW_EXPORT(0x0387fd28, (&destroySingletonDisposer<0x1032b7d0u, 0x1047c8bcu, 0x1047c8b8u, 0xcu>));
BOTW_EXPORT(0x03891f50, (&destroySingletonDisposer<0x1032de00u, 0x1047c8d0u, 0x1047c8ccu, 0x1cu>));
BOTW_EXPORT(0x03932f04, (&destroySingletonDisposer<0x1033b9b4u, 0x1047d744u, 0x1047d740u, 0xcu>));
BOTW_EXPORT(0x0396e118, (&destroySingletonDisposer<0x103467e4u, 0x1047d98cu, 0x1047d988u, 0xcu>));
BOTW_EXPORT(0x03719f28, (&makeHeapObject3<20u, 4u, 4, 0x03862d30u>));
BOTW_EXPORT(0x0392df4c, (&makeHeapObject3<12u, 4u, 4, 0x03961f08u>));
BOTW_EXPORT(0x0392e144, (&makeHeapObject3<12u, 4u, 4, 0x03969784u>));
BOTW_EXPORT(0x0392e1ac, (&makeHeapObject3<12u, 4u, 4, 0x03969dccu>));
BOTW_EXPORT(0x0392e214, (&makeHeapObject3<12u, 4u, 4, 0x03865d10u>));
BOTW_EXPORT(0x0392e3d8, (&makeHeapObject3<20u, 4u, 4, 0x0386292cu>));
BOTW_EXPORT(0x0392e440, (&makeHeapObject3<12u, 4u, 4, 0x03965bccu>));
BOTW_EXPORT(0x0392e4a8, (&makeHeapObject3<12u, 4u, 4, 0x03967594u>));
BOTW_EXPORT(0x0392e668, (&makeHeapObject3<12u, 4u, 4, 0x0386621cu>));
BOTW_EXPORT(0x0392e6d0, (&makeHeapObject3<12u, 4u, 4, 0x03967808u>));
BOTW_EXPORT(0x0392e738, (&makeHeapObject3<216u, 4u, 4, 0x03965e98u>));
BOTW_EXPORT(0x0392e7a0, (&makeHeapObject3<16u, 4u, 4, 0x0386946cu>));
BOTW_EXPORT(0x0392e808, (&makeHeapObject3<20u, 4u, 4, 0x03966704u>));
BOTW_EXPORT(0x0392e870, (&makeHeapObject3<12u, 4u, 4, 0x039646acu>));
BOTW_EXPORT(0x0392e8d8, (&makeHeapObject3<12u, 4u, 4, 0x039670b8u>));
BOTW_EXPORT(0x0392e940, (&makeHeapObject3<12u, 4u, 4, 0x03964774u>));
BOTW_EXPORT(0x0392e9a8, (&makeHeapObject3<12u, 4u, 4, 0x03967180u>));
BOTW_EXPORT(0x0392ea10, (&makeHeapObject3<12u, 4u, 4, 0x03860ba4u>));
BOTW_EXPORT(0x0392ea78, (&makeHeapObject3<20u, 4u, 4, 0x03967de4u>));
BOTW_EXPORT(0x0392eae0, (&makeHeapObject3<12u, 4u, 4, 0x03968c18u>));
BOTW_EXPORT(0x0392eb48, (&makeHeapObject3<12u, 4u, 4, 0x03969024u>));
BOTW_EXPORT(0x0392ebb0, (&makeHeapObject3<12u, 4u, 4, 0x03968e94u>));
BOTW_EXPORT(0x0392ed84, (&makeHeapObject3<12u, 4u, 4, 0x03866908u>));
BOTW_EXPORT(0x0392efcc, (&makeHeapObject3<20u, 4u, 4, 0x03863ac0u>));
BOTW_EXPORT(0x0392f034, (&makeHeapObject3<12u, 4u, 4, 0x03964afcu>));
BOTW_EXPORT(0x0392f09c, (&makeHeapObject3<12u, 4u, 4, 0x03969b4cu>));
BOTW_EXPORT(0x0392f20c, (&makeHeapObject3<12u, 4u, 4, 0x03867d48u>));
BOTW_EXPORT(0x0392f274, (&makeHeapObject3<12u, 4u, 4, 0x0396a1a4u>));
BOTW_EXPORT(0x0392f2dc, (&makeHeapObject3<12u, 4u, 4, 0x0396a8e0u>));
BOTW_EXPORT(0x0392f344, (&makeHeapObject3<12u, 4u, 4, 0x03964d34u>));
BOTW_EXPORT(0x0392f3ac, (&makeHeapObject3<12u, 4u, 4, 0x03964f6cu>));
BOTW_EXPORT(0x0392f414, (&makeHeapObject3<12u, 4u, 4, 0x0396abdcu>));
BOTW_EXPORT(0x0392f47c, (&makeHeapObject3<12u, 4u, 4, 0x03964478u>));
BOTW_EXPORT(0x0392f4e4, (&makeHeapObject3<12u, 4u, 4, 0x03966e3cu>));

} // namespace ksys
