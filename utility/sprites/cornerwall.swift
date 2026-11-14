import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
// swift utility/sprites/cornerwall.swift <1987 preview, 8x> <x0> <y0> <mode> <tile.png> <out.png>
// The houses' front-left corner: the shaded wall below the roof's left edge, a column of dark stones
// in a grid (444455 stones, 222233 joints), as 1987 draws it. Painted over a 64 x 128 tile (tile.png,
// the roof-corner tile from rooftile.swift) crisply, stone by stone, from the slabs' texture darkened,
// so it reads as the building's corner and not as a soft shadow on the street. mode is the tile:
//   top (280:10) the column's slanted top in the tile's last rows; side (280:19) its left half;
//   foot (280:2) its left half and the stones running down to the right beside the front wall
let a = CommandLine.arguments
func load(_ p: String) -> ([UInt8], Int, Int) {
  let i = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: p) as CFURL, nil)!, 0, nil)!
  var b = [UInt8](repeating: 0, count: i.width * i.height * 4)
  let c = CGContext(data: &b, width: i.width, height: i.height, bitsPerComponent: 8, bytesPerRow: i.width * 4, space: CGColorSpace(name: CGColorSpace.sRGB)!, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
  c.draw(i, in: CGRect(x: 0, y: 0, width: i.width, height: i.height)); return (b, i.width, i.height) }
let (p, pw, _) = load(a[1]); let x0 = Int(a[2])!, y0 = Int(a[3])!, mode = a[4]
var (out, _, _) = load(a[5]); let (s, sw, _) = load("assets/hires/map/slabs.png")
func px(_ gx: Int, _ gy: Int) -> Int { let o = ((y0 + gy * 8 + 4) * pw + x0 + gx * 8 + 4) * 4; return Int(p[o]) << 16 | Int(p[o+1]) << 8 | Int(p[o+2]) }
let dark: Set<Int> = [0x444455, 0x222233]
// how far right the column reaches on each row
var reach = [Int](repeating: -1, count: 32)
for gy in 0..<32 {
  switch mode {
  case "top": reach[gy] = gy >= 26 ? 7 : (gy == 25 ? 8 : -1)
  case "side": reach[gy] = 8
  default:  // foot: the stones beside the front wall step out to the right as they go down
    var r = 7
    for yy in max(0, gy - 3)...min(31, gy + 3) where yy >= 8 { for gx in 8..<16 where px(gx, yy) == 0x444455 { r = max(r, gx) } }
    reach[gy] = r }
}
for y in 0..<128 { for x in 0..<64 {
  let gx = x / 4, gy = y / 4
  guard gx <= reach[gy], dark.contains(px(gx, gy)) else { continue }
  let d = (y * 64 + x) * 4
  if px(gx, gy) == 0x222233 { out[d] = 0x14; out[d+1] = 0x14; out[d+2] = 0x1a }   // the joints
  else { let so = ((y * 2 + 140) * sw + x * 2 + 140) * 4                             // a stone in shade
    // a little lighter along each stone's top and left edge, as the light comes from there
    let edge = (gy > 0 && px(gx, gy - 1) == 0x222233 && y % 4 < 2) || (gx > 0 && px(gx - 1, gy) == 0x222233 && x % 4 < 2) ? 1.25 : 1.0
    for i in 0..<3 { out[d+i] = UInt8(min(255, Double(s[so+i]) * 0.42 * edge)) } }
  out[d+3] = 255 } }
let c = CGContext(data: &out, width: 64, height: 128, bitsPerComponent: 8, bytesPerRow: 256, space: CGColorSpace(name: CGColorSpace.sRGB)!, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
let dd = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[6]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(dd, c.makeImage()!, nil); CGImageDestinationFinalize(dd)
