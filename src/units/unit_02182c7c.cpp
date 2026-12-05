#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02182570(void* p) { return 8192; }

extern "C" unsigned fn_02182578(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" unsigned fn_02182584(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }

extern "C" int fn_02182590() { return -1; }

typedef int s32;

extern "C" int fn_021827c8(void);

extern "C" unsigned char fn_0294ba8c(void);

extern "C" s32 fn_02182a60(void) {
    if ((fn_021827c8() == 0) && (fn_0294ba8c() == 0)) {
        return 0;
    }
    return 1;
}

extern "C" void fn_02182aac(void* object);

extern "C" void fn_030ea2cc(void* object);

extern "C" void fn_02182c00(void* object) {
    __schedule_barrier();
    fn_02182aac(object);
    fn_030ea2cc(object);
}

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_10038720[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02182c3c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10038720;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" bool fn_02182cd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02182cdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02182ce8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02182cf4(void* p) { return false; }

extern "C" bool fn_02182cfc(void* p) { return false; }

extern "C" bool fn_02182d04(void* p) { return true; }

extern "C" bool fn_02182d0c(void* p) { return false; }

extern "C" bool fn_02182d14(void* p) { return false; }

extern "C" bool fn_02182d1c(void* p) { return true; }

extern "C" void* fn_02182d28(void*, void*) { return 0; }

extern "C" int fn_02182d30(const void*) { return 0; }

extern "C" bool fn_02182d38(void* p) { return true; }

extern "C" void* fn_02182d40(const void*) { return 0; }

extern "C" bool fn_02182d48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02182d5c(void*) {}

extern "C" void* fn_02182d60(const void*, unsigned int) { return 0; }

extern "C" bool fn_02182d68(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488148, data_1048814c, data_100386a0, Token,
                            data_10485ed4, data_10486d3c, data_10038680, Token, data_10485ed0,
                            data_10486d38, data_10038670);

extern "C" bool fn_02182d70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
