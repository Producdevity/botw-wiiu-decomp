#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10153088[];

extern "C" void* fn_028a132c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10153088;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028a1398(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028a13ec(void*, void*) { return true; }

extern "C" void fn_028a1808(void*) {}

extern "C" unsigned char data_10153064[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_028a180c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10153064;
    }
    fn_030ea03c(self, (char*)self + 32, &key);
}

extern "C" bool fn_028a18a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a18ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a18b8(void*) { return false; }

extern "C" bool fn_028a18c0(void*) { return false; }

extern "C" bool fn_028a18c8(void* p) { return true; }

extern "C" bool fn_028a18d0(void* p) { return false; }

extern "C" bool fn_028a18d8(void* p) { return false; }

extern "C" bool fn_028a18e0(void*) { return true; }

extern "C" void fn_028a18e8(void*) {}

extern "C" int fn_028a18f8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028a1900(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028a1920(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a1928(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048da60, data_1048da64, data_1015302c, Token,
                            data_10485ed8, data_10486e88, data_1015301c, Token, data_10485ed0,
                            data_10486d38, data_1015300c);

extern "C" bool fn_028a1934(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
