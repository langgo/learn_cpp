fn main() {
    let truncated = [0xE4u8, 0xB8];
    let mixed = [0xE4u8, 0xB8, b'A'];
    let standalone = [0xFFu8, 0xFE];
    for (label, bytes) in [
        ("truncated", &truncated[..]),
        ("mixed", &mixed[..]),
        ("standalone", &standalone[..]),
    ] {
        let text = String::from_utf8_lossy(bytes);
        let chars: Vec<u32> = text.chars().map(|c| c as u32).collect();
        println!("{label} count={} chars={chars:?}", text.chars().count());
    }
}
