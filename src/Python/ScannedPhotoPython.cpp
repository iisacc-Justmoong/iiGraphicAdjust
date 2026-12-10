#include "AdvancedPython.h"
#include <iiGraphicAdjust/ScannedPhotoSplit.h>

namespace iiGraphicAdjust::python {
// Bindings copy image data and result values across the Python boundary. The
// operation runs synchronously; no Python object is retained after it returns.
void bindScannedPhoto(py::module_& module) {
    py::class_<PixelRect>(module,"PixelRect")
        .def(py::init<std::size_t,std::size_t,std::size_t,std::size_t>(),
             py::arg("x"),py::arg("y"),py::arg("width"),py::arg("height"))
        .def_readwrite("x",&PixelRect::x).def_readwrite("y",&PixelRect::y)
        .def_readwrite("width",&PixelRect::width).def_readwrite("height",&PixelRect::height);
    py::class_<ScannedPhotoSplitLimits>(module,"ScannedPhotoSplitLimits").def(py::init<>())
        .def_readwrite("background_tolerance",&ScannedPhotoSplitLimits::background_tolerance)
        .def_readwrite("minimum_rectangularity",&ScannedPhotoSplitLimits::minimum_rectangularity)
        .def_readwrite("minimum_component_pixels",&ScannedPhotoSplitLimits::minimum_component_pixels)
        .def_readwrite("maximum_pixels",&ScannedPhotoSplitLimits::maximum_pixels)
        .def_readwrite("maximum_photos",&ScannedPhotoSplitLimits::maximum_photos)
        .def_readwrite("maximum_boundary_points",&ScannedPhotoSplitLimits::maximum_boundary_points)
        .def_readwrite("maximum_geometry_comparisons",&ScannedPhotoSplitLimits::maximum_geometry_comparisons)
        .def_readwrite("maximum_output_pixels",&ScannedPhotoSplitLimits::maximum_output_pixels);
    py::class_<ScannedPhotoPoint>(module,"ScannedPhotoPoint")
        .def_readonly("x",&ScannedPhotoPoint::x).def_readonly("y",&ScannedPhotoPoint::y);
    py::class_<ScannedPhoto>(module,"ScannedPhoto")
        .def_readonly("image",&ScannedPhoto::image).def_readonly("corners",&ScannedPhoto::corners)
        .def_readonly("rotation_radians",&ScannedPhoto::rotation_radians);
    py::class_<ScannedPhotoSplit>(module,"ScannedPhotoSplit").def(py::init<>())
        .def("execute",[](const ScannedPhotoSplit& op,const Image& source,std::optional<PixelRect> selection,
                          bool single_photo,const ScannedPhotoSplitLimits& limits) {
            return checked(op.execute({source.view(),selection,single_photo,limits}));
        },py::arg("source"),py::arg("selection"),py::arg("single_photo"),py::arg("limits"));
}
} // namespace iiGraphicAdjust::python
