#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" int data_102d3384;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0350a494(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d3384;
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

extern "C" void fn_0350a528(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0350a5b4(void* p) { return true; }

extern "C" bool fn_0350a7ac(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0350a7b8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0350a7c4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0350a7d0(void* p) { return false; }

extern "C" bool fn_0350a7d8(void* p) { return false; }

extern "C" bool fn_0350a7e8(void* p) { return false; }

extern "C" bool fn_0350a7f0(void* p) { return false; }

extern "C" bool fn_0350a7f8(void* p) { return true; }

extern "C" void* fn_0350a804(void*, void*) { return 0; }

extern "C" int fn_0350a80c(const void*) { return 0; }

extern "C" bool fn_0350a814(void* p) { return true; }

extern "C" void* fn_0350a81c(const void*) { return 0; }

extern "C" bool fn_0350a824(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0350a838(void*) {}

extern "C" void* fn_0350a83c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350a9f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490104, data_10494094, data_102d3360, Token,
                            data_10485ed4, data_10486d3c, data_102d3350, Token, data_10485ed0,
                            data_10486d38, data_102d3340);

extern "C" bool fn_0350aa00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
