// opendoorpaint.swift - an open door's painted tile made from the painted closed door
//
// The game opens a door by putting other tiles in its place (open_list in fmain.c); without
// paintings of those, an opened door shows the 1987 pixels among the painted map. This keeps the
// closed door's painting and changes only where the 1987 open tile differs from the closed one:
// black there becomes a dark doorway, anything else the painting brightened or darkened to the
// open tile's pixels, blended over a game pixel so the edges don't step. Used for the crystal
// palace's door (480:18, 19 -> 20, 21) and the desert town's (480:0, 1 -> 41, 42); the timber
// halls' (360:56, 57 -> 61, 62) were made with opendoor.swift instead, which has a plain wall to
// paint the newly seen logs from. The seeds are maptiles.swift tileseed's.
//
//   swiftc -O utility/sprites/opendoorpaint.swift -o /tmp/opendoorpaint
//   /tmp/opendoorpaint <closed seed> <open seed> <closed painting> <out.png>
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
let a = CommandLine.arguments
let (cs, sw, _) = load(a[1]), (os, _, _) = load(a[2]), (pc, W, H) = load(a[3])
func px(_ s: [UInt8], _ gx: Int, _ gy: Int) -> (Double, Double, Double) {
    let i = ((gy * 16 + 8) * sw + 128 + gx * 16 + 8) * 4
    return (Double(s[i]), Double(s[i + 1]), Double(s[i + 2]))
}
func lum(_ c: (Double, Double, Double)) -> Double { c.0 + c.1 + c.2 }
// per game pixel: 0 unchanged, 1 doorway (black), 2 changed but lit
var cls = [Int](repeating: 0, count: 512), ratio = [Double](repeating: 1, count: 512)
for gy in 0 ..< 32 { for gx in 0 ..< 16 {
    let c = px(cs, gx, gy), o = px(os, gx, gy), k = gy * 16 + gx
    if abs(c.0 - o.0) + abs(c.1 - o.1) + abs(c.2 - o.2) < 24 { continue }
    if lum(o) < 60 { cls[k] = 1 } else { cls[k] = 2; ratio[k] = min(1.6, max(0.25, (lum(o) + 30) / (lum(c) + 30))) }
} }
var out = pc
for y in 0 ..< H { for x in 0 ..< W {
    var hole = 0.0, lit = 0.0, r = 0.0, n = 0.0
    for dy in -3 ... 3 { for dx in -3 ... 3 {
        let gx = (x + dx) / 4, gy = (y + dy) / 4
        guard x + dx >= 0, y + dy >= 0, gx < 16, gy < 32 else { continue }
        let k = gy * 16 + gx; n += 1
        if cls[k] == 1 { hole += 1 } else if cls[k] == 2 { lit += 1; r += ratio[k] }
    } }
    hole = min(1, 1.5 * hole / n); let rr = lit > 0 ? r / lit : 1; lit = min(1 - hole, lit / n)
    let i = (y * W + x) * 4, t = Double(y) / Double(H)
    let dark = [8 + 10 * t, 6 + 8 * t, 10 + 10 * t]
    let alpha = Double(pc[i + 3]) / 255
    for c in 0 ..< 3 {
        let p = Double(pc[i + c])
        let v = p * (1 - hole - lit) + dark[c] * alpha * hole + min(255 * alpha, p * rr) * lit
        out[i + c] = UInt8(max(0, min(255, v)))
    }
} }
save(out, W, H, a[4])
