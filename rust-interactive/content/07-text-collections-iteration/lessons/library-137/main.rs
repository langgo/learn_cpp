fn main() {
    let units = [0x4F60u16, 0x597D, 0xD83D, 0xDE00];
    let text = String::from_utf16(&units).unwrap();
    println!("{} chars={} bytes={}", text, text.chars().count(), text.len());
    let bad = [0x4F60u16, 0xD800, 0x597D];
    println!("strict_ok={}", String::from_utf16(&bad).is_ok());
    let lossy = String::from_utf16_lossy(&bad);
    println!("lossy={} chars={} bytes={}", lossy, lossy.chars().count(), lossy.len());
}
