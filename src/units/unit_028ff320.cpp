#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028fec94(void* p) { return true; }

extern "C" unsigned char data_1015ef80[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_028ff250(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015ef80;
    }
    fn_030e9be0(self, (char*)self + 72, &key);
}

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_028fed24(void*, void*);

namespace {
struct Message {
    void* const* vtable;
};
} // namespace

extern "C" s32 fn_028ff290(void* object, void** message) {
    void* const* vtable;
    if (*((u32 * (*)(void**))(vtable = ((Message*)message)->vtable)[9])(message) == 0x03000003U) {
        fn_028fed24(object, 0);
    }
    return 0;
}

extern "C" bool fn_028ff548(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ff554(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ff560(void* p) { return false; }

extern "C" bool fn_028ff568(void* p) { return false; }

extern "C" bool fn_028ff570(void* p) { return true; }

extern "C" bool fn_028ff578(void* p) { return false; }

extern "C" bool fn_028ff580(void* p) { return true; }

extern "C" int fn_028ff598(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028ff5a0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028ff5c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028ff5c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dc8c, data_1048dc90, data_1015eef4, Token,
                            data_10485ed8, data_10486e88, data_1015eee4, Token, data_10485ed0,
                            data_10486d38, data_1015eed4);

extern "C" bool fn_028ff5d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
