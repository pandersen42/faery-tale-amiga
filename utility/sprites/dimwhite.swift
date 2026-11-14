// dimwhite.swift - a painted thing's near-white highlights toned down to pale grey
//
// thingpack (maptiles.swift) cuts a painting's white background away, and with it any near-white
// in the thing itself (the cabins' straw beds, things.txt strawbed). This tones such highlights
// down to pale grey first. The background, the white and pale grey reached from the picture's
// edges (a soft shadow the painting left round the thing too), becomes plain white.
//
//   swiftc -O utility/sprites/dimwhite.swift -o /tmp/dimwhite
//   /tmp/dimwhite <painting.png> <out.png>
import Foundation; import CoreGraphics; import ImageIO; import UniformTypeIdentifiers
let a = CommandLine.arguments
let im = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil)!, 0, nil)!
let w = im.width, h = im.height
var b = [UInt8](repeating: 0, count: w * h * 4)
let c = CGContext(data: &b, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4, space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
c.draw(im, in: CGRect(x: 0, y: 0, width: w, height: h))
func pale(_ i: Int) -> Bool {
    let lo = min(b[i * 4], b[i * 4 + 1], b[i * 4 + 2]), hi = max(b[i * 4], b[i * 4 + 1], b[i * 4 + 2])
    return lo > 165 && hi - lo < 30
}
var bg = [Bool](repeating: false, count: w * h), q: [Int] = []
for x in 0 ..< w { for y in [0, h - 1] where pale(y * w + x) { bg[y * w + x] = true; q.append(y * w + x) } }
for y in 0 ..< h { for x in [0, w - 1] where pale(y * w + x) && !bg[y * w + x] { bg[y * w + x] = true; q.append(y * w + x) } }
var hd = 0
while hd < q.count { let i = q[hd]; hd += 1; let x = i % w, y = i / w
    for (dx, dy) in [(1,0),(-1,0),(0,1),(0,-1)] { let xx = x + dx, yy = y + dy
        guard xx >= 0, xx < w, yy >= 0, yy < h else { continue }; let n = yy * w + xx
        if !bg[n] && pale(n) { bg[n] = true; q.append(n) } } }
for i in 0 ..< w * h where bg[i] { for k in 0 ..< 3 { b[i * 4 + k] = 255 } }
for i in 0 ..< w * h where !bg[i] { for k in 0 ..< 3 { let v = Double(b[i * 4 + k]); b[i * 4 + k] = UInt8(v < 150 ? v : 150 + (v - 150) * 0.5) } }
let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(d, c.makeImage()!, nil); CGImageDestinationFinalize(d)
