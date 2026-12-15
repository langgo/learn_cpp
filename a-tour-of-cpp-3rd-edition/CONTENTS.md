# 全部小节与示例

这里按原书顺序列出了全部 262 个编号小节。点击“学习文档”读说明，点击“示例”查看对应源码。
“原书页码”是书中印刷的页码；PDF 中对应第几页，可以查 source-map。
“最低标准”说的是完整程序至少需要哪个标准。例如，程序使用 `import std;` 时需要 C++23，即使它演示的语法早在旧版本中就已出现。
想知道某项语法或库功能最早在哪个版本加入，请看对应正文。

- [序言与致谢](docs/00-preface.md)
- [完整索引](docs/21-index.md)
- [编译与运行](README.md#编译与运行)

## 1 基础

配套[评注文档](docs/01-the-basics-commentary.md)进一步说明：怎样检查类型、传递字符串、输出布尔值，以及编译器怎样查找头文件和模块。模块与命名空间有什么区别，也在其中讲解。

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 1.1 | [引言（Introduction）](docs/01-the-basics.md#11-引言introduction) | [01_01_procedural_array_sum](examples/01_basics/01_01_procedural_array_sum.cpp) | C++23 | 1–2 |
| 1.2 | [程序（Programs）](docs/01-the-basics.md#12-程序programs) | [01_02_static_types_and_compilation](examples/01_basics/01_02_static_types_and_compilation.cpp) | C++23 | 2 |
| 1.2.1 | [你好，世界（Hello, World!）](docs/01-the-basics.md#121-你好世界hello-world) | [01_02_01_hello_world_and_function_call](examples/01_basics/01_02_01_hello_world_and_function_call.cpp) | C++23 | 2–4 |
| 1.3 | [函数（Functions）](docs/01-the-basics.md#13-函数functions) | [01_03_function_signatures_and_overloads](examples/01_basics/01_03_function_signatures_and_overloads.cpp) | C++23 | 4–5 |
| 1.4 | [类型、变量与算术（Types, Variables, and Arithmetic）](docs/01-the-basics.md#14-类型变量与算术types-variables-and-arithmetic) | [01_04_fundamental_types_and_literals](examples/01_basics/01_04_fundamental_types_and_literals.cpp) | C++23 | 5–7 |
| 1.4.1 | [算术（Arithmetic）](docs/01-the-basics.md#141-算术arithmetic) | [01_04_01_arithmetic_conversion_and_sequencing](examples/01_basics/01_04_01_arithmetic_conversion_and_sequencing.cpp) | C++23 | 7–8 |
| 1.4.2 | [初始化（Initialization）](docs/01-the-basics.md#142-初始化initialization) | [01_04_02_list_initialization_and_auto](examples/01_basics/01_04_02_list_initialization_and_auto.cpp) | C++23 | 8–9 |
| 1.5 | [作用域与生命周期（Scope and Lifetime）](docs/01-the-basics.md#15-作用域与生命周期scope-and-lifetime) | [01_05_scope_and_owned_object_lifetime](examples/01_basics/01_05_scope_and_owned_object_lifetime.cpp) | C++23 | 9–10 |
| 1.6 | [常量（Constants）](docs/01-the-basics.md#16-常量constants) | [01_06_constexpr_consteval_and_runtime_effects](examples/01_basics/01_06_constexpr_consteval_and_runtime_effects.cpp) | C++23 | 10–11 |
| 1.7 | [指针、数组与引用（Pointers, Arrays, and References）](docs/01-the-basics.md#17-指针数组与引用pointers-arrays-and-references) | [01_07_arrays_pointers_and_reference_iteration](examples/01_basics/01_07_arrays_pointers_and_reference_iteration.cpp) | C++23 | 11–13 |
| 1.7.1 | [空指针（The Null Pointer）](docs/01-the-basics.md#171-空指针the-null-pointer) | [01_07_01_nullptr_and_zero_terminated_strings](examples/01_basics/01_07_01_nullptr_and_zero_terminated_strings.cpp) | C++23 | 13–14 |
| 1.8 | [条件测试（Tests）](docs/01-the-basics.md#18-条件测试tests) | [01_08_selection_scopes_and_game_commands](examples/01_basics/01_08_selection_scopes_and_game_commands.cpp) | C++23 | 14–16 |
| 1.9 | [映射到硬件（Mapping to Hardware）](docs/01-the-basics.md#19-映射到硬件mapping-to-hardware) | [01_09_contiguous_storage_and_pointer_offsets](examples/01_basics/01_09_contiguous_storage_and_pointer_offsets.cpp) | C++23 | 16–17 |
| 1.9.1 | [赋值（Assignment）](docs/01-the-basics.md#191-赋值assignment) | [01_09_01_value_pointer_and_reference_assignment](examples/01_basics/01_09_01_value_pointer_and_reference_assignment.cpp) | C++23 | 17–18 |
| 1.9.2 | [初始化（Initialization）](docs/01-the-basics.md#192-初始化initialization) | [01_09_02_binding_and_assignment_semantics](examples/01_basics/01_09_02_binding_and_assignment_semantics.cpp) | C++23 | 18–19 |
| 1.10 | [建议（Advice）](docs/01-the-basics.md#110-建议advice) | [01_10_named_constants_and_small_operations](examples/01_basics/01_10_named_constants_and_small_operations.cpp) | C++23 | 19–20 |

## 2 用户自定义类型

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 2.1 | [引言（Introduction）](docs/02-user-defined-types.md#21-引言introduction) | [02_01_user_defined_distance_type](examples/02_user_defined_types/02_01_user_defined_distance_type.cpp) | C++23 | 21–22 |
| 2.2 | [结构体（Structures）](docs/02-user-defined-types.md#22-结构体structures) | [02_02_struct_vector_initialization_and_member_access](examples/02_user_defined_types/02_02_struct_vector_initialization_and_member_access.cpp) | C++23 | 22–23 |
| 2.3 | [类（Classes）](docs/02-user-defined-types.md#23-类classes) | [02_03_class_vector_interface_and_raii](examples/02_user_defined_types/02_03_class_vector_interface_and_raii.cpp) | C++23 | 23–25 |
| 2.4 | [枚举（Enumerations）](docs/02-user-defined-types.md#24-枚举enumerations) | [02_04_scoped_enums_and_using_enum](examples/02_user_defined_types/02_04_scoped_enums_and_using_enum.cpp) | C++23 | 25–27 |
| 2.5 | [联合体（Unions）](docs/02-user-defined-types.md#25-联合体unions) | [02_05_tagged_union_and_variant_access](examples/02_user_defined_types/02_05_tagged_union_and_variant_access.cpp) | C++23 | 27–28 |
| 2.6 | [建议（Advice）](docs/02-user-defined-types.md#26-建议advice) | [02_06_validated_types_and_safe_alternatives](examples/02_user_defined_types/02_06_validated_types_and_safe_alternatives.cpp) | C++23 | 28 |

## 3 模块化

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 3.1 | [引言（Introduction）](docs/03-modularity.md#31-引言introduction) | [03_01_class_interfaces_and_out_of_class_definitions](examples/03_modularity/03_01_class_interfaces_and_out_of_class_definitions.cpp) | C++23 | 29–30 |
| 3.2 | [分离编译（Separate Compilation）](docs/03-modularity.md#32-分离编译separate-compilation) | [03_02_declarations_definitions_and_linked_calls](examples/03_modularity/03_02_declarations_definitions_and_linked_calls.cpp) | C++23 | 30–31 |
| 3.2.1 | [头文件（Header Files）](docs/03-modularity.md#321-头文件header-files) | [03_02_01_header_interface_and_const_access](examples/03_modularity/03_02_01_header_interface_and_const_access.cpp) | C++23 | 31–33 |
| 3.2.2 | [模块（Modules）](docs/03-modularity.md#322-模块modules) | [03_02_02_module_interface_values_with_header_baseline](examples/03_modularity/03_02_02_module_interface_values_with_header_baseline.cpp) | C++23 | 33–35 |
| 3.3 | [命名空间（Namespaces）](docs/03-modularity.md#33-命名空间namespaces) | [03_03_qualified_names_and_local_using](examples/03_modularity/03_03_qualified_names_and_local_using.cpp) | C++23 | 35–37 |
| 3.4 | [函数实参与返回值（Function Arguments and Return Values）](docs/03-modularity.md#34-函数实参与返回值function-arguments-and-return-values) | [03_04_const_reference_input_and_value_result](examples/03_modularity/03_04_const_reference_input_and_value_result.cpp) | C++23 | 37–38 |
| 3.4.1 | [实参传递（Argument Passing）](docs/03-modularity.md#341-实参传递argument-passing) | [03_04_01_value_reference_and_default_arguments](examples/03_modularity/03_04_01_value_reference_and_default_arguments.cpp) | C++23 | 38–39 |
| 3.4.2 | [值返回（Value Return）](docs/03-modularity.md#342-值返回value-return) | [03_04_02_owned_value_returns_and_borrowed_elements](examples/03_modularity/03_04_02_owned_value_returns_and_borrowed_elements.cpp) | C++23 | 39–40 |
| 3.4.3 | [返回类型推导（Return Type Deduction）](docs/03-modularity.md#343-返回类型推导return-type-deduction) | [03_04_03_deduced_return_types_and_reference_loss](examples/03_modularity/03_04_03_deduced_return_types_and_reference_loss.cpp) | C++23 | 40 |
| 3.4.4 | [后置返回类型（Suffix Return Type）](docs/03-modularity.md#344-后置返回类型suffix-return-type) | [03_04_04_explicit_trailing_return_types](examples/03_modularity/03_04_04_explicit_trailing_return_types.cpp) | C++23 | 40–41 |
| 3.4.5 | [结构化绑定（Structured Binding）](docs/03-modularity.md#345-结构化绑定structured-binding) | [03_04_05_structured_bindings_and_named_records](examples/03_modularity/03_04_05_structured_bindings_and_named_records.cpp) | C++23 | 41–42 |
| 3.5 | [建议（Advice）](docs/03-modularity.md#35-建议advice) | [03_05_named_results_and_local_namespace_use](examples/03_modularity/03_05_named_results_and_local_namespace_use.cpp) | C++23 | 42 |

下面还有补充程序，以及需要一起编译的多文件示例：

| 原书小节 | 示例 | 最低标准 |
|---|---|---|
| 3.2 | [header_units/user.cpp](examples/03_modularity/header_units/user.cpp) | C++11 |
| 3.2.2 | [named_module/user.cpp](examples/03_modularity/named_module/user.cpp) | C++20 |

## 4 错误处理

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 4.1 | [引言（Introduction）](docs/04-error-handling.md#41-引言introduction) | [04_01_domain_types_and_error_boundaries](examples/04_error_handling/04_01_domain_types_and_error_boundaries.cpp) | C++23 | 43–44 |
| 4.2 | [异常（Exceptions）](docs/04-error-handling.md#42-异常exceptions) | [04_02_range_exceptions_and_stack_unwinding](examples/04_error_handling/04_02_range_exceptions_and_stack_unwinding.cpp) | C++23 | 44–45 |
| 4.3 | [不变式（Invariants）](docs/04-error-handling.md#43-不变式invariants) | [04_03_constructor_invariants_and_rethrow](examples/04_error_handling/04_03_constructor_invariants_and_rethrow.cpp) | C++23 | 45–47 |
| 4.4 | [错误处理方式的选择（Error-Handling Alternatives）](docs/04-error-handling.md#44-错误处理方式的选择error-handling-alternatives) | [04_04_expected_results_and_exception_propagation_cpp23](examples/04_error_handling/04_04_expected_results_and_exception_propagation_cpp23.cpp) | C++23 | 47–48 |
| 4.5 | [断言（Assertions）](docs/04-error-handling.md#45-断言assertions) | [04_05_compile_time_assertion_policies](examples/04_error_handling/04_05_compile_time_assertion_policies.cpp) | C++23 | 48–49 |
| 4.5.1 | [运行时断言 assert()（assert()）](docs/04-error-handling.md#451-运行时断言-assertassert) | [04_05_01_debug_assertions_without_required_side_effects](examples/04_error_handling/04_05_01_debug_assertions_without_required_side_effects.cpp) | C++23 | 49–50 |
| 4.5.2 | [静态断言（Static Assertions）](docs/04-error-handling.md#452-静态断言static-assertions) | [04_05_02_static_assertions_and_generic_type_requirements](examples/04_error_handling/04_05_02_static_assertions_and_generic_type_requirements.cpp) | C++23 | 50 |
| 4.5.3 | [noexcept（noexcept）](docs/04-error-handling.md#453-noexceptnoexcept) | [04_05_03_noexcept_boundaries_and_safe_iota_ranges](examples/04_error_handling/04_05_03_noexcept_boundaries_and_safe_iota_ranges.cpp) | C++23 | 50–51 |
| 4.6 | [建议（Advice）](docs/04-error-handling.md#46-建议advice) | [04_06_invariants_and_raii_at_exception_boundaries](examples/04_error_handling/04_06_invariants_and_raii_at_exception_boundaries.cpp) | C++23 | 51–52 |

## 5 类

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 5.1 | [引言（Introduction）](docs/05-classes.md#51-引言introduction) | [05_01_encapsulated_temperature_invariant](examples/05_classes/05_01_encapsulated_temperature_invariant.cpp) | C++23 | 53–54 |
| 5.1.1 | [类（Classes）](docs/05-classes.md#511-类classes) | [05_01_01_class_interface_and_domain_rules](examples/05_classes/05_01_01_class_interface_and_domain_rules.cpp) | C++23 | 54 |
| 5.2 | [具体类型（Concrete Types）](docs/05-classes.md#52-具体类型concrete-types) | [05_02_concrete_point_storage_and_values](examples/05_classes/05_02_concrete_point_storage_and_values.cpp) | C++23 | 54–55 |
| 5.2.1 | [算术类型（An Arithmetic Type）](docs/05-classes.md#521-算术类型an-arithmetic-type) | [05_02_01_complex_arithmetic_and_const_members](examples/05_classes/05_02_01_complex_arithmetic_and_const_members.cpp) | C++23 | 55–57 |
| 5.2.2 | [容器（A Container）](docs/05-classes.md#522-容器a-container) | [05_02_02_container_handle_and_scoped_destruction](examples/05_classes/05_02_02_container_handle_and_scoped_destruction.cpp) | C++23 | 57–58 |
| 5.2.3 | [初始化容器（Initializing Containers）](docs/05-classes.md#523-初始化容器initializing-containers) | [05_02_03_initializer_list_and_stream_growth](examples/05_classes/05_02_03_initializer_list_and_stream_growth.cpp) | C++23 | 58–60 |
| 5.3 | [抽象类型（Abstract Types）](docs/05-classes.md#53-抽象类型abstract-types) | [05_03_abstract_container_vector_and_list](examples/05_classes/05_03_abstract_container_vector_and_list.cpp) | C++23 | 60–62 |
| 5.4 | [虚函数（Virtual Functions）](docs/05-classes.md#54-虚函数virtual-functions) | [05_04_virtual_dispatch_and_qualified_calls](examples/05_classes/05_04_virtual_dispatch_and_qualified_calls.cpp) | C++23 | 62–63 |
| 5.5 | [类层次（Class Hierarchies）](docs/05-classes.md#55-类层次class-hierarchies) | [05_05_shape_hierarchy_and_owned_smiley_parts](examples/05_classes/05_05_shape_hierarchy_and_owned_smiley_parts.cpp) | C++23 | 63–65 |
| 5.5.1 | [类层次的收益（Benefits from Hierarchies）](docs/05-classes.md#551-类层次的收益benefits-from-hierarchies) | [05_05_01_interface_inheritance_and_shape_factory](examples/05_classes/05_05_01_interface_inheritance_and_shape_factory.cpp) | C++23 | 65–67 |
| 5.5.2 | [类层次导航（Hierarchy Navigation）](docs/05-classes.md#552-类层次导航hierarchy-navigation) | [05_05_02_dynamic_cast_pointer_and_reference_failures](examples/05_classes/05_05_02_dynamic_cast_pointer_and_reference_failures.cpp) | C++23 | 67 |
| 5.5.3 | [避免资源泄漏（Avoiding Resource Leaks）](docs/05-classes.md#553-避免资源泄漏avoiding-resource-leaks) | [05_05_03_unique_ownership_during_exception_unwinding](examples/05_classes/05_05_03_unique_ownership_during_exception_unwinding.cpp) | C++23 | 67–69 |
| 5.6 | [建议（Advice）](docs/05-classes.md#56-建议advice) | [05_06_concrete_values_and_polymorphic_owners](examples/05_classes/05_06_concrete_values_and_polymorphic_owners.cpp) | C++23 | 69–70 |

## 6 基本操作

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 6.1 | [引言（Introduction）](docs/06-essential-operations.md#61-引言introduction) | [06_01_value_initialization_assignment_and_return](examples/06_essential_operations/06_01_value_initialization_assignment_and_return.cpp) | C++23 | 71 |
| 6.1.1 | [基本操作（Essential Operations）](docs/06-essential-operations.md#611-基本操作essential-operations) | [06_01_01_matched_special_members_default_and_delete](examples/06_essential_operations/06_01_01_matched_special_members_default_and_delete.cpp) | C++23 | 71–73 |
| 6.1.2 | [转换（Conversions）](docs/06-essential-operations.md#612-转换conversions) | [06_01_02_explicit_container_and_arithmetic_conversion](examples/06_essential_operations/06_01_02_explicit_container_and_arithmetic_conversion.cpp) | C++23 | 73–74 |
| 6.1.3 | [成员初始化器（Member Initializers）](docs/06-essential-operations.md#613-成员初始化器member-initializers) | [06_01_03_default_member_initializers_and_overrides](examples/06_essential_operations/06_01_03_default_member_initializers_and_overrides.cpp) | C++23 | 74 |
| 6.2 | [拷贝与移动（Copy and Move）](docs/06-essential-operations.md#62-拷贝与移动copy-and-move) | [06_02_memberwise_values_and_borrowed_pointers](examples/06_essential_operations/06_02_memberwise_values_and_borrowed_pointers.cpp) | C++23 | 74–75 |
| 6.2.1 | [复制容器（Copying Containers）](docs/06-essential-operations.md#621-复制容器copying-containers) | [06_02_01_deep_copy_and_allocate_before_commit](examples/06_essential_operations/06_02_01_deep_copy_and_allocate_before_commit.cpp) | C++23 | 75–76 |
| 6.2.2 | [移动容器（Moving Containers）](docs/06-essential-operations.md#622-移动容器moving-containers) | [06_02_02_move_transfer_self_move_and_value_return](examples/06_essential_operations/06_02_02_move_transfer_self_move_and_value_return.cpp) | C++23 | 76–78 |
| 6.3 | [资源管理（Resource Management）](docs/06-essential-operations.md#63-资源管理resource-management) | [06_03_memory_thread_and_lock_resource_handles](examples/06_essential_operations/06_03_memory_thread_and_lock_resource_handles.cpp) | C++23 | 78–80 |
| 6.4 | [运算符重载（Operator Overloading）](docs/06-essential-operations.md#64-运算符重载operator-overloading) | [06_04_symmetric_arithmetic_operator_overloads](examples/06_essential_operations/06_04_symmetric_arithmetic_operator_overloads.cpp) | C++23 | 80–81 |
| 6.5 | [惯用操作（Conventional Operations）](docs/06-essential-operations.md#65-惯用操作conventional-operations) | [06_05_conventional_callable_and_container_interfaces](examples/06_essential_operations/06_05_conventional_callable_and_container_interfaces.cpp) | C++23 | 81 |
| 6.5.1 | [比较（关系运算符）（Comparisons (Relational Operators)）](docs/06-essential-operations.md#651-比较关系运算符comparisons-relational-operators) | [06_05_01_spaceship_default_custom_and_partial_order](examples/06_essential_operations/06_05_01_spaceship_default_custom_and_partial_order.cpp) | C++23 | 81–83 |
| 6.5.2 | [容器操作（Container Operations）](docs/06-essential-operations.md#652-容器操作container-operations) | [06_05_02_container_size_iterators_and_range_for](examples/06_essential_operations/06_05_02_container_size_iterators_and_range_for.cpp) | C++23 | 83–84 |
| 6.5.3 | [迭代器与智能指针（Iterators and ‘‘smart pointers’’）](docs/06-essential-operations.md#653-迭代器与智能指针iterators-and-smart-pointers) | [06_05_03_iterator_navigation_and_unique_pointer_access](examples/06_essential_operations/06_05_03_iterator_navigation_and_unique_pointer_access.cpp) | C++23 | 84 |
| 6.5.4 | [输入输出操作（Input and Output Operations）](docs/06-essential-operations.md#654-输入输出操作input-and-output-operations) | [06_05_04_stream_operators_and_failed_input_commit](examples/06_essential_operations/06_05_04_stream_operators_and_failed_input_commit.cpp) | C++23 | 84 |
| 6.5.5 | [swap()（swap()）](docs/06-essential-operations.md#655-swapswap) | [06_05_05_adl_swap_and_noexcept_resource_exchange](examples/06_essential_operations/06_05_05_adl_swap_and_noexcept_resource_exchange.cpp) | C++23 | 84 |
| 6.5.6 | [hash<>（hash<>）](docs/06-essential-operations.md#656-hashhash) | [06_05_06_hash_specialization_and_equal_keys](examples/06_essential_operations/06_05_06_hash_specialization_and_equal_keys.cpp) | C++23 | 84 |
| 6.6 | [用户定义字面量（User-Defined Literals）](docs/06-essential-operations.md#66-用户定义字面量user-defined-literals) | [06_06_standard_literal_namespaces_and_custom_suffix](examples/06_essential_operations/06_06_standard_literal_namespaces_and_custom_suffix.cpp) | C++23 | 84–85 |
| 6.7 | [建议（Advice）](docs/06-essential-operations.md#67-建议advice) | [06_07_rule_zero_copy_move_and_reuse](examples/06_essential_operations/06_07_rule_zero_copy_move_and_reuse.cpp) | C++23 | 85–86 |

## 7 模板

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 7.1 | [引言（Introduction）](docs/07-templates.md#71-引言introduction) | [07_01_type_parameterized_storage](examples/07_templates/07_01_type_parameterized_storage.cpp) | C++23 | 87–88 |
| 7.2 | [参数化类型（Parameterized Types）](docs/07-templates.md#72-参数化类型parameterized-types) | [07_02_vector_interfaces_and_empty_ranges](examples/07_templates/07_02_vector_interfaces_and_empty_ranges.cpp) | C++23 | 88–89 |
| 7.2.1 | [受约束的模板实参（Constrained Template Arguments）](docs/07-templates.md#721-受约束的模板实参constrained-template-arguments) | [07_02_01_copyable_element_constraints_cpp20](examples/07_templates/07_02_01_copyable_element_constraints_cpp20.cpp) | C++23 | 89–90 |
| 7.2.2 | [值模板实参（Value Template Arguments）](docs/07-templates.md#722-值模板实参value-template-arguments) | [07_02_02_fixed_buffers_and_string_values_cpp20](examples/07_templates/07_02_02_fixed_buffers_and_string_values_cpp20.cpp) | C++23 | 90–91 |
| 7.2.3 | [模板实参推导（Template Argument Deduction）](docs/07-templates.md#723-模板实参推导template-argument-deduction) | [07_02_03_ctad_initializers_and_deduction_guides](examples/07_templates/07_02_03_ctad_initializers_and_deduction_guides.cpp) | C++23 | 91–93 |
| 7.3 | [参数化操作（Parameterized Operations）](docs/07-templates.md#73-参数化操作parameterized-operations) | [07_03_three_callable_forms](examples/07_templates/07_03_three_callable_forms.cpp) | C++23 | 93 |
| 7.3.1 | [函数模板（Function Templates）](docs/07-templates.md#731-函数模板function-templates) | [07_03_01_sum_with_caller_chosen_accumulator](examples/07_templates/07_03_01_sum_with_caller_chosen_accumulator.cpp) | C++23 | 93–94 |
| 7.3.2 | [函数对象（Function Objects）](docs/07-templates.md#732-函数对象function-objects) | [07_03_02_stateful_predicates_and_policy_objects](examples/07_templates/07_03_02_stateful_predicates_and_policy_objects.cpp) | C++23 | 94–95 |
| 7.3.3 | [Lambda 表达式（Lambda Expressions）](docs/07-templates.md#733-lambda-表达式lambda-expressions) | [07_03_03_explicit_captures_and_object_lifetimes](examples/07_templates/07_03_03_explicit_captures_and_object_lifetimes.cpp) | C++23 | 95–96 |
| 7.3.3.1 | [Lambda 作为函数实参（Lamdas as function arguments）](docs/07-templates.md#7331-lambda-作为函数实参lamdas-as-function-arguments) | [07_03_03_01_generic_shape_operations_cpp20](examples/07_templates/07_03_03_01_generic_shape_operations_cpp20.cpp) | C++23 | 96–97 |
| 7.3.3.2 | [用 Lambda 初始化（Lambdas for initialization）](docs/07-templates.md#7332-用-lambda-初始化lambdas-for-initialization) | [07_03_03_02_immediately_invoked_complete_initialization](examples/07_templates/07_03_03_02_immediately_invoked_complete_initialization.cpp) | C++23 | 97–98 |
| 7.3.3.3 | [离开作用域时清理（Finally）](docs/07-templates.md#7333-离开作用域时清理finally) | [07_03_03_03_finally_guard_and_c_resource_cleanup](examples/07_templates/07_03_03_03_finally_guard_and_c_resource_cleanup.cpp) | C++23 | 98–99 |
| 7.4 | [模板机制（Template Mechanisms）](docs/07-templates.md#74-模板机制template-mechanisms) | [07_04_traits_aliases_and_compile_time_dispatch](examples/07_templates/07_04_traits_aliases_and_compile_time_dispatch.cpp) | C++23 | 99 |
| 7.4.1 | [变量模板（Variable Templates）](docs/07-templates.md#741-变量模板variable-templates) | [07_04_01_typed_constants_and_assignability](examples/07_templates/07_04_01_typed_constants_and_assignability.cpp) | C++23 | 99–100 |
| 7.4.2 | [别名（Aliases）](docs/07-templates.md#742-别名aliases) | [07_04_02_dependent_value_types_and_string_maps](examples/07_templates/07_04_02_dependent_value_types_and_string_maps.cpp) | C++23 | 100–101 |
| 7.4.3 | [编译期 if（Compile-Time if）](docs/07-templates.md#743-编译期-ifcompile-time-if) | [07_04_03_discarded_branches_and_exception_boundaries](examples/07_templates/07_04_03_discarded_branches_and_exception_boundaries.cpp) | C++23 | 101–102 |
| 7.5 | [建议（Advice）](docs/07-templates.md#75-建议advice) | [07_05_constrained_algorithms_and_type_aliases_cpp20](examples/07_templates/07_05_constrained_algorithms_and_type_aliases_cpp20.cpp) | C++23 | 102 |

## 8 概念与泛型编程

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 8.1 | [引言（Introduction）](docs/08-concepts-and-generic-programming.md#81-引言introduction) | [08_01_compile_time_values_types_and_templates](examples/08_concepts_and_generic_programming/08_01_compile_time_values_types_and_templates.cpp) | C++23 | 103–104 |
| 8.2 | [概念（Concepts）](docs/08-concepts-and-generic-programming.md#82-概念concepts) | [08_02_sequence_and_accumulator_requirements](examples/08_concepts_and_generic_programming/08_02_sequence_and_accumulator_requirements.cpp) | C++23 | 104 |
| 8.2.1 | [使用概念（Use of Concepts）](docs/08-concepts-and-generic-programming.md#821-使用概念use-of-concepts) | [08_02_01_related_numeric_ranges_and_accumulators_cpp20](examples/08_concepts_and_generic_programming/08_02_01_related_numeric_ranges_and_accumulators_cpp20.cpp) | C++23 | 104–106 |
| 8.2.2 | [基于概念的重载（Concept-based Overloading）](docs/08-concepts-and-generic-programming.md#822-基于概念的重载concept-based-overloading) | [08_02_02_iterator_category_overload_selection_cpp20](examples/08_concepts_and_generic_programming/08_02_02_iterator_category_overload_selection_cpp20.cpp) | C++23 | 106 |
| 8.2.3 | [有效代码（Valid Code）](docs/08-concepts-and-generic-programming.md#823-有效代码valid-code) | [08_02_03_named_expression_requirements_cpp20](examples/08_concepts_and_generic_programming/08_02_03_named_expression_requirements_cpp20.cpp) | C++23 | 106–107 |
| 8.2.4 | [定义概念（Definition of Concepts）](docs/08-concepts-and-generic-programming.md#824-定义概念definition-of-concepts) | [08_02_04_equality_arithmetic_and_sequence_concepts_cpp20](examples/08_concepts_and_generic_programming/08_02_04_equality_arithmetic_and_sequence_concepts_cpp20.cpp) | C++23 | 107–109 |
| 8.2.4.1 | [定义检查（Definition Checking）](docs/08-concepts-and-generic-programming.md#8241-定义检查definition-checking) | [08_02_04_01_interface_constraints_and_body_instantiation_cpp20](examples/08_concepts_and_generic_programming/08_02_04_01_interface_constraints_and_body_instantiation_cpp20.cpp) | C++23 | 109–110 |
| 8.2.5 | [概念与 auto（Concepts and auto）](docs/08-concepts-and-generic-programming.md#825-概念与-autoconcepts-and-auto) | [08_02_05_abbreviated_templates_and_constrained_results_cpp20](examples/08_concepts_and_generic_programming/08_02_05_abbreviated_templates_and_constrained_results_cpp20.cpp) | C++23 | 110–111 |
| 8.2.6 | [概念与类型（Concepts and Types）](docs/08-concepts-and-generic-programming.md#826-概念与类型concepts-and-types) | [08_02_06_layout_independent_operation_constraints_cpp20](examples/08_concepts_and_generic_programming/08_02_06_layout_independent_operation_constraints_cpp20.cpp) | C++23 | 111–112 |
| 8.3 | [泛型编程（Generic Programming）](docs/08-concepts-and-generic-programming.md#83-泛型编程generic-programming) | [08_03_one_algorithm_multiple_representations_cpp20](examples/08_concepts_and_generic_programming/08_03_one_algorithm_multiple_representations_cpp20.cpp) | C++23 | 112 |
| 8.3.1 | [使用概念（Use of Concepts）](docs/08-concepts-and-generic-programming.md#831-使用概念use-of-concepts) | [08_03_01_regular_values_and_semantic_laws_cpp20](examples/08_concepts_and_generic_programming/08_03_01_regular_values_and_semantic_laws_cpp20.cpp) | C++23 | 112 |
| 8.3.2 | [用模板抽象（Abstraction Using Templates）](docs/08-concepts-and-generic-programming.md#832-用模板抽象abstraction-using-templates) | [08_03_02_lifting_accumulation_from_concrete_code_cpp20](examples/08_concepts_and_generic_programming/08_03_02_lifting_accumulation_from_concrete_code_cpp20.cpp) | C++23 | 112–114 |
| 8.4 | [可变参数模板（Variadic Templates）](docs/08-concepts-and-generic-programming.md#84-可变参数模板variadic-templates) | [08_04_recursive_parameter_packs_and_empty_cases_cpp20](examples/08_concepts_and_generic_programming/08_04_recursive_parameter_packs_and_empty_cases_cpp20.cpp) | C++23 | 114–115 |
| 8.4.1 | [折叠表达式（Fold Expressions）](docs/08-concepts-and-generic-programming.md#841-折叠表达式fold-expressions) | [08_04_01_fold_direction_result_types_and_streams](examples/08_concepts_and_generic_programming/08_04_01_fold_direction_result_types_and_streams.cpp) | C++23 | 115–116 |
| 8.4.2 | [转发实参（Forwarding Arguments）](docs/08-concepts-and-generic-programming.md#842-转发实参forwarding-arguments) | [08_04_02_constrained_transport_constructor_forwarding_cpp20](examples/08_concepts_and_generic_programming/08_04_02_constrained_transport_constructor_forwarding_cpp20.cpp) | C++23 | 116–117 |
| 8.5 | [模板编译模型（Template Compilation Model）](docs/08-concepts-and-generic-programming.md#85-模板编译模型template-compilation-model) | [08_05_definition_visibility_and_instantiation_cpp20](examples/08_concepts_and_generic_programming/08_05_definition_visibility_and_instantiation_cpp20.cpp) | C++23 | 117 |
| 8.6 | [建议（Advice）](docs/08-concepts-and-generic-programming.md#86-建议advice) | [08_06_named_constraints_and_generic_value_semantics_cpp20](examples/08_concepts_and_generic_programming/08_06_named_constraints_and_generic_value_semantics_cpp20.cpp) | C++23 | 117–118 |

## 9 标准库概览

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 9.1 | [简介（Introduction）](docs/09-library-overview.md#91-简介introduction) | [09_01_library_reuse_with_sort_and_unique](examples/09_standard_library/09_01_library_reuse_with_sort_and_unique.cpp) | C++23 | 119–120 |
| 9.2 | [标准库组件（Standard-Library Components）](docs/09-library-overview.md#92-标准库组件standard-library-components) | [09_02_representative_library_components](examples/09_standard_library/09_02_representative_library_components.cpp) | C++23 | 120–121 |
| 9.3 | [标准库组织（Standard-Library Organization）](docs/09-library-overview.md#93-标准库组织standard-library-organization) | [09_03_qualified_library_organization](examples/09_standard_library/09_03_qualified_library_organization.cpp) | C++23 | 121 |
| 9.3.1 | [命名空间（Namespaces）](docs/09-library-overview.md#931-命名空间namespaces) | [09_03_01_scoped_literals_and_namespaces](examples/09_standard_library/09_03_01_scoped_literals_and_namespaces.cpp) | C++23 | 121–122 |
| 9.3.2 | [ranges 命名空间（The ranges namespace）](docs/09-library-overview.md#932-ranges-命名空间the-ranges-namespace) | [09_03_02_iterator_and_range_sort_names](examples/09_standard_library/09_03_02_iterator_and_range_sort_names.cpp) | C++23 | 122–123 |
| 9.3.3 | [模块（Modules）](docs/09-library-overview.md#933-模块modules) | [09_03_03_cpp23_module_or_header_access](examples/09_standard_library/09_03_03_cpp23_module_or_header_access.cpp) | C++23 | 123 |
| 9.3.4 | [头文件（Headers）](docs/09-library-overview.md#934-头文件headers) | [09_03_04_explicit_headers_and_c_library_names](examples/09_standard_library/09_03_04_explicit_headers_and_c_library_names.cpp) | C++23 | 123–124 |
| 9.4 | [建议（Advice）](docs/09-library-overview.md#94-建议advice) | [09_04_reuse_scoped_range_algorithm](examples/09_standard_library/09_04_reuse_scoped_range_algorithm.cpp) | C++23 | 124 |

## 10 字符串与正则表达式

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 10.1 | [简介（Introduction）](docs/10-strings-and-regular-expressions.md#101-简介introduction) | [10_01_own_view_and_match_text](examples/10_strings_and_regex/10_01_own_view_and_match_text.cpp) | C++23 | 125 |
| 10.2 | [字符串（Strings）](docs/10-strings-and-regular-expressions.md#102-字符串strings) | [10_02_string_concatenation_mutation_and_c_access](examples/10_strings_and_regex/10_02_string_concatenation_mutation_and_c_access.cpp) | C++23 | 125–127 |
| 10.2.1 | [string 的实现（string Implementation）](docs/10-strings-and-regular-expressions.md#1021-string-的实现string-implementation) | [10_02_01_basic_string_and_storage_observations](examples/10_strings_and_regex/10_02_01_basic_string_and_storage_observations.cpp) | C++23 | 127–128 |
| 10.3 | [字符串视图（String Views）](docs/10-strings-and-regular-expressions.md#103-字符串视图string-views) | [10_03_borrowed_substrings_and_mutable_span](examples/10_strings_and_regex/10_03_borrowed_substrings_and_mutable_span.cpp) | C++23 | 128–130 |
| 10.4 | [正则表达式（Regular Expressions）](docs/10-strings-and-regular-expressions.md#104-正则表达式regular-expressions) | [10_04_regex_match_search_replace_interfaces](examples/10_strings_and_regex/10_04_regex_match_search_replace_interfaces.cpp) | C++23 | 130 |
| 10.4.1 | [搜索（Searching）](docs/10-strings-and-regular-expressions.md#1041-搜索searching) | [10_04_01_line_search_and_capture_lifetime](examples/10_strings_and_regex/10_04_01_line_search_and_capture_lifetime.cpp) | C++23 | 130–131 |
| 10.4.2 | [正则表达式记法（Regular Expression Notation）](docs/10-strings-and-regular-expressions.md#1042-正则表达式记法regular-expression-notation) | [10_04_02_regex_notation_classes_groups_and_backreferences](examples/10_strings_and_regex/10_04_02_regex_notation_classes_groups_and_backreferences.cpp) | C++23 | 131–135 |
| 10.4.3 | [迭代器（Iterators）](docs/10-strings-and-regular-expressions.md#1043-迭代器iterators) | [10_04_03_match_and_token_forward_iteration](examples/10_strings_and_regex/10_04_03_match_and_token_forward_iteration.cpp) | C++23 | 135–136 |
| 10.5 | [建议（Advice）](docs/10-strings-and-regular-expressions.md#105-建议advice) | [10_05_own_text_borrow_view_validate_identifier](examples/10_strings_and_regex/10_05_own_text_borrow_view_validate_identifier.cpp) | C++23 | 136 |

## 11 输入输出与文件系统

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 11.1 | [简介（Introduction）](docs/11-input-and-output.md#111-简介introduction) | [11_01_stream_typed_value_roundtrip](examples/11_io_and_filesystem/11_01_stream_typed_value_roundtrip.cpp) | C++23 | 137–138 |
| 11.2 | [输出（Output）](docs/11-input-and-output.md#112-输出output) | [11_02_chained_output_and_character_encoding](examples/11_io_and_filesystem/11_02_chained_output_and_character_encoding.cpp) | C++23 | 138–139 |
| 11.3 | [输入（Input）](docs/11-input-and-output.md#113-输入input) | [11_03_formatted_tokens_and_whole_lines](examples/11_io_and_filesystem/11_03_formatted_tokens_and_whole_lines.cpp) | C++23 | 139–141 |
| 11.4 | [I/O 状态（I/O State）](docs/11-input-and-output.md#114-io-状态io-state) | [11_04_stream_fail_recovery_and_eof](examples/11_io_and_filesystem/11_04_stream_fail_recovery_and_eof.cpp) | C++23 | 141 |
| 11.5 | [用户类型的输入输出（I/O of User-Defined Types）](docs/11-input-and-output.md#115-用户类型的输入输出io-of-user-defined-types) | [11_05_entry_text_roundtrip_and_commit](examples/11_io_and_filesystem/11_05_entry_text_roundtrip_and_commit.cpp) | C++23 | 141–143 |
| 11.6 | [输出格式化（Output Formatting）](docs/11-input-and-output.md#116-输出格式化output-formatting) | [11_06_stream_and_format_local_controls](examples/11_io_and_filesystem/11_06_stream_and_format_local_controls.cpp) | C++23 | 143 |
| 11.6.1 | [流格式化（Stream Formatting）](docs/11-input-and-output.md#1161-流格式化stream-formatting) | [11_06_01_sticky_precision_bases_and_chrono_output](examples/11_io_and_filesystem/11_06_01_sticky_precision_bases_and_chrono_output.cpp) | C++23 | 143–144 |
| 11.6.2 | [printf 风格格式化（printf()-style Formatting）](docs/11-input-and-output.md#1162-printf-风格格式化printf-style-formatting) | [11_06_02_cpp20_format_and_cpp23_print](examples/11_io_and_filesystem/11_06_02_cpp20_format_and_cpp23_print.cpp) | C++23 | 144–146 |
| 11.7 | [流（Streams）](docs/11-input-and-output.md#117-流streams) | [11_07_stream_families_and_concrete_move](examples/11_io_and_filesystem/11_07_stream_families_and_concrete_move.cpp) | C++23 | 146–147 |
| 11.7.1 | [标准流（Standard Streams）](docs/11-input-and-output.md#1171-标准流standard-streams) | [11_07_01_standard_stream_roles_and_flags](examples/11_io_and_filesystem/11_07_01_standard_stream_roles_and_flags.cpp) | C++23 | 147 |
| 11.7.2 | [文件流（File Streams）](docs/11-input-and-output.md#1172-文件流file-streams) | [11_07_02_file_stream_raii_and_open_checks](examples/11_io_and_filesystem/11_07_02_file_stream_raii_and_open_checks.cpp) | C++23 | 147 |
| 11.7.3 | [字符串流（String Streams）](docs/11-input-and-output.md#1173-字符串流string-streams) | [11_07_03_stringstream_conversion_and_full_consumption](examples/11_io_and_filesystem/11_07_03_stringstream_conversion_and_full_consumption.cpp) | C++23 | 147–148 |
| 11.7.4 | [内存流（Memory Streams）](docs/11-input-and-output.md#1174-内存流memory-streams) | [11_07_04_cpp23_spanstream_and_local_streambuf](examples/11_io_and_filesystem/11_07_04_cpp23_spanstream_and_local_streambuf.cpp) | C++23 | 148–149 |
| 11.7.5 | [同步流（Synchronized Streams）](docs/11-input-and-output.md#1175-同步流synchronized-streams) | [11_07_05_osyncstream_atomic_messages](examples/11_io_and_filesystem/11_07_05_osyncstream_atomic_messages.cpp) | C++23 | 149 |
| 11.8 | [C 风格 I/O（C-style I/O）](docs/11-input-and-output.md#118-c-风格-ioc-style-io) | [11_08_c_stdio_and_type_safe_print](examples/11_io_and_filesystem/11_08_c_stdio_and_type_safe_print.cpp) | C++23 | 149–150 |
| 11.9 | [文件系统（File System）](docs/11-input-and-output.md#119-文件系统file-system) | [11_09_portable_filesystem_path_navigation](examples/11_io_and_filesystem/11_09_portable_filesystem_path_navigation.cpp) | C++23 | 150 |
| 11.9.1 | [路径（Paths）](docs/11-input-and-output.md#1191-路径paths) | [11_09_01_path_components_join_and_quoted_io](examples/11_io_and_filesystem/11_09_01_path_components_join_and_quoted_io.cpp) | C++23 | 150–153 |
| 11.9.2 | [文件与目录（Files and Directories）](docs/11-input-and-output.md#1192-文件与目录files-and-directories) | [11_09_02_filesystem_operations_and_file_status](examples/11_io_and_filesystem/11_09_02_filesystem_operations_and_file_status.cpp) | C++23 | 153–154 |
| 11.10 | [建议（Advice）](docs/11-input-and-output.md#1110-建议advice) | [11_10_checked_stream_conversion_and_formatting](examples/11_io_and_filesystem/11_10_checked_stream_conversion_and_formatting.cpp) | C++23 | 154–156 |

## 12 容器

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 12.1 | [引言（Introduction）](docs/12-containers.md#121-引言introduction) | [12_01_phone_book_values_and_traversal](examples/12_containers/12_01_phone_book_values_and_traversal.cpp) | C++23 | 157–158 |
| 12.2 | [vector（vector）](docs/12-containers.md#122-vectorvector) | [12_02_vector_initialization_capacity_and_copy](examples/12_containers/12_02_vector_initialization_capacity_and_copy.cpp) | C++23 | 158–160 |
| 12.2.1 | [元素（Elements）](docs/12-containers.md#1221-元素elements) | [12_02_01_value_elements_and_polymorphic_ownership](examples/12_containers/12_02_01_value_elements_and_polymorphic_ownership.cpp) | C++23 | 160–161 |
| 12.2.2 | [范围检查（Range Checking）](docs/12-containers.md#1222-范围检查range-checking) | [12_02_02_at_checked_access_and_exception_handlers](examples/12_containers/12_02_02_at_checked_access_and_exception_handlers.cpp) | C++23 | 161–162 |
| 12.3 | [list（list）](docs/12-containers.md#123-listlist) | [12_03_list_search_insert_erase_and_stable_elements](examples/12_containers/12_03_list_search_insert_erase_and_stable_elements.cpp) | C++23 | 162–164 |
| 12.4 | [forward_list（forward_list）](docs/12-containers.md#124-forward_listforward_list) | [12_04_forward_list_insert_after_and_count](examples/12_containers/12_04_forward_list_insert_after_and_count.cpp) | C++23 | 164 |
| 12.5 | [map（map）](docs/12-containers.md#125-mapmap) | [12_05_map_lookup_insertion_and_order](examples/12_containers/12_05_map_lookup_insertion_and_order.cpp) | C++23 | 164–165 |
| 12.6 | [unordered_map（unordered_map）](docs/12-containers.md#126-unordered_mapunordered_map) | [12_06_unordered_lookup_and_record_hash](examples/12_containers/12_06_unordered_lookup_and_record_hash.cpp) | C++23 | 165–167 |
| 12.7 | [分配器（Allocators）](docs/12-containers.md#127-分配器allocators) | [12_07_pmr_event_pool_and_resource_lifetime](examples/12_containers/12_07_pmr_event_pool_and_resource_lifetime.cpp) | C++23 | 167–168 |
| 12.8 | [容器概览（Container Overview）](docs/12-containers.md#128-容器概览container-overview) | [12_08_container_operations_and_adaptors](examples/12_containers/12_08_container_operations_and_adaptors.cpp) | C++23 | 168–170 |
| 12.9 | [建议（Advice）](docs/12-containers.md#129-建议advice) | [12_09_container_choice_and_stability_checks](examples/12_containers/12_09_container_choice_and_stability_checks.cpp) | C++23 | 170–172 |

下面还有补充程序，以及需要一起编译的多文件示例：

| 原书小节 | 示例 | 最低标准 |
|---|---|---|
| 12.2 | [12_containers/12_02_cpp20_allocator_slots_and_geometric_growth.cpp](examples/12_containers/12_02_cpp20_allocator_slots_and_geometric_growth.cpp) | C++23 |
| 12.6 | [12_containers/12_06_cpp11_std_hash_specialization.cpp](examples/12_containers/12_06_cpp11_std_hash_specialization.cpp) | C++23 |

## 13 算法

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 13.1 | [引言（Introduction）](docs/13-algorithms.md#131-引言introduction) | [13_01_sort_unique_copy_and_output_capacity](examples/13_algorithms/13_01_sort_unique_copy_and_output_capacity.cpp) | C++23 | 173–175 |
| 13.2 | [迭代器的使用（Use of Iterators）](docs/13-algorithms.md#132-迭代器的使用use-of-iterators) | [13_02_find_all_iterators_and_mutable_locations](examples/13_algorithms/13_02_find_all_iterators_and_mutable_locations.cpp) | C++23 | 175–178 |
| 13.3 | [迭代器类型（Iterator Types）](docs/13-algorithms.md#133-迭代器类型iterator-types) | [13_03_iterator_categories_and_container_interfaces](examples/13_algorithms/13_03_iterator_categories_and_container_interfaces.cpp) | C++23 | 178–179 |
| 13.3.1 | [流迭代器（Stream Iterators）](docs/13-algorithms.md#1331-流迭代器stream-iterators) | [13_03_01_stream_iterator_word_sort_and_set](examples/13_algorithms/13_03_01_stream_iterator_word_sort_and_set.cpp) | C++23 | 179–181 |
| 13.4 | [谓词的使用（Use of Predicates）](docs/13-algorithms.md#134-谓词的使用use-of-predicates) | [13_04_predicate_object_lambda_and_map_values](examples/13_algorithms/13_04_predicate_object_lambda_and_map_values.cpp) | C++23 | 181 |
| 13.5 | [算法概览（Algorithm Overview）](docs/13-algorithms.md#135-算法概览algorithm-overview) | [13_05_algorithm_inventory_and_sequence_mutation](examples/13_algorithms/13_05_algorithm_inventory_and_sequence_mutation.cpp) | C++23 | 181–183 |
| 13.6 | [并行算法（Parallel Algorithms）](docs/13-algorithms.md#136-并行算法parallel-algorithms) | [13_06_execution_policies_and_constrained_sort](examples/13_algorithms/13_06_execution_policies_and_constrained_sort.cpp) | C++23 | 183 |
| 13.7 | [建议（Advice）](docs/13-algorithms.md#137-建议advice) | [13_07_algorithm_search_and_insert_output](examples/13_algorithms/13_07_algorithm_search_and_insert_output.cpp) | C++23 | 183–184 |

下面还有补充程序，以及需要一起编译的多文件示例：

| 原书小节 | 示例 | 最低标准 |
|---|---|---|
| 13.1 | [13_algorithms/13_01_cpp20_checked_output_iterator.cpp](examples/13_algorithms/13_01_cpp20_checked_output_iterator.cpp) | C++23 |
| 13.3.1 | [13_algorithms/13_03_01_cpp20_file_word_sort_and_cleanup.cpp](examples/13_algorithms/13_03_01_cpp20_file_word_sort_and_cleanup.cpp) | C++23 |

## 14 范围

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 14.1 | [引言（Introduction）](docs/14-ranges.md#141-引言introduction) | [14_01_range_sort_subrange_and_counted_iterator](examples/14_ranges/14_01_range_sort_subrange_and_counted_iterator.cpp) | C++23 | 185–186 |
| 14.2 | [视图（Views）](docs/14-ranges.md#142-视图views) | [14_02_views_adaptors_and_member_projection](examples/14_ranges/14_02_views_adaptors_and_member_projection.cpp) | C++23 | 186–188 |
| 14.3 | [范围工厂（Generators）](docs/14-ranges.md#143-范围工厂generators) | [14_03_range_factories_iota_and_stream_values](examples/14_ranges/14_03_range_factories_iota_and_stream_values.cpp) | C++23 | 188 |
| 14.4 | [管道（Pipelines）](docs/14-ranges.md#144-管道pipelines) | [14_04_lazy_filter_take_pipeline_and_loop](examples/14_ranges/14_04_lazy_filter_take_pipeline_and_loop.cpp) | C++23 | 188–190 |
| 14.5 | [概念概览（Concepts Overview）](docs/14-ranges.md#145-概念概览concepts-overview) | [14_05_standard_concepts_constrain_range_operations](examples/14_ranges/14_05_standard_concepts_constrain_range_operations.cpp) | C++23 | 190 |
| 14.5.1 | [类型概念（Type Concepts）](docs/14-ranges.md#1451-类型概念type-concepts) | [14_05_01_type_common_comparison_and_callable_concepts](examples/14_ranges/14_05_01_type_common_comparison_and_callable_concepts.cpp) | C++23 | 190–192 |
| 14.5.2 | [迭代器概念（Iterator Concepts）](docs/14-ranges.md#1452-迭代器概念iterator-concepts) | [14_05_02_bounded_sentinel_and_iterator_requirements](examples/14_ranges/14_05_02_bounded_sentinel_and_iterator_requirements.cpp) | C++23 | 192–193 |
| 14.5.3 | [范围概念（Range Concepts）](docs/14-ranges.md#1453-范围概念range-concepts) | [14_05_03_range_categories_views_and_overload_selection](examples/14_ranges/14_05_03_range_categories_views_and_overload_selection.cpp) | C++23 | 193–194 |
| 14.6 | [建议（Advice）](docs/14-ranges.md#146-建议advice) | [14_06_constrained_pipeline_and_finite_generation](examples/14_ranges/14_06_constrained_pipeline_and_finite_generation.cpp) | C++23 | 194 |

下面还有补充程序，以及需要一起编译的多文件示例：

| 原书小节 | 示例 | 最低标准 |
|---|---|---|
| 14.4 | [14_ranges/14_04_cpp23_zip_and_range_materialization.cpp](examples/14_ranges/14_04_cpp23_zip_and_range_materialization.cpp) | C++23 |

## 15 指针与值容器

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 15.1 | [引言（Introduction）](docs/15-pointers-and-containers.md#151-引言introduction) | [15_01_encapsulated_sequence_access](examples/15_pointers_and_value_containers/15_01_encapsulated_sequence_access.cpp) | C++23 | 195–196 |
| 15.2 | [指针（Pointers）](docs/15-pointers-and-containers.md#152-指针pointers) | [15_02_owning_and_borrowed_references](examples/15_pointers_and_value_containers/15_02_owning_and_borrowed_references.cpp) | C++23 | 196–197 |
| 15.2.1 | [唯一与共享所有权（unique_ptr and shared_ptr）](docs/15-pointers-and-containers.md#1521-唯一与共享所有权unique_ptr-and-shared_ptr) | [15_02_01_raii_unique_shared_and_polymorphism](examples/15_pointers_and_value_containers/15_02_01_raii_unique_shared_and_polymorphism.cpp) | C++23 | 197–200 |
| 15.2.2 | [连续视图（span）](docs/15-pointers-and-containers.md#1522-连续视图span) | [15_02_02_span_size_subviews_and_mutation](examples/15_pointers_and_value_containers/15_02_02_span_size_subviews_and_mutation.cpp) | C++23 | 200–201 |
| 15.3 | [容器（Containers）](docs/15-pointers-and-containers.md#153-容器containers) | [15_03_homogeneous_heterogeneous_and_bit_storage](examples/15_pointers_and_value_containers/15_03_homogeneous_heterogeneous_and_bit_storage.cpp) | C++23 | 201–202 |
| 15.3.1 | [固定数组（array）](docs/15-pointers-and-containers.md#1531-固定数组array) | [15_03_01_array_copy_zero_extent_and_c_interface](examples/15_pointers_and_value_containers/15_03_01_array_copy_zero_extent_and_c_interface.cpp) | C++23 | 202–204 |
| 15.3.2 | [位集合（bitset）](docs/15-pointers-and-containers.md#1532-位集合bitset) | [15_03_02_bitset_flags_shifts_and_conversion](examples/15_pointers_and_value_containers/15_03_02_bitset_flags_shifts_and_conversion.cpp) | C++23 | 204–205 |
| 15.3.3 | [二元组（pair）](docs/15-pointers-and-containers.md#1533-二元组pair) | [15_03_03_pair_search_results_and_equal_range](examples/15_pointers_and_value_containers/15_03_03_pair_search_results_and_equal_range.cpp) | C++23 | 205–207 |
| 15.3.4 | [元组（tuple）](docs/15-pointers-and-containers.md#1534-元组tuple) | [15_03_04_tuple_binding_and_compile_time_traversal](examples/15_pointers_and_value_containers/15_03_04_tuple_binding_and_compile_time_traversal.cpp) | C++23 | 207–208 |
| 15.4 | [候选值（Alternatives）](docs/15-pointers-and-containers.md#154-候选值alternatives) | [15_04_alternative_sets_and_empty_states](examples/15_pointers_and_value_containers/15_04_alternative_sets_and_empty_states.cpp) | C++23 | 208–209 |
| 15.4.1 | [类型安全联合（variant）](docs/15-pointers-and-containers.md#1541-类型安全联合variant) | [15_04_01_variant_tag_checks_and_visitation](examples/15_pointers_and_value_containers/15_04_01_variant_tag_checks_and_visitation.cpp) | C++23 | 209–210 |
| 15.4.2 | [可选值（optional）](docs/15-pointers-and-containers.md#1542-可选值optional) | [15_04_02_optional_presence_sum_and_checked_access](examples/15_pointers_and_value_containers/15_04_02_optional_presence_sum_and_checked_access.cpp) | C++23 | 210–211 |
| 15.4.3 | [任意可复制值（any）](docs/15-pointers-and-containers.md#1543-任意可复制值any) | [15_04_03_any_type_checks_and_cast_failures](examples/15_pointers_and_value_containers/15_04_03_any_type_checks_and_cast_failures.cpp) | C++23 | 211–212 |
| 15.5 | [建议（Advice）](docs/15-pointers-and-containers.md#155-建议advice) | [15_05_ownership_boundary_and_named_result](examples/15_pointers_and_value_containers/15_05_ownership_boundary_and_named_result.cpp) | C++23 | 212 |

## 16 工具组件

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 16.1 | [引言（Introduction）](docs/16-utilities.md#161-引言introduction) | [16_01_small_utilities_composed_in_validation](examples/16_utilities/16_01_small_utilities_composed_in_validation.cpp) | C++23 | 213–214 |
| 16.2 | [时间（Time）](docs/16-utilities.md#162-时间time) | [16_02_time_points_duration_and_calendar](examples/16_utilities/16_02_time_points_duration_and_calendar.cpp) | C++23 | 214 |
| 16.2.1 | [时钟（Clocks）](docs/16-utilities.md#1621-时钟clocks) | [16_02_01_clock_measurement_and_explicit_units](examples/16_utilities/16_02_01_clock_measurement_and_explicit_units.cpp) | C++23 | 214 |
| 16.2.2 | [日历（Calendars）](docs/16-utilities.md#1622-日历calendars) | [16_02_02_calendar_validation_weekday_and_arithmetic](examples/16_utilities/16_02_02_calendar_validation_weekday_and_arithmetic.cpp) | C++23 | 214–215 |
| 16.2.3 | [时区（Time Zones）](docs/16-utilities.md#1623-时区time-zones) | [16_02_03_zoned_time_feature_conditions_and_fixed_offset](examples/16_utilities/16_02_03_zoned_time_feature_conditions_and_fixed_offset.cpp) | C++23 | 215–216 |
| 16.3 | [函数适配（Function Adaption）](docs/16-utilities.md#163-函数适配function-adaption) | [16_03_call_adaptation_and_stored_operation](examples/16_utilities/16_03_call_adaptation_and_stored_operation.cpp) | C++23 | 216 |
| 16.3.1 | [lambda 适配器（Lambdas as Adaptors）](docs/16-utilities.md#1631-lambda-适配器lambdas-as-adaptors) | [16_03_01_lambda_adapts_polymorphic_member_calls](examples/16_utilities/16_03_01_lambda_adapts_polymorphic_member_calls.cpp) | C++23 | 216–217 |
| 16.3.2 | [成员函数适配（mem_fn()）](docs/16-utilities.md#1632-成员函数适配mem_fn) | [16_03_02_mem_fn_objects_pointers_and_smart_pointers](examples/16_utilities/16_03_02_mem_fn_objects_pointers_and_smart_pointers.cpp) | C++23 | 217 |
| 16.3.3 | [函数包装（function）](docs/16-utilities.md#1633-函数包装function) | [16_03_03_function_erasure_deduction_and_empty_target](examples/16_utilities/16_03_03_function_erasure_deduction_and_empty_target.cpp) | C++23 | 217 |
| 16.4 | [类型函数（Type Functions）](docs/16-utilities.md#164-类型函数type-functions) | [16_04_type_functions_select_storage_and_call_signature](examples/16_utilities/16_04_type_functions_select_storage_and_call_signature.cpp) | C++23 | 217–218 |
| 16.4.1 | [类型谓词（Type Predicates）](docs/16-utilities.md#1641-类型谓词type-predicates) | [16_04_01_type_predicates_concepts_and_safe_copy_branch](examples/16_utilities/16_04_01_type_predicates_concepts_and_safe_copy_branch.cpp) | C++23 | 218–220 |
| 16.4.2 | [条件性质（Conditional Properties）](docs/16-utilities.md#1642-条件性质conditional-properties) | [16_04_02_constrained_arrow_operator](examples/16_utilities/16_04_02_constrained_arrow_operator.cpp) | C++23 | 220–221 |
| 16.4.3 | [类型生成器（Type Generators）](docs/16-utilities.md#1643-类型生成器type-generators) | [16_04_03_type_generators_and_sfinae_member_template](examples/16_utilities/16_04_03_type_generators_and_sfinae_member_template.cpp) | C++23 | 221–222 |
| 16.4.4 | [关联类型（Associated Types）](docs/16-utilities.md#1644-关联类型associated-types) | [16_04_04_range_and_iterator_associated_types](examples/16_utilities/16_04_04_range_and_iterator_associated_types.cpp) | C++23 | 222 |
| 16.5 | [源位置（source_location）](docs/16-utilities.md#165-源位置source_location) | [16_05_source_location_reports_call_site](examples/16_utilities/16_05_source_location_reports_call_site.cpp) | C++23 | 222–223 |
| 16.6 | [移动与转发（move() and forward()）](docs/16-utilities.md#166-移动与转发move-and-forward) | [16_06_ownership_move_and_perfect_forwarding](examples/16_utilities/16_06_ownership_move_and_perfect_forwarding.cpp) | C++23 | 223–224 |
| 16.7 | [位操作（Bit Manipulation）](docs/16-utilities.md#167-位操作bit-manipulation) | [16_07_bit_cast_bytes_unsigned_width_and_rotation](examples/16_utilities/16_07_bit_cast_bytes_unsigned_width_and_rotation.cpp) | C++23 | 224–225 |
| 16.8 | [退出程序（Exiting a Program）](docs/16-utilities.md#168-退出程序exiting-a-program) | [16_08_return_exception_and_exit_cleanup](examples/16_utilities/16_08_return_exception_and_exit_cleanup.cpp) | C++23 | 225 |
| 16.9 | [建议（Advice）](docs/16-utilities.md#169-建议advice) | [16_09_explicit_time_units_and_recoverable_failure](examples/16_utilities/16_09_explicit_time_units_and_recoverable_failure.cpp) | C++23 | 225–226 |

下面还有补充程序，以及需要一起编译的多文件示例：

| 原书小节 | 示例 | 最低标准 |
|---|---|---|
| 16.3.3 | [16_utilities/16_03_03_cpp23_move_only_function_feature_conditions.cpp](examples/16_utilities/16_03_03_cpp23_move_only_function_feature_conditions.cpp) | C++23 |

## 17 数值计算

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 17.1 | [引言（Introduction）](docs/17-numerics.md#171-引言introduction) | [17_01_library_algorithms_and_numeric_work](examples/17_numerics/17_01_library_algorithms_and_numeric_work.cpp) | C++23 | 227–228 |
| 17.2 | [数学函数（Mathematical Functions）](docs/17-numerics.md#172-数学函数mathematical-functions) | [17_02_math_domains_ranges_and_special_functions](examples/17_numerics/17_02_math_domains_ranges_and_special_functions.cpp) | C++23 | 228–229 |
| 17.3 | [数值算法（Numerical Algorithms）](docs/17-numerics.md#173-数值算法numerical-algorithms) | [17_03_reductions_scans_differences_and_integer_utilities](examples/17_numerics/17_03_reductions_scans_differences_and_integer_utilities.cpp) | C++23 | 229 |
| 17.3.1 | [并行数值算法（Parallel Numerical Algorithms）](docs/17-numerics.md#1731-并行数值算法parallel-numerical-algorithms) | [17_03_01_cpp20_execution_policies_and_numeric_scans](examples/17_numerics/17_03_01_cpp20_execution_policies_and_numeric_scans.cpp) | C++23 | 229–230 |
| 17.4 | [复数（Complex Numbers）](docs/17-numerics.md#174-复数complex-numbers) | [17_04_complex_precision_and_principal_values](examples/17_numerics/17_04_complex_precision_and_principal_values.cpp) | C++23 | 230–231 |
| 17.5 | [随机数（Random Numbers）](docs/17-numerics.md#175-随机数random-numbers) | [17_05_random_engines_seeding_and_histograms](examples/17_numerics/17_05_random_engines_seeding_and_histograms.cpp) | C++23 | 231–233 |
| 17.6 | [数组数值运算（Vector Arithmetic）](docs/17-numerics.md#176-数组数值运算vector-arithmetic) | [17_06_valarray_elementwise_arithmetic_and_strides](examples/17_numerics/17_06_valarray_elementwise_arithmetic_and_strides.cpp) | C++23 | 233–234 |
| 17.7 | [数值极限（Numeric Limits）](docs/17-numerics.md#177-数值极限numeric-limits) | [17_07_numeric_limits_and_compile_time_requirements](examples/17_numerics/17_07_numeric_limits_and_compile_time_requirements.cpp) | C++23 | 234 |
| 17.8 | [类型别名（Type Aliases）](docs/17-numerics.md#178-类型别名type-aliases) | [17_08_integer_width_size_and_pointer_difference_aliases](examples/17_numerics/17_08_integer_width_size_and_pointer_difference_aliases.cpp) | C++23 | 234 |
| 17.9 | [数学常量（Mathematical Constants）](docs/17-numerics.md#179-数学常量mathematical-constants) | [17_09_cpp20_typed_math_constants_and_tau](examples/17_numerics/17_09_cpp20_typed_math_constants_and_tau.cpp) | C++23 | 234–235 |
| 17.10 | [建议（Advice）](docs/17-numerics.md#1710-建议advice) | [17_10_range_checks_and_library_computation](examples/17_numerics/17_10_range_checks_and_library_computation.cpp) | C++23 | 235–236 |

## 18 并发

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 18.1 | [引言（Introduction）](docs/18-concurrency.md#181-引言introduction) | [18_01_isolated_tasks_and_future_results](examples/18_concurrency/18_01_isolated_tasks_and_future_results.cpp) | C++23 | 237–238 |
| 18.2 | [任务与线程（Tasks and threads）](docs/18-concurrency.md#182-任务与线程tasks-and-threads) | [18_02_thread_callables_and_raii_joining](examples/18_concurrency/18_02_thread_callables_and_raii_joining.cpp) | C++23 | 238–239 |
| 18.2.1 | [传递参数（Passing Arguments）](docs/18-concurrency.md#1821-传递参数passing-arguments) | [18_02_01_reference_arguments_and_function_objects](examples/18_concurrency/18_02_01_reference_arguments_and_function_objects.cpp) | C++23 | 239–240 |
| 18.2.2 | [返回结果（Returning Results）](docs/18-concurrency.md#1822-返回结果returning-results) | [18_02_02_const_inputs_and_joined_result_slots](examples/18_concurrency/18_02_02_const_inputs_and_joined_result_slots.cpp) | C++23 | 240–241 |
| 18.3 | [共享数据（Sharing Data）](docs/18-concurrency.md#183-共享数据sharing-data) | [18_03_shared_record_and_mutex_invariant](examples/18_concurrency/18_03_shared_record_and_mutex_invariant.cpp) | C++23 | 241 |
| 18.3.1 | [互斥量与锁（mutexes and Locks）](docs/18-concurrency.md#1831-互斥量与锁mutexes-and-locks) | [18_03_01_multi_mutex_transfer_and_shared_reading](examples/18_concurrency/18_03_01_multi_mutex_transfer_and_shared_reading.cpp) | C++23 | 241–243 |
| 18.3.2 | [原子操作（atomics）](docs/18-concurrency.md#1832-原子操作atomics) | [18_03_02_atomic_publication_and_double_checked_initialization](examples/18_concurrency/18_03_02_atomic_publication_and_double_checked_initialization.cpp) | C++23 | 243 |
| 18.4 | [等待事件（Waiting for Events）](docs/18-concurrency.md#184-等待事件waiting-for-events) | [18_04_condition_variable_queue_and_close_protocol](examples/18_concurrency/18_04_condition_variable_queue_and_close_protocol.cpp) | C++23 | 243–245 |
| 18.5 | [任务通信（Communicating Tasks）](docs/18-concurrency.md#185-任务通信communicating-tasks) | [18_05_task_abstractions_and_value_channels](examples/18_concurrency/18_05_task_abstractions_and_value_channels.cpp) | C++23 | 245 |
| 18.5.1 | [future 与 promise（future and promise）](docs/18-concurrency.md#1851-future-与-promisefuture-and-promise) | [18_05_01_promise_value_and_exception_transfer](examples/18_concurrency/18_05_01_promise_value_and_exception_transfer.cpp) | C++23 | 245–247 |
| 18.5.2 | [包装任务（packaged_task）](docs/18-concurrency.md#1852-包装任务packaged_task) | [18_05_02_packaged_task_split_ranges_and_join](examples/18_concurrency/18_05_02_packaged_task_split_ranges_and_join.cpp) | C++23 | 247 |
| 18.5.3 | [异步调用（async()）](docs/18-concurrency.md#1853-异步调用async) | [18_05_03_async_partitioning_and_launch_policies](examples/18_concurrency/18_05_03_async_partitioning_and_launch_policies.cpp) | C++23 | 247–248 |
| 18.5.4 | [停止线程（Stopping a thread）](docs/18-concurrency.md#1854-停止线程stopping-a-thread) | [18_05_04_cooperative_search_stop_and_no_match](examples/18_concurrency/18_05_04_cooperative_search_stop_and_no_match.cpp) | C++23 | 248–250 |
| 18.6 | [协程（Coroutines）](docs/18-concurrency.md#186-协程coroutines) | [18_06_coroutine_generator_state_and_frame_ownership](examples/18_concurrency/18_06_coroutine_generator_state_and_frame_ownership.cpp) | C++23 | 250–251 |
| 18.6.1 | [协作式多任务（Cooperative Multitasking）](docs/18-concurrency.md#1861-协作式多任务cooperative-multitasking) | [18_06_01_cooperative_events_and_coroutine_scheduler](examples/18_concurrency/18_06_01_cooperative_events_and_coroutine_scheduler.cpp) | C++23 | 251–253 |
| 18.7 | [建议（Advice）](docs/18-concurrency.md#187-建议advice) | [18_07_isolated_results_and_scoped_shared_update](examples/18_concurrency/18_07_isolated_results_and_scoped_shared_update.cpp) | C++23 | 253–254 |

下面还有补充程序，以及需要一起编译的多文件示例：

| 原书小节 | 示例 | 最低标准 |
|---|---|---|
| 18.6 | [18_concurrency/18_06_cpp23_standard_generator.cpp](examples/18_concurrency/18_06_cpp23_standard_generator.cpp) | C++23 |

## 19 历史与兼容性

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| 19.1 | [历史（History）](docs/19-history-and-compatibility.md#191-历史history) | [19_01_user_defined_types_and_standard_algorithms](examples/19_history_and_compatibility/19_01_user_defined_types_and_standard_algorithms.cpp) | C++23 | 255–256 |
| 19.1.1 | [时间线（Timeline）](docs/19-history-and-compatibility.md#1911-时间线timeline) | [19_01_01_language_timeline_and_constexpr_lookup](examples/19_history_and_compatibility/19_01_01_language_timeline_and_constexpr_lookup.cpp) | C++23 | 256–257 |
| 19.1.2 | [早期发展（The Early Years）](docs/19-history-and-compatibility.md#1912-早期发展the-early-years) | [19_01_02_constructors_destructors_and_exception_cleanup](examples/19_history_and_compatibility/19_01_02_constructors_destructors_and_exception_cleanup.cpp) | C++23 | 257–260 |
| 19.1.3 | [ISO C++ 标准（The ISO C++ Standards）](docs/19-history-and-compatibility.md#1913-iso-c-标准the-iso-c-standards) | [19_01_03_portable_thread_results_and_standard_epochs](examples/19_history_and_compatibility/19_01_03_portable_thread_results_and_standard_epochs.cpp) | C++23 | 260–261 |
| 19.1.4 | [标准与风格（Standards and Style）](docs/19-history-and-compatibility.md#1914-标准与风格standards-and-style) | [19_01_04_resource_safe_style_and_container_ownership](examples/19_history_and_compatibility/19_01_04_resource_safe_style_and_container_ownership.cpp) | C++23 | 261–262 |
| 19.1.5 | [C++ 的使用（C++ Use）](docs/19-history-and-compatibility.md#1915-c-的使用c-use) | [19_01_05_contiguous_data_and_deterministic_processing](examples/19_history_and_compatibility/19_01_05_contiguous_data_and_deterministic_processing.cpp) | C++23 | 262 |
| 19.1.6 | [C++ 模型（The C++ Model）](docs/19-history-and-compatibility.md#1916-c-模型the-c-model) | [19_01_06_value_reference_raii_and_generic_model](examples/19_history_and_compatibility/19_01_06_value_reference_raii_and_generic_model.cpp) | C++23 | 262–263 |
| 19.2 | [C++ 特性演进（C++ Feature Evolution）](docs/19-history-and-compatibility.md#192-c-特性演进c-feature-evolution) | [19_02_evolving_features_as_composable_styles](examples/19_history_and_compatibility/19_02_evolving_features_as_composable_styles.cpp) | C++23 | 263 |
| 19.2.1 | [C++11 语言特性（C++11 Language Features）](docs/19-history-and-compatibility.md#1921-c11-语言特性c11-language-features) | [19_02_01_cpp11_initialization_lambdas_and_move](examples/19_history_and_compatibility/19_02_01_cpp11_initialization_lambdas_and_move.cpp) | C++23 | 263–264 |
| 19.2.2 | [C++14 语言特性（C++14 Language Features）](docs/19-history-and-compatibility.md#1922-c14-语言特性c14-language-features) | [19_02_02_cpp14_generic_lambdas_and_constexpr_loops](examples/19_history_and_compatibility/19_02_02_cpp14_generic_lambdas_and_constexpr_loops.cpp) | C++23 | 264 |
| 19.2.3 | [C++17 语言特性（C++17 Language Features）](docs/19-history-and-compatibility.md#1923-c17-语言特性c17-language-features) | [19_02_03_cpp17_structured_bindings_and_fold_expressions](examples/19_history_and_compatibility/19_02_03_cpp17_structured_bindings_and_fold_expressions.cpp) | C++23 | 264–265 |
| 19.2.4 | [C++20 语言特性（C++20 Language Features）](docs/19-history-and-compatibility.md#1924-c20-语言特性c20-language-features) | [19_02_04_cpp20_concepts_designated_initializers_and_comparison](examples/19_history_and_compatibility/19_02_04_cpp20_concepts_designated_initializers_and_comparison.cpp) | C++23 | 265 |
| 19.2.5 | [C++11 标准库组件（C++11 Standard-Library Components）](docs/19-history-and-compatibility.md#1925-c11-标准库组件c11-standard-library-components) | [19_02_05_cpp11_library_ownership_tuples_and_hashing](examples/19_history_and_compatibility/19_02_05_cpp11_library_ownership_tuples_and_hashing.cpp) | C++23 | 265–266 |
| 19.2.6 | [C++14 标准库组件（C++14 Standard-Library Components）](docs/19-history-and-compatibility.md#1926-c14-标准库组件c14-standard-library-components) | [19_02_06_cpp14_typed_tuple_and_heterogeneous_lookup](examples/19_history_and_compatibility/19_02_06_cpp14_typed_tuple_and_heterogeneous_lookup.cpp) | C++23 | 266 |
| 19.2.7 | [C++17 标准库组件（C++17 Standard-Library Components）](docs/19-history-and-compatibility.md#1927-c17-标准库组件c17-standard-library-components) | [19_02_07_cpp17_optional_variant_and_character_conversion](examples/19_history_and_compatibility/19_02_07_cpp17_optional_variant_and_character_conversion.cpp) | C++23 | 266 |
| 19.2.8 | [C++20 标准库组件（C++20 Standard-Library Components）](docs/19-history-and-compatibility.md#1928-c20-标准库组件c20-standard-library-components) | [19_02_08_cpp20_ranges_span_latch_and_format](examples/19_history_and_compatibility/19_02_08_cpp20_ranges_span_latch_and_format.cpp) | C++23 | 266–267 |
| 19.2.9 | [移除与弃用的特性（Removed and Deprecated Features）](docs/19-history-and-compatibility.md#1929-移除与弃用的特性removed-and-deprecated-features) | [19_02_09_modern_replacements_for_removed_facilities](examples/19_history_and_compatibility/19_02_09_modern_replacements_for_removed_facilities.cpp) | C++23 | 267–268 |
| 19.3 | [C/C++ 兼容性（C/C++ Compatibility）](docs/19-history-and-compatibility.md#193-cc-兼容性cc-compatibility) | [19_03_common_subset_and_cpp_type_checking](examples/19_history_and_compatibility/19_03_common_subset_and_cpp_type_checking.cpp) | C++23 | 268 |
| 19.3.1 | [C 与 C++ 是兄弟语言（C and C++ Are Siblings）](docs/19-history-and-compatibility.md#1931-c-与-c-是兄弟语言c-and-c-are-siblings) | [19_03_01_classic_c_heritage_and_cpp_value_objects](examples/19_history_and_compatibility/19_03_01_classic_c_heritage_and_cpp_value_objects.cpp) | C++23 | 268–269 |
| 19.3.2 | [兼容问题（Compatibility Problems）](docs/19-history-and-compatibility.md#1932-兼容问题compatibility-problems) | [19_03_02_keyword_renaming_and_typed_c_boundary](examples/19_history_and_compatibility/19_03_02_keyword_renaming_and_typed_c_boundary.cpp) | C++23 | 269 |
| 19.3.2.1 | [风格问题（Style Problems）](docs/19-history-and-compatibility.md#19321-风格问题style-problems) | [19_03_02_01_containers_spans_and_named_conversions](examples/19_history_and_compatibility/19_03_02_01_containers_spans_and_named_conversions.cpp) | C++23 | 269–270 |
| 19.3.2.2 | [void* 转换（void∗）](docs/19-history-and-compatibility.md#19322-void-转换void) | [19_03_02_02_void_pointer_round_trip_and_typed_ownership](examples/19_history_and_compatibility/19_03_02_02_void_pointer_round_trip_and_typed_ownership.cpp) | C++23 | 270–271 |
| 19.3.2.3 | [语言链接（Linkage）](docs/19-history-and-compatibility.md#19323-语言链接linkage) | [19_03_02_03_c_linkage_and_cpp_argument_checking](examples/19_history_and_compatibility/19_03_02_03_c_linkage_and_cpp_argument_checking.cpp) | C++23 | 271 |
| 19.4 | [参考书目（Bibliography）](docs/19-history-and-compatibility.md#194-参考书目bibliography) | [19_04_bibliography_keys_and_source_lookup](examples/19_history_and_compatibility/19_04_bibliography_keys_and_source_lookup.cpp) | C++23 | 271–274 |
| 19.5 | [建议（Advice）](docs/19-history-and-compatibility.md#195-建议advice) | [19_05_modern_cpp_ownership_and_explicit_enum_values](examples/19_history_and_compatibility/19_05_modern_cpp_ownership_and_explicit_enum_values.cpp) | C++23 | 274–276 |

## A Module std

| 原书小节 | 学习文档 | 示例 | 最低标准 | 原书页码 |
|---|---|---|---|---|
| A.1 | [简介（Introduction）](docs/20-module-std.md#a1-简介introduction) | [20_01_import_std_without_macros](examples/20_standard_library_modules/20_01_import_std_without_macros.cpp) | C++23 | 277 |
| A.2 | [使用实现提供的模块（Use What Your Implementation Offers）](docs/20-module-std.md#a2-使用实现提供的模块use-what-your-implementation-offers) | [20_02_std_compat_global_c_names](examples/20_standard_library_modules/20_02_std_compat_global_c_names.cpp) | C++23 | 278 |
| A.3 | [使用头文件（Use Headers）](docs/20-module-std.md#a3-使用头文件use-headers) | [20_03_explicit_standard_headers](examples/20_standard_library_modules/20_03_explicit_standard_headers.cpp) | C++14 | 278 |
| A.4 | [自建模块的历史方案（Make Your Own module std）](docs/20-module-std.md#a4-自建模块的历史方案make-your-own-module-std) | [20_04_named_library_exports](examples/20_standard_library_modules/20_04_named_library_exports.cpp) | C++20 | 278 |
| A.5 | [建议（Advice）](docs/20-module-std.md#a5-建议advice) | [20_05_header_unit_macro_visibility](examples/20_standard_library_modules/20_05_header_unit_macro_visibility.cpp) | C++20 | 279 |

下面还有补充程序，以及需要一起编译的多文件示例：

| 原书小节 | 示例 | 最低标准 |
|---|---|---|
| A.1 | [20_standard_library_modules/20_01_headers_and_named_module.cpp](examples/20_standard_library_modules/20_01_headers_and_named_module.cpp) | C++23 |
| A.4 | [20_standard_library_modules/20_04_header_unit_reexport.cpp](examples/20_standard_library_modules/20_04_header_unit_reexport.cpp) | C++23 |

