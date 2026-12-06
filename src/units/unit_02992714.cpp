#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026b3778(void* object, unsigned flags);

extern "C" void fn_02990eb8(void* object, unsigned flags) {
    teardown::destroy<fn_026b3778, 0, 0>(object, flags);
}

extern "C" unsigned char data_10175734[];

extern "C" unsigned char data_10175758[];

extern "C" unsigned char data_10175744[];

extern "C" unsigned char data_10175770[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026b40f0(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn02991a38Self {
    unsigned char unknown_0[124];
    void* params[4];
};

extern "C" void fn_02991a38(Fn02991a38Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_026b40f0(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10175734;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10175758;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10175744;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10175770;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_0299293c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02992948(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02992954(void* p) { return false; }

extern "C" bool fn_0299295c(void* p) { return false; }

extern "C" bool fn_02992964(void* p) { return true; }

extern "C" bool fn_0299296c(void* p) { return false; }

extern "C" bool fn_02992974(void* p) { return false; }

extern "C" bool fn_0299297c(void* p) { return true; }

extern "C" unsigned fn_02992994(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0299299c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029929bc(void* p) { return false; }

extern "C" bool fn_029929d0(void* p) { return true; }

extern "C" bool fn_029929d8(void* p) { return true; }

extern "C" unsigned fn_029929e0(void* p) { return *(unsigned*)((char*)p + 92); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e344, data_1048e340, data_10175678, Pointer,
                            data_1048b2b4, data_1048b2b8, data_10175668, Pointer, data_10485ed8,
                            data_10486e88, data_10175658, Pointer, data_10485ed0, data_10486d38,
                            data_10175648);

extern "C" bool fn_029929e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
