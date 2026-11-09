// bookpages.swift - the painted storybook of the game's opening
//
// The opening shows a book (assets/page0.png, 320 x 200) and turns three
// pages: each pastes a brother's portrait (p1a-p3a, 112 x 147) over the
// picture on the left page and a few lines of text (p1b-p3b) over the right.
// The game draws a painted version of each, from assets/hires/, at 4 times
// the size (see hirespage in hires.c).
//
//   swift utility/sprites/bookpages.swift seeds
//       seeds for Draw Things in art/seeds/book/: the book with its words
//       taken out, the village picture, the three portraits and the four
//       illuminated capitals (paintbook.sh paints them)
//   swift utility/sprites/bookpages.swift pack [seed]
//       from art/painted/book/<name>-<seed>.png (default 1987), the painted
//       pages in assets/hires/, with the words set in Apple Chancery
//
// From the repo root.
import CoreGraphics
import CoreText
import Foundation
import ImageIO
import UniformTypeIdentifiers

let Z = 4  // painted pixels per game pixel

struct Rect { let x, y, w, h: Int }

// where things are on the 320 x 200 page, in game pixels
let picture = Rect(x: 34, y: 24, w: 105, h: 147)  // inside the left page's frame
let portraitAt = Rect(x: 32, y: 24, w: 112, h: 147)  // p1a-p3a, frame edges included
let wordsArea = Rect(x: 164, y: 27, w: 134, h: 132)  // all the right page's words
// Inside the frame of the painted book (in painted pixels), where the village
// and the portraits go. Draw Things moves the frame about, so measure it again
// for another painting of the book; it must lie within portraitAt.
let paintedPicture = CGRect(x: 196, y: 101, width: 378, height: 533)  // book-1987

struct Words {
    let file: String  // the game's picture of them, nil for the book itself
    let at: Rect  // where it is pasted
    let cap: String  // the illuminated capital
    let capBox: Rect
    let lines: [String]  // the first beside the capital
}

let pages = [
    Words(file: "page0", at: Rect(x: 0, y: 0, w: 320, h: 200), cap: "O",
          capBox: Rect(x: 171, y: 32, w: 32, h: 26),
          lines: ["nce upon", "a time, there", "lived three", "brothers in a",
                  "small village", "in the land of", "Holm."]),
    Words(file: "p1b", at: Rect(x: 168, y: 29, w: 128, h: 127), cap: "T",
          capBox: Rect(x: 171, y: 29, w: 33, h: 26),
          lines: ["he eldest", "brother, Julian,", "was bravest", "of the three."]),
    Words(file: "p2b", at: Rect(x: 160, y: 29, w: 136, h: 76), cap: "P",
          capBox: Rect(x: 166, y: 34, w: 33, h: 27),
          lines: ["hillip, the", "second brother,", "was lucky and", "clever."]),
    Words(file: "p3b", at: Rect(x: 160, y: 33, w: 136, h: 78), cap: "G",
          capBox: Rect(x: 174, y: 33, w: 27, h: 29),
          lines: ["entle and", "kind was the", "youngest", "brother, Kevin."]),
]
let lineStep = 15  // game pixels from one line to the next
let rightEdge = 294  // of the words, in game pixels
let ink = CGColor(red: 0.42, green: 0.20, blue: 0.05, alpha: 1)

// MARK: images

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

