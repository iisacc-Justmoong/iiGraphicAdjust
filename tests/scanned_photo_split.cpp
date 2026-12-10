#include <iiGraphicAdjust/ScannedPhotoSplit.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace iiGraphicAdjust;
namespace {
void require(bool value,const char* message) { if (!value) throw std::runtime_error(message); }
ScannedPhotoSplitLimits limits() { return {.background_tolerance=0.08,.minimum_rectangularity=0.7,
    .minimum_component_pixels=8,.maximum_pixels=16384,.maximum_photos=8,
    .maximum_boundary_points=16384,.maximum_geometry_comparisons=2000000,.maximum_output_pixels=16384}; }
Image scan() {
    Image image{40,24,std::vector<Rgba>(40*24,{1,1,1,1})};
    for (std::size_t y=3;y<9;++y) for (std::size_t x=2;x<10;++x) image.pixels[y*40+x]={1,0,0,1};
    for (std::size_t y=11;y<18;++y) for (std::size_t x=20;x<31;++x) image.pixels[y*40+x]={0,0,1,1};
    image.pixels[20*40+36]={0,0,0,1}; // sub-threshold dust cannot become a photo
    return image;
}
Image rotated() {
    Image image{64,64,std::vector<Rgba>(64*64,{1,1,1,1})};
    constexpr double angle=0.30;const double c=std::cos(angle),s=std::sin(angle);
    for (std::size_t y=0;y<64;++y) for (std::size_t x=0;x<64;++x) {
        const double dx=double(x)+0.5-32,dy=double(y)+0.5-32;
        const double u=c*dx+s*dy,v=-s*dx+c*dy;
        if (std::abs(u)<12 && std::abs(v)<6) image.pixels[y*64+x]={0.1f,0.3f,0.8f,1};
    }
    return image;
}
}

