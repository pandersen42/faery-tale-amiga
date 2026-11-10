// statusbar.swift - the painted status bar: parchment, compass and letters
//
// The status bar (assets/hiscreen.png, 640 x 57, each pixel shown twice as
// tall as wide) is drawn in the game at 4 x 8 painted pixels to each of its
// own (see hires_words in hires.c). From the paintings paintbar.sh makes in
// art/painted/bar/, this writes into assets/hires/:
//   hiscreen.png      the bar: the parchment scroll and the compass stone
//   compass.png       the compass as drawcompass copies it in (bm1_source)
//   compass-lit.png   the same with every pointer lit (bm2_source); the
//                     game copies in the lit one for the hero's heading
//   amber_9.png/.txt  the letters for the messages (the game's amber font)
//   topaz_8.png/.txt  the letters for the menu buttons (topaz)
//
//   swift utility/sprites/statusbar.swift seeds
//       art/seeds/bar/scroll.png and compass.png for paintbar.sh, cut from
//       the bar barseed.sh makes, at the shape they are shown in
//   swift utility/sprites/statusbar.swift [seed]       (default 1987)
//   swift utility/sprites/statusbar.swift letters
//       only the letters (also used for the title, placards and questions,
//       see hires_typeset in hires.c)
// From the repo root.
import CoreGraphics
import CoreText
import Foundation
import ImageIO
import UniformTypeIdentifiers

let ZX = 4, ZY = 8  // painted pixels to a bar pixel
let barW = 640, barH = 57
// the parts painted, in bar pixels: the scroll and the compass stone
let scroll = CGRect(x: 0, y: 0, width: 428, height: 57)
let stone = CGRect(x: 536, y: 0, width: 104, height: 57)
// where drawcompass puts the compass, and the size of its source bitmaps
let compassAt = CGRect(x: 567, y: 15, width: 48, height: 24)
let sourceW = 64, sourceH = 24

// the letters: the game's font, the font to paint it in, the game font's
// height, and how much of a line's height the painted letters fill (Apple
// Chancery's long tails leave its letters small otherwise)
let fonts: [(game: String, name: String, height: Int, fill: CGFloat)] = [
    ("amber_9", "Apple Chancery", 9, 1.2),
    ("topaz_8", "Palatino-Bold", 8, 0.92),
]

func load(_ path: String) -> CGImage {
    guard let src = CGImageSourceCreateWithURL(URL(fileURLWithPath: path) as CFURL, nil),
          let img = CGImageSourceCreateImageAtIndex(src, 0, nil)
    else { fatalError("can't read \(path)") }
    return img
}

func save(_ img: CGImage, _ path: String) {
    guard let dst = CGImageDestinationCreateWithURL(
        URL(fileURLWithPath: path) as CFURL, UTType.png.identifier as CFString, 1, nil)
    else { fatalError("can't write \(path)") }
    CGImageDestinationAddImage(dst, img, nil)
    CGImageDestinationFinalize(dst)
    print("wrote \(path) (\(img.width) x \(img.height))")
}

