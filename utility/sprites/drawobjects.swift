import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
// swift utility/sprites/drawobjects.swift <outdir>, then copy the tiles to art/painted/map/tiles/ and
// assets/hires/map/tiles/: the urn (720-20) and the wall torch (720-0), drawn as
// clean shapes on the 1987 pixels' own outlines, so they sit at exactly the game's angle. Also the throne
// (throne-whole.png), which with the king sitting on it became the seed for the painting of both that
// tiles 720:16 and 720:17 now hold (kingthrone.swift).
// Coordinates are game pixels (y down); tiles are 4 to a game pixel.
let outdir = CommandLine.arguments[1]
let Z = 4.0
let cs = CGColorSpace(name: CGColorSpace.sRGB)!
func col(_ h: Int, _ a: Double = 1) -> CGColor { CGColor(colorSpace: cs, components: [Double(h >> 16 & 255) / 255, Double(h >> 8 & 255) / 255, Double(h & 255) / 255, a])! }
func P(_ x: Double, _ y: Double) -> CGPoint { CGPoint(x: x * Z, y: y * Z) }
func poly(_ pts: [(Double, Double)]) -> CGPath { let p = CGMutablePath(); p.move(to: P(pts[0].0, pts[0].1)); for q in pts.dropFirst() { p.addLine(to: P(q.0, q.1)) }; p.closeSubpath(); return p }
func rect(_ x0: Double, _ y0: Double, _ x1: Double, _ y1: Double) -> CGPath { poly([(x0, y0), (x1, y0), (x1, y1), (x0, y1)]) }
func grad(_ c: CGContext, _ path: CGPath, _ cols: [Int], _ a: (Double, Double), _ b: (Double, Double), _ locs: [CGFloat]? = nil) {
  c.saveGState(); c.addPath(path); c.clip()
  let g = CGGradient(colorsSpace: cs, colors: cols.map { col($0) } as CFArray, locations: locs)!
  c.drawLinearGradient(g, start: P(a.0, a.1), end: P(b.0, b.1), options: [.drawsBeforeStartLocation, .drawsAfterEndLocation])
  c.restoreGState() }
func fill(_ c: CGContext, _ path: CGPath, _ h: Int, _ a: Double = 1) { c.addPath(path); c.setFillColor(col(h, a)); c.fillPath() }
func stroke(_ c: CGContext, _ path: CGPath, _ h: Int, _ w: Double, _ a: Double = 1) { c.addPath(path); c.setStrokeColor(col(h, a)); c.setLineWidth(w); c.setLineJoin(.round); c.setLineCap(.round); c.strokePath() }
func line(_ c: CGContext, _ pts: [(Double, Double)], _ h: Int, _ w: Double, _ a: Double = 1) {
  let p = CGMutablePath(); p.move(to: P(pts[0].0, pts[0].1)); for q in pts.dropFirst() { p.addLine(to: P(q.0, q.1)) }; stroke(c, p, h, w, a) }
var seed: UInt64 = 1987
func rnd() -> Double { seed = seed &* 6364136223846793005 &+ 1442695040888963407; return Double(seed >> 33) / Double(1 << 31) }
// fine speckle over an area, for velvet, leather and clay
func speckle(_ c: CGContext, _ path: CGPath, _ n: Int, _ h: Int, _ a: Double, _ box: (Double, Double, Double, Double)) {
  c.saveGState(); c.addPath(path); c.clip()
  for _ in 0..<n { let x = box.0 + rnd() * (box.2 - box.0), y = box.1 + rnd() * (box.3 - box.1); c.setFillColor(col(h, a * (0.4 + rnd() * 0.6)))
    c.fillEllipse(in: CGRect(x: x * Z - 0.6, y: y * Z - 0.6, width: 1.2 + rnd(), height: 1.2 + rnd())) }
  c.restoreGState() }
