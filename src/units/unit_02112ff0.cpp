#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_02112ae0(void* p) { return (char*)p + 80; }

extern "C" void* fn_02112ae8(void* p) { return (char*)p + 72; }

extern "C" int fn_02112af0(void* p) { return -1; }

extern "C" void fn_023fe5b0(void*);

extern "C" void fn_02b140d4(void*, void*);

extern "C" void fn_02b143d0(void*);

namespace {
struct FlaggedMemberOwner {
    char unknown_0[0xB];
    unsigned char flags;
    char unknown_c[0x54 - 0xC];
    char member[1];
};
} // namespace

extern "C" void fn_02112cdc(void* object) {
    FlaggedMemberOwner* self = static_cast<FlaggedMemberOwner*>(object);
    fn_023fe5b0(self);
    self->flags |= 4;
    fn_02b143d0(self->member);
    fn_02b140d4(self->member, 0);
}

extern "C" int fn_02112d28(void* object) {
    return ((*(unsigned*)(*(char**)(*(char**)object + 920) + 144)) >> 14) & 1;
}

extern "C" void fn_02b14274(void*, int);

extern "C" void fn_023fe894(void*);

extern "C" void fn_02112db0(char* self) {
    fn_02b14274(self + 0x54, 0);
    fn_023fe894(self);
}

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_02b140d4(void*, void*);

extern "C" s32 fn_02112f48(s32 object, void** context) {
    void* const* vt1;
    void* const* vt2;
    if ((u32) * ((u32 * (*)(void**))(vt1 = *(void* const**)&(*context))[9])(context) ==
        0x03000003U) {
        fn_02b14274((void*)(object + 0x54), 1);
        return 0;
    }
    if ((u32) * ((u32 * (*)(void**))(vt2 = *(void* const**)&(*context))[9])(context) ==
        0x03000004U) {
        fn_02b140d4((void*)(object + 0x54), (void*)1);
    }
    return 0;
}

extern "C" unsigned data_1049f7b0;

extern "C" float data_1049f7b4;

extern "C" float data_1049f7b8;

extern "C" unsigned data_1049f7bc;

extern "C" const float data_10024810;

extern "C" const float data_10024814;

extern "C" void fn_02112ff0() {
    data_1049f7b0 = 0;
    data_1049f7b4 = data_10024810;
    data_1049f7b8 = data_10024814;
    data_1049f7bc = 0x8004efu;
}

extern "C" bool fn_02113030(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211303c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02113048(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02113054(void* p) { return false; }

extern "C" bool fn_0211305c(void* p) { return false; }

extern "C" bool fn_02113064(void* p) { return true; }

extern "C" bool fn_0211306c(void* p) { return false; }

extern "C" bool fn_02113074(void* p) { return true; }

extern "C" void* fn_02113080(void*, void*) { return 0; }

extern "C" int fn_02113088(const void*) { return 0; }

extern "C" bool fn_02113090(void* p) { return true; }

extern "C" void* fn_02113098(const void*) { return 0; }

extern "C" bool fn_021130a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021130b4(void*) {}

extern "C" void* fn_021130b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021130c0(void*, const void*) { return true; }
