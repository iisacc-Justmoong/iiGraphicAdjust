#include <iiGraphicAdjust>
#include <cmath>
#include <limits>
#include <stdexcept>

using namespace iiGraphicAdjust;
using namespace iiGraphicAdjust::objects;
namespace {
void check(bool value,const char* message) {if (!value) throw std::runtime_error(message);}
bool near(double a,double b) {return std::abs(a-b)<.00001;}
double linear(double v) {return v<=.04045 ? v/12.92 : std::pow((v+.055)/1.055,2.4);}
double encoded(double v) {return v<=.0031308 ? 12.92*v : 1.055*std::pow(v,1/2.4)-.055;}
}
int main() {
    const Image source{3,1,{{.2F,.2F,.2F,1},{.4F,.4F,.4F,.5F},{.9F,.3F,.7F,0}}};
    const Image reference{2,1,{{.5F,.5F,.5F,1},{.9F,.9F,.9F,1}}};
    const auto sourceBefore=source.pixels,referenceBefore=reference.pixels;
    const Mask sourceSelection{3,1,{1,0,1}},referenceSelection{2,1,{1,0}};
    const MatchColorSelectionPass operation;
    const auto result=operation.execute(source.view(),reference.view(),sourceSelection.view(),referenceSelection.view());
    check(result && near(result->pixels[0].r,.5) &&
          near(result->pixels[1].r,encoded(linear(.5)+linear(.4)-linear(.2))),
          "Independent selections must calculate statistics without restricting output pixels");
    check(result->pixels[1].a==.5F && result->pixels[2]==sourceBefore[2] &&
          source.pixels==sourceBefore && reference.pixels==referenceBefore,
          "Input ownership, alpha and hidden RGB must be preserved");

    const Mask sourceAll{3,1,{1,1,1}},referenceAll{2,1,{1,1}};
    const auto all=operation.execute(source.view(),reference.view(),sourceAll.view(),referenceAll.view());
    const auto legacy=matchColor(source.view(),reference.view());
    const auto absent=operation.execute(source.view(),reference.view());
    check(all && legacy && absent && all->pixels==legacy->pixels && absent->pixels==legacy->pixels,
          "Full and absent selections must preserve the original operation");

    const Image single{1,1,{{.2F,.2F,.2F,.7F}}};
    const Image blackWhite{2,1,{{0,0,0,1},{1,1,1,1}}};
    const Mask half{2,1,{1,.5F}};
    const auto weighted=operation.execute(single.view(),blackWhite.view(),std::nullopt,half.view());
    check(weighted && near(weighted->pixels[0].r,.6125010249),
          "Reference selection must weight linear statistics together with alpha");

    const Mask none{2,1,{0,0}};
    check(!operation.execute(single.view(),blackWhite.view(),std::nullopt,none.view()),
          "A reference selection without visible samples must fail");
    const Mask wrong{1,1,{1}};
    check(!operation.execute(source.view(),reference.view(),wrong.view(),std::nullopt),
          "A selection with mismatched dimensions must fail");
    auto invalid=sourceAll;invalid.coverage[0]=std::numeric_limits<float>::quiet_NaN();
    check(!operation.execute(source.view(),reference.view(),invalid.view(),std::nullopt),
          "Non-finite selection coverage must fail");
    invalid=sourceAll;invalid.coverage[0]=1.01F;
    check(!operation.execute(source.view(),reference.view(),invalid.view(),std::nullopt),
          "Out-of-range selection coverage must fail");
    auto faded=operation;faded.options.fade=1;
    const auto exact=faded.execute(source.view(),reference.view(),sourceSelection.view(),referenceSelection.view());
    check(exact && exact->pixels==sourceBefore &&
          !faded.execute(single.view(),blackWhite.view(),std::nullopt,none.view()),
          "Full fade must preserve the input and still validate its statistics");
}
