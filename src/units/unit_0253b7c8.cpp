#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0253b0c4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0253b118(void* p) { return true; }

extern "C" unsigned char data_100d916c[];

extern "C" unsigned char data_100d917c[];

extern "C" unsigned char data_100d918c[];

extern "C" unsigned char data_100d9160[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct CheckLineOfSightSelector {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_0253b714(CheckLineOfSightSelector* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100d916c;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d917c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d918c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d9160;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_0253b81c(void* p) { return false; }

extern "C" bool fn_0253b824(void* p) { return false; }

extern "C" bool fn_0253b82c(void* p) { return true; }

extern "C" bool fn_0253b834(void* p) { return false; }

extern "C" bool fn_0253b83c(void* p) { return false; }

extern "C" bool fn_0253b844(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0253b85c(const void* object) {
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

extern "C" void* fn_0253b864(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0253b884(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253b88c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b780, data_1048b784, data_100d9108, Token,
                            data_10485ed8, data_10486e88, data_100d90f8, Token, data_10485ed0,
                            data_10486d38, data_100d90e8);

extern "C" bool fn_0253b898(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
