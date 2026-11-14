// drawbow.swift - the painted bow at rest (objects frames 80-83, 128 x 512) with its string
// pulled back, as 1987's frames 84-87 draw it: the limbs kept, the straight string taken out and
// drawn again from tip to a nock pulled away from the grip and back to the other tip.
//
//   swift utility/sprites/drawbow.swift assets/hires/shape_3_Objects_frames_80-83.png assets/hires/shape_3_Objects_frames_84-87.png
import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
let a = CommandLine.arguments
let img = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil)!, 0, nil)!
let W = img.width, H = img.height, F = W   // square frames
var px = [UInt8](repeating: 0, count: W * H * 4)
let ctx = CGContext(data: &px, width: W, height: H, bitsPerComponent: 8, bytesPerRow: W * 4,
                    space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
ctx.draw(img, in: CGRect(x: 0, y: 0, width: W, height: H))
func A(_ x: Int, _ y: Int) -> Int { Int(px[(y * W + x) * 4 + 3]) }
// per frame (80-83, pulled into 84-87): which way the string is pulled (-1 left, +1 right) and how far (frame pixels)
let pulls: [(Int, Int)] = [(-1, 30), (1, 14), (1, 30), (1, 14)]
for f in 0 ..< H / F {
    let (dir, pull) = pulls[f]; let y0 = f * F
    // the string: in each row, the opaque run on the string's side,
    // which is the side the pull goes to; a row is string alone when that run is at most 6 wide and
    // a gap of 2+ clear pixels parts it from the rest
    var rows: [(Int, Int, Int)] = []  // y, x0, x1
    for y in y0 ..< y0 + F {
        var runs: [(Int, Int)] = []; var x = 0
        while x < W { if A(x, y) > 12 { let s = x; while x < W && A(x, y) > 12 { x += 1 }; runs.append((s, x - 1)) } else { x += 1 } }
        guard runs.count >= 2 else { continue }
        let r = dir < 0 ? runs.first! : runs.last!
        if r.1 - r.0 <= 6 { rows.append((y, r.0, r.1)) }
    }
    guard let top = rows.first, let bot = rows.last else { print("frame \(f): no string"); continue }
    // its colour, and take it out
    var sr = 0, sg = 0, sb = 0, n = 0
    for (y, x0, x1) in rows { for x in x0 ... x1 { let o = (y * W + x) * 4
        if px[o + 3] > 200 { sr += Int(px[o]); sg += Int(px[o + 1]); sb += Int(px[o + 2]); n += 1 }
        px[o] = 0; px[o + 1] = 0; px[o + 2] = 0; px[o + 3] = 0 }
        // and its soft edge: faint pixels just beside it
        for x in max(x0 - 3, 0) ... min(x1 + 3, W - 1) where px[(y * W + x) * 4 + 3] < 140 {
            let o = (y * W + x) * 4; px[o] = 0; px[o + 1] = 0; px[o + 2] = 0; px[o + 3] = 0 } }
    let xt = Double(top.1 + top.2) / 2, xb = Double(bot.1 + bot.2) / 2
    let yt = Double(top.0) - 1, yb = Double(bot.0) + 1, ym = (yt + yb) / 2
    let xn = (xt + xb) / 2 + Double(dir * pull)
    print("frame \(f): string rows \(top.0 - y0)-\(bot.0 - y0), x \(Int(xt)), nock x \(Int(xn)), colour \(n > 0 ? [sr/n, sg/n, sb/n] : [])")
    // drawn again (CG's y runs up)
    ctx.setStrokeColor(red: CGFloat(sr / max(n, 1)) / 255, green: CGFloat(sg / max(n, 1)) / 255, blue: CGFloat(sb / max(n, 1)) / 255, alpha: 1)
    ctx.setLineWidth(2.2); ctx.setLineCap(.round); ctx.setLineJoin(.round)
    ctx.beginPath()
    ctx.move(to: CGPoint(x: xt + 0.5, y: Double(H) - yt - 0.5))
    ctx.addLine(to: CGPoint(x: xn + 0.5, y: Double(H) - ym - 0.5))
    ctx.addLine(to: CGPoint(x: xb + 0.5, y: Double(H) - yb - 0.5))
    ctx.strokePath()
}
let out = ctx.makeImage()!
let dst = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(dst, out, nil); CGImageDestinationFinalize(dst)
