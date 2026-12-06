#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026673a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_026673fc(void* p) { return true; }

extern "C" unsigned char data_1010458c[];

extern "C" unsigned char data_10104574[];

extern "C" unsigned char data_10104564[];

extern "C" unsigned char data_101045a0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct GolfBallRoot {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_02669564(GolfBallRoot* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1010458c;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10104574;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10104564;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101045a0;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_02669840(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0266984c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02669858(void* p) { return false; }

extern "C" bool fn_02669860(void* p) { return false; }

extern "C" bool fn_02669868(void* p) { return true; }

extern "C" bool fn_02669870(void* p) { return false; }

extern "C" bool fn_02669878(void* p) { return false; }

extern "C" bool fn_02669880(void* p) { return true; }

extern "C" int fn_02669898(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026698a0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026698c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026698c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c2e8, data_1048c2e4, data_101042d0, Token,
                            data_10485ed8, data_10486e88, data_101042c0, Token, data_10485ed0,
                            data_10486d38, data_101042b0);

extern "C" bool fn_026698d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
