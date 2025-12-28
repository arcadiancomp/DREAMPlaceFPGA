# dreamplacefpga/ops/timing/CMakeLists.txt

set(OP_NAME timer_cuda)

set(OP_SRCS
    src/timer.cpp
    src/timer_cuda.cpp
)

set(OP_CUDA_SRCS
    src/timer_cuda_kernel.cu
)

# -----------------------------------------------------------------------------
# CUDA compilation target (FindCUDA-style like the rest of the repo)
# -----------------------------------------------------------------------------
cuda_add_library(${OP_NAME}_cuda_cuda_tmp STATIC ${OP_CUDA_SRCS})
set_target_properties(${OP_NAME}_cuda_cuda_tmp PROPERTIES POSITION_INDEPENDENT_CODE ON)

# CRITICAL FIX:
# The CUDA target must also receive include paths (NVCC compiles separately).
target_include_directories(${OP_NAME}_cuda_cuda_tmp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${OPS_DIR}
    ${TORCH_INCLUDE_DIRS}
    ${PYTHON_INCLUDE_DIRS}
)

# If other CUDA targets in the repo use these, it’s safe to add too:
target_compile_definitions(${OP_NAME}_cuda_cuda_tmp PRIVATE
    ENABLE_CUDA=1
    _GLIBCXX_USE_CXX11_ABI=0
)

# -----------------------------------------------------------------------------
# Main Python extension module
# -----------------------------------------------------------------------------
add_library(${OP_NAME} SHARED ${OP_SRCS})

# Must be an identifier token (not quoted) so PYBIND11_MODULE(TORCH_EXTENSION_NAME, ...)
# becomes PyInit_timer_cpp (not PyInit_TORCH_EXTENSION_NAME).
target_compile_definitions(${OP_NAME} PRIVATE TORCH_EXTENSION_NAME=${OP_NAME})

target_include_directories(${OP_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${OPS_DIR}
    ${TORCH_INCLUDE_DIRS}
    ${PYTHON_INCLUDE_DIRS}
)

target_link_libraries(${OP_NAME} PRIVATE
    ${TORCH_LIBRARIES}
    ${CUDA_LIBRARIES}
    utility_cxx
    ${OP_NAME}_cuda_cuda_tmp
    "${TORCH_INSTALL_PREFIX}/lib/libtorch_python.so"
)

# Match other extensions: no "lib" prefix, output name == module name
set_target_properties(${OP_NAME} PROPERTIES
    PREFIX ""
    OUTPUT_NAME "${OP_NAME}"
)

# RPATH so the installed module can find torch libs
set(TORCH_LIB_DIR "${TORCH_INSTALL_PREFIX}/lib")
set_target_properties(${OP_NAME} PROPERTIES
    INSTALL_RPATH "${TORCH_LIB_DIR}"
    BUILD_WITH_INSTALL_RPATH TRUE
)

install(TARGETS ${OP_NAME} DESTINATION dreamplacefpga/ops/timing)
install(FILES timing.py timing_graph.py DESTINATION dreamplacefpga/ops/timing)
