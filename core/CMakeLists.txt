
add_library(stateforge_core INTERFACE)

target_include_directories(stateforge_core INTERFACE
        include
)

target_sources(stateforge_core INTERFACE
        include/quat.hpp
        include/vec3.hpp
        include/mat3.hpp
        include/floating_comparison.hpp
        include/constants.hpp
)
