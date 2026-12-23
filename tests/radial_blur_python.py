"""Exercise detached radial calculation and quality through the Python API."""
import sys

sys.path[:0] = sys.argv[1:3]
import iigraphicadjust as g

pixels = [g.Rgba((i * 37 % 251) / 250, (i * 73 % 251) / 250, (i * 17 % 251) / 250, 1)
          for i in range(100 * 100)]
source = g.Image(100, 100, pixels)
options = g.RadialBlurOptions()
options.amount = 100
options.center_x = 0
options.center_y = 0
options.method = g.RadialBlurMethod.ZOOM
low = g.radial_blur(source, options, g.FilterBlurQuality.LOW)
high = g.radial_blur(source, options, g.FilterBlurQuality.HIGH)
assert any(abs(a.r - b.r) > 1e-5 for a, b in zip(low.pixels, high.pixels))
assert source.pixels[1].r == pixels[1].r
options.center_x = 2
try:
    g.radial_blur(source, options)
except ValueError:
    pass
else:
    raise AssertionError("Out-of-range radial center was accepted")