int main() try {
    const auto input=scan();const auto original=input.pixels;
    auto result=ScannedPhotoSplit{}.execute({input.view(),std::nullopt,false,limits()});
    require(result && result->size()==2,"two separated photographs were not detected");
    require((*result)[0].image.width==8 && (*result)[0].image.height==6 &&
            (*result)[1].image.width==11 && (*result)[1].image.height==7,
            "axis-aligned photographs did not retain their dimensions");
    require((*result)[0].image.pixels.front().r>0.99f && (*result)[0].image.pixels.front().b<0.01f &&
            (*result)[1].image.pixels.front().b>0.99f && input.pixels==original,
            "results lost photo colors or changed the source scan");
    require(std::abs((*result)[0].corners[0].x-2)<1e-8 && std::abs((*result)[0].corners[0].y-3)<1e-8 &&
            std::abs((*result)[0].corners[2].x-10)<1e-8 && std::abs((*result)[0].corners[2].y-9)<1e-8,
            "the reported source quadrilateral does not enclose the original photo");
    const auto again=ScannedPhotoSplit{}.execute({input.view(),std::nullopt,false,limits()});
    require(again && (*again)[0].corners==(*result)[0].corners &&
            (*again)[1].image.pixels==(*result)[1].image.pixels,"photo order or output is not deterministic");
    const auto selected=ScannedPhotoSplit{}.execute({input.view(),PixelRect{18,9,16,11},true,limits()});
    require(selected && selected->size()==1 && (*selected)[0].image.width==11 &&
            (*selected)[0].corners[0].x>=18,"a finite selection did not isolate the second photo");
    require(!ScannedPhotoSplit{}.execute({input.view(),std::nullopt,true,limits()}),
            "single-photo mode silently discarded additional detected photos");
    const auto tilted=rotated();
    const auto aligned=ScannedPhotoSplit{}.execute({tilted.view(),std::nullopt,false,limits()});
    require(aligned && aligned->size()==1 && (*aligned)[0].image.width>=23 && (*aligned)[0].image.width<=26 &&
            (*aligned)[0].image.height>=11 && (*aligned)[0].image.height<=14 &&
            std::abs(std::abs((*aligned)[0].rotation_radians)-0.30)<0.13,
            "a rotated photograph was not cropped and straightened");
    const auto& aligned_image=(*aligned)[0].image;
    const auto center=aligned_image.pixels[(aligned_image.height/2)*aligned_image.width+aligned_image.width/2];
    require(center.b>0.79f && center.r<0.11f,"straightening did not sample the source photograph");
    auto invalid=input;invalid.pixels[0].r=std::numeric_limits<float>::quiet_NaN();
    require(!ScannedPhotoSplit{}.execute({invalid.view(),std::nullopt,false,limits()}),"nonfinite pixels were accepted");
    auto boundary=input;boundary.pixels[0]={0,0,0,1};
    require(!ScannedPhotoSplit{}.execute({boundary.view(),std::nullopt,false,limits()}),"an ambiguous background was accepted");
    Image empty{10,10,std::vector<Rgba>(100,{1,1,1,1})};
    require(!ScannedPhotoSplit{}.execute({empty.view(),std::nullopt,false,limits()}),"an empty scan produced a photograph");
    auto transparent=scan();
    for (auto& pixel:transparent.pixels) if (pixel.r==1 && pixel.g==1 && pixel.b==1)
        pixel={0.8f,0.2f,0.9f,0}; // Invisible RGB must not create a false boundary.
    const auto alpha=ScannedPhotoSplit{}.execute({transparent.view(),std::nullopt,false,limits()});
    require(alpha && alpha->size()==2 && (*alpha)[0].image.pixels.front().a==1,
            "transparent background was not compared in premultiplied alpha");
    auto transparent_tilted=rotated();
    for (auto& pixel:transparent_tilted.pixels) {
        if (pixel.r>0.9f) pixel={1,0,0,0};
        else pixel={0,0,1,.5f};
    }
    const auto alpha_rotated=ScannedPhotoSplit{}.execute({transparent_tilted.view(),std::nullopt,false,limits()});
    require(alpha_rotated && alpha_rotated->size()==1,"a transparent rotated photograph was not detected");
    bool interpolated=false;
    for (auto pixel:(*alpha_rotated)[0].image.pixels) {
        if (pixel.a>0.001f && pixel.a<.499f) {
            interpolated=true;
            require(pixel.r<1e-5f && pixel.b>0.999f,"hidden background RGB contaminated alpha interpolation");
        }
    }
    require(interpolated,"the rotated-alpha test did not exercise fractional interpolation");
    auto clipped=input;
    for (std::size_t y=3;y<9;++y) clipped.pixels[y*40]={1,0,0,1};
    require(!ScannedPhotoSplit{}.execute({clipped.view(),std::nullopt,false,limits()}),
            "a photograph touching the scan boundary was accepted");
    Image nonrect{24,24,std::vector<Rgba>(24*24,{1,1,1,1})};
    for (std::size_t y=3;y<20;++y) for (std::size_t x=3;x<20;++x)
        if (x<6 || y>=17) nonrect.pixels[y*24+x]={0,0,0,1};
    require(!ScannedPhotoSplit{}.execute({nonrect.view(),std::nullopt,false,limits()}),
            "a nonrectangular connected region was accepted as a photograph");
    auto short_limit=limits();short_limit.maximum_pixels=10;
    require(!ScannedPhotoSplit{}.execute({input.view(),std::nullopt,false,short_limit}),"pixel budget was ignored");
    short_limit=limits();short_limit.maximum_photos=1;
    require(!ScannedPhotoSplit{}.execute({input.view(),std::nullopt,false,short_limit}),"photo count budget was ignored");
    short_limit=limits();short_limit.maximum_boundary_points=2;
    require(!ScannedPhotoSplit{}.execute({input.view(),std::nullopt,false,short_limit}),"boundary budget was ignored");
    short_limit=limits();short_limit.maximum_geometry_comparisons=1;
    require(!ScannedPhotoSplit{}.execute({input.view(),std::nullopt,false,short_limit}),"geometry work budget was ignored");
    short_limit=limits();short_limit.maximum_output_pixels=10;
    require(!ScannedPhotoSplit{}.execute({input.view(),std::nullopt,false,short_limit}),"output budget was ignored");
    std::cout<<"SCANNED_PHOTO_SPLIT_OK\n";return 0;
} catch(const std::exception& error) {std::cerr<<error.what()<<'\n';return 1;}
