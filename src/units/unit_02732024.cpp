#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02731734(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02731788(void* p) { return true; }

extern "C" unsigned char data_10120158[];

extern "C" unsigned char data_10120164[];

extern "C" unsigned char data_10120148[];

extern "C" unsigned char data_10120174[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct LOSFurthestHitPointFinder {
    unsigned char unknown_0[44];
    void* params[4];
};

extern "C" void fn_02731f70(LOSFurthestHitPointFinder* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10120158;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10120164;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10120148;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10120174;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" bool fn_02732184(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02732190(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0273219c(void* p) { return false; }

extern "C" bool fn_027321a4(void* p) { return false; }

extern "C" bool fn_027321ac(void* p) { return true; }

extern "C" bool fn_027321b4(void* p) { return false; }

extern "C" bool fn_027321bc(void* p) { return false; }

extern "C" bool fn_027321c4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027321dc(const void* object) {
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

extern "C" void* fn_027321e4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02732204(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0273220c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ca70, data_1048ca74, data_101200f4, Token,
                            data_10485ed8, data_10486e88, data_101200e4, Token, data_10485ed0,
                            data_10486d38, data_101200d4);

extern "C" bool fn_02732218(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
