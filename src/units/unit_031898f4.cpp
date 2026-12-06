typedef float f32;

extern "C" void fn_03187d9c(void*, void*);

extern "C" void fn_0318822c(void*);

extern "C" void fn_0318bbbc(void*, void*);

extern "C" f32 data_1028be64;

namespace {
struct ComplementValueTarget {
    char unknown_0[4];
    f32 value_4;
    char unknown_8[4];
    char member_c[1];
    char unknown_d[0xAB];
    char member_b8[1];
};
} // namespace

extern "C" void fn_03188b74(void* object) {
    f32 value;

    fn_0318bbbc(static_cast<ComplementValueTarget*>(object)->member_c,
                &static_cast<ComplementValueTarget*>(object)->value_4);
    value = data_1028be64 - static_cast<ComplementValueTarget*>(object)->value_4;
    fn_03187d9c(static_cast<ComplementValueTarget*>(object)->member_b8, &value);
    fn_0318822c(static_cast<ComplementValueTarget*>(object)->member_b8);
}

extern "C" void fn_03188bd0(float* output, const float* input) {
    output[4] = input[0];
    output[5] = input[1];
    output[6] = input[2];
    output[47] = input[0];
    output[48] = input[1];
    output[49] = input[2];
}
