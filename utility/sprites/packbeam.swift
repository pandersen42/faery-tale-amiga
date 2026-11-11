// packbeam.swift - packs a painting of the witch's beam (DRAWTHINGS-GRAPHICS.md) for the game
//
// The painting is of the seed art/seeds/effects/witch-beam.png (beamseed.swift):
// 1024 square on black, 9.6 px to an original pixel, the witch at (32, 512), the
// beam pointing right. Packed, it is 400 x 120 RGBA at 4 px to an original pixel (the map's
// painted scale): the witch at (0, 60), the beam's narrow end 10 original pixels out (x 40), its
// far end 100 out (x 400). Black is see-through: each pixel's brightest channel is its opacity,
// its colour that brightness undone, so it glows over the ground. Anything painted well off the
// wedge (more than 6.5 to 8.5 degrees off its middle) fades out, and so does its far end, from 88
// original pixels out to 100, so it ends inside the picture.
//
// From the repo root:   swift utility/sprites/packbeam.swift <painting.png> <out.png>
import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
let a = CommandLine.arguments
let src = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil)!, 0, nil)!
let N = 1024
var inp = [UInt8](repeating: 0, count: N*N*4)
CGContext(data: &inp, width: N, height: N, bitsPerComponent: 8, bytesPerRow: N*4, space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    .draw(src, in: CGRect(x: 0, y: 0, width: N, height: N))
let W = 400, H = 120, k = 9.6 / 4
func smooth(_ e0: Double, _ e1: Double, _ x: Double) -> Double { let t = min(1, max(0, (x - e0) / (e1 - e0))); return t * t * (3 - 2 * t) }
var out = [UInt8](repeating: 0, count: W*H*4)
for y in 0..<H { for x in 0..<W {
    // the source pixels this one covers, averaged
    var c = [0.0, 0.0, 0.0]; var n = 0.0
    let sx0 = 32 + Double(x) * k, sy0 = 512 + (Double(y) - 60) * k
    for j in 0..<3 { for i in 0..<3 {
        let sx = Int(sx0 + Double(i) * k / 3), sy = Int(sy0 + Double(j) * k / 3)
        guard sx >= 0, sx < N, sy >= 0, sy < N else { continue }
        let o = (sy * N + sx) * 4; for q in 0..<3 { c[q] += Double(inp[o + q]) }; n += 1 } }
    if n > 0 { for q in 0..<3 { c[q] /= n } }
    let r = (Double(x) + 0.5) / 4, d = abs(Double(y) + 0.5 - 60) / 4
    let ang = atan2(d, max(r, 0.01)) * 180 / .pi
    let keep = (1 - smooth(6.5, 8.5, ang)) * smooth(6, 9, r) * (1 - smooth(88, 100, r))
    let m = max(c[0], c[1], c[2])
    let al = min(1, max(0, (m - 6) / 249)) * keep
    let o = (y * W + x) * 4
    // premultiplied: the colour scaled to the opacity
    for q in 0..<3 { out[o + q] = m > 0 ? UInt8(min(255, c[q] / m * 255 * al)) : 0 }
    out[o + 3] = UInt8(al * 255) } }
let ctx = CGContext(data: &out, width: W, height: H, bitsPerComponent: 8, bytesPerRow: W*4, space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(d, ctx.makeImage()!, nil); CGImageDestinationFinalize(d)
print("wrote \(a[2]) (\(W) x \(H))")
