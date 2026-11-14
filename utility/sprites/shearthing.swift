// shearthing.swift - paint a flat slanted thing face-on, then shear it back onto the 1987 outline
//
// Draw Things turns a thing drawn flat and slanted in 1987 (the cabins' window) into a square
// frame turned at an angle. So the thing is unsheared into an upright rectangle and painted
// face-on, which it paints well, and the painting is sheared back onto the outline. The outline
// is a parallelogram in the thing's 1024 x 1024 seed (paintthings.sh, art/seeds/map/things/<name>.png),
// in units of 32 of its pixels (a game pixel for a thing one tile wide, two for one two tiles
// wide): its top edge from x0 to x1 at row y0, its bottom edge from x2 to x3 at row y1, the rows in
// between slid evenly. With no slant (x0 = x2, x1 = x3) it only crops the thing and enlarges it to
// fill the picture, which Draw Things paints far better than a thing small in a corner (the stove).
// The 1987 window slides in a step rather than evenly; STEP=row:shift (or several, comma
// separated) unshears it by that step instead.
//
//   unshear <seed.png> x0 x1 y0 x2 x3 y1 <out.png>      the seed's thing as an upright rectangle
//   shear <painting.png> x0 x1 y0 x2 x3 y1 <out.png>    the painting, cropped to what isn't white,
//                                                       sheared onto the outline, on white
import Foundation; import CoreGraphics; import ImageIO; import UniformTypeIdentifiers
func load(_ p: String) -> ([UInt8], Int, Int) {
    let im = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: p) as CFURL, nil)!, 0, nil)!
    let w = im.width, h = im.height
    var b = [UInt8](repeating: 0, count: w * h * 4)
    let c = CGContext(data: &b, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4, space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    c.draw(im, in: CGRect(x: 0, y: 0, width: w, height: h)); return (b, w, h)
}
func save(_ b: [UInt8], _ w: Int, _ h: Int, _ p: String) {
    var b = b
    let c = CGContext(data: &b, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4, space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: p) as CFURL, UTType.png.identifier as CFString, 1, nil)!
    CGImageDestinationAddImage(d, c.makeImage()!, nil); CGImageDestinationFinalize(d)
}
// bilinear sample, white outside
func sample(_ b: [UInt8], _ w: Int, _ h: Int, _ x: Double, _ y: Double) -> [Double] {
    let x0 = Int(floor(x)), y0 = Int(floor(y)), fx = x - Double(x0), fy = y - Double(y0)
    var r = [0.0, 0.0, 0.0]
    for (dx, dy, wt) in [(0, 0, (1 - fx) * (1 - fy)), (1, 0, fx * (1 - fy)), (0, 1, (1 - fx) * fy), (1, 1, fx * fy)] {
        let xx = x0 + dx, yy = y0 + dy
        for c in 0 ..< 3 { r[c] += wt * ((xx < 0 || yy < 0 || xx >= w || yy >= h) ? 255 : Double(b[(yy * w + xx) * 4 + c])) }
    }
    return r
}
let a = CommandLine.arguments
let g = a[3 ... 8].map { Double($0)! * 32 }   // x0 x1 y0 x2 x3 y1, in seed pixels
let (x0, x1, y0, x2, x3, y1) = (g[0], g[1], g[2], g[3], g[4], g[5])
let (src, sw, sh) = load(a[2])
let N = 1024
var out = [UInt8](repeating: 255, count: N * N * 4)
for i in 0 ..< N * N { out[i * 4 + 3] = 255 }
let steps = (ProcessInfo.processInfo.environment["STEP"] ?? "").split(separator: ",").map { $0.split(separator: ":").map { Double($0)! } }
if a[1] == "unshear" {
    // the rectangle fills the middle of the square, keeping the thing's width : height
    let rw = max(x1 - x0, x3 - x2), rh = y1 - y0, k = 800 / max(rw, rh)
    let W = rw * k, H = rh * k, ox = (Double(N) - W) / 2, oy = (Double(N) - H) / 2
    for y in 0 ..< N { for x in 0 ..< N {
        let u = (Double(x) - ox) / W, v = (Double(y) - oy) / H
        guard u >= 0, u < 1, v >= 0, v < 1 else { continue }
        // the 1987 thing slides in steps, not evenly: each row's own left edge is where the
        // outline's row starts (STEP=row:shift,... in game pixels, the shift from x0)
        let sy = y0 + v * rh
        var l = x0
        for q in steps where sy >= q[0] * 32 { l = x0 + q[1] * 32 }
        let r = l + rw
        // the 1987 pixels stay crisp: nearest, not bilinear
        let sx = Int(l + u * (r - l)), syi = Int(sy)
        for c in 0 ..< 3 { out[(y * N + x) * 4 + c] = src[(syi * sw + min(sw - 1, sx)) * 4 + c] }
    } }
} else {
    // what isn't white in the painting
    var bx0 = sw, by0 = sh, bx1 = 0, by1 = 0
    for y in 0 ..< sh { for x in 0 ..< sw {
        let i = (y * sw + x) * 4
        if Int(src[i]) + Int(src[i + 1]) + Int(src[i + 2]) < 3 * 235 { bx0 = min(bx0, x); bx1 = max(bx1, x); by0 = min(by0, y); by1 = max(by1, y) }
    } }
    let bw = Double(bx1 - bx0 + 1), bh = Double(by1 - by0 + 1)
    for y in 0 ..< N { for x in 0 ..< N {
        let v = (Double(y) + 0.5 - y0) / (y1 - y0)
        guard v >= 0, v < 1 else { continue }
        let l = x0 + (x2 - x0) * v, r = x1 + (x3 - x1) * v
        let u = (Double(x) + 0.5 - l) / (r - l)
        guard u >= 0, u < 1 else { continue }
        let p = sample(src, sw, sh, Double(bx0) + u * bw - 0.5, Double(by0) + v * bh - 0.5)
        for c in 0 ..< 3 { out[(y * N + x) * 4 + c] = UInt8(max(0, min(255, p[c]))) }
    } }
}
save(out, N, N, a[9])
