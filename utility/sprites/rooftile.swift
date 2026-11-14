import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
// the houses' top-left roof corners (280-2, 280-10, 280-19), over the setts rule:
// swift utility/sprites/rooftile.swift <1987 preview, 8x> <x0> <y0> <col0> <row0> <row1> <slabs.png> <out.png>
// a 64 x 128 painted tile: game pixels col0...15, rows row0...row1 of the 1987 tile at (x0, y0) of
// the preview drawn as the roof is drawn (its 888899 from the slabs' texture, its other colours as
// they are); the rest see-through, so the ground's rules paint it
let a = CommandLine.arguments
func load(_ p: String) -> ([UInt8], Int, Int) {
  let i = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: p) as CFURL, nil)!, 0, nil)!
  var b = [UInt8](repeating: 0, count: i.width*i.height*4)
  let c = CGContext(data: &b, width: i.width, height: i.height, bitsPerComponent: 8, bytesPerRow: i.width*4, space: CGColorSpace(name: CGColorSpace.sRGB)!, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
  c.draw(i, in: CGRect(x: 0, y: 0, width: i.width, height: i.height)); return (b, i.width, i.height) }
let (p, pw, _) = load(a[1]); let x0 = Int(a[2])!, y0 = Int(a[3])!, col0 = Int(a[4])!, row0 = Int(a[5])!, row1 = Int(a[6])!
let (s, sw, _) = load(a[7])
var out = [UInt8](repeating: 0, count: 64 * 128 * 4)
for y in 0..<128 { for x in 0..<64 {
  let gx = x / 4, gy = y / 4
  guard gx >= col0, gy >= row0, gy <= row1 else { continue }
  let o = ((y0 + gy * 8 + 4) * pw + x0 + gx * 8 + 4) * 4
  let r = p[o], g = p[o+1], b = p[o+2]; let d = (y * 64 + x) * 4
  if r == 0x88 && g == 0x88 && b == 0x99 { let so = ((y * 2 + 300) * sw + x * 2 + 300) * 4; out[d] = s[so]; out[d+1] = s[so+1]; out[d+2] = s[so+2] }
  else { out[d] = r; out[d+1] = g; out[d+2] = b }
  out[d+3] = 255 } }
let c = CGContext(data: &out, width: 64, height: 128, bitsPerComponent: 8, bytesPerRow: 256, space: CGColorSpace(name: CGColorSpace.sRGB)!, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
let dd = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[8]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(dd, c.makeImage()!, nil); CGImageDestinationFinalize(dd)
