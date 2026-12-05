#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0238af84(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x5c;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 0x78), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0238aff8(void* p) { return true; }

extern "C" void fn_0238b930(void* p) { *(int*)((char*)p + 52) = 1; }

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_0238c4f8(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" u8 fn_0238c578(void* object) {
    s32 result = 0;
    if ((fn_03794838(object, 0, 0) != 0) && (fn_0238c4f8(object) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_0238d190(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0238d1d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0238d1e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0238d1ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0238d1f8(void* p) { return false; }

extern "C" bool fn_0238d200(void* p) { return false; }

extern "C" bool fn_0238d208(void* p) { return true; }

extern "C" bool fn_0238d210(void* p) { return false; }

extern "C" bool fn_0238d218(void* p) { return true; }

extern "C" void* fn_0238d224(void*, void*) { return 0; }

extern "C" int fn_0238d22c(const void*) { return 0; }

extern "C" bool fn_0238d234(void* p) { return true; }

extern "C" void* fn_0238d23c(const void*) { return 0; }

extern "C" bool fn_0238d244(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0238d258(void*) {}

extern "C" void* fn_0238d25c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0238d3f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a35c, data_1048a358, data_10096450, Token,
                            data_10485ed4, data_10486d3c, data_10096430, Token, data_10485ed0,
                            data_10486d38, data_10096420);

extern "C" bool fn_0238d3fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
