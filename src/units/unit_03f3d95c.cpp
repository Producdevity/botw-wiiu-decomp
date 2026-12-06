namespace {
struct InferredObject {
    unsigned char unknown_0[64];
    unsigned int value;
};
} // namespace

extern "C" void fn_03f3d94c(InferredObject* object) { object->value += 1u; }

extern "C" unsigned fn_03f3d978(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_03f3da18(void* p, int i) { return *(char**)((char*)p + 0) + i * 12; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03f3da84(const unsigned* value) { return *value; }

extern "C" unsigned fn_03f3db2c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_03f922f0(unsigned size);

extern "C" int data_103fe8a4;

extern "C" void fn_03f3db58(void* self) {
    if (self != 0 || (self = fn_03f922f0(8)) != 0) {
        *(int**)self = &data_103fe8a4;
        *(int*)((char*)self + 4) = 0xffff0001;
    }
}

extern "C" void* fn_03f3dba4(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" void fn_03f3dbb4(void* p) { *(int*)((char*)p + 4) = 0; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03f3dbc0(const unsigned* value) { return *value; }

extern "C" void* fn_03f3dd54(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_03f3dd64(void* p) { return *(unsigned*)((char*)p + 4); }

namespace {
struct PointerVector {
    const void* const* entries;
    int size;
};
} // namespace

extern "C" int fn_03f3ea2c(const void* vector, const void* const* key, int begin, int end) {
    const PointerVector* view = static_cast<const PointerVector*>(vector);
    if (end < 0) {
        end = view->size;
    }
    for (int i = begin; i < end; ++i) {
        if (view->entries[i] == *key) {
            return i;
        }
    }
    return -1;
}

extern "C" unsigned fn_03f3ed2c(void* p) { return *(unsigned*)((char*)p + 4); }
