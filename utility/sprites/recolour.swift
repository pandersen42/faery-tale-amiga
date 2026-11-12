// recolour.swift in.png out.png rrggbb: recolour a painting's non-white pixels to that colour's hue,
// keeping their brightness; near-white pixels (the background) are left as they are
// From the repo root:   swift utility/sprites/recolour.swift art/painted/map/things/raw/houseside-gpt-warm.png art/painted/map/things/raw/houseside-gpt.png bbbbcc
import Foundation
import ImageIO
import UniformTypeIdentifiers
let a = CommandLine.arguments
let src = CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil)!
let img = CGImageSourceCreateImageAtIndex(src, 0, nil)!
let w = img.width, h = img.height
var px = [UInt8](repeating: 0, count: w * h * 4)
let ctx = CGContext(data: &px, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
                    space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
ctx.draw(img, in: CGRect(x: 0, y: 0, width: w, height: h))
let hex = Int(a[3], radix: 16)!
let t = [Double((hex >> 16) & 255), Double((hex >> 8) & 255), Double(hex & 255)]
let tl = 0.299 * t[0] + 0.587 * t[1] + 0.114 * t[2]
for i in stride(from: 0, to: px.count, by: 4) {
    let r = Double(px[i]), g = Double(px[i + 1]), b = Double(px[i + 2])
    let lo = min(r, g, b)
    let k = max(0, min(1, (246 - lo) / 40))
    if k == 0 { continue }
    let l = 0.299 * r + 0.587 * g + 0.114 * b
    for c in 0 ..< 3 {
        let v = min(255, l * t[c] / tl)
        let o = Double(px[i + c])
        px[i + c] = UInt8(max(0, min(255, (k * v + (1 - k) * o).rounded())))
    }
}
let out = ctx.makeImage()!
let dst = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(dst, out, nil)
CGImageDestinationFinalize(dst)
