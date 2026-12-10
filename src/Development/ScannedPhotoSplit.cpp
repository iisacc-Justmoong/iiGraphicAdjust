#include <iiGraphicAdjust/ScannedPhotoSplit.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <new>
#include <numbers>
#include <stdexcept>
#include <utility>

namespace iiGraphicAdjust {
namespace {

// All helpers below operate only on caller-provided values or call-local data.
// Errors carry static messages; no result refers to temporary storage.
struct WorkLimit final {};
struct InvalidGeometry final {};
struct Point final { double x, y; };
struct Rectangle final {
    double c, s, min_u, min_v, max_u, max_v;
};

using Channels = std::array<double, 4>;

Channels premultiplied(Rgba p) {
    return {double(p.r) * p.a, double(p.g) * p.a, double(p.b) * p.a, p.a};
}

double distance(const Channels& a, const Channels& b) {
    double result = 0;
    for (std::size_t i = 0; i != a.size(); ++i) result = std::max(result, std::abs(a[i] - b[i]));
    return result;
}

// Meter comparisons rather than trusting the complexity of an implementation
// of std::sort or the size of a pathological convex hull.
void charge(std::size_t& used, std::size_t limit) {
    if (used == limit) throw WorkLimit{};
    ++used;
}

double cross(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Pixel-boundary points are local to the selection, keeping arithmetic precise
// even when the selection has a large source-coordinate offset.
std::vector<Point> convex_hull(std::vector<Point> points, std::size_t& work, std::size_t limit) {
    std::sort(points.begin(), points.end(), [&](Point a, Point b) {
        charge(work, limit);
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    auto end = std::unique(points.begin(), points.end(), [&](Point a, Point b) {
        charge(work, limit);
        return a.x == b.x && a.y == b.y;
    });
    points.erase(end, points.end());
    if (points.size() < 3) throw InvalidGeometry{};
    std::vector<Point> hull;
    hull.reserve(points.size() * 2);
    for (auto p : points) {
        while (hull.size() >= 2) {
            charge(work, limit);
            if (cross(hull[hull.size()-2], hull.back(), p) > 0) break;
            hull.pop_back();
        }
        hull.push_back(p);
    }
    const auto lower = hull.size();
    for (auto i = points.size()-1; i-- > 0;) {
        const auto p = points[i];
        while (hull.size() > lower) {
            charge(work, limit);
            if (cross(hull[hull.size()-2], hull.back(), p) > 0) break;
            hull.pop_back();
        }
        hull.push_back(p);
    }
    hull.pop_back();
    if (hull.size() < 3) throw InvalidGeometry{};
    return hull;
}

// Every minimum-area rectangle of a convex polygon has an edge parallel to a
// hull edge. Normalizing to +/-45 degrees chooses the least rotation and keeps
// output orientation deterministic; ties favor the smaller signed angle.
Rectangle minimum_rectangle(const std::vector<Point>& hull, std::size_t& work, std::size_t limit) {
    Rectangle best{};
    double best_area = std::numeric_limits<double>::infinity();
    double best_angle = 0;
    for (std::size_t i = 0; i < hull.size(); ++i) {
        charge(work, limit);
        const auto a = hull[i], b = hull[(i+1) % hull.size()];
        const double angle = std::remainder(std::atan2(b.y-a.y, b.x-a.x), std::numbers::pi / 2);
        const double c = std::cos(angle), s = std::sin(angle);
        Rectangle candidate{c, s, INFINITY, INFINITY, -INFINITY, -INFINITY};
        for (auto p : hull) {
            charge(work, limit);
            const double u = p.x*c + p.y*s, v = -p.x*s + p.y*c;
            candidate.min_u = std::min(candidate.min_u, u); candidate.max_u = std::max(candidate.max_u, u);
            candidate.min_v = std::min(candidate.min_v, v); candidate.max_v = std::max(candidate.max_v, v);
        }
        const double area = (candidate.max_u-candidate.min_u) * (candidate.max_v-candidate.min_v);
        const double epsilon = 64 * std::numeric_limits<double>::epsilon() * std::max(1., area);
        if (area < best_area - epsilon ||
            (std::abs(area-best_area) <= epsilon &&
             (std::abs(angle) < std::abs(best_angle)-epsilon ||
              (std::abs(std::abs(angle)-std::abs(best_angle)) <= epsilon && angle < best_angle)))) {
            best = candidate; best_area = area; best_angle = angle;
        }
    }
    if (!std::isfinite(best_area) || best_area <= 0) throw InvalidGeometry{};
    return best;
}

// Bilinear interpolation is performed in premultiplied channels and converted
// back to straight alpha. Samples are clamped to the caller's selected region.
Rgba sample(ImageView source, PixelRect region, double x, double y) {
    x = std::clamp(x - .5, 0., double(region.width-1));
    y = std::clamp(y - .5, 0., double(region.height-1));
    const auto x0 = std::size_t(std::floor(x)), y0 = std::size_t(std::floor(y));
    const auto x1 = std::min(x0+1, region.width-1), y1 = std::min(y0+1, region.height-1);
    const double fx=x-double(x0), fy=y-double(y0);
    const std::array<double,4> weights{(1-fx)*(1-fy), fx*(1-fy), (1-fx)*fy, fx*fy};
    const std::array<std::size_t,4> xs{x0,x1,x0,x1}, ys{y0,y0,y1,y1};
    Channels sum{};
    for (std::size_t i=0; i<4; ++i) {
        const auto p = premultiplied(source.pixels[(region.y+ys[i])*source.width+region.x+xs[i]]);
        for (std::size_t k=0; k<4; ++k) sum[k] += p[k]*weights[i];
    }
    if (sum[3] <= 0) return {0,0,0,0};
    return {float(std::clamp(sum[0]/sum[3],0.,1.)), float(std::clamp(sum[1]/sum[3],0.,1.)),
            float(std::clamp(sum[2]/sum[3],0.,1.)), float(std::clamp(sum[3],0.,1.))};
}

Point unproject(const Rectangle& r, double u, double v) {
    return {u*r.c-v*r.s, u*r.s+v*r.c};
}

std::size_t output_size(double extent) {
    const double epsilon = 64*std::numeric_limits<double>::epsilon()*std::max(1.,extent);
    const double rounded = std::ceil(extent-epsilon);
    if (!std::isfinite(rounded) || rounded < 1 ||
        rounded > double(std::numeric_limits<std::size_t>::max()/2)) throw InvalidGeometry{};
    return std::size_t(rounded);
}

} // namespace

Result<std::vector<ScannedPhoto>> ScannedPhotoSplit::execute(const ScannedPhotoSplitRequest& request) const {
    const auto& source=request.source;
    const auto& limits=request.limits;
    const auto invalid = [](const char* message) -> Result<std::vector<ScannedPhoto>> {
        return std::unexpected(Error{ErrorCode::InvalidParameter, message});
    };
    if (!source.width || !source.height || source.width > std::numeric_limits<std::size_t>::max()/source.height)
        return invalid("Invalid source dimensions");
    const auto source_pixels = source.width*source.height;
    if (!limits.maximum_pixels || source_pixels > limits.maximum_pixels || source.pixels.size()!=source_pixels)
        return invalid("Source exceeds pixel budget or has an invalid buffer");
    if (!std::isfinite(limits.background_tolerance) || limits.background_tolerance<0 || limits.background_tolerance>1 ||
        !std::isfinite(limits.minimum_rectangularity) || limits.minimum_rectangularity<=0 || limits.minimum_rectangularity>1 ||
        !limits.minimum_component_pixels || !limits.maximum_photos || !limits.maximum_boundary_points ||
        !limits.maximum_geometry_comparisons || !limits.maximum_output_pixels)
        return invalid("Invalid detection policy or work limits");
    const PixelRect region = request.selection.value_or(PixelRect{0,0,source.width,source.height});
    // Bounding side length preserves exact integer products in hull cross
    // products, and source coordinates remain exactly representable as doubles.
    constexpr std::size_t max_side = std::size_t{1}<<26;
    constexpr double max_coordinate = 4503599627370496.;
    if (region.width<3 || region.height<3 || region.x>=source.width || region.y>=source.height ||
        region.width>source.width-region.x || region.height>source.height-region.y ||
        region.width>max_side || region.height>max_side ||
        double(region.x)+double(region.width)>max_coordinate || double(region.y)+double(region.height)>max_coordinate)
        return invalid("Selection is outside the image or has unsupported dimensions");
    for (auto p:source.pixels) {
        for (float v : {p.r,p.g,p.b,p.a})
            if (!std::isfinite(v) || v<0 || v>1) return invalid("Image contains an invalid normalized pixel");
    }

    try {
        const auto at = [&](std::size_t x, std::size_t y) {
            return premultiplied(source.pixels[(region.y+y)*source.width+region.x+x]);
        };
        Channels background{};
        std::size_t samples=0;
        const auto border = [&](auto callback) {
            for (std::size_t x=0; x<region.width; ++x) { callback(x,0); callback(x,region.height-1); }
            for (std::size_t y=1; y+1<region.height; ++y) { callback(0,y); callback(region.width-1,y); }
        };
        border([&](std::size_t x, std::size_t y) {
            const auto p=at(x,y); for (std::size_t k=0;k<4;++k) background[k]+=p[k]; ++samples;
        });
        for (auto& value:background) value/=double(samples);
        bool ambiguous=false;
        border([&](std::size_t x, std::size_t y) { ambiguous |= distance(at(x,y),background)>limits.background_tolerance; });
        if (ambiguous) return invalid("The selected border does not have a uniform background");

        const auto area=region.width*region.height;
        // 0 is background, 1 is unvisited foreground, 2 is visited foreground.
        std::vector<unsigned char> state(area);
        for (std::size_t y=0;y<region.height;++y)
            for (std::size_t x=0;x<region.width;++x)
                state[y*region.width+x] = distance(at(x,y),background)>limits.background_tolerance ? 1 : 0;
        std::vector<ScannedPhoto> result;
        std::size_t boundary_used=0, work=0, output_pixels=0;
        for (std::size_t start=0;start<area;++start) {
            if (state[start]!=1) continue;
            std::vector<std::size_t> queue{start};
            std::vector<Point> boundary;
            state[start]=2;
            for (std::size_t head=0; head<queue.size(); ++head) {
                const auto index=queue[head], x=index%region.width, y=index/region.width;
                bool edge=false;
                for (int dy=-1;dy<=1;++dy) for (int dx=-1;dx<=1;++dx) {
                    if (!dx && !dy) continue;
                    if ((dx<0 && x==0) || (dy<0 && y==0) ||
                        (dx>0 && x+1==region.width) || (dy>0 && y+1==region.height)) { edge=true; continue; }
                    const auto nx=std::size_t(std::ptrdiff_t(x)+dx), ny=std::size_t(std::ptrdiff_t(y)+dy);
                    auto& neighbor=state[ny*region.width+nx];
                    if (neighbor==0) edge=true;
                    else if (neighbor==1) { neighbor=2; queue.push_back(ny*region.width+nx); }
                }
                if (edge) {
                    if (boundary_used>limits.maximum_boundary_points || limits.maximum_boundary_points-boundary_used<4)
                        throw WorkLimit{};
                    boundary_used+=4;
                    boundary.insert(boundary.end(), {{double(x),double(y)}, {double(x+1),double(y)},
                                                     {double(x+1),double(y+1)}, {double(x),double(y+1)}});
                }
            }
            if (queue.size()<limits.minimum_component_pixels) continue;
            if (result.size()>=limits.maximum_photos) throw WorkLimit{};
            const auto hull=convex_hull(std::move(boundary),work,limits.maximum_geometry_comparisons);
            const auto box=minimum_rectangle(hull,work,limits.maximum_geometry_comparisons);
            const double width=box.max_u-box.min_u, height=box.max_v-box.min_v;
            if (double(queue.size())/(width*height)<limits.minimum_rectangularity)
                return invalid("A detected region is not sufficiently rectangular");
            const auto out_width=output_size(width), out_height=output_size(height);
            if (out_width>limits.maximum_output_pixels/out_height ||
                out_width*out_height>limits.maximum_output_pixels-output_pixels) throw WorkLimit{};
            output_pixels+=out_width*out_height;
            ScannedPhoto photo;
            photo.image={out_width,out_height,std::vector<Rgba>(out_width*out_height)};
            const std::array<Point,4> points{unproject(box,box.min_u,box.min_v),unproject(box,box.max_u,box.min_v),
                                              unproject(box,box.max_u,box.max_v),unproject(box,box.min_u,box.max_v)};
            for (std::size_t i=0;i<points.size();++i)
                photo.corners[i]={points[i].x+double(region.x),points[i].y+double(region.y)};
            photo.rotation_radians=std::atan2(box.s,box.c);
            for (std::size_t y=0;y<out_height;++y) for (std::size_t x=0;x<out_width;++x) {
                const auto p=unproject(box,box.min_u+(double(x)+.5)*width/double(out_width),
                                       box.min_v+(double(y)+.5)*height/double(out_height));
                photo.image.pixels[y*out_width+x]=sample(source,region,p.x,p.y);
            }
            result.push_back(std::move(photo));
        }
        if (result.empty() || (request.single_photo && result.size()!=1))
            return invalid("The scan does not contain the required number of separated photographs");
        return result;
    } catch (const WorkLimit&) {
        return invalid("Scanned photo processing exceeded a work limit");
    } catch (const InvalidGeometry&) {
        return invalid("Scanned photo boundary is ambiguous or unsupported");
    } catch (const std::bad_alloc&) {
        return std::unexpected(Error{ErrorCode::AllocationFailure,"Scanned photo allocation failed"});
    } catch (const std::length_error&) {
        return std::unexpected(Error{ErrorCode::AllocationFailure,"Scanned photo allocation is too large"});
    }
}
} // namespace iiGraphicAdjust
