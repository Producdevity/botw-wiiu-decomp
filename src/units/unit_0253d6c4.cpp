#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0253d220(const unsigned char*) { return false; }

extern "C" void fn_026521d0(void* object, unsigned flags);

extern "C" void fn_0253d2a8(void* object, unsigned flags) {
    teardown::destroy<fn_026521d0, 0, 0>(object, flags);
}

extern "C" void fn_02652834(void*);

extern "C" void fn_0253d4f0(void*, int);

extern "C" void fn_0253d610(void* self) {
    fn_02652834(self);
    fn_0253d4f0(self, 0);
}

extern "C" unsigned char data_100d9950[];

extern "C" unsigned char data_100d993c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02652838(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct ChemicalGiantArmorRoot {
    unsigned char unknown_0[32];
    void* params[2];
};

extern "C" void fn_0253d648(ChemicalGiantArmorRoot* self) {
    SafeString key;
    fn_02652838(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100d9950;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d993c;
    }
    fn_030e9be0(self, &self->params[1], &key);
}

extern "C" bool fn_0253d718(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0253d724(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0253d730(void* p) { return false; }

extern "C" bool fn_0253d738(void* p) { return false; }

extern "C" bool fn_0253d740(void* p) { return true; }

extern "C" bool fn_0253d748(void* p) { return false; }

extern "C" bool fn_0253d750(void* p) { return false; }

extern "C" bool fn_0253d758(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0253d770(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0253d778(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0253d798(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253d7a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b7b0, data_1048b7b4, data_100d9918, Pointer,
                            data_1048b7a8, data_1048b7ac, data_100d9908, Pointer, data_10485ed8,
                            data_10486e88, data_100d98f8, Pointer, data_10485ed0, data_10486d38,
                            data_100d98e8);

extern "C" bool fn_0253d7ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
