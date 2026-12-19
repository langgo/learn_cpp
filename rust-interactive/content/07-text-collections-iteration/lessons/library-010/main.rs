fn main() {
    let text = "a\r\nb\nc\r\n\n";
    for line in text.lines() {
        println!("{line:?}");
    }
    println!("isolated={:?}", "x\ry".lines().next());
    println!("empty={}", "".lines().count());
}
