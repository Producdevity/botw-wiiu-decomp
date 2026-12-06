#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10139f60[];

extern "C" void* fn_027fe7bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10139f60;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027fe828(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_027fe87c(void* object, int value) {
    *(int*)(*(char**)((char*)object + 32)) = value;
}

extern "C" int fn_027fea28() { return 1; }

extern "C" void fn_027fea30() {}

extern "C" void fn_027fea34() {}

extern "C" void fn_027fea38() {}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_10139f34[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027fea3c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10139f34;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" bool fn_027feca4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027fecb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027fecbc(void* p) { return false; }

extern "C" bool fn_027fecc4(void* p) { return false; }

extern "C" bool fn_027feccc(void* p) { return true; }

extern "C" bool fn_027fecd4(void* p) { return false; }

extern "C" bool fn_027fecdc(void* p) { return false; }

extern "C" bool fn_027fece4(void* p) { return true; }

extern "C" int fn_027fecfc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027fed04(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027fed24(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027fed2c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d0d8, data_1048d0dc, data_10139ed4, Token,
                            data_10485ed8, data_10486e88, data_10139ec4, Token, data_10485ed0,
                            data_10486d38, data_10139eb4);

extern "C" bool fn_027fed38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
