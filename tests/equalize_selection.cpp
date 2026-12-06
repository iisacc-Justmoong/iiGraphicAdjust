#include <iiGraphicAdjust>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace iiGraphicAdjust;
using namespace iiGraphicAdjust::objects;
namespace {
void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}
bool near(float actual, float expected) {
    return std::abs(actual - expected) < 0.00001F;
}
}

// The fixtures are caller owned. No system resources are read or modified.
int main() {
    Image source{5, 1, {{32.F/255,32.F/255,32.F/255,1},
                        {96.F/255,96.F/255,96.F/255,.5F},
                        {160.F/255,160.F/255,160.F/255,1},
                        {224.F/255,224.F/255,224.F/255,1},
                        {.8F,.4F,.2F,0}}};
    Mask selection{5,1,{1,.5F,1,0,1}};
    const auto original = source.pixels;
    const EqualizeSelectionPass operation;
    const auto result = operation.execute(source.view(),selection.view());
    check(bool(result), "A valid selection must produce an image");
    check(near(result->pixels[0].r,0) && near(result->pixels[1].r,1.F/3) &&
          near(result->pixels[2].r,1) && near(result->pixels[3].r,1),
          "The entire result must use one selection-weighted cumulative distribution");
    check(result->pixels[1].a == .5F && result->pixels[4] == original[4] &&
          source.pixels == original, "Alpha, hidden RGB and the borrowed input must be preserved");
    Mask all{5,1,{1,1,1,1,1}};
    const auto selected_all = operation.execute(source.view(),all.view());
    const auto legacy = equalize(source.view());
    check(selected_all && legacy && selected_all->pixels == legacy->pixels,
          "A full selection must match the existing unselected Equalize operation");
    Mask empty{5,1,{0,0,0,0,0}};
    const auto empty_result = operation.execute(source.view(),empty.view());
    check(empty_result && empty_result->pixels == original, "An empty sample must return an exact copy");
    Mask single{5,1,{1,0,0,0,0}};
    const auto constant = operation.execute(source.view(),single.view());
    check(constant && constant->pixels == original, "A single occupied bin must return an exact copy");
    Mask wrong{4,1,{1,1,1,1}};
    check(!operation.execute(source.view(),wrong.view()), "Mismatched dimensions must fail");
    Mask bad = all; bad.coverage[0] = std::numeric_limits<float>::quiet_NaN();
    check(!operation.execute(source.view(),bad.view()), "Non-finite coverage must fail");
    bad = all; bad.coverage[0] = 1.01F;
    check(!operation.execute(source.view(),bad.view()), "Out-of-range coverage must fail");
    auto invalid = source; invalid.pixels[0].r = std::numeric_limits<float>::quiet_NaN();
    check(!operation.execute(invalid.view(),all.view()), "An invalid image must fail");
}
