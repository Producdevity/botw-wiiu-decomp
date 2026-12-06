#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink* link);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02525ac4(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x2c;
        fn_0378da14(handle);
        fn_0378c734(reinterpret_cast<ProcLink*>(bytes + 0x20));
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_02525bb0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02525c04(void* p) { return true; }

extern "C" unsigned char data_100d68dc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02526254(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d68dc;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" bool fn_025262e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025262f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02526300(void* p) { return false; }

extern "C" bool fn_02526308(void* p) { return false; }

extern "C" bool fn_02526310(void* p) { return true; }

extern "C" bool fn_02526318(void* p) { return false; }

extern "C" bool fn_02526320(void* p) { return false; }

extern "C" bool fn_02526328(void* p) { return true; }

extern "C" int fn_02526340(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02526348(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02526368(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02526370(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b6c8, data_1048b6c4, data_100d6840, Token,
                            data_10485ed8, data_10486e88, data_100d6830, Token, data_10485ed0,
                            data_10486d38, data_100d6820);

extern "C" bool fn_0252637c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
