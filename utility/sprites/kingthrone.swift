import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
// swift utility/sprites/kingthrone.swift <painting.png> <outdir>
// King Mar on his throne as one picture, in tiles 720:16 and 720:17. The painting was made by Draw Things
// from a crop of exactly those two tiles as the game drew them (the throne from drawobjects.swift with the
// painted king on it, his shoes painted out, enlarged 8 times: art/seeds/map/things/kingthrone-seed.png):
//   python3 -I utility/sprites/drawthings.py art/seeds/map/things/kingthrone-seed.png \
//     art/painted/map/things/raw/kingthrone-3.png art/seeds/map/things/kingthrone-prompt.txt 3 1024
// It still drew two shoes on his robe, filled in from the robe round them:
//   swift utility/sprites/fillshoes.swift art/painted/map/things/raw/kingthrone-3.png filled.png 790 395 870 470 740 575 850 650
// Here its white ground is cut away and it is shrunk to the two tiles, 128 x 128, written as 720-16.png and
// 720-17.png, to copy to art/painted/map/tiles/ and assets/hires/map/tiles/. Round the throne the tiles'
// 1987 pixels are painted as carpet (kinds.txt).
// The king's own frames (sheet 14, frames 4 and 5) are left empty ("king none" in
// art/painted/figures/chosen.txt): in 1987 he never moves from the throne or changes frame.
let a = CommandLine.arguments
let src = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil)!, 0, nil)!
let N = src.width, cs = CGColorSpace(name: CGColorSpace.sRGB)!
var p = [UInt8](repeating: 0, count: N * N * 4)
CGContext(data: &p, width: N, height: N, bitsPerComponent: 8, bytesPerRow: N * 4, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
  .draw(src, in: CGRect(x: 0, y: 0, width: N, height: N))
// the ground: near-white reached from the edges
func dark(_ i: Int) -> Double { 1 - Double(min(p[i*4], p[i*4+1], p[i*4+2])) / 255 }
var ground = [Bool](repeating: false, count: N * N), stack: [Int] = []
for k in 0..<N { stack += [k, (N - 1) * N + k, k * N, k * N + N - 1] }
while let i = stack.popLast() {
  if ground[i] || dark(i) > 0.12 { continue }; ground[i] = true
  let x = i % N, y = i / N
  if x > 0 { stack.append(i - 1) }; if x < N - 1 { stack.append(i + 1) }
  if y > 0 { stack.append(i - N) }; if y < N - 1 { stack.append(i + N) } }
// premultiplied, a pale edge pixel next to the ground part paint, part paper
var c = [Double](repeating: 0, count: N * N * 4)
for i in 0..<N * N where !ground[i] {
  let x = i % N, y = i / N
  let edge = (x > 0 && ground[i-1]) || (x < N-1 && ground[i+1]) || (y > 0 && ground[i-N]) || (y < N-1 && ground[i+N])
  var al = 1.0; if edge && dark(i) < 0.4 { al = dark(i) / 0.4 }
  for k in 0..<3 { c[i*4+k] = max(0, Double(p[i*4+k]) / 255 - (1 - al)) }; c[i*4+3] = al }
// shrink to 128 x 128 by averaging
let O = 128, f = N / O
var out = [UInt8](repeating: 0, count: O * O * 4)
for y in 0..<O { for x in 0..<O {
  var s = [0.0, 0, 0, 0]
  for v in 0..<f { for u in 0..<f { let i = ((y * f + v) * N + x * f + u) * 4; for k in 0..<4 { s[k] += c[i+k] } } }
  let al = s[3] / Double(f * f); guard al > 0.01 else { continue }
  let o = (y * O + x) * 4
  for k in 0..<3 { out[o+k] = UInt8(min(255, s[k] / Double(f * f) * 255)) }; out[o+3] = UInt8(min(255, al * 255)) } }
let ctx = CGContext(data: &out, width: O, height: O, bitsPerComponent: 8, bytesPerRow: O * 4, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
let im = ctx.makeImage()!
func save(_ i: CGImage, _ n: String) { let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2] + "/" + n) as CFURL, UTType.png.identifier as CFString, 1, nil)!; CGImageDestinationAddImage(d, i, nil); CGImageDestinationFinalize(d) }
save(im.cropping(to: CGRect(x: 0, y: 0, width: 64, height: 128))!, "720-16.png")
save(im.cropping(to: CGRect(x: 64, y: 0, width: 64, height: 128))!, "720-17.png")