func canvas(_ w: Int, _ h: Int, _ draw: (CGContext) -> Void) -> CGImage {
  let c = CGContext(data: nil, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4, space: cs, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
  c.translateBy(x: 0, y: CGFloat(h)); c.scaleBy(x: 1, y: -1); draw(c); return c.makeImage()! }
func save(_ i: CGImage, _ name: String) { let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: outdir + "/" + name + ".png") as CFURL, UTType.png.identifier as CFString, 1, nil)!; CGImageDestinationAddImage(d, i, nil); CGImageDestinationFinalize(d) }

// ---------------- the throne: 32 x 31, a gold block with a tall back on the left, a red velvet back,
// a dark leather seat leaning as the game's fronts lean, and a stepped plinth
let throne = canvas(128, 128) { c in
  // smaller than the 1987 block, so it is in scale with the king: shrunk round the middle of its
  // foot, the carpet showing round it (kinds.txt paints the tiles' old pixels there as carpet)
  let TS = 0.8
  c.translateBy(x: 19.5 * Z, y: 27 * Z); c.scaleBy(x: TS, y: TS); c.translateBy(x: -19.5 * Z, y: -31 * Z)   // and raised, so its seat is under the king
  let G0 = 0x8a5208, G1 = 0xd08a14, G2 = 0xf2b632, G3 = 0xffe27a, G4 = 0xfff6c8   // gold, dark to light
  let outline = poly([(0, 3), (4, 3), (4, 0), (10.6, 0), (10.6, 3), (32, 3), (32, 31), (0, 31)])
  // the block: lit from the upper left, darker to the right and below
  grad(c, rect(0, 3, 32, 27.2), [G3, G2, G1], (0, 3), (32, 27))
  grad(c, rect(0, 3, 1.4, 27.2), [G1, G0], (0, 0), (1.4, 0))                       // its left side in shade
  grad(c, rect(30.2, 3, 32, 27.2), [G3, G4], (30.2, 0), (32, 0))                   // its right edge catching the light
  line(c, [(0.8, 3.4), (3.6, 3.4)], G4, 2.2, 0.8); line(c, [(11, 3.4), (31.2, 3.4)], G4, 2.2, 0.8)                                  // the top edge's shine
  // the plinth: a gold step, a deeper step, then dark wood to the floor
  grad(c, rect(0.6, 27, 31.4, 28.2), [G3, G2], (0, 27), (0, 28.2))
  grad(c, rect(0.6, 28.2, 31.4, 29.2), [0xff7a10, 0xc84a08], (0, 28.2), (0, 29.2))
  grad(c, rect(0.6, 29.2, 31.4, 31), [0x6a3412, 0x3a1a08], (0, 29.2), (0, 31))
  // the tall left post of the back
  grad(c, rect(4, 0, 10.6, 14), [0xc85a08, G1, G2, G3, G4], (4, 0), (10.6, 0), [0, 0.15, 0.45, 0.75, 1])
  line(c, [(4.4, 0.4), (4.4, 13.4)], 0x9a4a06, 1.4)
  fill(c, rect(4, 0, 10.6, 0.9), G4, 0.9)                                         // its top
  // the back: a gold frame round a panel of red velvet, behind where the king sits
  grad(c, rect(12, 4, 25, 14), [G2, G1], (0, 4), (0, 14))
  fill(c, rect(12, 5, 25, 6), 0xd8640c); fill(c, rect(12, 6, 25, 7), 0x7a3810, 1); fill(c, rect(12.5, 7, 24.5, 8), 0xe8720e)
  let velvet = rect(13, 8, 24, 13.2)
  grad(c, velvet, [0x5a040a, 0xa80c14, 0xd41a20, 0x8a0810], (13, 8), (24, 13.2), [0, 0.35, 0.6, 1])
  speckle(c, velvet, 320, 0x300004, 0.35, (13, 8, 24, 13.2)); speckle(c, velvet, 150, 0xff6060, 0.18, (13, 8, 24, 13.2))
  for (bx, by) in [(15.2, 9.6), (18.5, 9.6), (21.8, 9.6), (16.8, 11.6), (20.2, 11.6)] { c.setFillColor(col(G3)); c.fillEllipse(in: CGRect(x: bx * Z - 1.6, y: by * Z - 1.6, width: 3.2, height: 3.2)) }
  line(c, [(12.5, 7.6), (12.5, 13.4)], 0x3a1a08, 1.8)                               // the velvet's shaded left edge
  line(c, [(24.2, 4.2), (24.2, 13.6)], G4, 1.6, 0.9)
  // the right arm, narrow, its inner face leaning down to the right beside the back and the seat
  grad(c, poly([(24.6, 6.8), (26.4, 6.8), (28.4, 13.6), (26.4, 13.6)]), [G4, G2], (24.6, 0), (28.4, 0))
  line(c, [(25.4, 7.4), (27.4, 13.4)], 0xd8640c, 1.2, 0.8)
  // the ledge in front of the back
  grad(c, rect(10, 13, 27.4, 16), [G4, G3, G2, 0xe0700c], (0, 13), (0, 16), [0, 0.3, 0.6, 1])
  grad(c, rect(4, 13, 10.2, 14.2), [0xe0700c, G1], (0, 13), (0, 14.2))
  // the seat's left side and front, dark wood
  let side = poly([(9.6, 14), (13.6, 23.2), (28.6, 23.2), (26.2, 27.1), (9.6, 27.1)])
  grad(c, side, [0x7a3a12, 0x9a4e1a, 0x5a2a0c], (9.6, 14), (26, 27))
  line(c, [(10.0, 14.4), (13.6, 23.2), (28.4, 23.2)], 0x3a1a08, 1.2, 0.8)
  // a little gold knob at the front of the left arm
  c.setFillColor(col(0x4a240c)); c.fillEllipse(in: CGRect(x: 6.0 * Z, y: 14.1 * Z, width: 3.4 * Z, height: 1.8 * Z))
  c.setFillColor(col(G3)); c.fillEllipse(in: CGRect(x: 6.6 * Z, y: 14.4 * Z, width: 2.0 * Z, height: 0.9 * Z))
  // the left arm's front, gold, down to the plinth
  grad(c, rect(4, 14.2, 9.6, 27.1), [G2, G1, G0], (4, 0), (9.6, 0))
  // the seat: dark leather, leaning as the game's fronts lean, under the king
  let seat = poly([(11, 16), (25.4, 16), (28.6, 23.2), (13.6, 23.2)])
  grad(c, seat, [0x7a3e1a, 0x5a2a10, 0x3e1c08], (11, 16), (28, 23))
  // its cushion, edged with a dark welt
  let cushion = poly([(13.2, 17.2), (24.4, 17.2), (26.2, 22.4), (15.0, 22.4)])
  grad(c, cushion, [0x9a5226, 0x7a3c18, 0x5a2a0e], (13.2, 17.2), (26.2, 22.4))
  speckle(c, cushion, 160, 0x2a1004, 0.3, (13, 17, 27, 22.6))
  line(c, [(14.4, 17.9), (23.8, 17.9)], 0xc87a40, 1.0, 0.7)
  stroke(c, cushion, 0x140804, 1.6)
  // the arm's edge where it meets the seat, catching the light
  line(c, [(25.6, 16.2), (28.8, 23.2)], G4, 1.8); line(c, [(26.6, 16.2), (29.6, 22.4)], G2, 1.0, 0.8)
  // a crisp dark outline round the whole throne, as the other painted things have
  stroke(c, outline, 0x2a1404, 1.6)
}
save(throne, "throne-whole")

