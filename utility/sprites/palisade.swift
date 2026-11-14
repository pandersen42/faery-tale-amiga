import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
// swift utility/sprites/palisade.swift <outdir>, then copy the six tiles to art/painted/map/tiles/ and
// assets/hires/map/tiles/: the log cabin's palisade as painted tiles (64 x 128, 4 to a game pixel), drawn
// in the game's own projection: every stake leans a third of a pixel left per pixel up, as in 1987.
//   200-62, 200-63: the north and south fences (200-61 beside them is the cabin's corner logs, not fence), a row of leaning stakes, joining seamlessly
//   200-60: the north-west corner, 240-63: the west fence (a stack of leaning stakes, tips on the left)
//   240-37: the south-west corner
let Z = 4.0, K = 1.0 / 3.0, L = 30.0, W = 3.9, TIP = 4.0
let cs = CGColorSpace(name: CGColorSpace.sRGB)!
func rgb(_ h: Int, _ a: Double = 1) -> CGColor { CGColor(colorSpace: cs, components: [Double(h >> 16 & 255) / 255, Double(h >> 8 & 255) / 255, Double(h & 255) / 255, a])! }
var seed: UInt64 = 1987
func rnd() -> Double { seed = seed &* 6364136223846793005 &+ 1442695040888963407; return Double(seed >> 33) / Double(1 << 31) }

// one stake, its foot at (bx, by) in game pixels, leaning up and to the left
func stake(_ c: CGContext, _ bx: Double, _ by: Double, _ id: Int) {
  seed = UInt64(id &* 7919 &+ 17)
  let len = L - rnd() * 2.0
  func p(_ u: Double, _ v: Double) -> CGPoint { CGPoint(x: (bx + u - K * v) * Z, y: (by - v) * Z) }
  let h = W / 2
  let body = CGMutablePath()
  body.move(to: p(-h, 0)); body.addLine(to: p(-h, len - TIP)); body.addLine(to: p(0, len))
  body.addLine(to: p(h, len - TIP)); body.addLine(to: p(h, 0)); body.closeSubpath()
  c.saveGState(); c.addPath(body); c.clip()
  // across the stake: lit on the left, round, dark on the right
  let g = CGGradient(colorsSpace: cs, colors: [rgb(0xf0a868), rgb(0xc0703a), rgb(0x9a4c1c), rgb(0x6a3412), rgb(0x45200c)] as CFArray,
                     locations: [0, 0.25, 0.55, 0.82, 1])!
  c.drawLinearGradient(g, start: p(-h, len / 2), end: p(h, len / 2), options: [.drawsBeforeStartLocation, .drawsAfterEndLocation])
  // the grain: a few thin dark streaks along it
  c.setLineCap(.round)
  for _ in 0..<3 {
    let u = -h * 0.6 + rnd() * W * 0.7, v0 = rnd() * len * 0.4, v1 = v0 + len * (0.3 + rnd() * 0.4)
    c.setStrokeColor(rgb(0x4a2410, 0.35 + rnd() * 0.25)); c.setLineWidth(0.6 + rnd() * 0.5)
    c.move(to: p(u, v0)); c.addLine(to: p(u + (rnd() - 0.5) * 0.4, v1)); c.strokePath() }
  // a knot now and then
  if rnd() < 0.35 { let v = 4 + rnd() * (len - 12), u = (rnd() - 0.5) * W * 0.4, q = p(u, v)
    c.setFillColor(rgb(0x4a2410, 0.6)); c.fillEllipse(in: CGRect(x: q.x - 2.2, y: q.y - 1.6, width: 4.4, height: 3.2)) }
  // the cut tip: a lighter facet on the left, a darker one on the right
  let lf = CGMutablePath(); lf.move(to: p(-h, len - TIP)); lf.addLine(to: p(0, len)); lf.addLine(to: p(0, len - TIP - 0.6)); lf.closeSubpath()
  c.addPath(lf); c.setFillColor(rgb(0xffcc88, 0.55)); c.fillPath()
  let rf = CGMutablePath(); rf.move(to: p(h, len - TIP)); rf.addLine(to: p(0, len)); rf.addLine(to: p(0, len - TIP - 0.6)); rf.closeSubpath()
  c.addPath(rf); c.setFillColor(rgb(0x2a1206, 0.35)); c.fillPath()
  // darker toward the foot, where it stands in the grass
  let fg = CGGradient(colorsSpace: cs, colors: [rgb(0x1a0c04, 0.55), rgb(0x1a0c04, 0)] as CFArray, locations: [0, 1])!
  c.drawLinearGradient(fg, start: p(0, 0), end: p(0, 7), options: [])
  c.restoreGState()
  c.addPath(body); c.setStrokeColor(rgb(0x1c0c04)); c.setLineWidth(1.6); c.setLineJoin(.round); c.strokePath()
}

func tile(_ name: String, _ draw: (CGContext) -> Void) {
  let c = CGContext(data: nil, width: 64, height: 128, bitsPerComponent: 8, bytesPerRow: 256, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
  c.translateBy(x: 0, y: 128); c.scaleBy(x: 1, y: -1)   // game pixels: x right, y down
  draw(c)
  let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: CommandLine.arguments[1] + "/" + name + ".png") as CFURL, UTType.png.identifier as CFString, 1, nil)!
  CGImageDestinationAddImage(d, c.makeImage()!, nil); CGImageDestinationFinalize(d)
}
let FOOT = 31.0, SP = 4.0, WX = 11.5, WSP = 8.0
// a row of stakes along a north or south fence; world x of the tile's left edge is a multiple of 16,
// so stake ids by world position keep the row's look the same in every tile of the pattern
func row(_ c: CGContext, from x0: Double = -99) {
  var i = -1; while Double(i) * SP <= 16 + L * K + 2 { let bx = Double(i) * SP + 1.5; if bx >= x0 { stake(c, bx, FOOT, (i % 4 + 4) % 4) }; i += 1 } }
// the west fence: stakes one behind another down the tile, the nearer (lower) ones in front
func west(_ c: CGContext, from y0: Double, to y1: Double) {
  var j = Int((y0 / WSP).rounded(.down)); while Double(j) * WSP <= y1 { stake(c, WX, Double(j) * WSP + 4, 100 + (j % 4 + 4) % 4); j += 1 } }

tile("200-62") { row($0) }
tile("200-63") { row($0) }
tile("200-60") { c in row(c, from: WX); west(c, from: 32, to: 32 + L) }
tile("240-63") { c in west(c, from: -WSP, to: 32 + L) }
tile("240-37") { c in west(c, from: -WSP, to: FOOT - 6); row(c, from: WX) }
