#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" int data_102d3240;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03509e6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d3240;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03509f00(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03509f8c(void* p) { return true; }

extern "C" bool fn_0350a184(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0350a190(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0350a19c(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0350a1a8(void* p) { return false; }

extern "C" bool fn_0350a1b0(void* p) { return false; }

extern "C" bool fn_0350a1c0(void* p) { return false; }

extern "C" bool fn_0350a1c8(void* p) { return false; }

extern "C" bool fn_0350a1d0(void* p) { return true; }

extern "C" void* fn_0350a1dc(void*, void*) { return 0; }

extern "C" int fn_0350a1e4(const void*) { return 0; }

extern "C" bool fn_0350a1ec(void* p) { return true; }

extern "C" void* fn_0350a1f4(const void*) { return 0; }

extern "C" bool fn_0350a1fc(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0350a210(void*) {}

extern "C" void* fn_0350a214(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350a3d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490100, data_10494090, data_102d321c, Token,
                            data_10485ed4, data_10486d3c, data_102d320c, Token, data_10485ed0,
                            data_10486d38, data_102d31fc);

extern "C" bool fn_0350a3d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
