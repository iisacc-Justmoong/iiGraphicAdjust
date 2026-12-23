"""The Python operation borrows selections for statistics and returns new pixels."""
import sys

sys.path[:0] = sys.argv[1:3]
import iigraphicadjust as g

source = g.Image(2, 1, [g.Rgba(.2, .2, .2, 1), g.Rgba(.4, .4, .4, .5)])
reference = g.Image(2, 1, [g.Rgba(.5, .5, .5, 1), g.Rgba(.9, .9, .9, 1)])
selected = g.Mask(2, 1, [1, 0])
operation = g.MatchColorSelectionPass()
result = operation.execute(source, reference, selected, selected)
assert abs(result.pixels[0].r - .5) < 1e-5
assert result.pixels[1].r > .5 and result.pixels[1].a == .5
assert abs(source.pixels[0].r - .2) < 1e-5
operation.options.fade = 1
faded = operation.execute(source, reference)
assert abs(faded.pixels[0].r - .2) < 1e-5
try:
    operation.execute(source, reference, g.Mask(1, 1, [1]), None)
except ValueError:
    pass
else:
    raise AssertionError("Mismatched selection dimensions must fail")
