import CoreGraphics; import CoreImage; import Foundation; import ImageIO; import UniformTypeIdentifiers
// swift utility/sprites/setts.swift art/painted/map/setts.png (and copy it to assets/hires/map/):
// the towns' streets as 1987 draws them, small square granite setts in a straight grid, one to every
// 4 x 4 game pixels (32 x 32 here, 8 to a game pixel), the joint on each one's left and below, its
// top and right edges catching the light; each sett its own shade, worn and grainy; seamless
let N = 1024, C = 32, J = 6
var g = SystemRandomNumberGenerator()
let cells = N / C
var shade = [[Double]](repeating: [Double](repeating: 0, count: cells), count: cells)
var bulge = [[(Double, Double)]](repeating: [(Double, Double)](repeating: (0, 0), count: cells), count: cells)
for r in 0..<cells { for c in 0..<cells { shade[r][c] = Double.random(in: -9...9, using: &g); bulge[r][c] = (Double.random(in: -1.5...1.5, using: &g), Double.random(in: -1.5...1.5, using: &g)) } }
var px = [UInt8](repeating: 255, count: N * N * 4)
for y in 0..<N { for x in 0..<N {
  let r = y / C, c = x / C, bx = x % C, by = y % C
  // the stone fills x J..C-1, y 0..C-J-1, its corners rounded
  let sx = Double(bx - J) + 0.5, sy = Double(by) + 0.5, w = Double(C - J), h = Double(C - J)
  let dx = max(0, max(2.5 - sx, sx - (w - 2.5))), dy = max(0, max(2.5 - sy, sy - (h - 2.5)))
  let inStone = bx >= J && by < C - J && dx * dx + dy * dy <= 6.25
  var v: (Double, Double, Double)
  if !inStone { v = (0x46, 0x46, 0x58) } else {
    let s = shade[r][c]
    // lit along the top and right, a little shade along the left and bottom, a soft dome
    let ex = sx / w, ey = sy / h
    var l = 0.0
    if ey < 0.16 { l += 22 * (1 - ey / 0.16) }
    if ex > 0.84 { l += 16 * ((ex - 0.84) / 0.16) }
    if ex < 0.12 { l -= 10 * (1 - ex / 0.12) }
    if ey > 0.86 { l -= 12 * ((ey - 0.86) / 0.14) }
    let cx = ex - 0.5 + bulge[r][c].0 * 0.05, cy = ey - 0.5 + bulge[r][c].1 * 0.05
    l += 8 * (0.25 - (cx * cx + cy * cy))
    let base = 0x8c + s + l
    v = (base, base, base + 12) }
  let n = Double.random(in: -7...7, using: &g); let o = (y * N + x) * 4
  px[o] = UInt8(max(0, min(255, v.0 + n))); px[o+1] = UInt8(max(0, min(255, v.1 + n))); px[o+2] = UInt8(max(0, min(255, v.2 + n))) } }
let cs = CGColorSpace(name: CGColorSpace.sRGB)!
let c0 = CGContext(data: &px, width: N, height: N, bitsPerComponent: 8, bytesPerRow: N * 4, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
let im = c0.makeImage()!
let big = CGContext(data: nil, width: 3*N, height: 3*N, bitsPerComponent: 8, bytesPerRow: 3*N*4, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
for i in 0..<3 { for j in 0..<3 { big.draw(im, in: CGRect(x: i*N, y: j*N, width: N, height: N)) } }
let ci = CIImage(cgImage: big.makeImage()!).applyingGaussianBlur(sigma: 0.8)
let out = CIContext().createCGImage(ci, from: CGRect(x: N, y: N, width: N, height: N))!
let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: CommandLine.arguments[1]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(d, out, nil); CGImageDestinationFinalize(d)
