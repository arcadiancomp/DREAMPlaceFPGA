/**
 * @file   timer.cpp
 * @brief  PyTorch / pybind wrapper for timing forward (CUDA).
 *
 * This file defines the Python module entry-point for the timing op.
 */

#include <torch/extension.h>  // Provides PYBIND11_MODULE and TORCH_EXTENSION_NAME

#include "utility/src/torch.h"
#include "utility/src/utils.h"

DREAMPLACE_BEGIN_NAMESPACE

// Forward declaration of the function defined in timer_cuda.cpp / timer_cuda_kernel.cu
std::vector<at::Tensor> timing_forward(
    at::Tensor pos,
    at::Tensor vertex2pin,
    at::Tensor tnet2src,
    at::Tensor tnet2dst,
    at::Tensor pin2node_map,
    at::Tensor flat_levelized_vertices,
    at::Tensor flat_levelized_vertices_start,
    at::Tensor flat_vertex2pred,
    at::Tensor flat_vertex2pred_start,
    at::Tensor flat_vertex2succ,
    at::Tensor flat_vertex2succ_start,
    at::Tensor vertex_logic_delays,
    at::Tensor vertex_net_delays,
    at::Tensor route_utilization_map,
    at::Tensor pin_utilization_map,
    at::Tensor is_high_fanout,
    double a0,
    double a1,
    double bias,
    double d_r,
    double d_p,
    double tau,
    double route_thresh,
    double pin_thresh,
    double constraint,
    int num_bins_y,
    int num_vertices,
    int num_tnets,
    int SUPER_SOURCE,
    int SUPER_SINK,
    int deterministic_flag);

DREAMPLACE_END_NAMESPACE

// IMPORTANT:
// Use TORCH_EXTENSION_NAME so the init symbol matches the name torch/cmake builds.
// Hardcoding a name (e.g. timer_cpp) can break when the target name differs.
//PYBIND11_MODULE(TORCH_EXTENSION_NAME, m)
//{
//    m.doc() = "timing_cpp (CUDA)";
//
//    m.def("forward",
//          &DREAMPLACE_NAMESPACE::timing_forward,
//          "Timing forward (CUDA)");
//}
PYBIND11_MODULE(TORCH_EXTENSION_NAME, m) {
    m.doc() = "timing_cpp";
    m.def("forward", &DREAMPLACE_NAMESPACE::timing_forward, "Timing forward (CUDA)");
}
