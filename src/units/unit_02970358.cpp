#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0296f95c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0296f998(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0296fa60(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0296fab4(void* p) { return true; }

extern "C" unsigned char data_10170ef8[];

extern "C" unsigned char data_10170f04[];

extern "C" unsigned char data_10170f10[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_029702c4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10170f04;
            key.string = (const char*)data_10170ef8;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10170f10;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_0297068c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02970698(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029706a4(void* p) { return false; }

extern "C" bool fn_029706ac(void* p) { return false; }

extern "C" bool fn_029706b4(void* p) { return true; }

extern "C" bool fn_029706bc(void* p) { return false; }

extern "C" bool fn_029706c4(void* p) { return false; }

extern "C" bool fn_029706cc(void* p) { return true; }

extern "C" int fn_029706e4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_029706ec(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0297070c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02970714(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e240, data_1048e23c, data_10170e28, Token,
                            data_10485ed8, data_10486e88, data_10170e18, Token, data_10485ed0,
                            data_10486d38, data_10170e08);

extern "C" bool fn_02970720(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