// ---------------- the urn: a wide-mouthed clay urn standing on the floor, seen from above as the game
// sees it, its round mouth open to the ceiling, lit from the right as in 1987
let urn = canvas(64, 128) { c in
  let cx = 7.5, ry = 4.3, rx = 6.0, cy = 11.2
  // a soft shadow on the floor
  c.setFillColor(col(0x000000, 0.28)); c.fillEllipse(in: CGRect(x: 1.8 * Z, y: 20.6 * Z, width: 12.4 * Z, height: 3.0 * Z))
  // the body below the rim, swelling out and round to its foot
  let body = CGMutablePath()
  body.move(to: P(cx - rx - 0.2, cy))
  body.addCurve(to: P(cx, 22.6), control1: P(cx - rx - 0.9, 18.6), control2: P(cx - 3.8, 22.6))
  body.addCurve(to: P(cx + rx + 0.2, cy), control1: P(cx + 3.8, 22.6), control2: P(cx + rx + 0.9, 18.6))
  body.closeSubpath()
  grad(c, body, [0x3a1608, 0x6a2e0e, 0xa04a18, 0xd86e22, 0xff9a38, 0xc85e1a], (1, 0), (14.2, 0), [0, 0.18, 0.42, 0.68, 0.86, 1])
  speckle(c, body, 160, 0x2a0e04, 0.25, (1, 11, 14.5, 23))
  // a glaze band round its shoulder and the light on its right side
  c.saveGState(); c.addPath(body); c.clip()
  let band = CGMutablePath(); band.addEllipse(in: CGRect(x: (cx - rx - 0.6) * Z, y: (cy + 1.6) * Z, width: (2 * rx + 1.2) * Z, height: (2 * ry + 2.6) * Z))
  stroke(c, band, 0xffb040, 1.4, 0.55)
  line(c, [(12.2, 13.6), (12.4, 17.0), (11.2, 19.6)], 0xffe0a0, 2.0, 0.55)
  c.restoreGState()
  stroke(c, body, 0x1c0a04, 1.6)
  // the mouth: the inside, dark, its far left wall catching the light from the right
  let mouth = CGPath(ellipseIn: CGRect(x: (cx - rx) * Z, y: (cy - ry) * Z, width: 2 * rx * Z, height: 2 * ry * Z), transform: nil)
  let inner = CGPath(ellipseIn: CGRect(x: (cx - rx + 1.4) * Z, y: (cy - ry + 1.2) * Z, width: (2 * rx - 2.8) * Z, height: (2 * ry - 2.4) * Z), transform: nil)
  grad(c, inner, [0xa0521e, 0x5a2a0e, 0x140604, 0x060202], (cx - rx + 1.4, 0), (cx + rx - 1.4, 0), [0, 0.3, 0.6, 1])
  // the rim: a thick round lip of glazed gold-orange
  c.saveGState(); c.addPath(mouth); c.addPath(inner); c.clip(using: .evenOdd)
  grad(c, mouth, [0xd8500a, 0xf08a1c, 0xffc040, 0xfff07a], (cx - rx, cy + ry), (cx + rx, cy - ry))
  c.restoreGState()
  stroke(c, mouth, 0x1c0a04, 1.6); stroke(c, inner, 0x5a2408, 1.0, 0.9)
  let shine = CGMutablePath(); shine.addArc(center: P(cx, cy), radius: 1, startAngle: 0, endAngle: 1, clockwise: false)
  line(c, [(10.0, 7.6), (12.0, 8.4), (13.1, 10.0)], 0xfffad0, 1.4, 0.8)
}
save(urn, "720-20")

