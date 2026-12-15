project('toolchain-basics', 'cpp',
  default_options : ['cpp_std=c++23', 'warning_level=3'])

headers = include_directories('include')
math_lib = static_library('hello_math', 'src/math.cpp',
  include_directories : headers)
math_dep = declare_dependency(
  link_with : math_lib, include_directories : headers)

executable('hello', 'src/main.cpp', dependencies : math_dep)
math_test = executable('hello_test', 'src/test_math.cpp',
  dependencies : math_dep)
test('hello.math', math_test)
