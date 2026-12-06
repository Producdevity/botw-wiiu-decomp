#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02716614(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02716650(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1011c070[];

extern "C" void* fn_0271668c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1011c070;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027166f8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0271674c(void*, void*) { return true; }

extern "C" void fn_02716964(void*) {}

extern "C" unsigned char data_1011c048[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02716968(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011c048;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" bool fn_02716bd0(void*) { return false; }

extern "C" bool fn_02716bd8(void*) { return false; }

extern "C" bool fn_02716be0(void* p) { return true; }

extern "C" bool fn_02716be8(void* p) { return false; }

extern "C" bool fn_02716bf0(void* p) { return false; }

extern "C" bool fn_02716bf8(void*) { return true; }

extern "C" void fn_02716c00(void*) {}

extern "C" int fn_02716c10(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02716c18(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02716c38(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02716c40(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c894, data_1048c898, data_1011bfd8, Token,
                            data_10485ed8, data_10486e88, data_1011bfc8, Token, data_10485ed0,
                            data_10486d38, data_1011bfb8);

extern "C" bool fn_02716c4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
