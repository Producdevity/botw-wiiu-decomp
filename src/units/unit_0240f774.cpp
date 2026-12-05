#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02254478(void*, unsigned);

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0240f360(void* object, s32 flags) {
    if (object != 0) {
        fn_02b61568((char*)object + 0x118, 2U);
        fn_02254478(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0225450c(void*);

extern "C" int fn_0240f400(void*);

extern "C" void fn_0240f4b0(void*);

extern "C" void fn_0240f5f4(void* object) {
    fn_0225450c(object);
    if (fn_0240f400(object) != 0) {
        fn_0240f4b0(object);
    }
}

extern "C" bool fn_0240f7c8(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0240f7d4(void* p) { return false; }

extern "C" bool fn_0240f7dc(void* p) { return false; }

extern "C" bool fn_0240f7e4(void* p) { return true; }

extern "C" bool fn_0240f7ec(void* p) { return false; }

extern "C" bool fn_0240f7f4(void* p) { return false; }

extern "C" bool fn_0240f7fc(void* p) { return true; }

extern "C" void* fn_0240f808(void*, void*) { return 0; }

extern "C" int fn_0240f810(const void*) { return 0; }

extern "C" bool fn_0240f818(void* p) { return true; }

extern "C" void* fn_0240f820(const void*) { return 0; }

extern "C" bool fn_0240f828(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240f83c(void*) {}

extern "C" void* fn_0240f840(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240f848(void*, const void*) { return true; }

extern "C" bool fn_0240f850(void* p) { return false; }

extern "C" float fn_0240f864(void* p) { return *(float*)(*(char**)((char*)p + 240) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aaa4, data_1048aaa8, data_100acf38, Pointer,
                            data_10489094, data_10489090, data_100acf28, Pointer, data_1048908c,
                            data_10489088, data_100acf18, Token, data_10485ed4, data_10486d3c,
                            data_100acf08, Token, data_10485ed0, data_10486d38, data_100acef8);

extern "C" bool fn_0240f870(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
