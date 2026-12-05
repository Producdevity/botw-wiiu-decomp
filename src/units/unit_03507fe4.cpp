#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" int data_102d2cb4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03507d4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d2cb4;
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

extern "C" void fn_03507de0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03507e6c(void* p) { return true; }

extern "C" bool fn_03508064(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_03508070(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0350807c(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_03508088(void* p) { return false; }

extern "C" bool fn_03508090(void* p) { return false; }

extern "C" bool fn_035080a0(void* p) { return false; }

extern "C" bool fn_035080a8(void* p) { return false; }

extern "C" bool fn_035080b0(void* p) { return true; }

extern "C" void* fn_035080bc(void*, void*) { return 0; }

extern "C" int fn_035080c4(const void*) { return 0; }

extern "C" bool fn_035080cc(void* p) { return true; }

extern "C" void* fn_035080d4(const void*) { return 0; }

extern "C" bool fn_035080dc(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_035080f0(void*) {}

extern "C" void* fn_035080f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_035082b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104900f0, data_10494080, data_102d2c90, Token,
                            data_10485ed4, data_10486d3c, data_102d2c80, Token, data_10485ed0,
                            data_10486d38, data_102d2c70);

extern "C" bool fn_035082b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
