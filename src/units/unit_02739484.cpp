#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10120d08[];

extern "C" void* fn_02739274(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10120d08;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027392e0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02739334(void* p) { return true; }

typedef int s32;

extern "C" int fn_0294ee18(void*);

extern "C" s32 fn_0273935c(void** object) {
    s32 state = fn_0294ee18(*object);
    if ((state != 2) && (state != 3)) {
        return 0;
    }
    return 1;
}

extern "C" void fn_0273933c(void*, void*);

extern "C" s32 fn_0273935c(void**);

extern "C" void fn_027393a8(void*, void*);

namespace {
struct StatePointerGate {
    char unknown_0[0x20];
    s32* state;
};
} // namespace

extern "C" void fn_027393b8(void** object, void* argument) {
    if ((*reinterpret_cast<StatePointerGate*>(object)->state & 0x20) || fn_0273935c(object) == 0) {
        fn_0273933c(object, argument);
        return;
    }
    fn_027393a8(object, argument);
}

extern "C" void fn_0273943c() {}

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" unsigned char data_10120cf0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02739444(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10120cf0;
    }
    fn_030ea164(self, (char*)self + 32, &key);
}

extern "C" bool fn_027394d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027394e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027394f0(void* p) { return false; }

extern "C" bool fn_027394f8(void* p) { return false; }

extern "C" bool fn_02739500(void* p) { return true; }

extern "C" bool fn_02739508(void* p) { return false; }

extern "C" bool fn_02739510(void* p) { return false; }

extern "C" bool fn_02739518(void* p) { return true; }

extern "C" int fn_02739530(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02739538(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02739558(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02739560(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ca94, data_1048ca98, data_10120cc0, Token,
                            data_10485ed8, data_10486e88, data_10120cb0, Token, data_10485ed0,
                            data_10486d38, data_10120ca0);

extern "C" bool fn_0273956c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