// a canvas with its origin at the top left
func canvas(_ w: Int, _ h: Int) -> CGContext {
    let c = CGContext(data: nil, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
                      space: CGColorSpace(name: CGColorSpace.sRGB)!,
                      bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    c.translateBy(x: 0, y: CGFloat(h))
    c.scaleBy(x: 1, y: -1)
    c.interpolationQuality = .high
    return c
}

func put(_ c: CGContext, _ img: CGImage, _ r: CGRect) {
    c.saveGState()
    c.translateBy(x: r.minX, y: r.maxY)
    c.scaleBy(x: 1, y: -1)
    c.draw(img, in: CGRect(x: 0, y: 0, width: r.width, height: r.height))
    c.restoreGState()
}

func painted(_ r: CGRect) -> CGRect {
    CGRect(x: r.minX * CGFloat(ZX), y: r.minY * CGFloat(ZY), width: r.width * CGFloat(ZX),
           height: r.height * CGFloat(ZY))
}

// the pixels of an image, RGBA, top row first
func pixels(_ img: CGImage) -> [UInt8] {
    let c = CGContext(data: nil, width: img.width, height: img.height, bitsPerComponent: 8,
                      bytesPerRow: img.width * 4, space: CGColorSpace(name: CGColorSpace.sRGB)!,
                      bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    c.draw(img, in: CGRect(x: 0, y: 0, width: img.width, height: img.height))
    let p = c.data!.assumingMemoryBound(to: UInt8.self)
    return Array(UnsafeBufferPointer(start: p, count: img.width * img.height * 4))
}

func image(_ px: [UInt8], _ w: Int, _ h: Int) -> CGImage {
    var px = px
    let c = CGContext(data: &px, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
                      space: CGColorSpace(name: CGColorSpace.sRGB)!,
                      bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    return c.makeImage()!
}

if CommandLine.arguments.count > 1 && CommandLine.arguments[1] == "seeds" {
    let plain = load("art/seeds/bar/hiscreen-plain.png")  // rows doubled: as shown
    for (name, part, w, h) in [("scroll", scroll, 1024, 256), ("compass", stone, 512, 576)] {
        let cut = plain.cropping(to: CGRect(x: part.minX, y: part.minY * 2, width: part.width,
                                            height: part.height * 2))!
        let c = canvas(w, h)
        put(c, cut, CGRect(x: 0, y: 0, width: w, height: h))
        save(c.makeImage()!, "art/seeds/bar/\(name).png")
    }
    exit(0)
}
let lettersOnly = CommandLine.arguments.count > 1 && CommandLine.arguments[1] == "letters"
let seed = CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : "1987"

// MARK: the bar
if !lettersOnly {
let W = barW * ZX, H = barH * ZY
let bar = canvas(W, H)
bar.setFillColor(CGColor(red: 0, green: 0, blue: 0, alpha: 1))
bar.fill(CGRect(x: 0, y: 0, width: W, height: H))
put(bar, load("art/painted/bar/scroll-\(seed).png"), painted(scroll))
put(bar, load("art/painted/bar/compass-\(seed).png"), painted(stone))
let barImg = bar.makeImage()!
save(barImg, "assets/hires/hiscreen.png")

// MARK: the compass, plain and lit
// Lit is the plain painting with its red pointers turned green, and orange
// yellow, as the game's colours do (the game copies in only the heading's part).
let cw = Int(compassAt.width) * ZX, ch = Int(compassAt.height) * ZY
let cx0 = Int(compassAt.minX) * ZX, cy0 = Int(compassAt.minY) * ZY
let barPx = pixels(barImg)
var plain = [UInt8](repeating: 0, count: sourceW * ZX * sourceH * ZY * 4)
var lit = plain
let sw = sourceW * ZX
for y in 0..<ch {
    for x in 0..<cw {
        let o = ((cy0 + y) * W + cx0 + x) * 4
        let d = (y * sw + x) * 4
        let r = Double(barPx[o]), g = Double(barPx[o + 1]), b = Double(barPx[o + 2])
        for k in 0..<4 { plain[d + k] = barPx[o + k] }
        let t = max(0, min(1, (r - max(g, b) - 40) / 80))  // how red
        // red and green swap: red becomes green, orange a yellowish green;
        // bright parts lean to yellow
        let bright = max(r, g) / 255
        let nr = g + (r - g) * 0.85 * bright * bright
        let ng = r, nb = b
        lit[d] = UInt8(max(0, min(255, r + (nr - r) * t)))
        lit[d + 1] = UInt8(max(0, min(255, g + (ng - g) * t)))
        lit[d + 2] = UInt8(max(0, min(255, b + (nb - b) * t)))
        lit[d + 3] = barPx[o + 3]
    }
}
save(image(plain, sw, sourceH * ZY), "assets/hires/compass.png")
save(image(lit, sw, sourceH * ZY), "assets/hires/compass-lit.png")
}

// MARK: the letters
// After the 95 characters from 32 to 126, curly quotes, which the game's
// fonts don't have: typeset pages use them for its straight ones.
let extras = ["\u{201C}", "\u{201D}", "\u{2018}", "\u{2019}"]
for f in fonts {
    let cellH = f.height * ZY
    let probe = CTFontCreateWithName(f.name as CFString, 100, nil)
    let perPoint = (CTFontGetAscent(probe) + CTFontGetDescent(probe)) / 100
    let size = CGFloat(cellH) * f.fill / perPoint
    let font = CTFontCreateWithName(f.name as CFString, size, nil)
    let base = Int(CTFontGetAscent(font).rounded()) + 2
    let tall = Int((CTFontGetAscent(font) + CTFontGetDescent(font)).rounded()) + 4
    let margin = Int(size * 0.3)
    var advances: [Int] = []
    var lines: [CTLine] = []
    for s in (32...126).map({ String(UnicodeScalar(UInt8($0))) }) + extras {
        let attrs: [NSAttributedString.Key: Any] = [
            NSAttributedString.Key(kCTFontAttributeName as String): font,
            NSAttributedString.Key(kCTForegroundColorAttributeName as String):
                CGColor(red: 1, green: 1, blue: 1, alpha: 1),
        ]
        let line = CTLineCreateWithAttributedString(NSAttributedString(string: s, attributes: attrs))
        lines.append(line)
        advances.append(Int(CTLineGetTypographicBounds(line, nil, nil, nil).rounded()))
    }
    let cellW = advances.max()! + 2 * margin
    let c = canvas(cellW * lines.count, max(cellH, tall))
    for (i, line) in lines.enumerated() {
        c.saveGState()
        c.translateBy(x: CGFloat(i * cellW + margin), y: CGFloat(base))
        c.scaleBy(x: 1, y: -1)
        c.textPosition = .zero
        CTLineDraw(line, c)
        c.restoreGState()
    }
    save(c.makeImage()!, "assets/hires/\(f.game).png")
    let txt = "\(cellW) \(max(cellH, tall)) \(base) \(margin)\n" + advances.map(String.init).joined(separator: " ") + "\n"
    try! txt.write(toFile: "assets/hires/\(f.game).txt", atomically: true, encoding: .utf8)
    print("wrote assets/hires/\(f.game).txt (\(f.name) at \(Int(size)) points)")
}
