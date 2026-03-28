
add_executable(stateforge_tests_core
        test_quat.cpp
        test_vec3.cpp
        test_mat3.cpp
        test_floating_comparison.cpp
)

target_link_libraries(stateforge_tests_core PRIVATE
        Catch2::Catch2WithMain
        stateforge_core
)

catch_discover_tests(stateforge_tests_core)
