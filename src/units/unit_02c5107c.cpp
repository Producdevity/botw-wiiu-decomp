extern "C" float data_10513668[];

extern "C" void fn_02c50fbc(const float* p) {
    data_10513668[0] = p[0];
    data_10513668[1] = p[1];
    data_10513668[2] = p[2];
}

typedef float f32;

extern "C" void fn_02c50fdc(void*);

extern "C" unsigned char data_1051365c[];

namespace {
struct Vector {
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_02c51000(void* source) {
    fn_02c50fdc(source);
    ((Vector*)data_1051365c)->x = ((Vector*)source)->x;
    ((Vector*)data_1051365c)->y = ((Vector*)source)->y;
    ((Vector*)data_1051365c)->z = ((Vector*)source)->z;
}
