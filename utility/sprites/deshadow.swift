// deshadow.swift in.png out.png: whiten a painting's cast shadow on its white background, so a
// thing cut from it (paintthings.sh) carries no grey smear: every bright, nearly colourless pixel
// (the channels averaging over 110 and within 30 of each other) becomes white. A thing painted in
// pale greys would lose them too; it suits the dark wooden cabinet it was made for.
// From the repo root:   swift utility/sprites/deshadow.swift art/painted/map/things/raw/wardrobe-steep-11.png /tmp/clean.png
// then shearthing.swift shear fits the clean painting onto the thing's outline (things.txt wardrobe).
import CoreGraphics
import Foundation
import ImageIO
import UniformTypeIdentifiers

let a = CommandLine.arguments
guard a.count == 3,
      let src = CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil),
      let img = CGImageSourceCreateImageAtIndex(src, 0, nil)
else {
    FileHandle.standardError.write("usage: deshadow.swift in.png out.png\n".data(using: .utf8)!)
    exit(2)
}
let w = img.width, h = img.height
var px = [UInt8](repeating: 0, count: w * h * 4)
let ctx = CGContext(data: &px, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4,
                    space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
ctx.draw(img, in: CGRect(x: 0, y: 0, width: w, height: h))
for i in 0 ..< w * h {
    let r = Int(px[i * 4]), g = Int(px[i * 4 + 1]), b = Int(px[i * 4 + 2])
    if max(r, g, b) - min(r, g, b) < 30 && r + g + b > 3 * 110 {
        px[i * 4] = 255; px[i * 4 + 1] = 255; px[i * 4 + 2] = 255
    }
}
let dest = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(dest, ctx.makeImage()!, nil)
if !CGImageDestinationFinalize(dest) {
    FileHandle.standardError.write("deshadow: couldn't write \(a[2])\n".data(using: .utf8)!)
    exit(1)
}
