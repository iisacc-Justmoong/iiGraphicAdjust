"""The Python surface must retain the native ownership and failure contract."""
import sys

sys.path[:0] = sys.argv[1:3]
import iigraphicadjust as g

limits = g.ScannedPhotoSplitLimits()
limits.background_tolerance = .08
limits.minimum_rectangularity = .7
limits.minimum_component_pixels = 8
limits.maximum_pixels = 1000
limits.maximum_photos = 4
limits.maximum_boundary_points = 1000
limits.maximum_geometry_comparisons = 100000
limits.maximum_output_pixels = 1000
pixels = [g.Rgba(1, 1, 1, 1) for _ in range(20 * 14)]
for y in range(3, 9):
    for x in range(4, 12):
        pixels[y * 20 + x] = g.Rgba(1, 0, 0, 1)
image = g.Image(20, 14, pixels)
output = g.ScannedPhotoSplit().execute(image, None, False, limits)
assert len(output) == 1 and output[0].image.width == 8 and output[0].image.height == 6
assert output[0].image.pixels[0].r == 1 and image.width == 20
limits.maximum_output_pixels = 1
try:
    g.ScannedPhotoSplit().execute(image, None, False, limits)
except ValueError:
    pass
else:
    raise AssertionError("Python must report exhausted output budgets without partial results")
