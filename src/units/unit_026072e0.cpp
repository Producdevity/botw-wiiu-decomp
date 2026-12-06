#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02606a00(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02606a54(void* p) { return true; }

extern "C" unsigned char data_100f5584[];

extern "C" unsigned char data_100f558c[];

extern "C" unsigned char data_100f5594[];

extern "C" unsigned char data_100f55a0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct EscapeFromTargetFront {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_02607194(EscapeFromTargetFront* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100f5584;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f558c;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f5594;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f55a0;
    }
    fn_030e9d18(self, &self->params[3], &key);
}

extern "C" bool fn_02607334(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026074a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026074b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026074c0(void* p) { return false; }

extern "C" bool fn_026074c8(void* p) { return false; }

extern "C" bool fn_026074d0(void* p) { return true; }

extern "C" bool fn_026074d8(void* p) { return false; }

extern "C" bool fn_026074e0(void* p) { return false; }

extern "C" bool fn_026074e8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0260764c(const void* object) {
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

extern "C" void* fn_02607654(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02607674(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0260767c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf18, data_1048bf14, data_100f5528, Token,
                            data_10485ed8, data_10486e88, data_100f5518, Token, data_10485ed0,
                            data_10486d38, data_100f5508);

extern "C" bool fn_02607688(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
