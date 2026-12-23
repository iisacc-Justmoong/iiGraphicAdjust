#include "AdvancedPython.h"
#include <iiGraphicAdjust/BlurFilters.h>

namespace iiGraphicAdjust::python {
// Python owns each image and options object. Execution borrows the image only
// for the synchronous call and returns a detached image or a ValueError.
void bindRadialBlur(py::module_& module) {
    py::enum_<RadialBlurMethod>(module,"RadialBlurMethod")
        .value("SPIN",RadialBlurMethod::Spin).value("ZOOM",RadialBlurMethod::Zoom);
    py::enum_<FilterBlurQuality>(module,"FilterBlurQuality")
        .value("LOW",FilterBlurQuality::Low).value("MEDIUM",FilterBlurQuality::Medium)
        .value("HIGH",FilterBlurQuality::High);
    py::class_<RadialBlurOptions>(module,"RadialBlurOptions").def(py::init<>())
        .def_readwrite("amount",&RadialBlurOptions::amount)
        .def_readwrite("method",&RadialBlurOptions::method)
        .def_readwrite("center_x",&RadialBlurOptions::centerX)
        .def_readwrite("center_y",&RadialBlurOptions::centerY);
    module.def("radial_blur",[](const Image& image,const RadialBlurOptions& options,FilterBlurQuality quality) {
        return checked(radialBlur(image.view(),options,quality));
    },py::arg("image"),py::arg("options"),py::arg("quality")=FilterBlurQuality::High);
}
} // namespace iiGraphicAdjust::python
