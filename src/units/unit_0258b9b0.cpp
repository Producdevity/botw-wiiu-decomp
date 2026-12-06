#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0258af50(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0258afa4(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" int fn_0258afd4(void);

extern "C" f32 data_100e6adc;

namespace {
struct Entry {
    char unknown_0[0x4C];
    f32 value;
};
} // namespace

extern "C" f32 fn_0258b0cc(void) {
    Entry* entry;

    entry = (Entry*)fn_0258afd4();
    if (entry != 0) {
        return entry->value;
    }
    return data_100e6adc;
}

extern "C" unsigned char data_100e6ba8[];

extern "C" unsigned char data_100e6bc8[];

extern "C" unsigned char data_100e6bbc[];

extern "C" unsigned char data_100e6bd8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct DungeonRotateTagWaterChemical {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_0258b8fc(DungeonRotateTagWaterChemical* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100e6ba8;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e6bc8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e6bbc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e6bd8;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_0258bafc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258bb08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258bb14(void* p) { return false; }

extern "C" bool fn_0258bb1c(void* p) { return false; }

extern "C" bool fn_0258bb24(void* p) { return true; }

extern "C" bool fn_0258bb2c(void* p) { return false; }

extern "C" bool fn_0258bb34(void* p) { return false; }

extern "C" bool fn_0258bb3c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0258bb54(const void* object) {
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

extern "C" void* fn_0258bb5c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258bb7c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258bb84(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bbc4, data_1048bbc0, data_100e6aac, Token,
                            data_10485ed8, data_10486e88, data_100e6a9c, Token, data_10485ed0,
                            data_10486d38, data_100e6a8c);

extern "C" bool fn_0258bb90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
