import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
// swift utility/sprites/defringe.swift in.png out.png (used on the banner, 720-1): a painted tile's white and grey cut-out fringe and faint halo removed (below its
// top 32 rows, which are the 1987 wall top)
let a = CommandLine.arguments
let im = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil)!, 0, nil)!
let W = im.width, H = im.height
var b = [UInt8](repeating: 0, count: W * H * 4)
let c = CGContext(data: &b, width: W, height: H, bitsPerComponent: 8, bytesPerRow: W * 4, space: CGColorSpace(name: CGColorSpace.sRGB)!, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
c.draw(im, in: CGRect(x: 0, y: 0, width: W, height: H))
func al(_ x: Int, _ y: Int) -> UInt8 { x < 0 || y < 0 || x >= W || y >= H ? 0 : b[(y * W + x) * 4 + 3] }
// faint pixels (the halo) go
for i in 0..<W * H where b[i * 4 + 3] < 170 { for k in 0..<4 { b[i * 4 + k] = 0 } }
// then near-white pixels on the edge, twice, so a two-pixel fringe goes too
for _ in 0..<3 {
  var kill: [Int] = []
  for y in 0..<H { for x in 0..<W { let o = (y * W + x) * 4; let A = Double(b[o + 3]); guard A > 0 else { continue }
    let r = Double(b[o]) / A * 255, g = Double(b[o + 1]) / A * 255, bl = Double(b[o + 2]) / A * 255
    let edge = al(x - 1, y) == 0 || al(x + 1, y) == 0 || al(x, y - 1) == 0 || al(x, y + 1) == 0
    let grey = max(r, g, bl) - min(r, g, bl) < 40 && max(r, g, bl) > 100
    let near = (-2...2).contains { dy in (-2...2).contains { dx in al(x + dx, y + dy) == 0 } }
    if y >= 32 && (edge && min(r, g, bl) > 150 || near && grey) { kill.append(o) } } }
  for o in kill { for k in 0..<4 { b[o + k] = 0 } } }
let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(d, c.makeImage()!, nil); CGImageDestinationFinalize(d)
