// beamseed.swift - the seed for painting the witch's beam (DRAWTHINGS-GRAPHICS.md; packed by packbeam.swift)
// From the repo root:   swift utility/sprites/beamseed.swift art/seeds/effects/witch-beam.png
// the witch at (32, 512), the wedge from 10 to 100 original pixels out, 11 degrees wide, pointing right
import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
let N = 1024, s = 9.6, ox = 32.0, oy = 512.0, half = 5.5 * Double.pi / 180
var px = [UInt8](repeating: 0, count: N*N*4)
for y in 0..<N { for x in 0..<N {
  let r = (Double(x) - ox) / s, d = abs(Double(y) - oy) / s
  var a = 0.0
  if r > 0 { let hw = r * tan(half), t = d / max(hw, 0.6)
    let across = t < 1 ? 1 - t*t : max(0, 1 - (t - 1) * 3) * 0.0
    let along = min(1, max(0, (r - 10) / 6)) * min(1, max(0, (100 - r) / 25))
    a = across * along }
  let o = (y*N+x)*4
  px[o] = UInt8(min(255, 40 + 180 * a) * a); px[o+1] = UInt8(255 * a); px[o+2] = UInt8(min(255, 30 + 150 * a) * a); px[o+3] = 255 } }
let c = CGContext(data: &px, width: N, height: N, bitsPerComponent: 8, bytesPerRow: N*4, space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: CommandLine.arguments[1]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(d, c.makeImage()!, nil); CGImageDestinationFinalize(d)
