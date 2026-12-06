extern "C" void* fn_041fdd64(void* p, int i) { return *(char**)((char*)p + 0) + i * 16; }

extern "C" int fn_03e5bdf0(void*, unsigned int, int);

extern "C" int fn_041fdd74(void* table, unsigned int key, int fallback) {
    return fn_03e5bdf0(table, key, fallback);
}

extern "C" int fn_041fdd78(void* table, unsigned int key, int fallback) {
    return fn_03e5bdf0(table, key, fallback);
}

extern "C" unsigned fn_041fdd7c(void* p) { return *(unsigned*)((char*)p + 4); }

namespace {
struct InferredObject {
    unsigned char unknown_0[8];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_041fdf68(const InferredObject* object) { return object->value + 12u; }
