#pragma once

#include <iiGraphicAdjust/PhotoOperations.h>
#include <array>
#include <optional>

namespace iiGraphicAdjust {

// Resource limits and the detection policy are caller-owned. Zero work limits,
// a tolerance outside [0,1], or rectangularity outside (0,1] are invalid.
// Counts bound the complete source image, all examined component boundaries,
// geometric comparisons, photo count, and total detached output pixels.
struct ScannedPhotoSplitLimits final {
    double background_tolerance = 0;
    double minimum_rectangularity = 0;
    std::size_t minimum_component_pixels = 0;
    std::size_t maximum_pixels = 0;
    std::size_t maximum_photos = 0;
    std::size_t maximum_boundary_points = 0;
    std::size_t maximum_geometry_comparisons = 0;
    std::size_t maximum_output_pixels = 0;
};

// A source pixel-boundary coordinate; the caller owns the containing result.
struct ScannedPhotoPoint final {
    double x = 0, y = 0;
    bool operator==(const ScannedPhotoPoint&) const = default;
};

// Detached straight-alpha image and its source quadrilateral, clockwise from
// the output's top-left. Rotation is the source x-axis angle in radians.
struct ScannedPhoto final {
    Image image;
    std::array<ScannedPhotoPoint, 4> corners;
    double rotation_radians = 0;
};

// The source view and optional rectangle remain valid only for the call. A
// selection is in source coordinates; single_photo requires exactly one result.
struct ScannedPhotoSplitRequest final {
    ImageView source;
    std::optional<PixelRect> selection;
    bool single_photo = false;
    ScannedPhotoSplitLimits limits;
};

// Stateless synchronous detector. It performs no I/O and retains no caller
// data. The immutable request can be used concurrently by independent calls.
// It accepts separated, background-contrasting rectangular scans; it returns
// an error and no partial output for invalid, ambiguous, or over-budget work.
class IIGRAPHICADJUST_EXPORT ScannedPhotoSplit final {
public:
    [[nodiscard]] Result<std::vector<ScannedPhoto>> execute(const ScannedPhotoSplitRequest&) const;
};

} // namespace iiGraphicAdjust
