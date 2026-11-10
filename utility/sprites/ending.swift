// ending.swift - the painted ending picture
//
// The game ends on assets/winpic.png (320 x 200): a couple on horseback under
// a tree at sunset, with the words "And they lived..." and "...Happily Ever
// After!". As it plays, the game darkens the sky colour by colour (win_colors
// in fmain2.c); the painted picture follows (see follows_palette in hires.c).
//
//   swift utility/sprites/ending.swift seeds
//       art/seeds/ending/winpic.png: the picture without its words, for
//       Draw Things (paintending.sh)
//   swift utility/sprites/ending.swift pack [seed]
//       from art/painted/ending/winpic-<seed>.png (default 1987):
//       assets/hires/winpic.png, the painting at 4 times the size, and
//       assets/hires/winpic-words.png, the words in Apple Chancery, which stay
//       white while the sky darkens
//
// From the repo root.
import CoreGraphics
import CoreText
import Foundation
import ImageIO
import UniformTypeIdentifiers

let Z = 4
let W = 320, H = 200
let wordColour: (UInt8, UInt8, UInt8) = (0xee, 0xff, 0xff)  // the words' colour in the picture
// where the words are, in the picture's pixels
let wordBoxes = [CGRect(x: 28, y: 10, width: 158, height: 26), CGRect(x: 110, y: 176, width: 195, height: 24)]
// each line: its text, where it starts, its baseline, how wide it is
let lines: [(String, CGFloat, CGFloat, CGFloat)] = [
    ("And they lived\u{2026}", 33, 26, 147),
    ("\u{2026}Happily Ever After!", 116, 189, 182),
]

func load(_ path: String) -> CGImage {
    guard let src = CGImageSourceCreateWithURL(URL(fileURLWithPath: path) as CFURL, nil),
          let img = CGImageSourceCreateImageAtIndex(src, 0, nil)
    else { fatalError("can't read \(path)") }
    return img
}

func save(_ img: CGImage, _ path: String) {
    try? FileManager.default.createDirectory(
        at: URL(fileURLWithPath: path).deletingLastPathComponent(), withIntermediateDirectories: true)
    guard let dst = CGImageDestinationCreateWithURL(
        URL(fileURLWithPath: path) as CFURL, UTType.png.identifier as CFString, 1, nil)
    else { fatalError("can't write \(path)") }
    CGImageDestinationAddImage(dst, img, nil)
    CGImageDestinationFinalize(dst)
    print("wrote \(path) (\(img.width) x \(img.height))")
}

func canvas(_ w: Int, _ h: Int) -> CGContext {
    CGContext(data: nil, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
              space: CGColorSpace(name: CGColorSpace.sRGB)!,
              bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
}

/// RGBA, top row first
func pixels(_ img: CGImage) -> [UInt8] {
    let c = canvas(img.width, img.height)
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

func seeds() {
    var px = pixels(load("assets/winpic.png"))
    func isWord(_ o: Int) -> Bool {
        px[o] == wordColour.0 && px[o + 1] == wordColour.1 && px[o + 2] == wordColour.2
    }
    // each letter's pixel takes the colour of the nearest one to its left
    for box in wordBoxes {
        for y in Int(box.minY)..<Int(box.maxY) {
            for x in Int(box.minX)..<Int(box.maxX) where isWord((y * W + x) * 4) {
                var k = x
                while k > 0 && isWord((y * W + k) * 4) { k -= 1 }
                for c in 0..<3 { px[(y * W + x) * 4 + c] = px[(y * W + k) * 4 + c] }
            }
        }
    }
    let c = canvas(1024, 640)
    c.interpolationQuality = .none
    c.draw(image(px, W, H), in: CGRect(x: 0, y: 0, width: 1024, height: 640))
    save(c.makeImage()!, "art/seeds/ending/winpic.png")
}

func pack(_ seed: String) {
    let pw = W * Z, ph = H * Z
    let c = canvas(pw, ph)
    c.interpolationQuality = .high
    c.draw(load("art/painted/ending/winpic-\(seed).png"), in: CGRect(x: 0, y: 0, width: pw, height: ph))
    // the picture's black edge on the left
    c.setFillColor(CGColor(red: 0, green: 0, blue: 0, alpha: 1))
    c.fill(CGRect(x: 0, y: 0, width: 7 * Z, height: ph))
    save(c.makeImage()!, "assets/hires/winpic.png")

    let words = canvas(pw, ph)
    for (text, x, baseline, width) in lines {
        func line(_ size: CGFloat) -> CTLine {
            let font = CTFontCreateWithName("Apple Chancery" as CFString, size, nil)
            let attrs: [NSAttributedString.Key: Any] = [
                NSAttributedString.Key(kCTFontAttributeName as String): font,
                NSAttributedString.Key(kCTForegroundColorAttributeName as String):
                    CGColor(red: 1, green: 1, blue: 1, alpha: 1),
            ]
            return CTLineCreateWithAttributedString(NSAttributedString(string: text, attributes: attrs))
        }
        // as wide as the game's words
        var size: CGFloat = 100
        while CGFloat(CTLineGetTypographicBounds(line(size), nil, nil, nil)) > width * CGFloat(Z) { size -= 1 }
        words.saveGState()
        words.setShadow(offset: CGSize(width: 0, height: -4), blur: 10,
                        color: CGColor(red: 0, green: 0, blue: 0, alpha: 0.6))
        words.textPosition = CGPoint(x: x * CGFloat(Z), y: CGFloat(ph) - baseline * CGFloat(Z))
        CTLineDraw(line(size), words)
        words.restoreGState()
        print("\"\(text)\" at \(Int(size)) points")
    }
    save(words.makeImage()!, "assets/hires/winpic-words.png")
}

let args = CommandLine.arguments
switch args.count > 1 ? args[1] : "" {
case "seeds": seeds()
case "pack": pack(args.count > 2 ? args[2] : "1987")
default: print("usage: swift utility/sprites/ending.swift seeds | pack [seed]")
}
