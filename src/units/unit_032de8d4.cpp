#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_032ddd90(void* p) { return true; }

extern "C" bool fn_032ddd98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032ddda4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032dddb0(void* p) { return false; }

extern "C" bool fn_032dddb8(void* p) { return false; }

extern "C" bool fn_032dddc0(void* p) { return true; }

extern "C" bool fn_032dddc8(void* p) { return false; }

extern "C" bool fn_032dddd0(void* p) { return false; }

extern "C" bool fn_032dddd8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_032dddf0(const void* object) {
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

extern "C" void* fn_032dddf8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032dde18(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032dde20(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032dded4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_032ddf28(void* p) { return true; }

extern "C" unsigned char data_102aae8c[];

extern "C" unsigned char data_102aae74[];

extern "C" unsigned char data_102aae80[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_032de840(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_102aae74;
            key.string = (const char*)data_102aae8c;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102aae80;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" unsigned data_1054d4cc;

extern "C" float data_1054d4d0;

extern "C" float data_1054d4d4;

extern "C" unsigned data_1054d4d8;

extern "C" const float data_102aae9c;

extern "C" const float data_102aaea0;

extern "C" void fn_032de8d4() {
    data_1054d4cc = 0;
    data_1054d4d0 = data_102aae9c;
    data_1054d4d4 = data_102aaea0;
    data_1054d4d8 = 0x8004efu;
}

extern "C" bool fn_032de914(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032de920(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032de92c(void* p) { return false; }

extern "C" bool fn_032de934(void* p) { return false; }

extern "C" bool fn_032de93c(void* p) { return true; }

extern "C" bool fn_032de944(void* p) { return false; }

extern "C" bool fn_032de94c(void* p) { return false; }

extern "C" bool fn_032de954(void* p) { return true; }

extern "C" int fn_032de96c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_032de974(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032de994(void*, const void*) { return false; }

extern "C" void fn_032de99c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490258, data_10492d94, data_102aae54, Token,
                            data_10485ed8, data_10486e88, data_102aae44, Token, data_10485ed0,
                            data_10486d38, data_102aae34);

extern "C" bool fn_032de9a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