// a canvas drawn on with the origin at the top left, like the game's pages
func canvas(_ w: Int, _ h: Int) -> CGContext {
    let c = CGContext(data: nil, width: w, height: h, bitsPerComponent: 8, bytesPerRow: 0,
                      space: CGColorSpace(name: CGColorSpace.sRGB)!,
                      bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    c.translateBy(x: 0, y: CGFloat(h))
    c.scaleBy(x: 1, y: -1)
    c.interpolationQuality = .high
    return c
}

// draw an image the right way up into a top-left rectangle
func put(_ c: CGContext, _ img: CGImage, _ r: CGRect) {
    c.saveGState()
    c.translateBy(x: r.minX, y: r.maxY)
    c.scaleBy(x: 1, y: -1)
    c.draw(img, in: CGRect(x: 0, y: 0, width: r.width, height: r.height))
    c.restoreGState()
}

func crop(_ img: CGImage, _ r: Rect, _ scale: Int = 1) -> CGImage {
    img.cropping(to: CGRect(x: r.x * scale, y: r.y * scale, width: r.w * scale, height: r.h * scale))!
}

func scaled(_ img: CGImage, _ w: Int, _ h: Int) -> CGImage {
    let c = canvas(w, h)
    put(c, img, CGRect(x: 0, y: 0, width: w, height: h))
    return c.makeImage()!
}

func box(_ r: Rect) -> CGRect {
    CGRect(x: r.x * Z, y: r.y * Z, width: r.w * Z, height: r.h * Z)
}

// MARK: seeds

func seeds() {
    let dir = "art/seeds/book"
    // the book, its words replaced by the clean parchment below them
    let page0 = load("assets/page0.png")
    let c = canvas(320, 200)
    c.interpolationQuality = .none
    put(c, page0, CGRect(x: 0, y: 0, width: 320, height: 200))
    let clean = crop(page0, Rect(x: wordsArea.x, y: 160, w: wordsArea.w, h: 30))
    var y = wordsArea.y
    while y < wordsArea.y + wordsArea.h {
        put(c, clean, CGRect(x: wordsArea.x, y: y, width: wordsArea.w, height: 30))
        y += 30
    }
    let blank = c.makeImage()!
    save(scaled(blank, 1024, 640), "\(dir)/book.png")
    save(scaled(crop(page0, picture), 512, 704), "\(dir)/village.png")
    for (n, name) in ["julian", "phillip", "kevin"].enumerated() {
        let p = load("assets/p\(n + 1)a.png")
        let inside = Rect(x: picture.x - portraitAt.x, y: 0, w: picture.w, h: picture.h)
        save(scaled(crop(p, inside), 512, 704), "\(dir)/\(name).png")
    }
    for w in pages {
        let img = load("assets/\(w.file).png")
        let r = Rect(x: w.capBox.x - w.at.x, y: w.capBox.y - w.at.y, w: w.capBox.w, h: w.capBox.h)
        save(scaled(crop(img, r), 512, 512 * r.h / r.w / 64 * 64), "\(dir)/cap-\(w.cap).png")
    }
}

// MARK: pack

func font(_ size: CGFloat) -> CTFont { CTFontCreateWithName("Apple Chancery" as CFString, size, nil) }

func line(_ s: String, _ size: CGFloat) -> CTLine {
    let attrs: [NSAttributedString.Key: Any] = [
        NSAttributedString.Key(kCTFontAttributeName as String): font(size),
        NSAttributedString.Key(kCTForegroundColorAttributeName as String): ink,
    ]
    return CTLineCreateWithAttributedString(NSAttributedString(string: s, attributes: attrs))
}

func width(_ s: String, _ size: CGFloat) -> CGFloat {
    CGFloat(CTLineGetTypographicBounds(line(s, size), nil, nil, nil))
}

// one size for every page: the largest at which every line fits
func wordSize() -> CGFloat {
    var size: CGFloat = 54  // at most: lines are 60 painted pixels apart
    for w in pages {
        for (i, s) in w.lines.enumerated() {
            let left = i == 0 ? w.capBox.x + w.capBox.w + 1 : w.capBox.x
            while width(s, size) > CGFloat((rightEdge - left) * Z) { size -= 1 }
        }
    }
    return size
}

func write(_ c: CGContext, _ w: Words, _ cap: CGImage, _ size: CGFloat) {
    put(c, cap, box(w.capBox))
    let firstBase = (w.capBox.y + w.capBox.h - 4) * Z
    for (i, s) in w.lines.enumerated() {
        let left = i == 0 ? w.capBox.x + w.capBox.w + 1 : w.capBox.x
        let base = firstBase + i * lineStep * Z
        c.saveGState()
        c.translateBy(x: CGFloat(left * Z), y: CGFloat(base))
        c.scaleBy(x: 1, y: -1)
        c.textPosition = .zero
        CTLineDraw(line(s, size), c)
        c.restoreGState()
    }
}

func pack(_ seed: String) {
    let dir = "art/painted/book"
    func painted(_ name: String) -> CGImage { load("\(dir)/\(name)-\(seed).png") }
    let book = scaled(painted("book"), 320 * Z, 200 * Z)
    let size = wordSize()
    print("words at \(size) points")

    // the book as it opens: the village and the first words
    let c = canvas(320 * Z, 200 * Z)
    put(c, book, CGRect(x: 0, y: 0, width: 320 * Z, height: 200 * Z))
    put(c, painted("village"), paintedPicture)
    write(c, pages[0], painted("cap-O"), size)
    save(c.makeImage()!, "assets/hires/page0.png")

    for (n, name) in ["julian", "phillip", "kevin"].enumerated() {
        let p = canvas(portraitAt.w * Z, portraitAt.h * Z)
        put(p, crop(book, portraitAt, Z), CGRect(x: 0, y: 0, width: portraitAt.w * Z, height: portraitAt.h * Z))
        put(p, painted(name), paintedPicture.offsetBy(dx: CGFloat(-portraitAt.x * Z),
                                                      dy: CGFloat(-portraitAt.y * Z)))
        save(p.makeImage()!, "assets/hires/p\(n + 1)a.png")
    }
    for w in pages.dropFirst() {
        let p = canvas(320 * Z, 200 * Z)
        put(p, book, CGRect(x: 0, y: 0, width: 320 * Z, height: 200 * Z))
        write(p, w, painted("cap-\(w.cap)"), size)
        save(crop(p.makeImage()!, w.at, Z), "assets/hires/\(w.file).png")
    }
}

let args = CommandLine.arguments
switch args.count > 1 ? args[1] : "" {
case "seeds": seeds()
case "pack": pack(args.count > 2 ? args[2] : "1987")
default: print("usage: swift utility/sprites/bookpages.swift seeds | pack [seed]")
}
