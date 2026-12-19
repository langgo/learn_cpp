fn main() {
    let signed = -8i8;
    let unsigned = 248u8;
    let distance = 2u32;
    println!("signed={} unsigned={}", signed >> distance, unsigned >> distance);
    let left: u8 = 3u8 << 1u32;
    println!("left={left}");
}
