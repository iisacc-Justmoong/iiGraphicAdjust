"""The Python binding exposes the same detached selection-weighted operation."""
import sys

sys.path[:0] = sys.argv[1:3]
import iigraphicadjust as g

source = g.Image(4, 1, [g.Rgba(v, v, v, a) for v, a in
                        [(32/255, 1), (96/255, .5), (160/255, 1), (224/255, 1)]])
selection = g.Mask(4, 1, [1, .5, 1, 0])
result = g.EqualizeSelectionPass().execute(source, selection)
assert abs(result.pixels[0].r) < 1e-6
assert abs(result.pixels[1].r - 1/3) < 1e-6
assert abs(result.pixels[3].r - 1) < 1e-6
assert result.pixels[1].a == .5 and abs(source.pixels[1].r - 96/255) < 1e-6
try:
    g.EqualizeSelectionPass().execute(source, g.Mask(1, 1, [1]))
except ValueError:
    pass
else:
    raise AssertionError("A selection with different dimensions must fail")
