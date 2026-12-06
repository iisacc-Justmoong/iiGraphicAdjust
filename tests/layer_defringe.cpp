#include <iiGraphicAdjust>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string_view>

using namespace iiGraphicAdjust;
using namespace iiGraphicAdjust::objects;
namespace {
void check(bool value,const char* message) { if (!value) throw std::runtime_error(message); }
Image fixture() {
    Image image{17,9,std::vector<Rgba>(17*9,{.2F,.3F,.4F,0})};
    for (std::size_t y=1;y<8;++y) for (std::size_t x=1;x<8;++x)
        image.pixels[y*17+x]={1,0,0,(x==1 ? .5F : 1.F)};
    for (std::size_t y=3;y<6;++y) for (std::size_t x=3;x<6;++x)
        image.pixels[y*17+x]={0,1,0,1};
    // An isolated one-pixel subject has no safe interior donor.
    image.pixels[4*17+12]={0,0,1,.5F};
    return image;
}
}
int main() {
    const auto image=fixture(); const auto before=image.pixels;
    const DefringePass two{.width=2,.maximum_pixels=17*9};
    const auto result=two.execute(image.view());
    check(bool(result),"valid bounded image must be processed");
    check(result->pixels[4*17+1]==Rgba{0,1,0,.5F} && result->pixels[4*17+2]==Rgba{0,1,0,1},
          "width two must replace edge colors with an interior color and preserve alpha");
    check(result->pixels[0]==before[0] && result->pixels[4*17+12]==before[4*17+12] &&
          result->pixels[4*17+4]==before[4*17+4],"hidden color, thin regions and interior must remain intact");
    const auto one=DefringePass{.width=1,.maximum_pixels=17*9}.execute(image.view());
    check(one && one->pixels[4*17+1].r==1 && one->pixels[4*17+2]==before[4*17+2],
          "width must control the replaced band and donor distance");
    const auto repeated=two.execute(image.view());
    check(repeated && repeated->pixels==result->pixels && image.pixels==before,
          "results must be deterministic without changing the borrowed input");
    const auto zero=DefringePass{.width=0,.maximum_pixels=17*9}.execute(image.view());
    check(zero && zero->pixels==before,"zero width must return an independent exact copy");
    check(!DefringePass{.width=256,.maximum_pixels=17*9}.execute(image.view()) &&
          !DefringePass{.width=1,.maximum_pixels=17*9-1}.execute(image.view()),
          "invalid width and budget must fail");
    auto invalid=image;invalid.pixels[0].r=std::numeric_limits<float>::quiet_NaN();
    check(!two.execute(invalid.view()),"invalid image values must fail");
}