// ---------------- the wall torch: a flat iron plate fixed to the wall, a torch in a ring on it; all of it
// lies flat in the wall, leaning as the wall's own uprights lean in the game (as the banner beside it)
let torch = canvas(64, 128) { c in
  let K = 0.45, ox = 4.6, oy = 10.2, hw = 3.3, len = 14.8
  func W(_ u: Double, _ v: Double) -> (Double, Double) { (ox + u + K * v, oy + v) }   // upright plate coords to the wall
  func wp(_ pts: [(Double, Double)]) -> CGPath { poly(pts.map { W($0.0, $0.1) }) }
  // the plate's outline: an arched top, straight sides, a flat foot
  var arch: [(Double, Double)] = []
  for i in 0...12 { let a = Double.pi * Double(i) / 12; arch.append((-hw * cos(a), hw - hw * sin(a))) }
  let plate = wp([(-hw, len)] + arch + [(hw, len)])
  // its shadow on the wall, just below and to the right
  c.saveGState(); c.translateBy(x: 0.7 * Z, y: 0.7 * Z); fill(c, plate, 0x000000, 0.45); c.restoreGState()
  grad(c, plate, [0x5a5a68, 0x3a3a46, 0x24242c, 0x18181e], W(-hw, 0), W(hw, len))
  // a raised border round it
  var archIn: [(Double, Double)] = []
  for i in 0...12 { let a = Double.pi * Double(i) / 12; archIn.append((-(hw - 0.9) * cos(a), hw - (hw - 0.9) * sin(a) + 0.3)) }
  stroke(c, wp([(-hw + 0.9, len - 0.9)] + archIn + [(hw - 0.9, len - 0.9)]), 0x6a6a7a, 0.9, 0.7)
  // rivets
  for (u, v) in [(-hw + 0.9, len - 0.9), (hw - 0.9, len - 0.9), (-hw + 1.1, 3.0), (hw - 1.1, 3.0)] { let q = W(u, v)
    c.setFillColor(col(0x9a9aaa)); c.fillEllipse(in: CGRect(x: q.0 * Z - 1.3, y: q.1 * Z - 1.3, width: 2.6, height: 2.6)) }
  stroke(c, plate, 0x08080a, 1.6)
  // the torch's glow on the plate
  c.saveGState(); c.addPath(plate); c.clip()
  let gq = W(0, 4.0)
  let glow = CGGradient(colorsSpace: cs, colors: [col(0xff9a30, 0.55), col(0xff6a10, 0.0)] as CFArray, locations: [0, 1])!
  c.drawRadialGradient(glow, startCenter: P(gq.0, gq.1), startRadius: 0, endCenter: P(gq.0, gq.1), endRadius: 4.6 * Z, options: [])
  c.restoreGState()
  // the wooden torch, upright in the wall's plane
  let handle = wp([(-0.75, 5.0), (0.75, 5.0), (0.6, 12.6), (-0.6, 12.6)])
  grad(c, handle, [0xe0a060, 0xa05a24, 0x5a2a0c], W(-0.75, 8), W(0.75, 8))
  stroke(c, handle, 0x1a0c04, 1.0)
  // the iron ring holding it, and its bracket to the plate
  stroke(c, wp([(-1.4, 9.2), (1.4, 9.2), (1.4, 10.4), (-1.4, 10.4)]), 0x0a0a0c, 1.6)
  fill(c, wp([(-1.4, 9.2), (1.4, 9.2), (1.4, 10.4), (-1.4, 10.4)]), 0x6a6a76)
  // pitch-soaked head and the flame
  fill(c, wp([(-0.95, 4.2), (0.95, 4.2), (0.8, 5.6), (-0.8, 5.6)]), 0x2a1a10)
  let flame = CGMutablePath(); let f0 = W(0, 4.6), f1 = W(0.1, 0.9)
  flame.move(to: P(f0.0 - 1.5, f0.1))
  flame.addCurve(to: P(f1.0, f1.1), control1: P(f0.0 - 1.9, f0.1 - 2.4), control2: P(f1.0 - 0.6, f1.1 + 1.8))
  flame.addCurve(to: P(f0.0 + 1.5, f0.1), control1: P(f1.0 + 1.0, f1.1 + 1.6), control2: P(f0.0 + 2.0, f0.1 - 2.2))
  flame.closeSubpath()
  grad(c, flame, [0xfff6b0, 0xffd040, 0xff8a10, 0xd83a04], (f0.0, f0.1), (f1.0, f1.1), [0, 0.3, 0.7, 1])
  let core = CGMutablePath(); core.addEllipse(in: CGRect(x: (f0.0 - 0.6) * Z, y: (f0.1 - 2.0) * Z, width: 1.2 * Z, height: 1.9 * Z))
  fill(c, core, 0xfffbe0, 0.85)
}
save(torch, "720-0")
