// opendoor.swift - the timber halls' open door, painted from the painted log wall and closed door
//
// When a timber hall's door opens, the game puts 360:61, 62 where the door's 360:56, 57 were
// (open_list in fmain.c), and without paintings of those the opened door showed the 1987 pixels.
// This makes each from the 1987 open tile (maptiles.swift tileseed): its eave and logs from the
// painted plain wall (360:44), its black doorway a warm near-black, and the door swung open
// inside (the checkered pixels) the painted closed door darkened, blended over a game pixel.
// opendoorpaint.swift does the other doors, which have no plain wall to paint from.
//
//   swiftc -O utility/sprites/opendoor.swift -o /tmp/opendoor
//   /tmp/opendoor <open seed> assets/hires/map/tiles/360-44.png <closed door painting> <out.png>
import Foundation
import CoreGraphics
import ImageIO
import UniformTypeIdentifiers
func load(_ p: String) -> ([UInt8], Int, Int) {
    let src = CGImageSourceCreateWithURL(URL(fileURLWithPath: p) as CFURL, nil)!
    let im = CGImageSourceCreateImageAtIndex(src, 0, nil)!
    let w = im.width, h = im.height
    var buf = [UInt8](repeating: 0, count: w * h * 4)
    let ctx = CGContext(data: &buf, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
                        space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    ctx.draw(im, in: CGRect(x: 0, y: 0, width: w, height: h))
    return (buf, w, h)
}
func save(_ b: [UInt8], _ w: Int, _ h: Int, _ p: String) {
    var b = b
    let ctx = CGContext(data: &b, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
                        space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: p) as CFURL, UTType.png.identifier as CFString, 1, nil)!
    CGImageDestinationAddImage(d, ctx.makeImage()!, nil); CGImageDestinationFinalize(d)
}
let a = CommandLine.arguments
let (seed, sw, _) = load(a[1]); let (wall, W, H) = load(a[2]); let (door, _, _) = load(a[3])
// the 1987 tile, 16 x 32: 0 = wall/eave, 1 = black opening, 2 = the open leaf (checker of black and brown)
var cls = [Int](repeating: 0, count: 16 * 32)
func lum(_ gx: Int, _ gy: Int) -> Int {
    let i = ((gy * 16 + 8) * sw + 128 + gx * 16 + 8) * 4
    return Int(seed[i]) + Int(seed[i + 1]) + Int(seed[i + 2])
}
for gy in 0 ..< 32 { for gx in 0 ..< 16 { cls[gy * 16 + gx] = gy >= 12 && lum(gx, gy) < 60 ? 1 : 0 } }
// a lit pixel with black on both sides across or above and below is part of the checkered leaf
var leaf = cls
for gy in 0 ..< 32 { for gx in 0 ..< 16 where cls[gy * 16 + gx] == 0 {
    let l = gx > 0 && cls[gy * 16 + gx - 1] == 1, r = gx < 15 && cls[gy * 16 + gx + 1] == 1
    let u = gy > 0 && cls[(gy - 1) * 16 + gx] == 1, d = gy < 31 && cls[(gy + 1) * 16 + gx] == 1
    if (l && r) || (u && d) { leaf[gy * 16 + gx] = 2 }
} }
for gy in 0 ..< 32 { for gx in 0 ..< 16 where leaf[gy * 16 + gx] == 1 {
    // black inside the leaf's checker is the leaf too
    var n = 0
    for (dx, dy) in [(1,0),(-1,0),(0,1),(0,-1)] {
        let x = gx + dx, y = gy + dy
        if x >= 0, x < 16, y >= 0, y < 32, leaf[y * 16 + x] == 2 { n += 1 }
    }
    if n >= 2 { leaf[gy * 16 + gx] = 3 }
} }
// soft class map at 4 per game pixel: weight of opening (black) and leaf
var out = [UInt8](repeating: 0, count: W * H * 4)
func w8(_ x: Int, _ y: Int, _ want: (Int) -> Bool) -> Double {
    // box blur 3x3 game px of the class, sampled at sub-pixel position
    var s = 0.0, n = 0.0
    for dy in -2 ... 2 { for dx in -2 ... 2 {
        let gx = (x + dx) / 4, gy = (y + dy) / 4
        guard gx >= 0, gx < 16, gy >= 0, gy < 32 else { continue }
        s += want(leaf[gy * 16 + gx]) ? 1 : 0; n += 1
    } }
    return s / n
}
for y in 0 ..< H { for x in 0 ..< W {
    let i = (y * W + x) * 4
    let leafW = w8(x, y) { $0 >= 2 }, holeW = w8(x, y) { $0 == 1 }
    let wallW = max(0, 1 - leafW - holeW)
    // the opening: near black, a little warm, lighter toward the floor
    let t = Double(y) / Double(H)
    let hole = [10 + 18 * t, 6 + 10 * t, 4 + 6 * t]
    for c in 0 ..< 3 {
        let leafC = Double(door[i + c]) * 0.42
        let v = Double(wall[i + c]) * wallW + leafC * leafW + hole[c] * holeW
        out[i + c] = UInt8(max(0, min(255, v)))
    }
    out[i + 3] = 255
} }
save(out, W, H, a[4])
