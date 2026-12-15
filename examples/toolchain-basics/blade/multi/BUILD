cc_library(
    name='hello_math',
    srcs=['src/math.cpp'],
    hdrs=['include/math.hpp'],
    export_incs=['include'],
)

cc_binary(
    name='hello',
    srcs=['src/main.cpp'],
    deps=[':hello_math'],
)
