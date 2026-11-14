import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
// swift utility/sprites/fillshoes.swift <in.png> <out.png> x0 y0 x1 y1 ...: in each box, the large dark
// patches (the king's shoes, not the ermine's small black tails) are filled in smoothly from what is round
// them, with a little grain. Used on the king-and-throne painting: see kingthrone.swift.
let a = CommandLine.arguments
let i = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil)!, 0, nil)!
let W = i.width, H = i.height, cs = CGColorSpace(name: CGColorSpace.sRGB)!
var b = [UInt8](repeating: 0, count: W * H * 4)
let c = CGContext(data: &b, width: W, height: H, bitsPerComponent: 8, bytesPerRow: W * 4, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
c.draw(i, in: CGRect(x: 0, y: 0, width: W, height: H))
var mask = [Bool](repeating: false, count: W * H)
let boxes = stride(from: 3, to: a.count, by: 4).map { (Int(a[$0])!, Int(a[$0+1])!, Int(a[$0+2])!, Int(a[$0+3])!) }
func dark(_ k: Int) -> Bool { max(b[k*4], b[k*4+1], b[k*4+2]) < 95 }
for (x0, y0, x1, y1) in boxes {
  var seen = Set<Int>()
  for y in y0...y1 { for x in x0...x1 { let k = y * W + x; guard dark(k), !seen.contains(k) else { continue }
    var comp = [k], st = [k]; seen.insert(k)
    while let p = st.popLast() { let px = p % W
      for q in [p - 1, p + 1, p - W, p + W] { let qx = q % W, qy = q / W
        guard abs(qx - px) <= 1, qx >= x0, qx <= x1, qy >= y0, qy <= y1, !seen.contains(q), dark(q) else { continue }
        seen.insert(q); comp.append(q); st.append(q) } }
    if comp.count > 250 { for p in comp { mask[p] = true } } } } }
// grow the mask a little, to take the shoes' soft edges and highlights
for _ in 0..<5 { var m = mask; for k in W..<(W * H - W) where !mask[k] && (mask[k-1] || mask[k+1] || mask[k-W] || mask[k+W]) {
  let br = Int(b[k*4]) + Int(b[k*4+1]) + Int(b[k*4+2]); if br < 600 || true { m[k] = true } }; mask = m }
// fill: repeated averaging of the neighbours, the surroundings held fixed
var f = (0..<W * H * 3).map { Double(b[$0 / 3 * 4 + $0 % 3]) }
let ks = (0..<W * H).filter { mask[$0] }
for _ in 0..<600 { for k in ks { for ch in 0..<3 { f[k*3+ch] = (f[(k-1)*3+ch] + f[(k+1)*3+ch] + f[(k-W)*3+ch] + f[(k+W)*3+ch]) / 4 } } }
// a little of the robe's grain back, so the patch isn't flat
var seed: UInt64 = 5
for k in ks { seed = seed &* 6364136223846793005 &+ 1442695040888963407; let n = (Double(seed >> 33) / Double(1 << 31) - 0.5) * 10
  for ch in 0..<3 { b[k*4+ch] = UInt8(max(0, min(255, f[k*3+ch] + n))) } }
print("filled", ks.count)
let o = c.makeImage()!
let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(d, o, nil); CGImageDestinationFinalize(d)
