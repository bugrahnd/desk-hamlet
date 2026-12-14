// posts real mouse and keyboard events: mac_mouse move X Y | click X Y | cmdhover X Y | cmdclick X Y | type TEXT | key CODE | wait S ...
import Cocoa
var a = Array(CommandLine.arguments.dropFirst())
let src = CGEventSource(stateID: .hidSystemState)
func mouse(_ t: CGEventType, _ p: CGPoint, _ f: CGEventFlags = []) { let e = CGEvent(mouseEventSource: src, mouseType: t, mouseCursorPosition: p, mouseButton: .left)!; e.flags = f; e.post(tap: .cghidEventTap); usleep(120000) }
func key(_ c: CGKeyCode, _ d: Bool, _ f: CGEventFlags = []) { let e = CGEvent(keyboardEventSource: src, virtualKey: c, keyDown: d)!; e.flags = f; e.post(tap: .cghidEventTap); usleep(60000) }
func pt() -> CGPoint { CGPoint(x: Double(a.removeFirst())!, y: Double(a.removeFirst())!) }
while !a.isEmpty {
  switch a.removeFirst() {
  case "move": mouse(.mouseMoved, pt())
  case "click": let p = pt(); mouse(.mouseMoved, p); mouse(.leftMouseDown, p); mouse(.leftMouseUp, p)
  case "rclick": let p = pt(); mouse(.mouseMoved, p); for t in [CGEventType.rightMouseDown, .rightMouseUp] { CGEvent(mouseEventSource: src, mouseType: t, mouseCursorPosition: p, mouseButton: .right)!.post(tap: .cghidEventTap); usleep(120000) }
  case "drag": let p = pt(), q = pt(); mouse(.mouseMoved, p); mouse(.leftMouseDown, p); for k in 1...10 { mouse(.leftMouseDragged, CGPoint(x: p.x + (q.x - p.x) * Double(k) / 10, y: p.y + (q.y - p.y) * Double(k) / 10)) }; mouse(.leftMouseUp, q)
  case "cmdhover": let p = pt(); key(55, true, .maskCommand); mouse(.mouseMoved, p, .maskCommand)
  case "cmdclick": let p = pt(); key(55, true, .maskCommand); mouse(.mouseMoved, p, .maskCommand); usleep(800000); mouse(.leftMouseDown, p, .maskCommand); mouse(.leftMouseUp, p, .maskCommand); key(55, false)
  case "cmdup": key(55, false)
  case "type": for u in a.removeFirst().utf16 { for d in [true, false] { let e = CGEvent(keyboardEventSource: src, virtualKey: 0, keyDown: d)!; var c = [u]; e.flags = []; e.keyboardSetUnicodeString(stringLength: 1, unicodeString: &c); e.post(tap: .cghidEventTap); usleep(30000) } }
  case "paste": key(9, true, .maskCommand); key(9, false, .maskCommand)
  case "selectall": key(0, true, .maskCommand); key(0, false, .maskCommand)
  case "key": let c = CGKeyCode(a.removeFirst())!; key(c, true); key(c, false)
  case "wait": usleep(UInt32(Double(a.removeFirst())! * 1e6))
  default: break
  }
}
print("trusted", AXIsProcessTrusted())
