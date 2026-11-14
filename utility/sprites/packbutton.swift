// packbutton.swift - a painted stone plaque on black cut to the button plate:
// cropped to the plaque, 192 x 64, see-through where the black was, grey, its average brightness
// set to 215 so the pen's colour (paint_button in hires.c) comes out a little lighter than itself
//
//   swift utility/sprites/packbutton.swift art/painted/bar/button-11.png assets/hires/button.png
//
// The painting is from "sh utility/sprites/paintbar.sh 11 button", from art/seeds/bar/button.png
// (a plain grey bevelled plate on black). From the repo root.
import CoreGraphics; import Foundation; import ImageIO; import UniformTypeIdentifiers
let a = CommandLine.arguments
let img = CGImageSourceCreateImageAtIndex(CGImageSourceCreateWithURL(URL(fileURLWithPath: a[1]) as CFURL, nil)!, 0, nil)!
func pixels(_ i: CGImage, _ w: Int, _ h: Int) -> [UInt8] {
    var p = [UInt8](repeating: 0, count: w * h * 4)
    let c = CGContext(data: &p, width: w, height: h, bitsPerComponent: 8, bytesPerRow: w * 4, space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    c.interpolationQuality = .high; c.draw(i, in: CGRect(x: 0, y: 0, width: w, height: h)); return p
}
let W0 = img.width, H0 = img.height, p0 = pixels(img, W0, H0)
func lum(_ p: [UInt8], _ o: Int) -> Double { (Double(p[o]) + Double(p[o + 1]) + Double(p[o + 2])) / 3 }
var x0 = W0, y0 = H0, x1 = 0, y1 = 0
for y in 0 ..< H0 { for x in 0 ..< W0 where lum(p0, (y * W0 + x) * 4) > 40 { x0 = min(x0, x); x1 = max(x1, x); y0 = min(y0, y); y1 = max(y1, y) } }
let crop = img.cropping(to: CGRect(x: x0, y: y0, width: x1 - x0 + 1, height: y1 - y0 + 1))!
let W = 192, H = 64
var p = pixels(crop, W, H)
var sum = 0.0, n = 0.0
for o in stride(from: 0, to: p.count, by: 4) where lum(p, o) > 40 { sum += lum(p, o); n += 1 }
let k = 215 / (sum / n)
for o in stride(from: 0, to: p.count, by: 4) {
    let l = lum(p, o), al = max(0, min(1, (l - 15) / 35))
    let g = min(255, l * k)
    let v = UInt8(g * al)
    p[o] = v; p[o + 1] = v; p[o + 2] = v; p[o + 3] = UInt8(255 * al)
}
let ctx = CGContext(data: &p, width: W, height: H, bitsPerComponent: 8, bytesPerRow: W * 4, space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
let d = CGImageDestinationCreateWithURL(URL(fileURLWithPath: a[2]) as CFURL, UTType.png.identifier as CFString, 1, nil)!
CGImageDestinationAddImage(d, ctx.makeImage()!, nil); CGImageDestinationFinalize(d)
print("plaque at \(x0),\(y0) to \(x1),\(y1); brightness x \(String(format: "%.2f", k))")
