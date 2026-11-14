// maptiles.swift - a trial of painted ground for the map (way A in DRAWTHINGS-GRAPHICS.md)
//
// The map is made of 16 x 32 tiles. Each pixel of a tile is sorted by its colour into a kind
// of ground (grass, road, water, sand...) or into "keep" (walls, roofs, trees: anything that
// isn't ground). Draw Things paints each kind once as a large texture; the preview fills every
// ground pixel of the map from its kind's texture at that pixel's place in the world, so
// neighbouring tiles carry on from each other, and blends where one kind meets another. The
// "keep" pixels stay as they are, smoothed.
//
//   swift utility/sprites/maptiles.swift overview <region> <out.png>
//       the whole region, an eighth of the size, with a grid every 8 sectors
//   swift utility/sprites/maptiles.swift colours <region>
//       the colours the region's tiles use, most used first, with the kind each is sorted into
//   swift utility/sprites/maptiles.swift seed <region> <kind> <out.png> [soft]
//       a 1024 x 1024 picture of the region's ground of one kind, for Draw Things; soft blurs it,
//       so Draw Things paints the ground rather than copying the pixels' pattern
//   swift utility/sprites/maptiles.swift seamless <in.png> <out.png> [band]
//       a painted texture made to join itself at its edges, cross-fading a band that wide (256
//       unless given; narrower for busy textures like stones, where the fade shows as a blur)
//   swift utility/sprites/maptiles.swift underlay <top.png> <under.png> <out.png> [lo] [hi]
//       top over under, where top's dark pixels (brightness lo and below, 12 unless given) show
//       under and its bright ones (hi and above, 45) cover it: long grass's blades over grass
//   swift utility/sprites/maptiles.swift calm <in.png> <out.png> [broad] [fine] [like]
//       a texture with its large shapes (swirls, ripples) kept at broad of their strength (0.25
//       unless given) and its small detail at fine (0.6); with like (a picture, or a colour as rrggbb), in its average colour
//   swift utility/sprites/maptiles.swift shrink <in.png> <out.png> <times>
//       a seamless texture made times smaller and tiled times x times, so its detail (cobbles,
//       say) is smaller on the map
//   swift utility/sprites/maptiles.swift tiles <region> <set>
//       how often the region's map uses each tile of one of its sets, most used first
//   swift utility/sprites/maptiles.swift tileat <region> <tx> <ty> <tw> <th>
//       the set and tile number of each world tile in an area
//   swift utility/sprites/maptiles.swift find <region> <set> <tile>
//       the first few world tiles where the region's map uses that tile
//   swift utility/sprites/maptiles.swift tileseed <set> <tile> <out.png>
//       a 512 x 512 seed for painting one tile's thing (a standing stone, a shrub: way C): the
//       tile's pixels that aren't ground, on white, sixteen times the size and softened, 256 x 512
//       in the middle
//   swift utility/sprites/maptiles.swift tilepack <set> <tile> <painting.png> <out.png>
//       a painting of that seed cut back to a 64 x 128 tile for the game (4 to a game pixel): the
//       painting where it isn't white, near where the tile isn't ground; see-through elsewhere, so
//       the painted ground shows there
//   swift utility/sprites/maptiles.swift thingseed <region> <tx> <ty> <tw> <th> <out.png>
//       a 1024 x 1024 seed for painting a whole thing made of tiles (a keep, a house: way B): the
//       pixels of tw x th world tiles from (tx, ty) that aren't ground, on white, as big as fits,
//       in the top left
//   swift utility/sprites/maptiles.swift thingpack <region> <tx> <ty> <tw> <th> <painting.png> <dir> [set-tile | -set-tile...]
//       a painting of that seed cut back into its tiles, 64 x 128 each, as dir/<set>-<tile>.png:
//       the painting where the tile isn't ground, see-through elsewhere; a tile used more than
//       once is cut where it is first used. With set-tile, only those tiles; -set-tile leaves one out
//   swift utility/sprites/maptiles.swift preview <region> <tx> <ty> <tw> <th> <out.png> [original.png]
//       tw x th tiles from tile (tx, ty) of the world at 8 times the size, with the painted
//       ground from art/painted/map/<kind>.png and the painted tiles from art/painted/map/tiles/;
//       and the same place as the game draws it
//
// From the repo root. Regions are numbered as file_index in fmain.c (5 is Bay/City/Farms).
import CoreGraphics
import Foundation
import ImageIO
import UniformTypeIdentifiers

// file_index in fmain.c: the four tile sets, the sectors and the region map
let regions: [Int: ([Int], Int, Int)] = [
    0: ([320, 480, 520, 560], 32, 160), 1: ([320, 360, 400, 440], 32, 160),
    2: ([320, 360, 520, 560], 32, 168), 3: ([320, 360, 400, 440], 32, 168),
    4: ([320, 480, 520, 600], 32, 176), 5: ([320, 280, 240, 200], 32, 176),
    6: ([320, 640, 520, 600], 32, 184), 7: ([320, 280, 240, 200], 32, 184),
    8: ([680, 720, 800, 840], 96, 192), 9: ([680, 760, 800, 840], 96, 192),
]
let Z = 8          // the preview's scale
let TW = 16, TH = 32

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

