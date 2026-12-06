#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02596418(void*, const void*);

extern "C" unsigned char data_100d3790[];

extern "C" void* fn_0250d77c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    fn_02596418(storage, arg);
    *(const void**)((char*)storage + 12) = data_100d3790;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0250d7e0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0250d834(void*, void*) { return true; }

extern "C" unsigned data_104ce388;

extern "C" float data_104ce38c;

extern "C" float data_104ce390;

extern "C" unsigned data_104ce394;

extern "C" const float data_100d3788;

extern "C" const float data_100d378c;

extern "C" void fn_0250d9a8() {
    data_104ce388 = 0;
    data_104ce38c = data_100d3788;
    data_104ce390 = data_100d378c;
    data_104ce394 = 0x8004efu;
}

extern "C" bool fn_0250d9e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0250d9f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250da00(void*) { return false; }

extern "C" bool fn_0250da08(void*) { return false; }

extern "C" bool fn_0250da10(void* p) { return true; }

extern "C" bool fn_0250da18(void* p) { return false; }

extern "C" bool fn_0250da20(void* p) { return false; }

extern "C" bool fn_0250da28(void*) { return true; }

extern "C" void fn_0250da30(void*) {}

extern "C" int fn_0250da40(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0250da48(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0250da68(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0250da70(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0250da7c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0250dab8(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_0250dac0(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b5c0, data_1048b5c4, data_100d3778, Pointer,
                            data_1048b288, data_1048b284, data_100d3758, Pointer, data_10485ed8,
                            data_10486e88, data_100d3748, Pointer, data_10485ed0, data_10486d38,
                            data_100d3738);

extern "C" bool fn_0250daf8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
