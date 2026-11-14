import CoreGraphics; import CoreImage; import Foundation; import ImageIO; import UniformTypeIdentifiers
// swift utility/sprites/housefront.swift art/painted/map/housefront.png (and copy it to assets/hires/map/):
// the town houses' and the crypt's fronts, sheared like the game's south faces (half a pixel across per pixel down); dark stone bricks in courses, running bond, 1024 square and seamless:
// bricks 64 x 32 (8 x 4 game pixels), mortar between, each brick its own shade, worn and grainy
let N = 1024, BW = 64, BH = 32, M = 4
var g = SystemRandomNumberGenerator()
var shade = [[Double]](repeating: [Double](repeating: 0, count: N / BW), count: N / BH)
for r in 0..<N/BH { for c in 0..<N/BW { shade[r][c] = Double.random(in: -10...10, using: &g) } }
var px = [UInt8](repeating: 255, count: N * N * 4)
var noise = [Double](repeating: 0, count: N * N)
for i in 0..<N*N { noise[i] = Double.random(in: -6...6, using: &g) }
for y in 0..<N { for x in 0..<N {
  let r = y / BH, off = (r % 2) * BW / 2, xx = ((x - y / 2 + off) % N + N) % N, c = xx / BW
  let bx = xx % BW, by = y % BH
  let mortar = bx < M || by < M
  var v: (Double, Double, Double)
  if mortar { v = (0x1c, 0x1c, 0x24) } else {
    let s = shade[r][c]
    // a soft bevel: lighter along the brick's top, darker along its bottom
    let bev = by < M + 3 ? 8.0 : (by > BH - 4 ? -8.0 : 0)
    let base = 0x3a + s + bev
    v = (base, base, base + 9) }
  let n = noise[y * N + x]; let o = (y * N + x) * 4
  px[o] = UInt8(max(0, min(255, v.0 + n))); px[o+1] = UInt8(max(0, min(255, v.1 + n))); px[o+2] = UInt8(max(0, min(255, v.2 + n))) } }
let cs = CGColorSpace(name: CGColorSpace.sRGB)!
let c0 = CGContext(data: &px, width: N, height: N, bitsPerComponent: 8, bytesPerRow: N * 4, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
let im = c0.makeImage()!
// soften a little, wrapping, so it reads as painted
let big = CGContext(data: nil, width: 3*N, height: 3*N, bitsPerComponent: 8, bytesPerRow: 3*N*4, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
for i in 0..<3 { for j in 0..<3 { big.draw(im, in: CGRect(x: i*N, y: j*N, width: N, height: N)) } }
let ci = CIImage(cgImage: big.makeImage()!).applyingGaussianBlur(sigma: 1.0)
let out = CIContext().createCGImage(ci, from: CGRect(x: N, y: N, width: N, height: N))!
let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: CommandLine.arguments[1]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(d, out, nil); CGImageDestinationFinalize(d)