/// RGBA, top row first
func pixels(_ img: CGImage, _ w: Int? = nil, _ h: Int? = nil) -> [UInt8] {
    let w = w ?? img.width, h = h ?? img.height
    var px = [UInt8](repeating: 0, count: w * h * 4)
    let c = CGContext(data: &px, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
                      space: CGColorSpace(name: CGColorSpace.sRGB)!,
                      bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    c.interpolationQuality = .high
    c.draw(img, in: CGRect(x: 0, y: 0, width: w, height: h))
    return px
}

func image(_ px: [UInt8], _ w: Int, _ h: Int) -> CGImage {
    var px = px
    let c = CGContext(data: &px, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
                      space: CGColorSpace(name: CGColorSpace.sRGB)!,
                      bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    return c.makeImage()!
}

func bytes(_ path: String) -> [UInt8] {
    guard let d = FileManager.default.contents(atPath: path) else { fatalError("can't read \(path)") }
    return [UInt8](d)
}

// MARK: the world

struct World {
    let sets: [[UInt8]]   // four tile sets, RGBA, 16 x 2048 each
    let sector: [UInt8]   // 256 sectors of 16 x 8 tiles
    let map: [UInt8]      // 128 x 32 sectors
    let yreg: Int
    let setNumbers: [Int]

    init(_ region: Int) {
        let (images, sec, reg) = regions[region]!
        setNumbers = images
        sets = images.map { n in
            let img = load(String(format: "assets/image_%03d.png", n))
            // only the top 2048 rows belong to the set
            let full = pixels(img)
            return Array(full[0 ..< TW * 64 * TH * 4])
        }
        sector = bytes(String(format: "assets/sector_%03d.bin", sec))
        map = bytes(String(format: "assets/map_%03d.bin", reg))
        yreg = (region >> 1) << 5
    }

    /// the tile at world tile (x, y), as genmini in fsubs.c finds it
    func tile(_ x: Int, _ y: Int) -> Int {
        let xs = (x >> 4) & 127
        let ys = min(max((y >> 3) - yreg, 0), 31)
        let s = Int(map[(xs + (ys << 7)) & 0xfff])
        return Int(sector[(s << 7) + ((y & 7) << 4) + (x & 15)])
    }

    /// the colour of world pixel (x, y)
    func rgb(_ x: Int, _ y: Int) -> (UInt8, UInt8, UInt8) {
        let t = tile(x / TW, y / TH)
        return rgb(t, x, y)
    }

    /// the colour of tile t at world pixel (x, y)
    func rgb(_ t: Int, _ x: Int, _ y: Int) -> (UInt8, UInt8, UInt8) {
        let set = sets[t >> 6]
        let o = (((t & 63) * TH + y % TH) * TW + x % TW) * 4
        return (set[o], set[o + 1], set[o + 2])
    }
}

func key(_ c: (UInt8, UInt8, UInt8)) -> Int { Int(c.0) << 16 | Int(c.1) << 8 | Int(c.2) }
func hex(_ k: Int) -> String { String(format: "%06x", k) }

// MARK: kinds of ground

/// the kinds of ground, from utility/sprites/mapkinds.txt: lines of "<set>[:<tiles>] <colour> <kind>",
/// where set 0 means any set and tiles is a list like 2-5,17; the most particular line wins. A
/// colour not listed is kept as it is.
let kindsFile = "utility/sprites/mapkinds.txt"
func kkey(_ set: Int, _ tile: Int, _ c: Int) -> Int { set << 40 | (tile + 1) << 32 | c }
func kinds(_ region: Int) -> [Int: String] {
    var out: [Int: String] = [:]
    guard let text = try? String(contentsOfFile: kindsFile, encoding: .utf8) else { return out }
    for line in text.split(separator: "\n") {
        let f = line.split(separator: " ", omittingEmptySubsequences: true).map(String.init)
        // a rule for some rows of a tile ("680:56@0-6") is paintmap.c's alone: the tools sort by
        // tile and colour, so they leave it out
        guard f.count >= 3, !f[0].hasPrefix("#"), !f[0].contains("@") else { continue }
        let st = f[0].split(separator: ":").map(String.init)
        let set = Int(st[0])!, c = Int(f[1], radix: 16)!
        if st.count == 1 { out[kkey(set, -1, c)] = f[2]; continue }
        for part in st[1].split(separator: ",") {
            let r = part.split(separator: "-").map { Int($0)! }
            for t in r[0] ... (r.count > 1 ? r[1] : r[0]) { out[kkey(set, t, c)] = f[2] }
        }
    }
    return out
}
func kind(_ k: [Int: String], _ set: Int, _ tile: Int, _ c: Int) -> String? {
    k[kkey(set, tile, c)] ?? k[kkey(set, -1, c)] ?? k[kkey(0, -1, c)]
}

extension World {
    /// the kind of ground at world pixel (x, y), or nil
    func kind(_ k: [Int: String], _ x: Int, _ y: Int) -> String? {
        let t = tile(x / TW, y / TH)
        return maptiles.kind(k, setNumbers[t >> 6], t & 63, key(rgb(t, x, y)))
    }
}

// MARK: modes

/// a tile's pixels that aren't ground (true), sorted as the game's kinds sort them
func thingMask(_ set: Int, _ tile: Int) -> ([Bool], [UInt8]) {
    let img = pixels(load(String(format: "assets/image_%03d.png", set)))
    let k = kinds(0)
    var mask = [Bool](repeating: false, count: TW * TH)
    var px = [UInt8](repeating: 0, count: TW * TH * 4)
    for y in 0 ..< TH {
        for x in 0 ..< TW {
            let o = ((tile * TH + y) * TW + x) * 4
            let c = key((img[o], img[o + 1], img[o + 2]))
            let kd = kind(k, set, tile, c)
            mask[y * TW + x] = kd == nil || kd == "keep"
            for i in 0 ..< 4 { px[(y * TW + x) * 4 + i] = img[o + i] }
        }
    }
    // a few pixels on their own (flecks in the grass) are ground, as the game's painted ground
    // takes them: only groups of four or more touching pixels (diagonals too) are the thing
    var group = [Int](repeating: -1, count: TW * TH)
    for start in 0 ..< TW * TH where mask[start] && group[start] < 0 {
        var stack = [start], members: [Int] = []
        group[start] = start
        while let c = stack.popLast() {
            members.append(c)
            let x = c % TW, y = c / TW
            for yy in max(y - 1, 0) ... min(y + 1, TH - 1) {
                for xx in max(x - 1, 0) ... min(x + 1, TW - 1) where mask[yy * TW + xx] && group[yy * TW + xx] < 0 {
                    group[yy * TW + xx] = start; stack.append(yy * TW + xx)
                }
            }
        }
        if members.count < 4 { for m in members { mask[m] = false } }
    }
    return (mask, px)
}

func tileseed(_ set: Int, _ tile: Int, _ out: String) {
    let (mask, px) = thingMask(set, tile)
    // eight times, white where the tile is ground
    let f = 8, w = TW * f, h = TH * f
    var big = [UInt8](repeating: 255, count: w * h * 4)
    for y in 0 ..< h {
        for x in 0 ..< w {
            let s = (y / f) * TW + x / f
            guard mask[s] else { continue }
            for i in 0 ..< 3 { big[(y * w + x) * 4 + i] = px[s * 4 + i] }
        }
    }
    // softened up to 256 x 512, in the middle of 512 x 512 white
    let soft = pixels(image(big, w, h), 256, 512)
    var seed = [UInt8](repeating: 255, count: 512 * 512 * 4)
    for y in 0 ..< 512 {
        for x in 0 ..< 256 {
            for i in 0 ..< 4 { seed[(y * 512 + x + 128) * 4 + i] = soft[(y * 256 + x) * 4 + i] }
        }
    }
    save(image(seed, 512, 512), out)
}

func tilepack(_ set: Int, _ tile: Int, _ painting: String, _ out: String) {
    let (mask, _) = thingMask(set, tile)
    let p = load(painting)
    // the middle half, where the seed's tile was, at 4 to a game pixel
    let crop = p.cropping(to: CGRect(x: p.width / 4, y: 0, width: p.width / 2, height: p.height))!
    let W = TW * 4, H = TH * 4
    let col = pixels(crop, W, H)
    // where the thing may be: its outline grown by two game pixels, since the painting drifts a
    // little, with the edge fading inwards
    let grow = 2
    var near = [Bool](repeating: false, count: TW * TH)
    for y in 0 ..< TH {
        for x in 0 ..< TW where mask[y * TW + x] {
            for yy in max(y - grow, 0) ... min(y + grow, TH - 1) {
                for xx in max(x - grow, 0) ... min(x + grow, TW - 1) { near[yy * TW + xx] = true }
            }
        }
    }
    var a = [Double](repeating: 0, count: W * H)
    for y in 0 ..< H {
        for x in 0 ..< W where near[(y / 4) * TW + x / 4] {
            var n = 0, t = 0
            for yy in max(y - 2, 0) ... min(y + 2, H - 1) {
                for xx in max(x - 2, 0) ... min(x + 2, W - 1) {
                    t += 1; if near[(yy / 4) * TW + xx / 4] { n += 1 }
                }
            }
            // and within that, the painting itself: its white background is see-through
            let o = (y * W + x) * 4
            let lo = Double(min(col[o], col[o + 1], col[o + 2]))
            let paint = max(0, min(1, (246 - lo) / 40))
            a[y * W + x] = min(1, Double(n) / Double(t) * 1.6) * paint
        }
    }
    // a pixel tighter, so no white from the painting's edges shows
    let before = a
    for y in 0 ..< H {
        for x in 0 ..< W where before[y * W + x] > 0 {
            for yy in max(y - 1, 0) ... min(y + 1, H - 1) {
                for xx in max(x - 1, 0) ... min(x + 1, W - 1) { a[y * W + x] = min(a[y * W + x], before[yy * W + xx]) }
            }
        }
    }
    // a soft shadow of the thing's shape, down and to the left as the game's shadows fall, under
    // it: see-through black, so the ground under it is darker
    var sh = [Double](repeating: 0, count: W * H)
    let dx = -10, dy = 4
    for y in 0 ..< H {
        for x in 0 ..< W {
            let sx = x - dx, sy = y - dy
            if sx >= 0, sx < W, sy >= 0, sy < H { sh[y * W + x] = a[sy * W + sx] }
        }
    }
    for _ in 0 ..< 3 {   // a 7 x 7 box blur, three times
        var t = sh
        for y in 0 ..< H {
            for x in 0 ..< W {
                var sum = 0.0, n = 0.0
                for yy in max(y - 3, 0) ... min(y + 3, H - 1) {
                    for xx in max(x - 3, 0) ... min(x + 3, W - 1) { sum += sh[yy * W + xx]; n += 1 }
                }
                t[y * W + x] = sum / n
            }
        }
        sh = t
    }
    var px = [UInt8](repeating: 0, count: W * H * 4)
    for i in 0 ..< W * H {
        // the shadow's share where the thing doesn't cover it, fading out over the last eight
        // pixels to the tile's edges, so it doesn't stop in a straight line there
        let ex = min(i % W, W - 1 - i % W), ey = min(i / W, H - 1 - i / W)
        let edge = min(1, Double(min(ex, ey)) / 8)
        let s = sh[i] * 0.6 * edge * edge * (3 - 2 * edge) * (1 - a[i])
        let alpha = a[i] + s
        for c in 0 ..< 3 { px[i * 4 + c] = UInt8(Double(col[i * 4 + c]) * a[i]) }
        px[i * 4 + 3] = UInt8(min(1, alpha) * 255)
    }
    save(image(px, W, H), out)
}

// MARK: whole things made of tiles (way B)

/// the pixels of an area of the world that aren't ground: a building, a tower. The area is tw x th
/// tiles from world tile (tx, ty); the mask has a game pixel's border of ground round it
func areaMask(_ w: World, _ tx: Int, _ ty: Int, _ tw: Int, _ th: Int) -> ([Bool], [UInt8], Int, Int) {
    let k = kinds(0)
    let W = tw * TW, H = th * TH
    var mask = [Bool](repeating: false, count: W * H)
    var px = [UInt8](repeating: 255, count: W * H * 4)
    for y in 0 ..< H {
        for x in 0 ..< W {
            let wx = tx * TW + x, wy = ty * TH + y
            let kd = w.kind(k, wx, wy)
            let c = w.rgb(wx, wy)
            mask[y * W + x] = kd == nil || kd == "keep"
            px[(y * W + x) * 4] = c.0; px[(y * W + x) * 4 + 1] = c.1; px[(y * W + x) * 4 + 2] = c.2
        }
    }
    // THINGMASK=file: the thing's outline drawn by hand, W x H, dark where it is the thing, for a
    // thing in the same colours as the ground round it (a table on a floor of its browns) or
    // against a wall that isn't ground
    if let f = ProcessInfo.processInfo.environment["THINGMASK"], !f.isEmpty {
        let m = pixels(load(f), W, H)
        for i in 0 ..< W * H { mask[i] = Int(m[i * 4]) + Int(m[i * 4 + 1]) + Int(m[i * 4 + 2]) < 384 }
        return (mask, px, W, H)
    }
    // flecks in the grass (fewer than four touching pixels) are ground
    var seen = [Bool](repeating: false, count: W * H)
    for start in 0 ..< W * H where mask[start] && !seen[start] {
        var stack = [start], members: [Int] = []
        seen[start] = true
        while let c = stack.popLast() {
            members.append(c)
            let x = c % W, y = c / W
            for yy in max(y - 1, 0) ... min(y + 1, H - 1) {
                for xx in max(x - 1, 0) ... min(x + 1, W - 1) where mask[yy * W + xx] && !seen[yy * W + xx] {
                    seen[yy * W + xx] = true; stack.append(yy * W + xx)
                }
            }
        }
        if members.count < 4 { for m in members { mask[m] = false } }
    }
    return (mask, px, W, H)
}

/// the scale of an area's seed: as many seed pixels to a game pixel as fit it in 1024 x 1024
func areaScale(_ W: Int, _ H: Int) -> Double { 1024 / Double(max(W, H)) }

func thingseed(_ region: Int, _ tx: Int, _ ty: Int, _ tw: Int, _ th: Int, _ out: String) {
    let w = World(region)
    let (mask, px, W, H) = areaMask(w, tx, ty, tw, th)
    // eight times, white where it is ground, then softened to its size in the seed
    let f = 8
    var big = [UInt8](repeating: 255, count: W * f * H * f * 4)
    for y in 0 ..< H * f {
        for x in 0 ..< W * f {
            let s = (y / f) * W + x / f
            guard mask[s] else { continue }
            for i in 0 ..< 3 { big[(y * W * f + x) * 4 + i] = px[s * 4 + i] }
        }
    }
    let sc = areaScale(W, H)
    let sw = Int(Double(W) * sc), sh = Int(Double(H) * sc)
    let soft = pixels(image(big, W * f, H * f), sw, sh)
    var seed = [UInt8](repeating: 255, count: 1024 * 1024 * 4)
    for y in 0 ..< sh {
        for x in 0 ..< sw {
            for i in 0 ..< 4 { seed[(y * 1024 + x) * 4 + i] = soft[(y * sw + x) * 4 + i] }
        }
    }
    save(image(seed, 1024, 1024), out)
}

/// a painting of an area's seed cut back into its tiles, each 64 x 128 as painttiles.sh makes them,
/// into dir/<set>-<tile>.png: the painting where the tile isn't ground, see-through elsewhere. A
/// tile used more than once in the area is cut where it is first used; with only, just those tiles
/// (as set-tile); tiles named in skip are left out
func thingpack(_ region: Int, _ tx: Int, _ ty: Int, _ tw: Int, _ th: Int, _ painting: String,
               _ dir: String, only: Set<String>, skip: Set<String>) {
    let w = World(region)
    var (mask, orig, W, H) = areaMask(w, tx, ty, tw, th)
    // with an outline drawn by hand, the tile's other pixels that aren't ground (a floor's grid
    // lines, the brown strip along a wall) are kept as the game draws them, not painted over with
    // the ground under a painted tile
    var keepOrig = [Bool](repeating: false, count: W * H)
    if let f = ProcessInfo.processInfo.environment["THINGMASK"], !f.isEmpty {
        let k = kinds(0)
        for y in 0 ..< H { for x in 0 ..< W {
            let kd = w.kind(k, tx * TW + x, ty * TH + y)
            keepOrig[y * W + x] = (kd == nil || kd == "keep") && !mask[y * W + x]
        } }
    }
    // and behind the painting, where the thing stands on what isn't ground (a torch on a wall),
    // the colour of the nearest pixel round it that isn't the thing, so the pixel art of the
    // thing doesn't show where the painting doesn't quite cover its outline
    var behind = [Int](repeating: -1, count: W * H)
    if keepOrig.contains(true) {
        var queue: [Int] = [], head = 0
        for i in 0 ..< W * H where keepOrig[i] { behind[i] = i; queue.append(i) }
        let k = kinds(0)
        while head < queue.count {
            let i = queue[head]; head += 1
            let x = i % W, y = i / W
            for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
                let xx = x + dx, yy = y + dy
                guard xx >= 0, xx < W, yy >= 0, yy < H else { continue }
                let n = yy * W + xx
                guard behind[n] < 0, mask[n] else { continue }
                let kd = w.kind(k, tx * TW + xx, ty * TH + yy)
                guard kd == nil || kd == "keep" else { continue }
                behind[n] = behind[i]; queue.append(n)
            }
        }
        for i in 0 ..< W * H where keepOrig[i] { behind[i] = -1 }
    }
    // THINGGROW=n grows the thing's outline by n game pixels, for things of thin lines (a
    // railing's bars) whose painting doesn't land exactly on the pixels; white in the painting
    // stays see-through, so only the painted thing shows in the grown part
    if let g = Int(ProcessInfo.processInfo.environment["THINGGROW"] ?? ""), g > 0 {
        var grown = mask
        for y in 0 ..< H { for x in 0 ..< W where mask[y * W + x] {
            for yy in max(y - g, 0) ... min(y + g, H - 1) { for xx in max(x - g, 0) ... min(x + g, W - 1) { grown[yy * W + xx] = true } }
        } }
        mask = grown
    }
    let sc = areaScale(W, H)
    let p = load(painting)
    // the painting at 4 to a game pixel, where the seed's area was
    let ps = Double(p.width) / 1024
    let crop = p.cropping(to: CGRect(x: 0, y: 0, width: Double(W) * sc * ps, height: Double(H) * sc * ps))!
    let PW = W * 4, PH = H * 4
    var col = pixels(crop, PW, PH)
    // THINGFIT=1: the painted thing, wherever Draw Things put it and however big, stretched onto
    // the bounds of the thing's outline (a lone thing on white tends to be re-centred and shrunk)
    if ProcessInfo.processInfo.environment["THINGFIT"] == "1" {
        let all = pixels(p)
        var x0 = p.width, y0 = p.height, x1 = -1, y1 = -1
        for y in 0 ..< p.height { for x in 0 ..< p.width {
            let o = (y * p.width + x) * 4
            if min(all[o], all[o + 1], all[o + 2]) < 215 { x0 = min(x0, x); x1 = max(x1, x); y0 = min(y0, y); y1 = max(y1, y) }
        } }
        var mx0 = W, my0 = H, mx1 = -1, my1 = -1
        for y in 0 ..< H { for x in 0 ..< W where mask[y * W + x] { mx0 = min(mx0, x); mx1 = max(mx1, x); my0 = min(my0, y); my1 = max(my1, y) } }
        if x1 >= x0 && mx1 >= mx0 {
            let thing = p.cropping(to: CGRect(x: x0, y: y0, width: x1 - x0 + 1, height: y1 - y0 + 1))!
            var buf = [UInt8](repeating: 255, count: PW * PH * 4)
            let ctx = CGContext(data: &buf, width: PW, height: PH, bitsPerComponent: 8, bytesPerRow: PW * 4,
                                space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
            ctx.interpolationQuality = .high
            // CoreGraphics counts y up from the bottom
            ctx.draw(thing, in: CGRect(x: mx0 * 4, y: PH - (my1 + 1) * 4, width: (mx1 - mx0 + 1) * 4, height: (my1 - my0 + 1) * 4))
            col = buf
            print("fitted the painting's \(x1 - x0 + 1) x \(y1 - y0 + 1) onto the outline's \(mx1 - mx0 + 1) x \(my1 - my0 + 1) game pixels")
        }
    }
    let trimSet = Int(ProcessInfo.processInfo.environment["THINGTRIM"] ?? "")
    let trim = max(1, trimSet ?? 1), trimAll = trimSet != nil
    // THINGCLEAR=1: where the painting doesn't cover its outline (the gaps in a straw bed's
    // ragged fringe), see-through to the painted floor rather than filled with the pixel art's
    // colours round it; for a thing lying on a floor whose colours are a kind (kinds.txt)
    let clear = ProcessInfo.processInfo.environment["THINGCLEAR"] == "1"
    var done = Set<String>()
    for j in 0 ..< th {
        for i in 0 ..< tw {
            let t = w.tile(tx + i, ty + j)
            let name = "\(w.setNumbers[t >> 6])-\(t & 63)"
            if done.contains(name) || skip.contains(name) || (!only.isEmpty && !only.contains(name)) { continue }
            // a tile with only a sprinkling of such pixels (speckles at the edge of the grass) isn't
            // part of the thing: its painting would show wherever the tile is used
            var count = 0
            for y in 0 ..< TH { for x in 0 ..< TW where mask[(j * TH + y) * W + i * TW + x] { count += 1 } }
            print("\(name): \(count) of \(TW * TH)")
            guard count >= TW * TH / 16 else { continue }
            done.insert(name)
            // how much of the 5 x 5 round each pixel is the thing (a soft edge a game pixel wide,
            // across the tile's edges too), and within that, where the painting isn't white: it
            // sits a little inside the pixel art's outline in places
            var al = [Double](repeating: 0, count: 64 * 128)
            for y in 0 ..< 128 {
                for x in 0 ..< 64 {
                    let ax = i * 64 + x, ay = j * 128 + y
                    var n = 0, tot = 0
                    for yy in max(ay - 2, 0) ... min(ay + 2, PH - 1) {
                        for xx in max(ax - 2, 0) ... min(ax + 2, PW - 1) {
                            tot += 1; if mask[(yy / 4) * W + xx / 4] { n += 1 }
                        }
                    }
                    let inside = mask[(ay / 4) * W + ax / 4] ? max(0.5, Double(n) / Double(tot)) : Double(n) / Double(tot) * 0.5
                    let o = (ay * PW + ax) * 4
                    let lo = Double(min(col[o], col[o + 1], col[o + 2]))
                    al[y * 64 + x] = inside * max(0, min(1, (246 - lo) / 40))
                }
            }
            // a pixel tighter where it meets the white, so none of it shows; THINGTRIM=n trims n
            // (a quarter of a game pixel each) all round, opaque pixels too, for a painting whose
            // edges blend into the white as a pale rim (ChatGPT's forest roots)
            var out = [UInt8](repeating: 0, count: 64 * 128 * 4)
            for y in 0 ..< 128 {
                for x in 0 ..< 64 {
                    var a = al[y * 64 + x]
                    if a < 1 || trimAll {
                        for yy in max(y - trim, 0) ... min(y + trim, 127) { for xx in max(x - trim, 0) ... min(x + trim, 63) { a = min(a, al[yy * 64 + xx]) } }
                    }
                    let o = ((j * 128 + y) * PW + i * 64 + x) * 4, q = (y * 64 + x) * 4
                    let g = (j * TH + y / 4) * W + i * TW + x / 4
                    if !clear && (keepOrig[g] || behind[g] >= 0) {
                        let b = keepOrig[g] ? g : behind[g]
                        for c in 0 ..< 3 { out[q + c] = UInt8(Double(col[o + c]) * a + Double(orig[b * 4 + c]) * (1 - a)) }
                        out[q + 3] = 255
                    } else {
                        for c in 0 ..< 3 { out[q + c] = UInt8(Double(col[o + c]) * a) }
                        out[q + 3] = UInt8(a * 255)
                    }
                }
            }
            save(image(out, 64, 128), "\(dir)/\(name).png")
        }
    }
}

/// how often each tile of one set is used in the region
func tiles(_ region: Int, _ set: Int) {
    let w = World(region)
    guard let slot = w.setNumbers.firstIndex(of: set) else { fatalError("set \(set) isn't in region \(region)") }
    var n = [Int](repeating: 0, count: 64)
    // two outdoor regions share each map file, one in each half; indoors share all of it
    let half = region > 7 ? 0 ..< 128 : (region & 1) * 64 ..< (region & 1) * 64 + 64
    for ys in 0 ..< 32 { for xs in half {
        let s = Int(w.map[xs + (ys << 7)])
        for i in 0 ..< 128 { let t = Int(w.sector[(s << 7) + i]); if t >> 6 == slot { n[t & 63] += 1 } }
    } }
    for t in n.indices.sorted(by: { n[$0] > n[$1] }) where n[t] > 0 { print(t, n[t]) }
}

func overview(_ region: Int, _ out: String) {
    let w = World(region)
    let tw = region > 7 ? 2048 : 1024, th = 256   // the region in tiles (indoors, the whole map)
    let y0 = w.yreg * 8
    let W = tw * TW / 8, H = th * TH / 8
    var px = [UInt8](repeating: 255, count: W * H * 4)
    for y in 0 ..< H {
        for x in 0 ..< W {
            let wx = (region > 7 ? 0 : 64 * 16 * TW * (region & 1)) + x * 8 + 4
            let c = w.rgb(wx, (y0 * TH) + y * 8 + 4)
            let o = (y * W + x) * 4
            let grid = (x % (16 * TW) == 0) || (y % (8 * TH) == 0)
            px[o] = grid ? 255 : c.0; px[o + 1] = grid ? 0 : c.1; px[o + 2] = grid ? 0 : c.2
        }
    }
    save(image(px, W, H), out)
    print("tile (0, 0) of the picture is world tile (\(region > 7 ? 0 : (region & 1) * 1024), \(y0)); each red square is 8 x 8 sectors... no, 1 sector (16 x 8 tiles)")
}

func colours(_ region: Int) {
    let w = World(region)
    let k = kinds(region)
    var count: [Int: Int] = [:]
    let x0 = region > 7 ? 0 : (region & 1) * 1024 * TW, y0 = w.yreg * 8 * TH
    let span = region > 7 ? 2048 : 1024
    let (images, _, _) = regions[region]!
    for y in stride(from: y0, to: y0 + 256 * TH, by: 2) {
        for x in stride(from: x0, to: x0 + span * TW, by: 2) {
            let t = w.tile(x / TW, y / TH)
            count[key(w.rgb(t, x, y)) | t << 24, default: 0] += 1
        }
    }
    let total = count.values.reduce(0, +)
    var bySet: [String: Int] = [:]
    for (c, n) in count {
        let set = images[c >> 30], kd = kind(k, set, (c >> 24) & 63, c & 0xffffff) ?? "keep"
        bySet["\(set) \(hex(c & 0xffffff)) \(kd)", default: 0] += n
    }
    for (s, n) in bySet.sorted(by: { $0.value > $1.value }) where n * 10000 >= total {
        print(s, String(format: "%5.2f%%", Double(n) * 100 / Double(total)))
    }
}

/// a 1024 x 1024 seed: the region's largest patch of this kind, its other pixels in the kind's
/// most common colour
func seed(_ region: Int, _ kind: String, _ out: String, soft: Bool = false) {
    let w = World(region)
    let k = kinds(region)
    // outdoors, each region is one half of its map; indoors, the whole map
    let x0 = region > 7 ? 0 : (region & 1) * 1024 * TW, y0 = w.yreg * 8 * TH
    let span = region > 7 ? 2048 : 1024
    // the 128 x 128 square (8 x 4 tiles) with the most of this kind
    var best = (0, 0, -1)
    var count: [Int: Int] = [:]
    for ty in stride(from: 0, to: 256 - 4, by: 2) {
        for tx in stride(from: 0, to: span - 8, by: 4) {
            var n = 0
            for y in stride(from: 0, to: 128, by: 4) {
                for x in stride(from: 0, to: 128, by: 4) {
                    let wx = x0 + tx * TW + x, wy = y0 + ty * TH + y
                    if w.kind(k, wx, wy) == kind { n += 1; count[key(w.rgb(wx, wy)), default: 0] += 1 }
                }
            }
            if n > best.2 { best = (tx, ty, n) }
        }
    }
    let common = count.max(by: { $0.value < $1.value })!.key
    var px = [UInt8](repeating: 255, count: 128 * 128 * 4)
    for y in 0 ..< 128 {
        for x in 0 ..< 128 {
            let wx = x0 + best.0 * TW + x, wy = y0 + best.1 * TH + y
            var c = w.rgb(wx, wy)
            if w.kind(k, wx, wy) != kind { c = (UInt8(common >> 16), UInt8((common >> 8) & 255), UInt8(common & 255)) }
            let o = (y * 128 + x) * 4
            px[o] = c.0; px[o + 1] = c.1; px[o + 2] = c.2
        }
    }
    let c = CGContext(data: nil, width: 1024, height: 1024, bitsPerComponent: 8, bytesPerRow: 4096,
                      space: CGColorSpace(name: CGColorSpace.sRGB)!,
                      bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    if soft {
        // blurred, so Draw Things paints the ground rather than copying the pixels' pattern
        for _ in 0 ..< 3 {
            let a = px
            for y in 0 ..< 128 {
                for x in 0 ..< 128 {
                    for ch in 0 ..< 3 {
                        var t = 0
                        for d in -1 ... 1 {
                            t += Int(a[(y * 128 + (x + d + 128) % 128) * 4 + ch])
                            t += Int(a[(((y + d + 128) % 128) * 128 + x) * 4 + ch])
                        }
                        px[(y * 128 + x) * 4 + ch] = UInt8(t / 6)
                    }
                }
            }
        }
    }
    c.interpolationQuality = soft ? .high : .none
    c.draw(image(px, 128, 128), in: CGRect(x: 0, y: 0, width: 1024, height: 1024))
    save(c.makeImage()!, out)
    print("from world tile (\((x0 / TW) + best.0), \((y0 / TH) + best.1))")
}

/// the painting at (1024 + k) square, its last k columns faded into its first and then the same
/// for rows: 1024 x 1024 that joins itself at its edges with no seam anywhere
func seamless(_ inp: String, _ out: String, _ k: Int = 256) {
    let n = 1024, m = n + k
    let a = pixels(load(inp), m, m)
    func fade(_ i: Int) -> Double {
        let t = Double(i) / Double(k)
        return t * t * (3 - 2 * t)
    }
    // columns: x < k is a[x] faded in from a[x + n], which carries on from a[n - 1] at the end
    var b = [Double](repeating: 0, count: m * n * 3)
    for y in 0 ..< m {
        for x in 0 ..< n {
            let w = x < k ? fade(x) : 1
            for c in 0 ..< 3 {
                b[(y * n + x) * 3 + c] = Double(a[(y * m + x) * 4 + c]) * w
                    + (x < k ? Double(a[(y * m + x + n) * 4 + c]) * (1 - w) : 0)
            }
        }
    }
    var px = [UInt8](repeating: 255, count: n * n * 4)
    for y in 0 ..< n {
        let w = y < k ? fade(y) : 1
        for x in 0 ..< n {
            for c in 0 ..< 3 {
                let v = b[(y * n + x) * 3 + c] * w + (y < k ? b[((y + n) * n + x) * 3 + c] * (1 - w) : 0)
                px[(y * n + x) * 4 + c] = UInt8(min(max(v.rounded(), 0), 255))
            }
        }
    }
    save(image(px, n, n), out)
}

/// smaller and tiled, so the detail is smaller
func shrink(_ inp: String, _ out: String, _ t: Int) {
    let n = 1024, m = n / t
    let a = pixels(load(inp), m, m)
    var px = [UInt8](repeating: 255, count: n * n * 4)
    for y in 0 ..< n {
        for x in 0 ..< n {
            let o = (y * n + x) * 4, s = ((y % m) * m + x % m) * 4
            for c in 0 ..< 3 { px[o + c] = a[s + c] }
        }
    }
    save(image(px, n, n), out)
}

/// top over under, where top's dark pixels let under show through
func underlay(_ top: String, _ under: String, _ out: String, _ lo: Double, _ hi: Double) {
    let n = 1024
    let t = pixels(load(top), n, n), u = pixels(load(under), n, n)
    var px = t
    for o in stride(from: 0, to: n * n * 4, by: 4) {
        let l = 0.3 * Double(t[o]) + 0.59 * Double(t[o + 1]) + 0.11 * Double(t[o + 2])
        let x = min(max((l - lo) / (hi - lo), 0), 1)
        let w = x * x * (3 - 2 * x)
        for c in 0 ..< 3 { px[o + c] = UInt8(Double(t[o + c]) * w + Double(u[o + c]) * (1 - w)) }
        px[o + 3] = 255
    }
    save(image(px, n, n), out)
}

/// a box blur of radius r, three times over, wrapping round the edges; on n x n values per channel
func blur(_ v: [Double], _ n: Int, _ r: Int) -> [Double] {
    var a = v, b = v
    for _ in 0 ..< 3 {
        for pass in 0 ..< 2 {
            for i in 0 ..< n {
                for c in 0 ..< 3 {
                    func at(_ j: Int) -> Int {
                        let j = (j % n + n) % n
                        return (pass == 0 ? i * n + j : j * n + i) * 3 + c
                    }
                    var sum = 0.0
                    for j in -r ... r { sum += a[at(j)] }
                    for j in 0 ..< n {
                        b[at(j)] = sum / Double(2 * r + 1)
                        sum += a[at(j + r + 1)] - a[at(j - r)]
                    }
                }
            }
            swap(&a, &b)
        }
    }
    return a
}

/// the large shapes made fainter, and the detail a little
func calm(_ inp: String, _ out: String, _ broad: Double, _ fine: Double, _ like: String? = nil) {
    let n = 1024
    let p = pixels(load(inp), n, n)
    var v = [Double](repeating: 0, count: n * n * 3)
    for i in 0 ..< n * n { for c in 0 ..< 3 { v[i * 3 + c] = Double(p[i * 4 + c]) } }
    let low = blur(v, n, 24)
    var mean = [0.0, 0.0, 0.0]
    for i in 0 ..< n * n { for c in 0 ..< 3 { mean[c] += v[i * 3 + c] / Double(n * n) } }
    var target = mean
    if let like, like.count == 6, let k = Int(like, radix: 16) {
        target = [Double(k >> 16), Double(k >> 8 & 255), Double(k & 255)]
    } else if let like {
        let q = pixels(load(like), n, n)
        target = [0, 0, 0]
        for i in 0 ..< n * n { for c in 0 ..< 3 { target[c] += Double(q[i * 4 + c]) / Double(n * n) } }
    }
    var px = p
    for i in 0 ..< n * n {
        for c in 0 ..< 3 {
            let o = target[c] + (low[i * 3 + c] - mean[c]) * broad + (v[i * 3 + c] - low[i * 3 + c]) * fine
            px[i * 4 + c] = UInt8(min(max(o, 0), 255))
        }
        px[i * 4 + 3] = 255
    }
    save(image(px, n, n), out)
}

func preview(_ region: Int, _ tx: Int, _ ty: Int, _ tw: Int, _ th: Int, _ out: String, _ orig: String?) {
    let w = World(region)
    let k = kinds(region)
    let names = Array(Set(k.values)).sorted()
    var tex: [String: [UInt8]] = [:]
    for n in names {
        let p = "\(ProcessInfo.processInfo.environment["MAPTEX"] ?? "art/painted/map")/\(n).png"
        if FileManager.default.fileExists(atPath: p) { tex[n] = pixels(load(p), 1024, 1024) }
    }
    // a kind written a>b: b's texture, darker as a's colour is darker than b's, as paintmap.c does
    // (an a^b kind has no texture here, so the preview shows its pixels as the game draws them,
    // without the grain paintmap.c's paint_grain gives them)
    func colour(_ n: String) -> Int? { k.first(where: { $0.value == n }).map { $0.key & 0xffffff } }
    for n in names where n.contains(">") {
        let b = String(n.split(separator: ">")[1])
        let p = "\(ProcessInfo.processInfo.environment["MAPTEX"] ?? "art/painted/map")/\(b).png"
        guard FileManager.default.fileExists(atPath: p), let ca = colour(n), let cb = colour(b) else { continue }
        var t = pixels(load(p), 1024, 1024)
        func lum(_ c: Int) -> Double {
            0.3 * Double(c >> 16 & 255) + 0.59 * Double(c >> 8 & 255) + 0.11 * Double(c & 255)
        }
        let f = [Double](repeating: (lum(ca) + 8) / (lum(cb) + 8), count: 3)
        for o in stride(from: 0, to: t.count, by: 4) {
            for c in 0 ..< 3 { t[o + c] = UInt8(min(Double(t[o + c]) * f[c], 255)) }
        }
        tex[n] = t
    }
    let gw = tw * TW, gh = th * TH          // game pixels
    let W = gw * Z, H = gh * Z
    let x0 = tx * TW, y0 = ty * TH
    // each game pixel's kind (-1: keep) and colour
    var kind = [Int](repeating: -1, count: gw * gh)
    var col = [Double](repeating: 0, count: gw * gh * 3)
    for y in 0 ..< gh {
        for x in 0 ..< gw {
            let c = w.rgb(x0 + x, y0 + y)
            if let n = w.kind(k, x0 + x, y0 + y), tex[n] != nil { kind[y * gw + x] = names.firstIndex(of: n)! }
            col[(y * gw + x) * 3] = Double(c.0); col[(y * gw + x) * 3 + 1] = Double(c.1)
            col[(y * gw + x) * 3 + 2] = Double(c.2)
        }
    }
    // painted tiles (art/painted/map/tiles/<set>-<tile>.png, 64 x 128), as paintmap.c draws them:
    // all of such a tile is ground underneath, filled from the nearest ground where it isn't ground
    var paintedTiles: [Int: [UInt8]?] = [:]
    func painted(_ t: Int) -> [UInt8]? {
        if let p = paintedTiles[t] { return p }
        let path = "art/painted/map/tiles/\(w.setNumbers[t >> 6])-\(t & 63).png"
        let p = FileManager.default.fileExists(atPath: path) ? pixels(load(path), 64, 128) : nil
        paintedTiles[t] = p
        return p
    }
    for ty in 0 ..< th {
        for tx in 0 ..< tw where painted(w.tile(x0 / TW + tx, y0 / TH + ty)) != nil {
            // the tile's other pixels filled from the ground round them, a ring at a time
            func at(_ x: Int, _ y: Int) -> Int { (ty * TH + y) * gw + tx * TW + x }
            var changed = true
            while changed {
                let before = kind
                changed = false
                for y in 0 ..< TH { for x in 0 ..< TW where before[at(x, y)] < 0 {
                    var n = [Int](repeating: 0, count: names.count)
                    for dy in -1 ... 1 { for dx in -1 ... 1 where y + dy >= 0 && y + dy < TH && x + dx >= 0 && x + dx < TW {
                        let k = before[at(x + dx, y + dy)]
                        if k >= 0 { n[k] += 1 }
                    } }
                    if let g = n.indices.max(by: { n[$0] < n[$1] }), n[g] > 0 { kind[at(x, y)] = g; changed = true }
                } }
            }
        }
    }
    // a lone pixel among ground of one kind (a fleck in the grass) is that ground too
    for _ in 0 ..< 2 {
        let before = kind
        for y in 1 ..< gh - 1 {
            for x in 1 ..< gw - 1 {
                let n = [before[y * gw + x - 1], before[y * gw + x + 1], before[(y - 1) * gw + x], before[(y + 1) * gw + x]]
                for c in Set(n) where c >= 0 && c != before[y * gw + x] && n.filter({ $0 == c }).count >= 3 {
                    kind[y * gw + x] = c
                }
            }
        }
    }
    // each ground pixel takes the commonest kind of ground around it (5 x 5), so the grass
    // between the blades of long grass is long grass and borders are smooth
    do {
        let before = kind
        for y in 0 ..< gh {
            for x in 0 ..< gw where before[y * gw + x] >= 0 {
                var n = [Int](repeating: 0, count: names.count)
                for yy in max(y - 2, 0) ... min(y + 2, gh - 1) {
                    for xx in max(x - 2, 0) ... min(x + 2, gw - 1) where before[yy * gw + xx] >= 0 {
                        n[before[yy * gw + xx]] += 1
                    }
                }
                kind[y * gw + x] = n.indices.max(by: { n[$0] < n[$1] })!
            }
        }
    }
    if let orig = orig {
        var px = [UInt8](repeating: 255, count: W * H * 4)
        for y in 0 ..< H {
            for x in 0 ..< W {
                let s = ((y / Z) * gw + x / Z) * 3, o = (y * W + x) * 4
                for c in 0 ..< 3 { px[o + c] = UInt8(col[s + c]) }
            }
        }
        save(image(px, W, H), orig)
    }
    // soft masks: each kind's share of each output pixel, from the game pixels around it
    // (a tent filter a game pixel and a half wide), and the kept pixels' colour, bilinear
    let K = names.count
    var px = [UInt8](repeating: 255, count: W * H * 4)
    let r = 1.5
    for y in 0 ..< H {
        let fy = (Double(y) + 0.5) / Double(Z) - 0.5
        for x in 0 ..< W {
            let fx = (Double(x) + 0.5) / Double(Z) - 0.5
            var share = [Double](repeating: 0, count: K + 1)
            var keep = (0.0, 0.0, 0.0), keepW = 0.0
            var total = 0.0
            for gy in max(Int((fy - r).rounded(.up)), 0) ... min(Int((fy + r).rounded(.down)), gh - 1) {
                for gx in max(Int((fx - r).rounded(.up)), 0) ... min(Int((fx + r).rounded(.down)), gw - 1) {
                    let wt = max(0, 1 - abs(Double(gx) - fx) / r) * max(0, 1 - abs(Double(gy) - fy) / r)
                    if wt <= 0 { continue }
                    let i = gy * gw + gx
                    let kd = kind[i]
                    share[kd < 0 ? K : kd] += wt
                    total += wt
                    if kd < 0 {
                        keep.0 += col[i * 3] * wt; keep.1 += col[i * 3 + 1] * wt; keep.2 += col[i * 3 + 2] * wt
                        keepW += wt
                    }
                }
            }
            // a pixel that is kept in the game stays kept: walls keep their edges
            let gi = min(max(Int(fy.rounded()), 0), gh - 1) * gw + min(max(Int(fx.rounded()), 0), gw - 1)
            var out = (0.0, 0.0, 0.0)
            if kind[gi] < 0 && keepW > 0 {
                // the kept colour of the nearest pixels, sharp-ish
                let c = col[gi * 3 ..< gi * 3 + 3].map { $0 }
                out = ((c[0] + keep.0 / keepW) / 2, (c[1] + keep.1 / keepW) / 2, (c[2] + keep.2 / keepW) / 2)
            } else {
                let groundTotal = total - share[K]
                let wx = ((x0 * Z + x) % 1024 + 1024) % 1024, wy = ((y0 * Z + y) % 1024 + 1024) % 1024
                for i in 0 ..< K where share[i] > 0 {
                    let t = tex[names[i]]!
                    let o = (wy * 1024 + wx) * 4
                    let f = share[i] / groundTotal
                    out.0 += Double(t[o]) * f; out.1 += Double(t[o + 1]) * f; out.2 += Double(t[o + 2]) * f
                }
            }
            // a painted tile over it (premultiplied, at 4 to a game pixel: half the preview's 8)
            if let p = painted(w.tile(x0 / TW + (x / Z) / TW, y0 / TH + (y / Z) / TH)) {
                let o = ((((y0 * Z + y) / 2) & 127) * 64 + (((x0 * Z + x) / 2) & 63)) * 4
                let a = Double(p[o + 3]) / 255
                out = (Double(p[o]) + out.0 * (1 - a), Double(p[o + 1]) + out.1 * (1 - a), Double(p[o + 2]) + out.2 * (1 - a))
            }
            let o = (y * W + x) * 4
            px[o] = UInt8(min(max(out.0, 0), 255)); px[o + 1] = UInt8(min(max(out.1, 0), 255))
            px[o + 2] = UInt8(min(max(out.2, 0), 255))
        }
    }
    save(image(px, W, H), out)
}

let a = CommandLine.arguments
switch a.count > 1 ? a[1] : "" {
case "overview": overview(Int(a[2])!, a[3])
case "colours": colours(Int(a[2])!)
case "seed": seed(Int(a[2])!, a[3], a[4], soft: a.count > 5 && a[5] == "soft")
case "seamless": seamless(a[2], a[3], a.count > 4 ? Int(a[4])! : 256)
case "underlay":
    underlay(a[2], a[3], a[4], a.count > 5 ? Double(a[5])! : 12, a.count > 6 ? Double(a[6])! : 45)
case "calm":
    calm(a[2], a[3], a.count > 4 ? Double(a[4])! : 0.25, a.count > 5 ? Double(a[5])! : 0.6, a.count > 6 ? a[6] : nil)
case "shrink": shrink(a[2], a[3], Int(a[4])!)
case "tiles": tiles(Int(a[2])!, Int(a[3])!)
case "tileseed": tileseed(Int(a[2])!, Int(a[3])!, a[4])
case "tilepack": tilepack(Int(a[2])!, Int(a[3])!, a[4], a[5])
case "thingseed": thingseed(Int(a[2])!, Int(a[3])!, Int(a[4])!, Int(a[5])!, Int(a[6])!, a[7])
case "thingpack":
    var only = Set<String>(), skip = Set<String>()
    for x in a.dropFirst(9) { if x.hasPrefix("-") { skip.insert(String(x.dropFirst())) } else { only.insert(x) } }
    thingpack(Int(a[2])!, Int(a[3])!, Int(a[4])!, Int(a[5])!, Int(a[6])!, a[7], a[8], only: only, skip: skip)
case "find":
    let w = World(Int(a[2])!), r = Int(a[2])!
    guard let slot = w.setNumbers.firstIndex(of: Int(a[3])!) else { fatalError("no such set here") }
    let want = slot << 6 | Int(a[4])!
    var found = 0
    let xs = r > 7 ? 0 ..< 2048 : (r & 1) * 1024 ..< (r & 1) * 1024 + 1024
    outer: for y in w.yreg * 8 ..< w.yreg * 8 + 256 { for x in xs where w.tile(x, y) == want {
        print(x, y); found += 1; if found >= 8 { break outer }
    } }
case "tileat":
    // the tile numbers (set slot, tile) over an area of world tiles
    let w = World(Int(a[2])!), x0 = Int(a[3])!, y0 = Int(a[4])!
    for y in y0 ..< y0 + Int(a[6])! {
        print((x0 ..< x0 + Int(a[5])!).map { x in let t = w.tile(x, y); return "\(w.setNumbers[t >> 6]):\(t & 63)" }.joined(separator: " "))
    }
case "preview":
    preview(Int(a[2])!, Int(a[3])!, Int(a[4])!, Int(a[5])!, Int(a[6])!, a[7], a.count > 8 ? a[8] : nil)
default: print("usage: see the top of utility/sprites/maptiles.swift")
}
